# E1–E3 on the M5StickC PLUS2 (2026-12-25)

Firmware `pqc-probe` (this directory's `firmware/`), ESP-IDF v5.5.5, 240 MHz, probe task on core 1, priority 1, as the benchmark.
Logs: `run_A.log` (build A), `run_B.log` (build B), `run_Ap.log`, `run_Bp.log` (same builds with 28,568 B of static padding so that the
free internal RAM at boot equals the benchmark firmware's 142,772 B; with padding Wi-Fi on gives 96,036 B (benchmark 96,740 B) and
Wi-Fi stopped 123,768 B (benchmark 124,036 B)). States: never = Wi-Fi never started; sar = SAR-ADC entropy on (bootloader_random_enable),
Wi-Fi never started; on = station started, not connected; on-psnone = same with WIFI_PS_NONE; off = Wi-Fi stopped after it had run.
All operations returned success except the ML-DSA-87 fast-signing cases listed under E3. 200 runs per lattice operation, 1,000 per micro-benchmark.

## E1 Random numbers (R1.3, R2.5)
- esp_fill_random() cost is the same in all five states: 32 B 6.84–6.87 µs, 64 B 12.2–12.5 µs, 1,024 B 181.4–181.5 µs
  (ESP-IDF v5.5.5 hw_random.c waits a fixed number of CPU cycles (16 APB cycles) between 32-bit reads; the wait does not depend on the RF state).
- Random bytes and RNG time per operation (counted): ML-KEM keygen 64 B / 11.4 µs, encaps 32 B / 5.7–6.1 µs, decaps 0;
  ML-DSA keygen 32 B / 5.7–6.2 µs, sign 32 B (hedged) / 5.7 µs, verify 0. That is ≤ 0.3% of any operation (ML-KEM-512 keygen 3.82 ms).
- SAR-ADC entropy on vs never: ML-KEM-512/768 and ML-DSA keygen/verify within 0.3% (ML-KEM-768 keygen 6.179 vs 6.178 ms);
  ML-KEM-1024 encaps +0.9% (11.094 vs 10.997 ms) and decaps +0.8% (13.369 vs 13.261 ms); signing means are dominated by rejection-sampling variance.

## E2 Wi-Fi and the allocator (R2.3)
- Counted per operation (build A): ML-KEM keygen/encaps/decaps 8/15/19 heap_caps_aligned_alloc + equal frees; ML-DSA keygen and verify 9,
  sign 35–45 on average (varies with rejection-sampling iterations).
- heap_caps_aligned_alloc (32-byte alignment, internal RAM), padded build: 6.8–7.0 µs per call when Wi-Fi was never started
  (13.8–17.3 µs for 4–8 KB), 31.0–31.4 µs with Wi-Fi on (53.8–55.5 µs for 4–8 KB), 17.2–17.3 µs after Wi-Fi was stopped (30–31 µs for 4–8 KB, except 4,096 B: 17.2 µs);
  heap_caps_free 5.8–6.1 µs → 6.3–6.6 µs → 6.1–6.8 µs. Unpadded build: 55.6 µs per allocation with Wi-Fi on for every size.
- Attribution (padded build A): for all 15 deterministic operations (ML-KEM keygen/encaps/decaps, ML-DSA keygen/verify) the extra latency with
  Wi-Fi on vs never started equals the extra time inside heap_caps_aligned_alloc/heap_caps_free to within 8 µs
  (e.g. ML-KEM-768 keygen +241.4 vs +245.4 µs; ML-KEM-1024 decaps +673.1 vs +673.7 µs; ML-DSA-65 verify +285.4 vs +283.8 µs).
  Unpadded build: same within 34 µs (ML-KEM-768 keygen +360.3 vs +360.4 µs).
- On vs stopped (the comparison of Table 6): probe deltas reproduce the campaign (ML-KEM-768 keygen +173.8 µs vs campaign +181.0 µs; ML-DSA-65 verify +213.4 vs +195.6 µs);
  allocator time explains them within 12 µs for 13 of 15 operations; ML-KEM-768 encaps and decaps have about 93–96 µs of extra latency after Wi-Fi was stopped
  that is not in the allocator.
- WIFI_PS_NONE (power save off) changes nothing: ML-KEM-768 keygen 6.540 vs 6.539 ms; all deterministic operations within 0.1%.
- Not determined: why each allocation is slower while (and after) Wi-Fi runs; the per-call cost depends on the heap layout (31 vs 56 µs padded vs unpadded).

## E3 ML-DSA-87 fast signing (R1.2, R2.2)
Allocation requests of one signature (32-byte aligned): 352, 32, 256, 57,344 (expanded matrix A), then per signing attempt 7,168, 8,192, 8,192, 64,
7,168, 7,168, 1,024, 8,192, 1,024, 1,024 (the 64…1,024 block repeats once per rejection-sampling attempt). Largest free internal block before the request:
- never (padded): free 141,820 B, largest block 77,812 B before the 57,344-B request; at request 10 (7,168 B) 53,596 B free, largest 20,468 B → signature produced.
- on (padded): request 9 (7,168 B) fails: 14,308 B free in total, largest block 7,156 B; total free before signing 96,036 B < 107,424-B peak → MLD_ERR_OUT_OF_MEMORY.
- stopped (padded): request 10 (7,168 B) fails: 34,848 B free in total but largest block 6,132 B; request 12 (8,192 B) also fails → out of memory although the total
  free RAM (123,768 B) exceeds the peak. Fragmentation is therefore the cause after Wi-Fi was stopped.
- Largest free internal block at boot: 77,812 B (padded) / 110,580 B (unpadded); unchanged by starting and stopping Wi-Fi. The free RAM around the large block
  is what Wi-Fi consumes and fragments.
- Unpadded build B (28.5 KB more free RAM): fast signing succeeds in all three states (with Wi-Fi on: 17,912 B free before the last request).
- Reduced-RAM mode (build A): largest request 8,192 B; all operations succeed in every state.
