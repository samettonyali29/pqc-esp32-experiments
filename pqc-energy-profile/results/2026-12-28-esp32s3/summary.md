# Energy per operation, ESP32-S3 (Pentrix board), FNIRSI FNB58 (2026-12-28)

Firmware `pqc-energy-profile`, software-only build (PQCENERGY_SW_ONLY, default off the original ESP32: the 5 accelerator phases
are left out, 12 phases), build A defaults (ML-KEM heap mode, ML-DSA reduced RAM), FQBN
esp32:esp32:esp32s3:CDCOnBoot=cdc,PSRAM=opi,FlashSize=16M, no HW_FLAGS; same PQCEnergy.cpp and driver as
`../2026-12-25-plus2-kg` (copies in `firmware/`). Wi-Fi/BT never started, no peripheral of the board initialised (LCD, CC1101,
nRF24, PN532, IR, microSD untouched), 240 MHz, workload on core 1, USB-Serial/JTAG link to the PC active.
Meter in the USB supply line, 100 samples/s over HID; 3 complete profiles after a board reset, 41 min; 340,103 samples,
0 checksum errors, 0 ERROR lines. Window = "measuring" + 3 s to end − 1 s. E_total = P_phase × t_op, E_incr = (P_phase − P_idle) × t_op.

Battery (1000 mAh Li-Po per the vendor pin map; gauge reports FullChargeCapacity 1,300 mAh): checked right after the run with
`battery-check/gauge-check-bq27220.ino`, which reads the board's TI BQ27220 fuel gauge (I2C IO8/IO18, 0x55; a second device answers
at 0x6b, presumably the charger IC). Over 2 min (121 readings): Current() and AverageCurrent() 0 mA throughout, 4,025–4,026 mV,
RelativeStateOfCharge 62 %, RemainingCapacity 803 mAh constant, BatteryStatus 0x5028 = BATTPRES, OCVGD, SLEEP, OCVCOMP
(FC = 0, DSG = 0). So the battery is present and partly charged but neither charging nor discharging: the gauge sits in SLEEP mode,
i.e. |current| is below its sleep threshold, and all the meter's power is the board's own. The meter read 434.6 mW during the check,
the same as the profiles' idle. Idle power was also flat across the whole run (434.5–435.1 mW), with no charge taper.
Charger (`battery-check/charger-check-bq25896.ino`, read-only dump of the TI BQ25896 at 0x6B once per second for 19 s, with the gauge):
charging is enabled (REG03 CHG_CONFIG = 1), BATFET not forced off (REG09 BATFET_DIS = 0), adapter input and power good, no charge,
battery or NTC fault (REG0C = 0x80: only the I2C watchdog has expired, as expected with no host software); VREG 4.208 V,
ICHG 2,048 mA, ITERM 256 mA, recharge threshold VREG − 100 mV. CHRG_STAT (REG0B) cycles: mostly 11 "charge termination done",
with a new cycle every 9–10 s that shows 10 "fast charging" for 1–2 s (once followed by 00 "not charging") before terminating again.
The gauge reads 0 mA and 4,025 mV throughout, so no current reaches the cell even during the "fast charging" seconds.
Interpretation (an inference, not stated in the datasheet): the charger behaves as if no battery were connected at its BAT pin —
each new cycle terminates at once because no charge current flows — so the cell appears to be isolated from the charger and the
system (e.g. by a battery switch or protection path on the board). Either way no current flows into or out of the cell, so the
meter measures the board's own consumption. This should be re-checked before any later S3 run.

| Phase | P (mW) | Operation | t (ms) | E_total (mJ) | E_incr (mJ) |
|---|---|---|---|---|---|
| Idle | 434.6 | — | — | — | — |
| Busy loop, one core | 545.9 | 1M-iteration loop | 37.67 | 20.57 | 4.20 |
| ML-KEM-768 | 588.5 | keygen / encaps / decaps | 4.90 / 5.64 / 6.71 | 2.88 / 3.32 / 3.95 | 0.75 / 0.87 / 1.03 |
| ML-DSA-65 (reduced RAM) | 592.8 | keygen / sign / verify | 18.01 / 113.0* / 18.06 | 10.68 / 67.0* / 10.70 | 2.85 / 17.9* / 2.86 |
| SLH-DSA-SHA2-128f, software | 577.9 | keygen / sign / verify | 99.0 / 2,324 / 139.4 | 57.2 / 1,343 / 80.6 | 14.2 / 333.1 / 20.0 |
| SLH-DSA-SHAKE-128f | 608.8 | keygen / sign / verify | 394.1 / 9,238 / 547.1 | 239.9 / 5,624 / 333.1 | 68.6 / 1,609 / 95.3 |
| HSS H10+H10 W4, software | 590.7 | sign / verify | 32.27 / 23.13 | 19.06 / 13.66 | 5.04 / 3.61 |
| XMSS^MT 20/4_256, software | 591.3 | sign / verify | 175.1 / 189.5 | 103.5 / 112.0 | 27.4 / 29.7 |
| HSS H10+H10 W4 keygen, software | 590.9 | keygen | 44,431 | 26,256 | 6,946 |
| XMSS^MT 20/4_256 keygen, software | 591.9 | keygen | 11,473 | 6,791 | 1,805 |
| NVS write loop | 595.4 | 8-byte NVS write | 2.33 | 1.39 | 0.37 |
| Idle again (drift) | 435.0 | — | — | — | — |

\* ML-DSA-65 signing is heavy-tailed (rejection sampling); per-profile mean 110.4–114.9 ms. As for the PLUS2, P_phase × the campaign's
1,000-run mean signing time is the steadier figure.

- Repeatability: phase power SD over the profiles ≤ 1.1 mW (≤ 0.2 %); idle drift within a profile +0.07 to +0.14 %.
- Against the PLUS2 (`../2026-12-25-plus2-kg`, software rows): the S3 is faster (t 0.73–0.98×) but its board draws more —
  idle 434.6 vs 186.0 mW, load 578–609 vs 281–294 mW — so its board-level energy per operation is higher: E_total 1.5–2.0×,
  E_incr 1.2–1.4× (e.g. ML-KEM-768 keygen 0.75 vs 0.59 mJ; HSS keygen 6.95 vs 5.27 J; SLH-DSA-SHA2-128f sign 333 vs 256 mJ).
  Exception: the 8-byte NVS write (t 0.52×, E_total 1.00×, E_incr 0.67×), where the S3's faster flash write outweighs the power.
  Board-level figures include each board's regulator, LEDs and idle peripherals, so they compare boards, not the two chips' cores.
- Method limits as for the PLUS2: one power value per phase; 10-ms sampling does not resolve millisecond operations individually.
