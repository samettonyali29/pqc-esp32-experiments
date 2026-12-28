#!/usr/bin/env python3
# Copyright (c) 2026 The pqc-esp32-experiments authors
# SPDX-License-Identifier: Apache-2.0
"""
Host driver for pqc-energy-profile with an FNIRSI FNB58 USB meter logged over
USB HID (fnb58.py): runs every phase, logs the meter continuously on the same
PC clock as the serial phase markers, and computes the mean power of each
measuring window from the samples.

Usage: run_energy_fnb58.py PORT OUTDIR [reps] [settle_s] [tail_s]
  reps      complete profiles, each after a board reset (default 3)
  settle_s  seconds dropped at the start of each window (default 3)
  tail_s    seconds dropped before the window ends (default 1)

A window starts when the board prints "PHASE,k,name,measuring" and ends
when it prints the first "T," line (the per-run times are printed after the
window, so printing is not in the window).

Energy per operation (as pqc-energy-profile): E_total = P_phase * t_op,
E_incremental = (P_phase - P_idle) * t_op, with P_idle from phase 1 (Idle)
of the same profile. t_op: mean time of the operation in the phase.

Writes to OUTDIR
  meter.csv     every meter sample: t_host_s, V, A
  serial.log    every serial line with its host time
  phases.csv    rep, phase, name, window_s, samples, P_mean_W, P_sd_W, V_mean, I_mean_mA, batt_mV
  energy.csv    rep, phase, name, op, runs, t_mean_ms, t_sd_ms, P_W, P_idle_W, E_total_mJ, E_incr_mJ
  summary.csv   per phase and op over the reps: mean and SD of P, t, E_total, E_incr
"""
import csv
import os
import statistics as st
import sys
import threading
import time

import serial

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fnb58 import FNB58  # noqa: E402


