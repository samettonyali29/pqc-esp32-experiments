#!/usr/bin/env python3
# Copyright (c) 2026 The pqc-esp32-experiments authors
# SPDX-License-Identifier: Apache-2.0
"""Reader for the FNIRSI FNB58 USB power meter over USB HID (Linux hidraw).

Protocol, as implemented by the open-source loggers OpenFNB58 (fnb58.py) and
baryluk/fnirsi-usb-power-data-logger (fnirsi_logger.py); not documented by FNIRSI:
  - 64-byte reports on HID interface 3 of 2E3C:5558 (the meter's Micro-USB "PC" port).
  - Start: aa 81 00..00 8e, then aa 82 00..00 96 twice (FNB58). Keep-alive: aa 83 00..00 9e
    about once per second, otherwise the meter stops streaming.
  - Data report: [0]=aa [1]=04, then 4 samples of 15 bytes:
      voltage uint32-LE / 1e5 V, current uint32-LE / 1e5 A, D+ / D- uint16-LE / 1e3 V,
      1 unknown byte, temperature uint16-LE / 10 degC.
    [63] = CRC-8 (poly 0x39, init 0x42, no reflection) over bytes [1:63].

Each sample gets a host timestamp by spreading the 4 samples of a report evenly over the
measured report interval, so the samples share the PC clock with the serial phase markers.

Usage:  python3 fnb58.py --seconds 10 [--csv out.csv]
"""
import argparse
import glob
import os
import select
import struct
import sys
import time

VID, PID = 0x2E3C, 0x5558


def crc8(data):
    crc = 0x42
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x39) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
    return crc


def command(code):
    inner = bytes([code]) + bytes(61)
    return bytes([0xAA]) + inner + bytes([crc8(inner)])


CMD_START1, CMD_START2, CMD_KEEPALIVE = command(0x81), command(0x82), command(0x83)
assert (CMD_START1[-1], CMD_START2[-1], CMD_KEEPALIVE[-1]) == (0x8E, 0x96, 0x9E)


def find_hidraw():
    want = 'HID_ID=0003:%08X:%08X' % (VID, PID)
    for d in sorted(glob.glob('/sys/class/hidraw/hidraw*')):
        with open(os.path.join(d, 'device', 'uevent')) as f:
            if want in f.read():
                return '/dev/' + os.path.basename(d)
    raise SystemExit('FNB58 (2E3C:5558) not found; is the Micro-USB "PC" port connected?')


def decode(report):
    """Return a list of 4 (V, A, D+, D-, degC) tuples, None for a non-data report,
    or raise ValueError on a checksum error."""
    if len(report) != 64 or report[0] != 0xAA or report[1] != 0x04:
        return None
    if crc8(report[1:63]) != report[63]:
        raise ValueError('checksum')
    out = []
    for i in range(4):
        o = 2 + 15 * i
        v, a = struct.unpack_from('<II', report, o)
        dp, dn = struct.unpack_from('<HH', report, o + 8)
        t, = struct.unpack_from('<H', report, o + 13)
        out.append((v / 1e5, a / 1e5, dp / 1e3, dn / 1e3, t / 10))
    return out


class FNB58:
    def __init__(self, path=None):
        self.path = path or find_hidraw()
        self.fd = os.open(self.path, os.O_RDWR)
        self.bad_crc = 0
        self.other = 0

    def _write(self, cmd):
        for _ in range(5):
            try:
                os.write(self.fd, cmd)
                return
            except OSError:
                time.sleep(0.15)
        raise SystemExit('cannot write to ' + self.path)

    def _drain(self):
        while select.select([self.fd], [], [], 0.02)[0]:
            os.read(self.fd, 64)

    def start(self):
        self._drain()
        for cmd in (CMD_START1, CMD_START2, CMD_START2):
            self._write(cmd)
            time.sleep(0.05)
        self.next_keepalive = time.time() + 1.0
        self.last = None

    def samples(self, seconds):
        """Yield (host_time, V, A, D+, D-, degC) for `seconds`."""
        end = time.time() + seconds
        while time.time() < end:
            now = time.time()
            if now >= self.next_keepalive:
                self._write(CMD_KEEPALIVE)
                self.next_keepalive = now + 1.0
            if not select.select([self.fd], [], [], 0.5)[0]:
                continue
            rep = os.read(self.fd, 64)
            t = time.time()
            try:
                s = decode(rep)
            except ValueError:
                self.bad_crc += 1
                continue
            if s is None:
                self.other += 1
                continue
            dt = (t - self.last) / 4 if self.last and t - self.last < 0.2 else 0.01
            self.last = t
            for k, x in enumerate(s):
                yield (t - (3 - k) * dt,) + x

    def close(self):
        self._drain()
        os.close(self.fd)


def stats(xs):
    n = len(xs)
    m = sum(xs) / n
    sd = (sum((x - m) ** 2 for x in xs) / (n - 1)) ** 0.5 if n > 1 else 0.0
    return m, sd, min(xs), max(xs)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--seconds', type=float, default=10)
    ap.add_argument('--csv')
    ap.add_argument('--device')
    a = ap.parse_args()
    m = FNB58(a.device)
    m.start()
    rows = list(m.samples(a.seconds))
    m.close()
    if not rows:
        raise SystemExit('no data reports received')
    if a.csv:
        with open(a.csv, 'w') as f:
            f.write('t_host_s,voltage_V,current_A,dp_V,dn_V,temp_C\n')
            for r in rows:
                f.write('%.4f,%.5f,%.5f,%.3f,%.3f,%.1f\n' % r)
    span = rows[-1][0] - rows[0][0]
    print('device %s: %d samples in %.2f s = %.1f samples/s; %d checksum errors, %d other reports'
          % (m.path, len(rows), span, (len(rows) - 1) / span if span else 0, m.bad_crc, m.other))
    for name, col, unit, scale in (('voltage', 1, 'V', 1), ('current', 2, 'mA', 1e3),
                                   ('power', None, 'mW', 1e3), ('temperature', 5, 'degC', 1)):
        xs = [r[1] * r[2] if col is None else r[col] for r in rows]
        mu, sd, lo, hi = stats(xs)
        print('%-11s mean %.4f  SD %.4f  min %.4f  max %.4f %s' % (name, mu * scale, sd * scale, lo * scale,
                                                                   hi * scale, unit))
    cur = sorted({round(r[2] * 1e5) for r in rows})
    steps = [b - a for a, b in zip(cur, cur[1:])]
    print('distinct current codes: %d; smallest step %s x 10 uA' % (len(cur), min(steps) if steps else '-'))


if __name__ == '__main__':
    main()
