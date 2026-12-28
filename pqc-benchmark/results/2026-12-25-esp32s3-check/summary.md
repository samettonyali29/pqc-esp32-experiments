# pqc-benchmark summary

- run_check: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=heap,mldsa=reduce-ram,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8585676,free_internal=199732,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=71,nvs_free=559,nvs_total=630`

Times are mean ± sample standard deviation over N runs.

All summary rows match their 27626 per-run lines (`runs.csv`).


## ML-KEM (run_check, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-KEM-512 | heap | keygen | 1000 | 3.19 ms ± 0.02 ms | 3.19 ms | 3.18 ms | 3.46 ms | 765 k | 0 |
| ML-KEM-512 | heap | encaps | 1000 | 3.64 ms ± 0.02 ms | 3.63 ms | 3.62 ms | 3.78 ms | 872 k | 0 |
| ML-KEM-512 | heap | decaps | 1000 | 4.40 ms ± 0.02 ms | 4.40 ms | 4.39 ms | 4.54 ms | 1.06 M | 0 |
| ML-KEM-768 | heap | keygen | 1000 | 4.93 ms ± 0.02 ms | 4.92 ms | 4.91 ms | 5.16 ms | 1.18 M | 0 |
| ML-KEM-768 | heap | encaps | 1000 | 5.68 ms ± 0.02 ms | 5.67 ms | 5.66 ms | 5.82 ms | 1.36 M | 0 |
| ML-KEM-768 | heap | decaps | 1000 | 6.76 ms ± 0.02 ms | 6.75 ms | 6.74 ms | 6.90 ms | 1.62 M | 0 |
| ML-KEM-1024 | heap | keygen | 1000 | 7.45 ms ± 0.03 ms | 7.44 ms | 7.43 ms | 7.68 ms | 1.79 M | 0 |
| ML-KEM-1024 | heap | encaps | 1000 | 8.38 ms ± 0.03 ms | 8.37 ms | 8.36 ms | 8.53 ms | 2.01 M | 0 |
| ML-KEM-1024 | heap | decaps | 1000 | 9.79 ms ± 0.03 ms | 9.78 ms | 9.77 ms | 9.97 ms | 2.35 M | 0 |

## Radio interference control (same build, radio off vs on)

| Scheme | Impl | Operation | Radio on | Radio off | Difference |
|---|---|---|--:|--:|--:|
| ML-KEM-512 | heap | keygen | 3.19 ms ± 0.02 ms | 3.18 ms ± 0.02 ms | +0.44% |
| ML-KEM-512 | heap | encaps | 3.64 ms ± 0.02 ms | 3.61 ms ± 0.01 ms | +0.60% |
| ML-KEM-512 | heap | decaps | 4.40 ms ± 0.02 ms | 4.39 ms ± 0.01 ms | +0.33% |
| ML-KEM-768 | heap | keygen | 4.93 ms ± 0.02 ms | 4.92 ms ± 0.02 ms | +0.23% |
| ML-KEM-768 | heap | encaps | 5.68 ms ± 0.02 ms | 5.66 ms ± 0.02 ms | +0.32% |
| ML-KEM-768 | heap | decaps | 6.76 ms ± 0.02 ms | 6.73 ms ± 0.02 ms | +0.36% |
| ML-KEM-1024 | heap | keygen | 7.45 ms ± 0.03 ms | 7.44 ms ± 0.03 ms | +0.14% |
| ML-KEM-1024 | heap | encaps | 8.38 ms ± 0.03 ms | 8.36 ms ± 0.03 ms | +0.22% |
| ML-KEM-1024 | heap | decaps | 9.79 ms ± 0.03 ms | 9.77 ms ± 0.03 ms | +0.20% |
