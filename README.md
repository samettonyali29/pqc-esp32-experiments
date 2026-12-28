# pqc-esp32-experiments

Benchmark and energy experiments for the five ESP32 PQC libraries
(fips203-mlkem-esp32, fips204-mldsa-esp32, fips205-slhdsa-esp32, sp800-208-lms-esp32, sp800-208-xmss-esp32) on the
M5StickC PLUS2 (ESP32-PICO-V3-02, 240 MHz, 2 MB PSRAM). The benchmark and the energy profile also build for
other ESP32 chips in a software-only mode; they were repeated on an ESP32-S3 board (see
[Other ESP32 chips](#other-esp32-chips-esp32-s3)).

Every experiment exists twice:

| Experiment | Headless firmware (measurements) | GUI firmware (demonstration) |
|---|---|---|
| Uniform benchmark | `pqc-benchmark/` | `pqc-benchmark-gui/` |
| Energy phases | `pqc-energy-profile/` | `pqc-energy-gui/` |

A third, headless-only firmware, `pqc-probe/`, holds three short follow-up
measurements (random numbers, Wi-Fi and the heap allocator, ML-DSA-87 memory);
see [Follow-up probe](#follow-up-probe-pqc-probe).

Both firmwares of an experiment run the same workloads from
`libraries/PQCBench` and print the same serial output. Every operation runs
at least 10 times (`MIN_RUNS`). Every run is printed and saved, and results
are reported as mean ± sample standard deviation.

The two firmwares differ only in what else runs on the board:

- **Headless** (used for the numbers in the paper). The display is never
  initialised, so there is no backlight, no SPI traffic and no UI task. The
  workload runs on core 1, driven over the serial port by a host script.
- **GUI**. The live screen uses the same layout as the library demos
  (`libraries/PQCGui`). The buttons select and start a group or phase. The
  UI task runs on core 0 at 5 Hz. The display adds power and bus traffic,
  so use these firmwares for demonstrations, not for the reported figures.

## Shared libraries

- `libraries/PQCBench`: the workloads, with no display code.
  - `pqcbench::run(cmd)` runs the benchmark groups.
  - `pqcenergy::prepare/measure` run the energy phases.
  - Results go to an `Observer`. The headless sketches only print its lines;
    the GUIs also update the screen. Callbacks run outside the timed
    regions.
- `libraries/PQCGui`: the screen layout of all demos, header-only.
  - Teal header with the algorithm and the bold parameter set, then
    "HW" and the battery level.
  - Three timing cards; the running card is grey with orange text.
  - An info and status line, then the footer.
  - `pqcgui::dump()` sends a screenshot over the serial port (`#` in the
    GUIs).

## Setup

This repository holds only the experiments. The five libraries are separate
repositories:

| Library | Repository |
|---|---|
| ML-KEM (FIPS 203) | https://github.com/ANONYMIZED-FOR-REVIEW/fips203-mlkem-esp32 |
| ML-DSA (FIPS 204) | https://github.com/ANONYMIZED-FOR-REVIEW/fips204-mldsa-esp32 |
| SLH-DSA (FIPS 205) | https://github.com/ANONYMIZED-FOR-REVIEW/fips205-slhdsa-esp32 |
| LMS/HSS (SP 800-208) | https://github.com/ANONYMIZED-FOR-REVIEW/sp800-208-lms-esp32 |
| XMSS/XMSS^MT (SP 800-208) | https://github.com/ANONYMIZED-FOR-REVIEW/sp800-208-xmss-esp32 |

Clone them next to this repository, so that all six folders share one
parent directory:

```
for r in pqc-esp32-experiments fips203-mlkem-esp32 fips204-mldsa-esp32 \
         fips205-slhdsa-esp32 sp800-208-lms-esp32 sp800-208-xmss-esp32; do
  git clone https://github.com/ANONYMIZED-FOR-REVIEW/$r.git
done
```

```
<parent>/
  fips203-mlkem-esp32/
  fips204-mldsa-esp32/
  fips205-slhdsa-esp32/
  sp800-208-lms-esp32/
  sp800-208-xmss-esp32/
  pqc-esp32-experiments/   (this repository)
```

`build.sh` and `pqc-benchmark/codesize.sh` look for the libraries in the
parent directory. To keep them somewhere else, set `LIBS_DIR`, e.g.
`LIBS_DIR=~/src bash build.sh pqc-benchmark`.

Requirements, with the versions used for all results in `results/` folders:

| Component | Version |
|---|---|
| arduino-cli | 1.5.2 |
| Arduino-ESP32 core (`esp32:esp32`) | 3.3.11 (ESP-IDF 5.5.5) |
| Board | M5StickC PLUS2, FQBN `esp32:esp32:m5stack_stickc_plus2` |
| Second board (software only) | ESP32-S3, FQBN `esp32:esp32:esp32s3:CDCOnBoot=cdc,PSRAM=opi,FlashSize=16M` |
| M5Unified | 0.2.21 (GUI firmwares only) |
| Python | 3.x with pyserial (3.5 used), for the host scripts |
| Power meter (energy) | FNIRSI FNB58, read over USB HID (Linux `hidraw`); see [Energy](#energy-pqc-energy-profile) |

Install the core and M5Unified with:

```
arduino-cli core install esp32:esp32@3.3.11
arduino-cli lib install M5Unified@0.2.21
pip install pyserial
```

## Build

```
bash build.sh pqc-benchmark                  # compile
bash build.sh pqc-benchmark /dev/ttyACM0     # compile and upload
bash build.sh pqc-benchmark /dev/ttyACM0 "-DMLDSA_ESP32_NO_REDUCE_RAM -DMLKEM_ESP32_USE_STACK"
                                          # alternative ML-KEM / ML-DSA memory modes (build B)
```

`build.sh` passes the five libraries, `libraries/PQCBench` and
`libraries/PQCGui`. By default it sets `-DLMS_ESP32_HW_SHA
-DXMSS_ESP32_HW_SHA`; the software measurements switch the SHA
accelerator off at run time. Build outputs go to `build/<sketch>/`.
Environment variables:

| Variable | Default | Use |
|---|---|---|
| `FQBN` | `esp32:esp32:m5stack_stickc_plus2` | board |
| `HW_FLAGS` | `-DLMS_ESP32_HW_SHA -DXMSS_ESP32_HW_SHA` | set it empty (`HW_FLAGS=`) for chips other than the original ESP32 |
| `BUILD` | `build/<sketch>` | build folder; use a separate one per board |
| `LIBS_DIR` | parent directory | where the five libraries are |

For example, the ESP32-S3 energy firmware:

```
FQBN=esp32:esp32:esp32s3:CDCOnBoot=cdc,PSRAM=opi,FlashSize=16M HW_FLAGS= \
  BUILD=$PWD/build/pqc-energy-profile-s3 bash build.sh pqc-energy-profile /dev/ttyACM0
```

## Benchmark (`pqc-benchmark/`)

The complete campaign is a single command. It builds and flashes each
firmware variant, runs all groups, and writes the logs, firmware sources,
build sizes and tables into one folder per campaign:

```
bash pqc-benchmark/run_campaign.sh /dev/ttyACM0 pqc-benchmark/results/<date>
```

| Segment | Build | Groups | Time |
|---|---|---|---|
| A1 | A (library defaults) | radio on: `k d n`; radio off: `c` | ~0.6 h |
| B1 | B (`-DMLKEM_ESP32_USE_STACK -DMLDSA_ESP32_NO_REDUCE_RAM`) | radio on: `k d`; radio off: `c q` | ~0.6 h |
| B2 | B with `-DMEM_STACK_KB=8` | radio off: `r` | ~5 min |
| B3 | B | radio never switched on: `d` | ~5 min |
| A2 | A | radio on: `s l x` | ~12.5 h |
| A3 | A | radio off: `m` | ~5.3 h |

Each segment resets the board. B3 exists because ML-DSA-87 fast-sign needs
about 107 KB of internal heap: once Wi-Fi has been started, it keeps about
19 KB of internal RAM even after it is stopped and leaves the rest
fragmented (see the probe results), so these runs fail in B1 on the PLUS2.
Single segments can be repeated, e.g. `… run_campaign.sh PORT DIR A1`.
`run_campaign.sh` also reads `FQBN`, `HW_FLAGS` (as `build.sh`) and
`GROUP_TIMEOUT` (seconds per group, default 30000).

The steps can also be run by hand:

```
R=pqc-benchmark/results/<date>
python3 pqc-benchmark/run_bench.py /dev/ttyACM0 $R/run_A1.log wekdnoc 30000
python3 pqc-benchmark/analyze.py $R/run_*.log > $R/summary.md
python3 pqc-benchmark/sizes.py $R > $R/sizes.md   # also writes $R/sizes.csv
bash pqc-benchmark/codesize.sh > $R/codesize.csv
```

Groups:

| Command | Group |
|---|---|
| `k` | ML-KEM |
| `d` | ML-DSA |
| `s` | SLH-DSA |
| `l` | LMS/HSS |
| `x` | XMSS/XMSS^MT |
| `n` | NVS state costs |
| `c` | radio control (run with the radio off) |
| `m` | memory |
| `q` | memory, ML-KEM + ML-DSA |
| `r` | memory, ML-DSA |
| `w` / `o` | radio on / off |
| `e` | environment |

"Radio on" means the Wi-Fi station is started but not connected, so
`esp_fill_random()` returns true random numbers. The radio control group
`c` repeats all ML-KEM and ML-DSA sets and a subset of the hash-based sets
with the radio off.

Runs per operation:

| Operation | Runs |
|---|---|
| ML-KEM, ML-DSA | 1000 |
| SLH-DSA keygen and sign | 10 |
| SLH-DSA verify | 10 |
| LMS/XMSS key generation | 10 |
| LMS/XMSS sign and verify | 256 (32 for LMS H5 and the XMSS^MT sets with 2^5 signatures per tree) |
| NVS state: key generation, load, first and second sign after a load | 10 |
| NVS state: sign | 100 (+20 after loads) |
| NVS state: raw 8-byte write | 200 |
| memory group, each operation | 10 (fresh key each run) |

The full campaign takes about 19 hours. `analyze.py` combines the logs of
all segments.

`analyze.py` writes:

- `summary.md`: tables with mean ± SD; rows with fewer than 10 runs are
  flagged;
- `timings.csv`: one row per operation (n, mean, SD, median, min, max);
- `runs.csv`: every run;
- `memory.csv`: mean, SD and max per operation;
- `memory_runs.csv`: every memory run;
- `state.csv`.

The output format is described in `libraries/PQCBench/src/PQCBench.cpp`.
`results/` holds one folder per measurement campaign:

- `preliminary-2026-10-08/` is the first campaign. Some operations ran fewer
  than 10 times there, and its radio control covered fewer sets. See the
  README in that folder before using its numbers.
- `2026-10-09/`: the full campaign on the M5StickC PLUS2 (the numbers in the
  paper).
- `2026-12-25-esp32s3-check/`: a 16-minute check run on the ESP32-S3
  (commands `ewkoc`) before its campaign.
- `2026-12-25-esp32s3/`: the full campaign on the ESP32-S3, software only
  (18.3 h, `GROUP_TIMEOUT=50000`).

`pqc-benchmark-gui/` usage:

- Button B selects the group; button A runs it.
- The radio is switched on at start.
- Serial commands and the CSV output are the same as in the headless
  firmware.

## Other ESP32 chips (ESP32-S3)

On every chip except the original ESP32, `PQCBench.cpp` and `PQCEnergy.cpp`
build in a software-only mode (`PQCBENCH_SW_ONLY`, `PQCENERGY_SW_ONLY`; can
also be set by hand). The SHA-accelerator code paths of the libraries were
validated on the original ESP32 only, so this mode:

- leaves out the accelerator rows and phases and the accelerator self-tests;
- runs in software the rows that use the accelerator on the original ESP32
  (LMS H15, NVS state, hash-based memory and radio-control rows), labelled SW.

The environment line (`E,…`) records `chip`, `chip_rev`, `psram` and
`sw_only`. The ESP32-S3 campaign:

```
FQBN=esp32:esp32:esp32s3:CDCOnBoot=cdc,PSRAM=opi,FlashSize=16M HW_FLAGS= GROUP_TIMEOUT=50000 \
  bash pqc-benchmark/run_campaign.sh /dev/ttyACM0 pqc-benchmark/results/<date>-esp32s3
```

The host scripts reset the board through RTS, which also works over the
ESP32-S3's USB-Serial/JTAG port.

## Follow-up probe (`pqc-probe/`)

Three short measurements on the PLUS2 (about 30 min of device time) that
answer questions the benchmark cannot:

- **E1, random numbers:** cost of `esp_fill_random()` for 4–1,024 bytes, and
  the random bytes and time per lattice operation, with Wi-Fi never started,
  with the SAR-ADC entropy source on (`bootloader_random_enable()`), with
  Wi-Fi started (also with power save off, `WIFI_PS_NONE`) and after Wi-Fi
  was stopped.
- **E2, Wi-Fi and the heap:** number and time of the
  `heap_caps_aligned_alloc` / `heap_caps_free` calls of each ML-KEM and
  ML-DSA operation in the same states, and a micro-benchmark of every
  allocation size seen.
- **E3, ML-DSA-87 fast signing:** every allocation request of one
  signature with the free internal RAM and the largest free block
  (`heap_caps_get_largest_free_block`) just before it.

Link-time wrappers (`-Wl,--wrap=heap_caps_aligned_alloc,…`, set by the
script) count and time the calls of the probe task only. Builds A and B are
those of the benchmark; Ap and Bp add `PROBE_PAD` bytes (default 28,568) of
static padding, so that the free internal RAM matches that of the benchmark
firmware (142,772 bytes at boot).

```
bash pqc-probe/run_probe.sh /dev/ttyACM0 pqc-probe/results/<date> A B Ap Bp
```

The output format is described at the top of `pqc-probe.ino`.
`results/2026-12-25-plus2/summary.md` has the results.

## Energy (`pqc-energy-profile/`)

The energy firmware runs one workload per phase. Each phase runs for at least
45 s and until every operation has completed at least 10 runs, so a phase can
take longer than 45 s. The phases are:

- idle and busy loop;
- ML-KEM-768 (key generation, encapsulation, decapsulation);
- ML-DSA-65 (key generation, signing, verification);
- SLH-DSA-SHA2-128f in software and with the SHA accelerator, and
  SLH-DSA-SHAKE-128f (key generation, signing, verification);
- HSS H10+H10 and XMSS^MT 20/4_256 signing and verification, each in
  software and with the SHA accelerator;
- HSS H10+H10 and XMSS^MT 20/4_256 key generation, each in software and
  with the SHA accelerator (a new key per run, state in RAM);
- an NVS write loop;
- idle again, to check for drift.

That is 17 phases on the original ESP32 and 12 in the software-only build.
Key generation is measured for every scheme: the ML-KEM, ML-DSA and SLH-DSA
phases generate a new key in every iteration. The firmware prints `ERROR`
lines for failed calls (none in the results). On the PLUS2 it also reports
the battery voltage (`READY …,batt_mv=`, `BATT,`).

Energy per operation:

- E_total = P × t_op;
- E_incremental = (P − P_idle) × t_op,

with P the mean power of the phase, t_op the mean time of the operation in
that phase, and P_idle from phase 1 of the same profile.

### With an FNIRSI FNB58 (automatic)

Connect the board to the meter's Type-C output, the meter's Type-C input to
power, and the meter's Micro-USB "PC" port to the host. The meter is a USB
HID device (2E3C:5558); on Linux, give your user access to it, e.g.

```
SUBSYSTEM=="hidraw", ATTRS{idVendor}=="2e3c", ATTRS{idProduct}=="5558", MODE="0660", GROUP="plugdev"
```

in `/etc/udev/rules.d/70-fnb58.rules`. Then:

```
python3 pqc-energy-profile/fnb58.py --seconds 10          # check the meter (samples/s, checksum errors)
python3 pqc-energy-profile/run_energy_fnb58.py /dev/ttyACM0 pqc-energy-profile/results/<date> [reps] [settle_s] [tail_s]
```

`run_energy_fnb58.py` logs the meter continuously (100 samples/s) on the
same PC clock as the serial phase markers, resets the board for each of
`reps` complete profiles (default 3), and takes the mean power of each
phase from its measuring window minus `settle_s` (default 3 s) at the start
and `tail_s` (default 1 s) at the end. It writes `meter.csv` (every sample),
`serial.log`, `phases.csv`, `energy.csv` and `summary.csv` (mean and SD over
the profiles). The meter protocol is described at the top of `fnb58.py`.

### With a display-only meter (manual)

```
python3 pqc-energy-profile/run_energy.py /dev/ttyACM0 energy.csv
```

The script starts each phase and shows the time in the phase, marking when
the reading has settled ("READ NOW"). It then asks for the power shown by
the meter (e.g. FNIRSI FNB-C2) and writes the energy per operation as
mean ± SD to `energy.csv`, and every run to `energy_runs.csv`. The meter
gives one power value per phase, so the SD of the energy is the SD of the
run times scaled by P.

### Battery

The meter only sees the board's own consumption if no current flows into or
out of a battery. Check before measuring:

- `battery-check/` (M5StickC PLUS2): prints the battery voltage (GPIO38) once
  per second. A full battery reads about 4.2 V, and its voltage and the meter
  current stay constant.
- `gauge-check-bq27220/`: reads a TI BQ27220 fuel gauge (I2C 0x55; SDA IO8,
  SCL IO18 by default, as on the ESP32-S3 board used here): voltage, battery
  current (positive while charging), state of charge and status flags.
- `charger-check-bq25896/`: read-only register dump of a TI BQ25896 charger
  (I2C 0x6B), with the gauge current.

Each is a plain Arduino sketch; flash it with arduino-cli and read the
serial port at 115200 baud. All three only read.

### Results

- `results/2026-12-25-plus2/`: PLUS2, 13 phases without key generation
  (superseded by the next folder).
- `results/2026-12-25-plus2-kg/`: PLUS2, 17 phases with key generation
  (3 profiles, battery full).
- `results/2026-12-28-esp32s3/`: ESP32-S3 board, 12 software phases
  (3 profiles); `battery-check/` holds the gauge and charger logs (no battery
  current).

Each folder has a `summary.md` and the firmware sources used in `firmware/`.

`pqc-energy-gui/` usage:

- Button B selects the first phase; button A runs from there to the end.
- Phases follow the same rule: at least 45 s and at least 10 runs per
  operation.
- The display stays on during every phase.

## License

Licensed under the **Apache License, Version 2.0** (see `LICENSE`). The
five PQC libraries are separate repositories with their own licenses and
credits.
