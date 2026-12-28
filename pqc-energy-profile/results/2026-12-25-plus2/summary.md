# Energy per operation, M5StickC PLUS2, FNIRSI FNB58 (2026-12-25)

Firmware `pqc-energy-profile` (build A defaults: ML-KEM heap mode, ML-DSA reduced RAM; built with -DLMS_ESP32_HW_SHA -DXMSS_ESP32_HW_SHA),
driver `run_energy_fnb58.py` (copies in `firmware/`). Wi-Fi and Bluetooth never started, display not initialised, CPU 240 MHz, workload on core 1.
Meter in the USB supply line (Type-C in/out), logged over its HID port at 100 samples/s (230,851 samples, 0 checksum errors).
Three complete profiles, each after a board reset. Window = from "measuring" + 3 s to the end of the loop − 1 s (≈ 4,100 samples per 45-s phase).
Battery 4,243–4,245 mV at the start of the profiles and 4,240–4,241 mV at the end (full; no charging current).
Power is board-level at the 5.07-V USB input (includes the PLUS2's regulators). E_total = P_phase × t_op; E_incr = (P_phase − P_idle) × t_op,
P_idle from phase 1 of the same profile. Values: mean over the 3 profiles (SD over profiles in summary.csv).

| Phase | P (mW) | Operation | t (ms) | E_total (mJ) | E_incr (mJ) |
|---|---|---|---|---|---|
| Idle | 185.9 | — | — | — | — |
| Busy loop, one core | 251.0 | 1M-iteration loop | 50.21 | 12.60 | 3.27 |
| ML-KEM-768 | 281.0 | keygen / encaps / decaps | 6.16 / 7.42 / 9.19 | 1.73 / 2.09 / 2.58 | 0.59 / 0.71 / 0.87 |
| ML-DSA-65 (reduced RAM) | 286.4 | sign / verify | 140.4 / 22.62 | 40.2 / 6.48 | 14.1 / 2.27 |
| SLH-DSA-SHA2-128f, software | 283.9 | sign / verify | 2,610 / 157.6 | 741.0 / 44.7 | 255.8 / 15.4 |
| SLH-DSA-SHA2-128f, SHA accelerator | 279.3 | sign / verify | 1,058 / 63.6 | 295.6 / 17.8 | 98.9 / 5.94 |
| SLH-DSA-SHAKE-128f | 287.2 | sign / verify | 12,319 / 728.7 | 3,538 / 209.3 | 1,248 / 73.8 |
| HSS H10+H10 W4, software | 293.3 | sign / verify | 35.27 / 24.82 | 10.34 / 7.28 | 3.79 / 2.66 |
| HSS H10+H10 W4, SHA accelerator | 285.8 | sign / verify | 12.71 / 7.74 | 3.63 / 2.21 | 1.27 / 0.77 |
| XMSS^MT 20/4_256, software | 293.2 | sign / verify | 178.2 / 211.8 | 52.2 / 62.1 | 19.1 / 22.7 |
| XMSS^MT 20/4_256, SHA accelerator | 276.3 | sign / verify | 46.10 / 50.33 | 12.74 / 13.90 | 4.17 / 4.55 |
| NVS write loop | 310.0 | 8-byte NVS write | 4.38 | 1.36 | 0.54 |
| Idle again (drift) | 186.4 | — | — | — | — |

- Repeatability: phase power SD over the three profiles ≤ 0.4 mW (≤ 0.15%); idle drift +0.5 mW (0.26%) over each ~16-min profile.
- Within a window, the sample SD is ≤ 0.25 mW for the lattice and software-hash phases, 1–6 mW for accelerator and hash-based phases,
  and 36 mW for the NVS loop (flash erase/write bursts).
- The SHA accelerator lowers both the time and the phase power: SLH-DSA-SHA2-128f signing 255.8 → 98.9 mJ incremental (2.6×),
  HSS signing 3.79 → 1.27 mJ (3.0×), XMSS^MT signing 19.1 → 4.17 mJ (4.6×).
- Method limits: one power value per phase, so operations that share a phase (ML-KEM keygen/encaps/decaps, sign/verify) are assumed to draw
  the same power; the meter's 10-ms sampling cannot resolve millisecond operations individually; stateful key generation is not in the profile.
