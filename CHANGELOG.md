# Changelog

## 0.2.0 (2026-12-28)

Follow-up measurements for the first revision of the paper. On the original
ESP32 (M5StickC PLUS2) the benchmark firmware measures exactly as in 0.1.0,
so the 2026-10-09 results remain reproducible.

### Added

- `pqc-probe/`: headless probe firmware and `run_probe.sh` for three short
  measurements on the PLUS2: cost of `esp_fill_random()` and random bytes per
  lattice operation (also with the SAR-ADC entropy source); number and time of
  heap allocations per ML-KEM / ML-DSA operation with Wi-Fi never started,
  started and stopped; allocation trace of ML-DSA-87 fast signing with the
  largest free block. Results: `pqc-probe/results/2026-12-25-plus2/`.
- Software-only mode for chips other than the original ESP32
  (`PQCBENCH_SW_ONLY`, `PQCENERGY_SW_ONLY`, on by default there): no
  SHA-accelerator rows or phases; rows that use the accelerator on the ESP32
  run in software and are labelled SW. The environment line records `chip`,
  `chip_rev`, `psram` and `sw_only`; cycles above 15 s use the actual CPU clock.
- ESP32-S3 results: full campaign `pqc-benchmark/results/2026-12-25-esp32s3/`
  and check run `2026-12-25-esp32s3-check/`.
- Energy profile: key generation for every scheme (ML-KEM, ML-DSA and SLH-DSA
  phases time key generation; new HSS H10+H10 and XMSS^MT 20/4 key-generation
  phases in software and with the accelerator), 17 phases on the ESP32 and 12
  in the software-only build; `ERROR` lines for failed calls; battery voltage
  on the PLUS2 (`batt_mv=`, `BATT,`).
- `pqc-energy-profile/fnb58.py` (FNIRSI FNB58 reader over USB HID) and
  `run_energy_fnb58.py` (automatic profiles with continuous meter logging).
- Battery checks: `battery-check/` (PLUS2), `gauge-check-bq27220/` and
  `charger-check-bq25896/` (read-only).
- Energy results: `pqc-energy-profile/results/2026-12-25-plus2-kg/` (PLUS2,
  with key generation), `2026-12-28-esp32s3/` (ESP32-S3, with battery checks)
  and the superseded first PLUS2 run `2026-12-25-plus2/`.
- `.gitignore`, `CHANGELOG.md`.

### Changed

- `build.sh`, `pqc-benchmark/run_campaign.sh`: board, accelerator flags, build
  folder and group timeout from the environment (`FQBN`, `HW_FLAGS`, `BUILD`,
  `GROUP_TIMEOUT`); the campaign log records the board and flags.
- `pqc-benchmark.ino`, `pqc-energy-profile.ino`: PLUS2-specific pins only on
  the PLUS2.
- `libraries/PQCBench` 0.2.0 (`PQCGui` unchanged, 0.1.0).
- README: ESP32-S3, probe, FNB58 and battery sections.

## 0.1.0 (2026-10-12)

Benchmark and energy firmware, scripts and results of the 2026-10-09
campaign on the M5StickC PLUS2.