class MeterLog(threading.Thread):
    def __init__(self, path):
        super().__init__(daemon=True)
        self.samples = []  # (t, V, A)
        self.stop = threading.Event()
        self.fh = open(path, "w", newline="")
        self.w = csv.writer(self.fh)
        self.w.writerow(["t_host_s", "voltage_V", "current_A"])
        self.m = FNB58()

    def run(self):
        self.m.start()
        t_start = time.time()
        while not self.stop.is_set():
            for t, v, a, *_ in self.m.samples(1.0):
                if t - t_start < 1.0:  # start-up burst
                    continue
                self.samples.append((t, v, a))
                self.w.writerow([f"{t:.4f}", f"{v:.5f}", f"{a:.5f}"])
        self.fh.flush()
        self.m.close()

    def window(self, t0, t1):
        return [(v, a) for t, v, a in self.samples if t0 <= t < t1]


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    port, out = sys.argv[1], sys.argv[2]
    reps = int(sys.argv[3]) if len(sys.argv) > 3 else 3
    settle = float(sys.argv[4]) if len(sys.argv) > 4 else 3.0
    tail = float(sys.argv[5]) if len(sys.argv) > 5 else 1.0
    os.makedirs(out, exist_ok=True)
    meter = MeterLog(os.path.join(out, "meter.csv"))
    meter.start()
    slog = open(os.path.join(out, "serial.log"), "w")

    s = serial.Serial()
    s.port, s.baudrate, s.timeout = port, 115200, 0.2
    s.dtr = False
    s.rts = False
    s.open()

    def readline(deadline):
        while time.time() < deadline:
            ln = s.readline().decode(errors="replace").strip()
            if ln:
                t = time.time()
                slog.write(f"{t:.4f} {ln}\n")
                if "Guru Meditation" in ln or "abort()" in ln:
                    sys.exit("device crashed: " + ln)
                return t, ln
        return None, None

    def kv(line):
        return dict(x.split("=", 1) for x in line.split(",")[1:] if "=" in x)

    phase_rows, energy_rows = [], []
    for rep in range(1, reps + 1):
        s.rts = True  # reset the board
        time.sleep(0.1)
        s.rts = False
        deadline, ready = time.time() + 20, None
        while time.time() < deadline:
            _, ln = readline(deadline)
            if ln and ln.startswith("READY pqc-energy-profile"):
                ready = kv(ln)
                break
        if ready is None:
            sys.exit("no READY line from the board")
        nph = int(ready["phases"])
        batt = ready.get("batt_mv", "")
        print(f"rep {rep}/{reps}: {nph} phases, phase_s {ready['phase_s']}, battery {batt or '-'} mV",
              flush=True)
        idle_w = None
        for k in range(1, nph + 1):
            s.write(b"g")
            name, t_meas, t_end, result, runs = "?", None, None, None, {}
            deadline = time.time() + 6 * 3600
            while result is None:
                t, ln = readline(deadline)
                if ln is None:
                    sys.exit(f"timeout in phase {k}")
                if ln.startswith("PHASE,") and ln.endswith(",ready"):
                    name = ln.split(",")[2]
                elif ln.startswith("PHASE,") and ln.endswith(",measuring"):
                    t_meas = t
                elif ln.startswith("T,"):
                    if t_end is None:
                        t_end = t
                    _, _, op, _, us = ln.split(",")
                    runs.setdefault(op, []).append(int(us) / 1000.0)
                elif ln.startswith("RESULT,"):
                    result = ln
                    if t_end is None:
                        t_end = t
            time.sleep(0.2)  # let the meter thread catch up
            w = meter.window(t_meas + settle, t_end - tail)
            p = [v * a for v, a in w]
            pm = st.fmean(p) if p else float("nan")
            psd = st.stdev(p) if len(p) > 1 else 0.0
            vm = st.fmean([v for v, _ in w]) if w else float("nan")
            im = st.fmean([a for _, a in w]) * 1000 if w else float("nan")
            if k == 1:
                idle_w = pm
            phase_rows.append([rep, k, name, round(t_end - t_meas, 2), len(p), round(pm, 5),
                               round(psd, 5), round(vm, 5), round(im, 3), batt])
            msg = f"  {k:2d} {name:24s} {t_end - t_meas:6.1f} s  {len(p):5d} samples  P = {pm * 1000:7.2f} ± {psd * 1000:5.2f} mW"
            for op, t_ms in runs.items():
                tm = st.fmean(t_ms)
                tsd = st.stdev(t_ms) if len(t_ms) > 1 else 0.0
                e_tot = pm * tm
                e_inc = (pm - idle_w) * tm
                energy_rows.append([rep, k, name, op, len(t_ms), round(tm, 4), round(tsd, 4),
                                    round(pm, 5), round(idle_w, 5), round(e_tot, 5), round(e_inc, 5)])
                if k > 2:
                    msg += f" | {op} {tm:.2f} ms: {e_tot:.3f} / {e_inc:.3f} mJ"
            print(msg, flush=True)
        while True:  # PROFILE,complete and the battery line after it
            _, ln = readline(time.time() + 3)
            if ln is None or ln.startswith("BATT"):
                break

    meter.stop.set()
    meter.join(timeout=5)
    slog.close()
    with open(os.path.join(out, "phases.csv"), "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["rep", "phase", "name", "window_s", "samples", "P_mean_W", "P_sd_W", "V_mean",
                    "I_mean_mA", "batt_mV"])
        w.writerows(phase_rows)
    with open(os.path.join(out, "energy.csv"), "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["rep", "phase", "name", "op", "runs", "t_mean_ms", "t_sd_ms", "P_W", "P_idle_W",
                    "E_total_mJ", "E_incr_mJ"])
        w.writerows(energy_rows)
    groups = {}
    for r in energy_rows:
        groups.setdefault((r[1], r[2], r[3]), []).append(r)
    with open(os.path.join(out, "summary.csv"), "w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["phase", "name", "op", "reps", "P_mean_W", "P_sd_W", "t_mean_ms", "t_sd_ms",
                    "E_total_mean_mJ", "E_total_sd_mJ", "E_incr_mean_mJ", "E_incr_sd_mJ"])
        for (k, name, op), rs in sorted(groups.items()):
            def ms(i):
                xs = [r[i] for r in rs]
                return round(st.fmean(xs), 5), round(st.stdev(xs), 5) if len(xs) > 1 else 0.0
            pm, psd = ms(7)
            tm, tsd = ms(5)
            et, etsd = ms(9)
            ei, eisd = ms(10)
            w.writerow([k, name, op, len(rs), pm, psd, tm, tsd, et, etsd, ei, eisd])
    print(f"written to {out}; meter: {len(meter.samples)} samples, "
          f"{meter.m.bad_crc} checksum errors", flush=True)


if __name__ == "__main__":
    main()
