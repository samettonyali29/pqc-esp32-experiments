# pqc-benchmark summary

- run_A1: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=heap,mldsa=reduce-ram,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8585484,free_internal=199540,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`
- run_A2: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=on,mlkem=heap,mldsa=reduce-ram,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8550512,free_internal=169052,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`
- run_A3: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=heap,mldsa=reduce-ram,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8603856,free_internal=217760,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`
- run_B1: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=stack,mldsa=fast-sign,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8585292,free_internal=199348,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`
- run_B2: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=stack,mldsa=fast-sign,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8603856,free_internal=217760,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`
- run_B3: `E,chip=ESP32-S3,chip_rev=2,psram=8388608,sw_only=1,cpu_mhz=240,idf=v5.5.5,arduino=3.3.11,radio=off,mlkem=stack,mldsa=fast-sign,slh_hw=0,lms_hw=0,xmss_hw=0,free_heap=8603856,free_internal=217760,n_fast=1000,n_slh_f=10,n_slh_s=10,n_hbs_sign=256,min_runs=10,nvs_used=73,nvs_free=557,nvs_total=630`

Times are mean ± sample standard deviation over N runs.

All summary rows match their 91662 per-run lines (`runs.csv`).


## ML-KEM (run_A1, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-KEM-512 | heap | keygen | 1000 | 3.19 ms ± 0.02 ms | 3.19 ms | 3.18 ms | 3.44 ms | 765 k | 0 |
| ML-KEM-512 | heap | encaps | 1000 | 3.63 ms ± 0.01 ms | 3.63 ms | 3.62 ms | 3.78 ms | 871 k | 0 |
| ML-KEM-512 | heap | decaps | 1000 | 4.40 ms ± 0.02 ms | 4.40 ms | 4.39 ms | 4.67 ms | 1.06 M | 0 |
| ML-KEM-768 | heap | keygen | 1000 | 4.93 ms ± 0.02 ms | 4.92 ms | 4.91 ms | 5.16 ms | 1.18 M | 0 |
| ML-KEM-768 | heap | encaps | 1000 | 5.68 ms ± 0.02 ms | 5.67 ms | 5.66 ms | 5.83 ms | 1.36 M | 0 |
| ML-KEM-768 | heap | decaps | 1000 | 6.76 ms ± 0.02 ms | 6.75 ms | 6.74 ms | 6.91 ms | 1.62 M | 0 |
| ML-KEM-1024 | heap | keygen | 1000 | 7.45 ms ± 0.03 ms | 7.44 ms | 7.43 ms | 7.68 ms | 1.79 M | 0 |
| ML-KEM-1024 | heap | encaps | 1000 | 8.38 ms ± 0.03 ms | 8.37 ms | 8.36 ms | 8.52 ms | 2.01 M | 0 |
| ML-KEM-1024 | heap | decaps | 1000 | 9.79 ms ± 0.03 ms | 9.78 ms | 9.77 ms | 9.95 ms | 2.35 M | 0 |

## ML-DSA (run_A1, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-DSA-44 | reduce-ram | keygen | 1000 | 10.4 ms ± 0.10 ms | 10.4 ms | 10.1 ms | 10.7 ms | 2.50 M | 0 |
| ML-DSA-44 | reduce-ram | sign | 1000 | 63.6 ms ± 52.7 ms | 46.2 ms | 17.1 ms | 380.8 ms | 15.27 M | 0 |
| ML-DSA-44 | reduce-ram | verify | 1000 | 10.9 ms ± 0.02 ms | 10.9 ms | 10.9 ms | 11.0 ms | 2.62 M | 0 |
| ML-DSA-65 | reduce-ram | keygen | 1000 | 18.1 ms ± 0.02 ms | 18.0 ms | 18.0 ms | 18.3 ms | 4.33 M | 0 |
| ML-DSA-65 | reduce-ram | sign | 1000 | 119.6 ms ± 100.5 ms | 89.6 ms | 26.2 ms | 700.8 ms | 28.71 M | 0 |
| ML-DSA-65 | reduce-ram | verify | 1000 | 18.1 ms ± 0.02 ms | 18.1 ms | 18.1 ms | 18.2 ms | 4.34 M | 0 |
| ML-DSA-87 | reduce-ram | keygen | 1000 | 30.2 ms ± 0.14 ms | 30.2 ms | 29.8 ms | 30.6 ms | 7.24 M | 0 |
| ML-DSA-87 | reduce-ram | sign | 1000 | 144.1 ms ± 111.1 ms | 111.7 ms | 41.8 ms | 707.3 ms | 34.59 M | 0 |
| ML-DSA-87 | reduce-ram | verify | 1000 | 30.7 ms ± 0.02 ms | 30.7 ms | 30.6 ms | 30.7 ms | 7.36 M | 0 |

## SLH-DSA (run_A2, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| SLH-DSA-SHA2-128f | SW | keygen | 10 | 99.3 ms ± 0.70 ms | 98.8 ms | 98.7 ms | 100.3 ms | 23.83 M | 0 |
| SLH-DSA-SHA2-128f | SW | sign | 10 | 2.33 s ± 1.03 ms | 2.33 s | 2.32 s | 2.33 s | 558.02 M | 0 |
| SLH-DSA-SHA2-128f | SW | verify | 10 | 137.7 ms ± 0.71 ms | 137.3 ms | 137.3 ms | 138.8 ms | 33.06 M | 0 |
| SLH-DSA-SHA2-192f | SW | keygen | 10 | 148.3 ms ± 0.64 ms | 148.0 ms | 147.9 ms | 149.6 ms | 35.59 M | 0 |
| SLH-DSA-SHA2-192f | SW | sign | 10 | 4.29 s ± 1.35 ms | 4.29 s | 4.28 s | 4.29 s | 1.03 G | 0 |
| SLH-DSA-SHA2-192f | SW | verify | 10 | 231.4 ms ± 0.90 ms | 231.4 ms | 230.5 ms | 232.4 ms | 55.54 M | 0 |
| SLH-DSA-SHA2-256f | SW | keygen | 10 | 394.4 ms ± 0.79 ms | 394.8 ms | 393.2 ms | 395.2 ms | 94.65 M | 0 |
| SLH-DSA-SHA2-256f | SW | sign | 10 | 8.89 s ± 1.94 ms | 8.89 s | 8.89 s | 8.89 s | 2.13 G | 0 |
| SLH-DSA-SHA2-256f | SW | verify | 10 | 240.6 ms ± 0.87 ms | 240.6 ms | 239.7 ms | 241.5 ms | 57.75 M | 0 |
| SLH-DSA-SHAKE-128f | SW | keygen | 10 | 393.8 ms ± 0.47 ms | 393.8 ms | 393.2 ms | 394.6 ms | 94.52 M | 0 |
| SLH-DSA-SHAKE-128f | SW | sign | 10 | 9.24 s ± 3.28 ms | 9.24 s | 9.23 s | 9.24 s | 2.22 G | 0 |
| SLH-DSA-SHAKE-128f | SW | verify | 10 | 526.9 ms ± 0.56 ms | 526.7 ms | 526.3 ms | 528.3 ms | 126.44 M | 0 |
| SLH-DSA-SHAKE-192f | SW | keygen | 10 | 576.6 ms ± 0.35 ms | 576.5 ms | 576.4 ms | 577.6 ms | 138.38 M | 0 |
| SLH-DSA-SHAKE-192f | SW | sign | 10 | 15.06 s ± 2.11 ms | 15.06 s | 15.06 s | 15.07 s | 3.62 G | 0 |
| SLH-DSA-SHAKE-192f | SW | verify | 10 | 806.8 ms ± 0.67 ms | 807.0 ms | 805.5 ms | 807.5 ms | 193.63 M | 0 |
| SLH-DSA-SHAKE-256f | SW | keygen | 10 | 1.52 s ± 0.49 ms | 1.52 s | 1.52 s | 1.52 s | 364.98 M | 0 |
| SLH-DSA-SHAKE-256f | SW | sign | 10 | 31.07 s ± 4.22 ms | 31.08 s | 31.07 s | 31.08 s | 7.46 G | 0 |
| SLH-DSA-SHAKE-256f | SW | verify | 10 | 815.8 ms ± 0.68 ms | 815.9 ms | 814.6 ms | 816.8 ms | 195.79 M | 0 |
| SLH-DSA-SHA2-128s | SW | keygen | 10 | 6.34 s ± 0.71 ms | 6.34 s | 6.34 s | 6.34 s | 1.52 G | 0 |
| SLH-DSA-SHA2-128s | SW | sign | 10 | 48.45 s ± 0.80 ms | 48.45 s | 48.45 s | 48.45 s | 11.63 G | 0 |
| SLH-DSA-SHA2-128s | SW | verify | 10 | 47.5 ms ± 0.46 ms | 47.4 ms | 47.4 ms | 48.8 ms | 11.40 M | 0 |
| SLH-DSA-SHA2-192s | SW | keygen | 10 | 9.48 s ± 0.50 ms | 9.48 s | 9.48 s | 9.48 s | 2.28 G | 0 |
| SLH-DSA-SHA2-192s | SW | sign | 10 | 1.67 min ± 7.99 ms | 1.67 min | 1.67 min | 1.67 min | 24.10 G | 0 |
| SLH-DSA-SHA2-192s | SW | verify | 10 | 89.5 ms ± 0.59 ms | 89.2 ms | 89.1 ms | 90.6 ms | 21.48 M | 0 |
| SLH-DSA-SHA2-256s | SW | keygen | 10 | 6.31 s ± 0.79 ms | 6.31 s | 6.31 s | 6.31 s | 1.51 G | 0 |
| SLH-DSA-SHA2-256s | SW | sign | 10 | 1.58 min ± 5.69 ms | 1.58 min | 1.58 min | 1.58 min | 22.70 G | 0 |
| SLH-DSA-SHA2-256s | SW | verify | 10 | 128.1 ms ± 0.66 ms | 127.8 ms | 127.6 ms | 129.3 ms | 30.75 M | 0 |
| SLH-DSA-SHAKE-128s | SW | keygen | 10 | 25.23 s ± 0.48 ms | 25.23 s | 25.23 s | 25.23 s | 6.06 G | 0 |
| SLH-DSA-SHAKE-128s | SW | sign | 10 | 3.21 min ± 3.37 ms | 3.21 min | 3.21 min | 3.21 min | 46.25 G | 0 |
| SLH-DSA-SHAKE-128s | SW | verify | 10 | 181.7 ms ± 0.65 ms | 181.2 ms | 181.2 ms | 182.6 ms | 43.61 M | 0 |
| SLH-DSA-SHAKE-192s | SW | keygen | 10 | 36.88 s ± 0.82 ms | 36.88 s | 36.88 s | 36.88 s | 8.85 G | 0 |
| SLH-DSA-SHAKE-192s | SW | sign | 10 | 5.63 min ± 4.04 ms | 5.63 min | 5.63 min | 5.63 min | 81.13 G | 0 |
| SLH-DSA-SHAKE-192s | SW | verify | 10 | 266.8 ms ± 0.65 ms | 266.6 ms | 266.1 ms | 267.6 ms | 64.02 M | 0 |
| SLH-DSA-SHAKE-256s | SW | keygen | 10 | 24.35 s ± 1.09 ms | 24.35 s | 24.34 s | 24.35 s | 5.84 G | 0 |
| SLH-DSA-SHAKE-256s | SW | sign | 10 | 5.01 min ± 4.20 ms | 5.01 min | 5.01 min | 5.01 min | 72.11 G | 0 |
| SLH-DSA-SHAKE-256s | SW | verify | 10 | 408.8 ms ± 0.56 ms | 409.0 ms | 407.9 ms | 409.4 ms | 98.12 M | 0 |

## LMS / HSS (run_A2, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| LMS-SHA256-M32-H5-W1 | SW | keygen | 10 | 460.1 ms ± 0.22 ms | 460.1 ms | 459.8 ms | 460.4 ms | 110.42 M | 0 |
| LMS-SHA256-M32-H5-W1 | SW | sign | 32 | 16.2 ms ± 7.29 ms | 16.2 ms | 8.75 ms | 23.8 ms | 3.88 M | 0 |
| LMS-SHA256-M32-H5-W1 | SW | verify | 32 | 7.13 ms ± 0.14 ms | 7.16 ms | 6.87 ms | 7.36 ms | 1.71 M | 0 |
| LMS-SHA256-M32-H5-W2 | SW | keygen | 10 | 396.0 ms ± 0.34 ms | 396.0 ms | 395.4 ms | 396.4 ms | 95.03 M | 0 |
| LMS-SHA256-M32-H5-W2 | SW | sign | 32 | 13.4 ms ± 6.31 ms | 13.5 ms | 6.82 ms | 20.6 ms | 3.22 M | 0 |
| LMS-SHA256-M32-H5-W2 | SW | verify | 32 | 6.28 ms ± 0.22 ms | 6.21 ms | 5.75 ms | 6.67 ms | 1.51 M | 0 |
| LMS-SHA256-M32-H5-W4 | SW | keygen | 10 | 694.8 ms ± 0.37 ms | 694.7 ms | 694.1 ms | 695.3 ms | 166.76 M | 0 |
| LMS-SHA256-M32-H5-W4 | SW | sign | 32 | 22.2 ms ± 11.1 ms | 21.7 ms | 10.1 ms | 34.7 ms | 5.33 M | 0 |
| LMS-SHA256-M32-H5-W4 | SW | verify | 32 | 11.2 ms ± 0.69 ms | 10.9 ms | 10.0 ms | 12.6 ms | 2.68 M | 0 |
| LMS-SHA256-M32-H5-W8 | SW | keygen | 10 | 5.36 s ± 0.53 ms | 5.36 s | 5.35 s | 5.36 s | 1.29 G | 0 |
| LMS-SHA256-M32-H5-W8 | SW | sign | 32 | 164.9 ms ± 85.2 ms | 167.4 ms | 69.3 ms | 260.7 ms | 39.57 M | 0 |
| LMS-SHA256-M32-H5-W8 | SW | verify | 32 | 86.7 ms ± 6.54 ms | 88.7 ms | 69.2 ms | 98.4 ms | 20.81 M | 0 |
| LMS-SHA256-M32-H10-W2 | SW | keygen | 10 | 12.65 s ± 0.35 ms | 12.65 s | 12.65 s | 12.65 s | 3.04 G | 0 |
| LMS-SHA256-M32-H10-W2 | SW | sign | 256 | 18.0 ms ± 4.13 ms | 19.6 ms | 6.81 ms | 22.3 ms | 4.33 M | 0 |
| LMS-SHA256-M32-H10-W2 | SW | verify | 256 | 6.55 ms ± 0.25 ms | 6.48 ms | 5.90 ms | 7.22 ms | 1.57 M | 0 |
| LMS-SHA256-M32-H10-W4 | SW | keygen | 10 | 22.21 s ± 0.35 ms | 22.21 s | 22.21 s | 22.21 s | 5.33 G | 0 |
| LMS-SHA256-M32-H10-W4 | SW | sign | 256 | 30.4 ms ± 7.30 ms | 33.2 ms | 9.56 ms | 35.8 ms | 7.29 M | 0 |
| LMS-SHA256-M32-H10-W4 | SW | verify | 256 | 11.4 ms ± 0.77 ms | 11.2 ms | 8.88 ms | 14.0 ms | 2.73 M | 0 |
| LMS-SHA256-M32-H10-W8 | SW | keygen | 10 | 2.86 min ± 0.45 ms | 2.86 min | 2.86 min | 2.86 min | 41.14 G | 0 |
| LMS-SHA256-M32-H10-W8 | SW | sign | 256 | 228.9 ms ± 56.5 ms | 247.4 ms | 59.6 ms | 275.3 ms | 54.93 M | 0 |
| LMS-SHA256-M32-H10-W8 | SW | verify | 256 | 85.8 ms ± 8.00 ms | 84.1 ms | 59.7 ms | 108.5 ms | 20.59 M | 0 |
| LMS-SHA256-M24-H10-W4 | SW | keygen | 10 | 16.65 s ± 0.19 ms | 16.65 s | 16.65 s | 16.65 s | 4.00 G | 0 |
| LMS-SHA256-M24-H10-W4 | SW | sign | 256 | 22.7 ms ± 5.47 ms | 24.6 ms | 7.05 ms | 26.9 ms | 5.45 M | 0 |
| LMS-SHA256-M24-H10-W4 | SW | verify | 256 | 8.72 ms ± 0.55 ms | 8.68 ms | 7.25 ms | 10.1 ms | 2.09 M | 0 |
| LMS-SHA256-M24-H10-W8 | SW | keygen | 10 | 2.17 min ± 0.12 ms | 2.17 min | 2.17 min | 2.17 min | 31.23 G | 0 |
| LMS-SHA256-M24-H10-W8 | SW | sign | 256 | 172.8 ms ± 42.7 ms | 186.7 ms | 44.4 ms | 206.4 ms | 41.47 M | 0 |
| LMS-SHA256-M24-H10-W8 | SW | verify | 256 | 66.4 ms ± 7.12 ms | 68.8 ms | 49.4 ms | 83.4 ms | 15.95 M | 0 |
| LMS-SHAKE-M32-H10-W4 | SW | keygen | 10 | 1.77 min ± 0.40 ms | 1.77 min | 1.77 min | 1.77 min | 25.44 G | 0 |
| LMS-SHAKE-M32-H10-W4 | SW | sign | 256 | 144.7 ms ± 34.4 ms | 157.8 ms | 47.8 ms | 167.5 ms | 34.73 M | 0 |
| LMS-SHAKE-M32-H10-W4 | SW | verify | 256 | 51.0 ms ± 3.75 ms | 50.1 ms | 41.7 ms | 60.0 ms | 12.24 M | 0 |
| LMS-SHAKE-M24-H10-W4 | SW | keygen | 10 | 1.33 min ± 0.70 ms | 1.33 min | 1.33 min | 1.33 min | 19.09 G | 0 |
| LMS-SHAKE-M24-H10-W4 | SW | sign | 256 | 107.9 ms ± 26.0 ms | 117.4 ms | 34.5 ms | 125.3 ms | 25.90 M | 0 |
| LMS-SHAKE-M24-H10-W4 | SW | verify | 256 | 39.1 ms ± 2.60 ms | 39.0 ms | 32.0 ms | 47.3 ms | 9.38 M | 0 |
| LMS-SHA256-M32-H15-W4 | SW | keygen | 10 | 11.84 min ± 0.51 ms | 11.84 min | 11.84 min | 11.84 min | 170.52 G | 0 |
| LMS-SHA256-M32-H15-W4 | SW | sign | 256 | 11.3 ms ± 0.80 ms | 11.3 ms | 9.28 ms | 13.3 ms | 2.71 M | 0 |
| LMS-SHA256-M32-H15-W4 | SW | verify | 256 | 11.7 ms ± 0.80 ms | 11.7 ms | 9.72 ms | 13.7 ms | 2.81 M | 0 |
| HSS-SHA256-M32-H10+H10-W4 | SW | keygen | 10 | 44.43 s ± 0.95 ms | 44.43 s | 44.43 s | 44.43 s | 10.66 G | 0 |
| HSS-SHA256-M32-H10+H10-W4 | SW | sign | 256 | 30.4 ms ± 7.29 ms | 32.9 ms | 9.29 ms | 36.9 ms | 7.31 M | 0 |
| HSS-SHA256-M32-H10+H10-W4 | SW | verify | 256 | 22.5 ms ± 0.76 ms | 22.6 ms | 20.6 ms | 24.6 ms | 5.41 M | 0 |
| HSS-SHA256-M24-H10+H10-W4 | SW | keygen | 10 | 33.31 s ± 0.49 ms | 33.31 s | 33.30 s | 33.31 s | 7.99 G | 0 |
| HSS-SHA256-M24-H10+H10-W4 | SW | sign | 256 | 22.8 ms ± 5.50 ms | 24.7 ms | 7.34 ms | 28.8 ms | 5.47 M | 0 |
| HSS-SHA256-M24-H10+H10-W4 | SW | verify | 256 | 17.3 ms ± 0.59 ms | 17.4 ms | 15.6 ms | 18.8 ms | 4.16 M | 0 |

## XMSS / XMSS^MT (run_A2, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| XMSS-SHA2_10_256 | SW | keygen | 10 | 1.51 min ± 0.72 ms | 1.51 min | 1.51 min | 1.51 min | 21.78 G | 0 |
| XMSS-SHA2_10_256 | SW | sign | 256 | 119.2 ms ± 29.7 ms | 129.7 ms | 35.4 ms | 141.0 ms | 28.62 M | 0 |
| XMSS-SHA2_10_256 | SW | verify | 256 | 48.6 ms ± 3.14 ms | 48.8 ms | 38.3 ms | 59.3 ms | 11.67 M | 0 |
| XMSS-SHA2_10_192 | SW | keygen | 10 | 1.44 min ± 0.44 ms | 1.44 min | 1.44 min | 1.44 min | 20.81 G | 0 |
| XMSS-SHA2_10_192 | SW | sign | 256 | 112.8 ms ± 28.4 ms | 123.1 ms | 31.4 ms | 131.7 ms | 27.07 M | 0 |
| XMSS-SHA2_10_192 | SW | verify | 256 | 47.7 ms ± 2.93 ms | 47.5 ms | 40.2 ms | 56.3 ms | 11.45 M | 0 |
| XMSS-SHAKE256_10_256 | SW | keygen | 10 | 6.84 min ± 0.25 ms | 6.84 min | 6.84 min | 6.84 min | 98.43 G | 0 |
| XMSS-SHAKE256_10_256 | SW | sign | 256 | 537.3 ms ± 133.5 ms | 586.3 ms | 159.1 ms | 613.8 ms | 128.95 M | 0 |
| XMSS-SHAKE256_10_256 | SW | verify | 256 | 219.2 ms ± 13.7 ms | 219.6 ms | 192.8 ms | 262.5 ms | 52.62 M | 0 |
| XMSS-SHAKE256_10_192 | SW | keygen | 10 | 4.68 min ± 0.06 ms | 4.68 min | 4.68 min | 4.68 min | 67.44 G | 0 |
| XMSS-SHAKE256_10_192 | SW | sign | 256 | 367.2 ms ± 91.3 ms | 400.7 ms | 107.4 ms | 425.3 ms | 88.12 M | 0 |
| XMSS-SHAKE256_10_192 | SW | verify | 256 | 151.7 ms ± 9.73 ms | 151.7 ms | 122.8 ms | 175.9 ms | 36.42 M | 0 |
| XMSSMT-SHA2_20/2_256 | SW | keygen | 10 | 3.03 min ± 2.71 ms | 3.03 min | 3.03 min | 3.03 min | 43.57 G | 0 |
| XMSSMT-SHA2_20/2_256 | SW | sign | 256 | 119.2 ms ± 29.3 ms | 129.7 ms | 36.6 ms | 138.0 ms | 28.62 M | 0 |
| XMSSMT-SHA2_20/2_256 | SW | verify | 256 | 93.8 ms ± 2.96 ms | 94.0 ms | 87.0 ms | 101.0 ms | 22.52 M | 0 |
| XMSSMT-SHA2_20/4_256 | SW | keygen | 10 | 11.48 s ± 5.39 ms | 11.48 s | 11.47 s | 11.48 s | 2.75 G | 0 |
| XMSSMT-SHA2_20/4_256 | SW | sign | 32 | 86.5 ms ± 45.6 ms | 86.1 ms | 36.7 ms | 137.9 ms | 20.75 M | 0 |
| XMSSMT-SHA2_20/4_256 | SW | verify | 32 | 189.6 ms ± 3.08 ms | 189.1 ms | 183.3 ms | 196.1 ms | 45.51 M | 0 |
| XMSSMT-SHA2_20/4_192 | SW | keygen | 10 | 10.95 s ± 5.28 ms | 10.95 s | 10.94 s | 10.96 s | 2.63 G | 0 |
| XMSSMT-SHA2_20/4_192 | SW | sign | 32 | 81.5 ms ± 44.0 ms | 82.4 ms | 31.4 ms | 130.3 ms | 19.57 M | 0 |
| XMSSMT-SHA2_20/4_192 | SW | verify | 32 | 185.1 ms ± 3.12 ms | 183.9 ms | 178.1 ms | 192.7 ms | 44.42 M | 0 |
| XMSSMT-SHA2_40/8_256 | SW | keygen | 10 | 22.99 s ± 5.38 ms | 22.99 s | 22.98 s | 23.00 s | 5.52 G | 0 |
| XMSSMT-SHA2_40/8_256 | SW | sign | 32 | 85.7 ms ± 46.1 ms | 85.6 ms | 35.5 ms | 135.9 ms | 20.56 M | 0 |
| XMSSMT-SHA2_40/8_256 | SW | verify | 32 | 391.5 ms ± 2.67 ms | 391.0 ms | 386.3 ms | 396.8 ms | 93.95 M | 0 |
| XMSSMT-SHA2_60/12_256 | SW | keygen | 10 | 34.50 s ± 15.8 ms | 34.50 s | 34.48 s | 34.53 s | 8.28 G | 0 |
| XMSSMT-SHA2_60/12_256 | SW | sign | 32 | 86.5 ms ± 45.4 ms | 86.3 ms | 37.9 ms | 136.8 ms | 20.77 M | 0 |
| XMSSMT-SHA2_60/12_256 | SW | verify | 32 | 565.6 ms ± 2.92 ms | 566.0 ms | 560.2 ms | 571.8 ms | 135.76 M | 0 |
| XMSSMT-SHAKE256_20/4_256 | SW | keygen | 10 | 51.83 s ± 22.7 ms | 51.83 s | 51.79 s | 51.87 s | 12.44 G | 0 |
| XMSSMT-SHAKE256_20/4_256 | SW | sign | 32 | 385.0 ms ± 202.3 ms | 385.2 ms | 164.5 ms | 616.9 ms | 92.39 M | 0 |
| XMSSMT-SHAKE256_20/4_256 | SW | verify | 32 | 885.6 ms ± 14.9 ms | 883.9 ms | 857.1 ms | 916.1 ms | 212.54 M | 0 |
| XMSSMT-SHAKE256_20/4_192 | SW | keygen | 10 | 35.51 s ± 13.0 ms | 35.51 s | 35.49 s | 35.53 s | 8.52 G | 0 |
| XMSSMT-SHAKE256_20/4_192 | SW | sign | 32 | 265.5 ms ± 139.0 ms | 263.2 ms | 112.2 ms | 423.5 ms | 63.71 M | 0 |
| XMSSMT-SHAKE256_20/4_192 | SW | verify | 32 | 567.5 ms ± 9.58 ms | 568.8 ms | 549.6 ms | 588.1 ms | 136.20 M | 0 |

## ML-KEM (run_B1, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-KEM-512 | stack | keygen | 1000 | 3.07 ms ± 0.02 ms | 3.07 ms | 3.06 ms | 3.32 ms | 737 k | 0 |
| ML-KEM-512 | stack | encaps | 1000 | 3.41 ms ± 0.02 ms | 3.40 ms | 3.40 ms | 3.53 ms | 817 k | 0 |
| ML-KEM-512 | stack | decaps | 1000 | 4.12 ms ± 0.02 ms | 4.11 ms | 4.11 ms | 4.23 ms | 988 k | 0 |
| ML-KEM-768 | stack | keygen | 1000 | 4.81 ms ± 0.02 ms | 4.80 ms | 4.79 ms | 5.03 ms | 1.15 M | 0 |
| ML-KEM-768 | stack | encaps | 1000 | 5.45 ms ± 0.02 ms | 5.45 ms | 5.44 ms | 5.59 ms | 1.31 M | 0 |
| ML-KEM-768 | stack | decaps | 1000 | 6.48 ms ± 0.02 ms | 6.47 ms | 6.46 ms | 6.62 ms | 1.55 M | 0 |
| ML-KEM-1024 | stack | keygen | 1000 | 7.34 ms ± 0.03 ms | 7.32 ms | 7.31 ms | 7.61 ms | 1.76 M | 0 |
| ML-KEM-1024 | stack | encaps | 1000 | 8.14 ms ± 0.03 ms | 8.13 ms | 8.12 ms | 8.29 ms | 1.95 M | 0 |
| ML-KEM-1024 | stack | decaps | 1000 | 9.50 ms ± 0.03 ms | 9.49 ms | 9.47 ms | 9.66 ms | 2.28 M | 0 |

## ML-DSA (run_B1, radio on)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-DSA-44 | fast-sign | keygen | 1000 | 10.3 ms ± 0.10 ms | 10.3 ms | 10.1 ms | 10.8 ms | 2.48 M | 0 |
| ML-DSA-44 | fast-sign | sign | 1000 | 33.4 ms ± 19.7 ms | 26.9 ms | 15.6 ms | 168.2 ms | 8.03 M | 0 |
| ML-DSA-44 | fast-sign | verify | 1000 | 10.8 ms ± 0.01 ms | 10.8 ms | 10.8 ms | 10.9 ms | 2.58 M | 0 |
| ML-DSA-65 | fast-sign | keygen | 1000 | 17.8 ms ± 0.02 ms | 17.8 ms | 17.8 ms | 18.0 ms | 4.27 M | 0 |
| ML-DSA-65 | fast-sign | sign | 1000 | 54.4 ms ± 34.1 ms | 44.1 ms | 24.2 ms | 309.6 ms | 13.06 M | 0 |
| ML-DSA-65 | fast-sign | verify | 1000 | 17.8 ms ± 0.02 ms | 17.8 ms | 17.8 ms | 17.9 ms | 4.28 M | 0 |
| ML-DSA-87 | fast-sign | keygen | 1000 | 29.6 ms ± 0.14 ms | 29.6 ms | 29.1 ms | 30.0 ms | 7.11 M | 0 |
| ML-DSA-87 | fast-sign | sign | 1000 | 65.8 ms ± 30.3 ms | 57.6 ms | 38.7 ms | 233.3 ms | 15.80 M | 0 |
| ML-DSA-87 | fast-sign | verify | 1000 | 30.1 ms ± 0.02 ms | 30.1 ms | 30.1 ms | 30.2 ms | 7.23 M | 0 |

## ML-DSA (run_B3, radio off)

| Scheme | Impl | Operation | N | Mean ± SD | Median | Min | Max | Cycles (mean) | Fail |
|---|---|---|--:|--:|--:|--:|--:|--:|--:|
| ML-DSA-44 | fast-sign | keygen | 1000 | 10.3 ms ± 0.10 ms | 10.3 ms | 9.98 ms | 10.6 ms | 2.47 M | 0 |
| ML-DSA-44 | fast-sign | sign | 1000 | 33.2 ms ± 20.0 ms | 26.8 ms | 15.6 ms | 161.3 ms | 7.96 M | 0 |
| ML-DSA-44 | fast-sign | verify | 1000 | 10.7 ms ± 0.01 ms | 10.7 ms | 10.7 ms | 10.8 ms | 2.58 M | 0 |
| ML-DSA-65 | fast-sign | keygen | 1000 | 17.8 ms ± 0.01 ms | 17.8 ms | 17.7 ms | 18.0 ms | 4.26 M | 0 |
| ML-DSA-65 | fast-sign | sign | 1000 | 53.4 ms ± 31.5 ms | 44.0 ms | 24.1 ms | 225.0 ms | 12.81 M | 0 |
| ML-DSA-65 | fast-sign | verify | 1000 | 17.8 ms ± 0.01 ms | 17.8 ms | 17.8 ms | 17.8 ms | 4.27 M | 0 |
| ML-DSA-87 | fast-sign | keygen | 1000 | 29.6 ms ± 0.14 ms | 29.6 ms | 29.2 ms | 30.1 ms | 7.11 M | 0 |
| ML-DSA-87 | fast-sign | sign | 1000 | 67.2 ms ± 34.8 ms | 55.9 ms | 38.7 ms | 284.4 ms | 16.13 M | 0 |
| ML-DSA-87 | fast-sign | verify | 1000 | 30.1 ms ± 0.01 ms | 30.1 ms | 30.1 ms | 30.1 ms | 7.22 M | 0 |

## Radio interference control (same build, radio off vs on)

| Scheme | Impl | Operation | Radio on | Radio off | Difference |
|---|---|---|--:|--:|--:|
| ML-KEM-512 | heap | keygen | 3.19 ms ± 0.02 ms | 3.17 ms ± 0.02 ms | +0.55% |
| ML-KEM-512 | heap | encaps | 3.63 ms ± 0.01 ms | 3.61 ms ± 0.01 ms | +0.63% |
| ML-KEM-512 | heap | decaps | 4.40 ms ± 0.02 ms | 4.38 ms ± 0.01 ms | +0.52% |
| ML-KEM-768 | heap | keygen | 4.93 ms ± 0.02 ms | 4.92 ms ± 0.02 ms | +0.26% |
| ML-KEM-768 | heap | encaps | 5.68 ms ± 0.02 ms | 5.65 ms ± 0.02 ms | +0.41% |
| ML-KEM-768 | heap | decaps | 6.76 ms ± 0.02 ms | 6.73 ms ± 0.02 ms | +0.45% |
| ML-KEM-1024 | heap | keygen | 7.45 ms ± 0.03 ms | 7.44 ms ± 0.03 ms | +0.18% |
| ML-KEM-1024 | heap | encaps | 8.38 ms ± 0.03 ms | 8.36 ms ± 0.03 ms | +0.31% |
| ML-KEM-1024 | heap | decaps | 9.79 ms ± 0.03 ms | 9.76 ms ± 0.03 ms | +0.34% |
| ML-DSA-44 | reduce-ram | keygen | 10.4 ms ± 0.10 ms | 10.4 ms ± 0.10 ms | +0.05% |
| ML-DSA-44 | reduce-ram | sign | 63.6 ms ± 52.7 ms | 63.8 ms ± 55.4 ms | -0.22% |
| ML-DSA-44 | reduce-ram | verify | 10.9 ms ± 0.02 ms | 10.9 ms ± 0.01 ms | +0.11% |
| ML-DSA-65 | reduce-ram | keygen | 18.1 ms ± 0.02 ms | 18.0 ms ± 0.02 ms | +0.07% |
| ML-DSA-65 | reduce-ram | sign | 119.6 ms ± 100.5 ms | 113.2 ms ± 103.9 ms | +5.65% |
| ML-DSA-65 | reduce-ram | verify | 18.1 ms ± 0.02 ms | 18.1 ms ± 0.01 ms | +0.06% |
| ML-DSA-87 | reduce-ram | keygen | 30.2 ms ± 0.14 ms | 30.2 ms ± 0.14 ms | +0.02% |
| ML-DSA-87 | reduce-ram | sign | 144.1 ms ± 111.1 ms | 144.5 ms ± 118.9 ms | -0.24% |
| ML-DSA-87 | reduce-ram | verify | 30.7 ms ± 0.02 ms | 30.7 ms ± 0.02 ms | +0.05% |
| ML-KEM-512 | stack | keygen | 3.07 ms ± 0.02 ms | 3.07 ms ± 0.02 ms | +0.01% |
| ML-KEM-512 | stack | encaps | 3.41 ms ± 0.02 ms | 3.41 ms ± 0.02 ms | +0.00% |
| ML-KEM-512 | stack | decaps | 4.12 ms ± 0.02 ms | 4.12 ms ± 0.02 ms | +0.00% |
| ML-KEM-768 | stack | keygen | 4.81 ms ± 0.02 ms | 4.81 ms ± 0.02 ms | -0.01% |
| ML-KEM-768 | stack | encaps | 5.45 ms ± 0.02 ms | 5.45 ms ± 0.02 ms | -0.01% |
| ML-KEM-768 | stack | decaps | 6.48 ms ± 0.02 ms | 6.48 ms ± 0.02 ms | -0.01% |
| ML-KEM-1024 | stack | keygen | 7.34 ms ± 0.03 ms | 7.33 ms ± 0.03 ms | +0.05% |
| ML-KEM-1024 | stack | encaps | 8.14 ms ± 0.03 ms | 8.15 ms ± 0.03 ms | -0.04% |
| ML-KEM-1024 | stack | decaps | 9.50 ms ± 0.03 ms | 9.50 ms ± 0.03 ms | +0.06% |
| ML-DSA-44 | fast-sign | keygen | 10.3 ms ± 0.10 ms | 10.3 ms ± 0.10 ms | +0.17% |
| ML-DSA-44 | fast-sign | sign | 33.4 ms ± 19.7 ms | 32.6 ms ± 19.0 ms | +2.73% |
| ML-DSA-44 | fast-sign | verify | 10.8 ms ± 0.01 ms | 10.8 ms ± 0.01 ms | +0.11% |
| ML-DSA-65 | fast-sign | keygen | 17.8 ms ± 0.02 ms | 17.8 ms ± 0.02 ms | +0.06% |
| ML-DSA-65 | fast-sign | sign | 54.4 ms ± 34.1 ms | 53.6 ms ± 33.1 ms | +1.49% |
| ML-DSA-65 | fast-sign | verify | 17.8 ms ± 0.02 ms | 17.8 ms ± 0.02 ms | +0.05% |
| ML-DSA-87 | fast-sign | keygen | 29.6 ms ± 0.14 ms | 29.6 ms ± 0.14 ms | +0.02% |
| ML-DSA-87 | fast-sign | sign | 65.8 ms ± 30.3 ms | 69.5 ms ± 33.3 ms | -5.34% |
| ML-DSA-87 | fast-sign | verify | 30.1 ms ± 0.02 ms | 30.1 ms ± 0.02 ms | +0.04% |

## Memory (bytes; stack and heap net of the empty measurement task; mean ± SD and max over the runs with return code 0)

| Run | Scheme | Impl | Operation | Runs | Stack | Stack max | Heap peak | Heap max | of which internal (max) | Persistent | of which internal | Failed |
|---|---|---|---|--:|--:|--:|--:|--:|--:|--:|--:|--:|
| run_A3 | baseline | - | empty-task | 1 | 676 ± 0 | 676 | 40 ± 0 | 40 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-512 | heap | keygen | 10 | 1878 ± 44 | 1920 | 5952 ± 0 | 5952 | 5952 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-512 | heap | encaps | 10 | 1670 ± 8 | 1680 | 8592 ± 0 | 8592 | 8592 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-512 | heap | decaps | 10 | 1817 ± 60 | 1836 | 9360 ± 0 | 9360 | 9360 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-768 | heap | keygen | 10 | 1580 ± 0 | 1580 | 10304 ± 0 | 10304 | 10304 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-768 | heap | encaps | 10 | 1626 ± 29 | 1680 | 13456 ± 0 | 13456 | 13456 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-768 | heap | decaps | 10 | 1564 ± 0 | 1564 | 14544 ± 0 | 14544 | 14544 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-1024 | heap | keygen | 10 | 1596 ± 0 | 1596 | 15680 ± 0 | 15680 | 15680 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-1024 | heap | encaps | 10 | 1612 ± 0 | 1612 | 19344 ± 0 | 19344 | 19344 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-KEM-1024 | heap | decaps | 10 | 1564 ± 0 | 1564 | 20912 ± 0 | 20912 | 20912 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-44 | reduce-ram | keygen | 10 | 1700 ± 27 | 1776 | 11728 ± 0 | 11728 | 11728 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-44 | reduce-ram | sign | 10 | 1806 ± 43 | 1856 | 10016 ± 0 | 10016 | 10016 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-44 | reduce-ram | verify | 10 | 2204 ± 0 | 2204 | 9264 ± 0 | 9264 | 9264 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-65 | reduce-ram | keygen | 10 | 1700 ± 27 | 1776 | 14800 ± 0 | 14800 | 14800 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-65 | reduce-ram | sign | 10 | 1839 ± 35 | 1856 | 12096 ± 0 | 12096 | 12096 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-65 | reduce-ram | verify | 10 | 2212 ± 27 | 2288 | 10352 ± 0 | 10352 | 10352 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-87 | reduce-ram | keygen | 10 | 1742 ± 43 | 1776 | 18896 ± 0 | 18896 | 18896 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-87 | reduce-ram | sign | 10 | 1822 ± 43 | 1856 | 14400 ± 0 | 14400 | 14400 | 0 ± 0 | 0 | 0 |
| run_A3 | ML-DSA-87 | reduce-ram | verify | 10 | 2229 ± 41 | 2288 | 12656 ± 0 | 12656 | 12656 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128f | SW | keygen | 10 | 4070 ± 14 | 4096 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128f | SW | sign | 10 | 4288 ± 0 | 4288 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128f | SW | verify | 10 | 4202 ± 29 | 4240 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192f | SW | keygen | 10 | 4591 ± 40 | 4640 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192f | SW | sign | 10 | 4814 ± 27 | 4864 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192f | SW | verify | 10 | 4775 ± 17 | 4816 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256f | SW | keygen | 10 | 4621 ± 14 | 4640 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256f | SW | sign | 10 | 4834 ± 32 | 4896 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256f | SW | verify | 10 | 4768 ± 21 | 4784 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128f | SW | keygen | 10 | 3960 ± 25 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128f | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128f | SW | verify | 10 | 4051 ± 10 | 4080 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192f | SW | keygen | 10 | 3955 ± 25 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192f | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192f | SW | verify | 10 | 4061 ± 16 | 4080 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256f | SW | keygen | 10 | 3965 ± 25 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256f | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256f | SW | verify | 10 | 4054 ± 14 | 4080 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128s | SW | keygen | 10 | 4128 ± 0 | 4128 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128s | SW | sign | 10 | 4288 ± 0 | 4288 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-128s | SW | verify | 10 | 4196 ± 29 | 4240 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192s | SW | keygen | 10 | 4672 ± 29 | 4704 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192s | SW | sign | 10 | 4861 ± 10 | 4864 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-192s | SW | verify | 10 | 4723 ± 30 | 4784 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256s | SW | keygen | 10 | 4673 ± 24 | 4704 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256s | SW | sign | 10 | 4870 ± 14 | 4896 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHA2-256s | SW | verify | 10 | 4756 ± 36 | 4784 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128s | SW | keygen | 10 | 3984 ± 0 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128s | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-128s | SW | verify | 10 | 4048 ± 0 | 4048 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192s | SW | keygen | 10 | 3984 ± 0 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192s | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-192s | SW | verify | 10 | 4048 ± 0 | 4048 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256s | SW | keygen | 10 | 3984 ± 0 | 3984 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256s | SW | sign | 10 | 4144 ± 0 | 4144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | SLH-DSA-SHAKE-256s | SW | verify | 10 | 4058 ± 16 | 4080 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H5-W4 | SW | keygen | 10 | 1554 ± 5 | 1568 | 3136 ± 0 | 3136 | 3136 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H5-W4 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 2892 ± 0 | 2892 | 0 |
| run_A3 | LMS-SHA256-M32-H5-W4 | SW | sign | 10 | 960 ± 0 | 960 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H5-W4 | SW | verify | 10 | 1408 ± 0 | 1408 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H10-W4 | SW | keygen | 10 | 1568 ± 0 | 1568 | 11296 ± 0 | 11296 | 11296 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H10-W4 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 9148 ± 0 | 9148 | 0 |
| run_A3 | LMS-SHA256-M32-H10-W4 | SW | sign | 10 | 984 ± 25 | 1008 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H10-W4 | SW | verify | 10 | 1408 ± 0 | 1408 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H15-W4 | SW | keygen | 10 | 1568 ± 0 | 1568 | 52304 ± 0 | 52304 | 1596 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H15-W4 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 43772 ± 0 | 1516 | 0 |
| run_A3 | LMS-SHA256-M32-H15-W4 | SW | sign | 10 | 970 ± 20 | 1008 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | LMS-SHA256-M32-H15-W4 | SW | verify | 10 | 1413 ± 15 | 1456 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | HSS-SHA256-M32-H10+H10-W4 | SW | keygen | 10 | 1792 ± 0 | 1792 | 23716 ± 0 | 23716 | 23716 | 0 ± 0 | 0 | 0 |
| run_A3 | HSS-SHA256-M32-H10+H10-W4 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 20952 ± 0 | 20952 | 0 |
| run_A3 | HSS-SHA256-M32-H10+H10-W4 | SW | sign | 10 | 965 ± 15 | 1008 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | HSS-SHA256-M32-H10+H10-W4 | SW | verify | 10 | 1486 ± 23 | 1520 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSS-SHA2_10_256 | SW | keygen | 10 | 3458 ± 5 | 3472 | 13424 ± 0 | 13424 | 13424 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSS-SHA2_10_256 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 11304 ± 0 | 11304 | 0 |
| run_A3 | XMSS-SHA2_10_256 | SW | sign | 10 | 1230 ± 35 | 1296 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSS-SHA2_10_256 | SW | verify | 10 | 3620 ± 27 | 3696 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/2_256 | SW | keygen | 10 | 3570 ± 5 | 3584 | 25732 ± 0 | 25732 | 25732 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/2_256 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 22972 ± 0 | 22972 | 0 |
| run_A3 | XMSSMT-SHA2_20/2_256 | SW | sign | 10 | 1240 ± 39 | 1296 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/2_256 | SW | verify | 10 | 3616 ± 7 | 3628 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/4_256 | SW | keygen | 10 | 3568 ± 0 | 3568 | 25752 ± 0 | 25752 | 25752 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/4_256 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 22996 ± 0 | 22996 | 0 |
| run_A3 | XMSSMT-SHA2_20/4_256 | SW | sign | 10 | 1249 ± 41 | 1296 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_20/4_256 | SW | verify | 10 | 3622 ± 26 | 3696 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_60/12_256 | SW | keygen | 10 | 3568 ± 0 | 3568 | 73376 ± 0 | 73376 | 73376 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_60/12_256 | SW | key-in-ram | 10 | 0 ± 0 | 0 | 0 ± 0 | 0 | 0 | 70620 ± 0 | 70620 | 0 |
| run_A3 | XMSSMT-SHA2_60/12_256 | SW | sign | 10 | 1247 ± 42 | 1296 | 24 ± 0 | 24 | 24 | 0 ± 0 | 0 | 0 |
| run_A3 | XMSSMT-SHA2_60/12_256 | SW | verify | 10 | 3654 ± 39 | 3696 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-512 | stack | keygen | 10 | 7688 ± 64 | 7708 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-512 | stack | encaps | 10 | 10144 ± 0 | 10144 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-512 | stack | decaps | 10 | 10832 ± 0 | 10832 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-768 | stack | keygen | 10 | 11801 ± 7 | 11804 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-768 | stack | encaps | 10 | 14970 ± 5 | 14972 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-768 | stack | decaps | 10 | 15972 ± 27 | 16048 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-1024 | stack | keygen | 10 | 17170 ± 8 | 17180 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-1024 | stack | encaps | 10 | 20862 ± 35 | 20928 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-KEM-1024 | stack | decaps | 10 | 22332 ± 0 | 22332 | 0 ± 0 | 0 | 0 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-44 | fast-sign | keygen | 10 | 1868 ± 0 | 1868 | 27056 ± 0 | 27056 | 27056 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-44 | fast-sign | sign | 10 | 1924 ± 27 | 2000 | 44672 ± 0 | 44672 | 44672 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-44 | fast-sign | verify | 10 | 2397 ± 35 | 2464 | 24592 ± 0 | 24592 | 24592 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-65 | fast-sign | keygen | 10 | 1893 ± 41 | 1952 | 44464 ± 0 | 44464 | 44464 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-65 | fast-sign | sign | 10 | 1940 ± 27 | 2016 | 68256 ± 0 | 68256 | 68256 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-65 | fast-sign | verify | 10 | 2397 ± 35 | 2464 | 40016 ± 0 | 40016 | 40016 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-87 | fast-sign | keygen | 10 | 1876 ± 27 | 1952 | 75184 ± 0 | 75184 | 75184 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-87 | fast-sign | sign | 10 | 1949 ± 35 | 2016 | 107424 ± 0 | 107424 | 107424 | 0 ± 0 | 0 | 0 |
| run_B1 | ML-DSA-87 | fast-sign | verify | 10 | 2405 ± 41 | 2464 | 68944 ± 0 | 68944 | 68944 | 0 ± 0 | 0 | 0 |

## State management (NVS storage, SHA hardware on)

| Scheme | Item | N | Mean ± SD | Median | Max |
|---|---|--:|--:|--:|--:|
| NVS | nvs-write-8B | 200 | 2.00 ms ± 1.95 ms | 1.53 ms | 21.1 ms |
| LMS-SHA256-M32-H10-W4 | keygen-nvs | 10 | 22.23 s ± 8.97 ms | 22.24 s | 22.24 s |
| LMS-SHA256-M32-H10-W4 | sign-nvs | 100 | 30.4 ms ± 11.2 ms | 36.6 ms | 58.1 ms |
| LMS-SHA256-M32-H10-W4 | load-nvs | 10 | 10.1 ms ± 0.11 ms | 10.1 ms | 10.4 ms |
| LMS-SHA256-M32-H10-W4 | first-sign-after-load | 10 | 763.7 ms ± 15.3 ms | 753.9 ms | 796.2 ms |
| LMS-SHA256-M32-H10-W4 | second-sign-after-load | 10 | 67.7 ms ± 15.7 ms | 59.1 ms | 103.3 ms |
| XMSSMT-SHA2_20/4_192 | keygen-nvs | 10 | 11.01 s ± 9.82 ms | 11.01 s | 11.03 s |
| XMSSMT-SHA2_20/4_192 | sign-nvs | 100 | 167.1 ms ± 472.7 ms | 119.1 ms | 2.83 s |
| XMSSMT-SHA2_20/4_192 | load-nvs | 10 | 21.0 ms ± 0.06 ms | 21.0 ms | 21.1 ms |
| XMSSMT-SHA2_20/4_192 | first-sign-after-load | 10 | 920.8 ms ± 101.6 ms | 885.9 ms | 1.06 s |
| XMSSMT-SHA2_20/4_192 | second-sign-after-load | 10 | 244.1 ms ± 98.5 ms | 211.4 ms | 379.1 ms |
| LMS-SHA256-M32-H10-W4 | cache_ram_bytes | | 5120.0 | | |
| XMSSMT-SHA2_20/4_192 | cache_ram_bytes | | 2496.0 | | |
| LMS-SHA256-M32-H5-W4 | cache_ram_bytes | | 1024 | | |
| LMS-SHA256-M32-H10-W4 | cache_ram_bytes | | 5120 | | |
| LMS-SHA256-M32-H15-W4 | cache_ram_bytes | | 32768 | | |
| HSS-SHA256-M32-H10+H10-W4 | cache_ram_bytes | | 9216 | | |
| XMSS-SHA2_10_256 | cache_ram_bytes | | 5120 | | |
| XMSSMT-SHA2_20/2_256 | cache_ram_bytes | | 9216 | | |
| XMSSMT-SHA2_20/4_256 | cache_ram_bytes | | 3328 | | |
| XMSSMT-SHA2_60/12_256 | cache_ram_bytes | | 9472 | | |
