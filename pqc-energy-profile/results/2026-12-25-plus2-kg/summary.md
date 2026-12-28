# Energy per operation incl. key generation, M5StickC PLUS2, FNIRSI FNB58 (2026-12-25, second run)

Same set-up and method as `../2026-12-25-plus2/summary.md` (build A defaults, -DLMS_ESP32_HW_SHA -DXMSS_ESP32_HW_SHA; Wi-Fi/BT never
started, display off, 240 MHz, core 1; meter in the USB supply line, 100 samples/s over HID; 3 complete profiles after a board reset;
window = "measuring" + 3 s to end − 1 s; E_total = P_phase × t_op, E_incr = (P_phase − P_idle) × t_op, P_idle from phase 1 of the profile).
Changed firmware (`firmware/PQCEnergy.cpp`): key generation is measured for every scheme — as an operation of the ML-KEM, ML-DSA and
SLH-DSA phases (new key every iteration) and in four phases of its own for HSS / XMSS^MT (new key per run, state in RAM, ≥ 10 runs;
accelerator setting of the phase, so the SW phase is software throughout). Failed calls would print ERROR lines: none.
17 phases per profile, 77 min for the three; 463,663 meter samples, 0 checksum errors; battery 4,240–4,244 mV at the start and
4,237–4,238 mV at the end of the profiles (full).

| Phase | P (mW) | Operation | t (ms) | E_total (mJ) | E_incr (mJ) |
|---|---|---|---|---|---|
| Idle | 186.0 | — | — | — | — |
| Busy loop, one core | 250.1 | 1M-iteration loop | 50.21 | 12.56 | 3.22 |
| ML-KEM-768 | 281.1 | keygen / encaps / decaps | 6.17 / 7.42 / 9.19 | 1.73 / 2.09 / 2.58 | 0.59 / 0.71 / 0.87 |
| ML-DSA-65 (reduced RAM) | 286.5 | keygen / sign / verify | 22.47 / 145.0* / 22.62 | 6.44 / 41.5* / 6.48 | 2.26 / 14.6* / 2.27 |
| SLH-DSA-SHA2-128f, software | 284.0 | keygen / sign / verify | 111.1 / 2,610 / 158.7 | 31.5 / 741.4 / 45.1 | 10.9 / 256.0 / 15.6 |
| SLH-DSA-SHA2-128f, SHA accelerator | 280.2 | keygen / sign / verify | 45.35 / 1,058 / 63.5 | 12.7 / 296.5 / 17.8 | 4.27 / 99.7 / 5.98 |
| SLH-DSA-SHAKE-128f | 287.2 | keygen / sign / verify | 525.3 / 12,319 / 734.4 | 150.9 / 3,538 / 210.9 | 53.2 / 1,247 / 74.3 |
| HSS H10+H10 W4, software | 293.5 | sign / verify | 35.28 / 24.92 | 10.35 / 7.31 | 3.79 / 2.68 |
| HSS H10+H10 W4, SHA accelerator | 286.0 | sign / verify | 12.73 / 7.77 | 3.64 / 2.22 | 1.27 / 0.78 |
| XMSS^MT 20/4_256, software | 293.2 | sign / verify | 178.1 / 209.1 | 52.2 / 61.3 | 19.1 / 22.4 |
| XMSS^MT 20/4_256, SHA accelerator | 276.2 | sign / verify | 46.14 / 50.65 | 12.74 / 13.99 | 4.16 / 4.57 |
| HSS H10+H10 W4 keygen, software | 293.8 | keygen | 48,907 | 14,370 | 5,274 |
| HSS H10+H10 W4 keygen, SHA accelerator | 286.1 | keygen | 11,080 | 3,170 | 1,110 |
| XMSS^MT 20/4_256 keygen, software | 293.9 | keygen | 12,599 | 3,702 | 1,359 |
| XMSS^MT 20/4_256 keygen, SHA accelerator | 276.6 | keygen | 3,024 | 836.4 | 274.1 |
| NVS write loop | 310.4 | 8-byte NVS write | 4.47 | 1.39 | 0.56 |
| Idle again (drift) | 186.9 | — | — | — | — |

\* ML-DSA-65 signing time is heavy-tailed (rejection sampling; median 88–117 ms, max 841 ms) and only 212–262 signatures fall in a
45-s window, so the per-profile mean varied 127–167 ms (E_total 36.5–47.8 mJ). For the paper, P_phase × the campaign's 1,000-run mean
signing time is the steadier energy figure; the phase power itself varied by 0.6 mW only.

- Key generation dominates the stateful schemes: one software HSS H10+H10 key costs 14.4 J (≈ 1,390 software signatures); with the
  accelerator 3.17 J. XMSS^MT 20/4: 3.70 J software, 0.84 J accelerator. Incremental saving from the accelerator: HSS 4.8×, XMSS^MT 5.0×
  (signing: SLH-DSA 2.6×, HSS 3.0×, XMSS^MT 4.6×, as in the first run).
- HSS keygen time (48.9 s SW, 11.08 s HW) is two LMS H10 W4 trees, consistent with the campaign's LMS H10 W4 keygen (24.4 s SW on the PLUS2).
- Repeatability: phase power SD over the profiles ≤ 1.0 mW (≤ 0.35%); keygen-phase SD ≤ 0.4 mW. Idle drift within a profile +0.96%
  (profile 1, the first after flashing), +0.17% and +0.31% (profiles 2, 3).
- Agreement with the first run (`../2026-12-25-plus2`), whose phases had no key generation: ML-KEM and signing energies within 0.5%
  (except ML-DSA-65 signing, see *), verification energies within 1.3% (verify times vary slightly between runs); phase power within 1.0 mW (adding key generation to a phase changes its mix only slightly).
- Method limits: one power value per phase (operations of a phase assumed to draw the same power); 10-ms sampling does not resolve
  millisecond operations individually (multi-second key generations get 300–4,900 samples per run).
