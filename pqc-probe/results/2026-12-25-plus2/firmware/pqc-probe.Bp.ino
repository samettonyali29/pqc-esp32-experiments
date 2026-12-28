/*
 * pqc-probe - targeted measurements for the first revision of the paper
 * (headless firmware, driven over the serial port by ../pqc-benchmark/run_bench.py)
 *
 *   E1  random numbers: cost of esp_fill_random() with the radio never started,
 *       with the SAR-ADC entropy source (bootloader_random_enable()), with the
 *       radio on and after it was stopped; lattice timings in each state.
 *   E2  Wi-Fi and the allocator: allocations, frees and random bytes per
 *       ML-KEM / ML-DSA operation, and the time spent in them, radio on vs off
 *       in the same boot (and with Wi-Fi power save disabled); plus an
 *       alloc/free micro-benchmark of the sizes the libraries request.
 *   E3  ML-DSA-87 memory: every allocation request of one key generation,
 *       signature and verification, with the free internal RAM and the
 *       largest free internal block just before it, in each boot history.
 *
 * Commands (one character each; every command ends with "DONE,<c>,<s> s"):
 *   e  environment / heap line          w  radio on (station, not connected)
 *   o  radio off (Wi-Fi stopped)        z  radio on, power save off (WIFI_PS_NONE)
 *   a  SAR-ADC entropy on (only before Wi-Fi was ever started)
 *   b  SAR-ADC entropy off
 *   g  E1: esp_fill_random() of 4, 32, 64 and 1024 bytes (N_RNG runs each)
 *   p  E1/E2: ML-KEM-512/768/1024 and ML-DSA-44/65/87, N_PROBE runs per operation,
 *      with allocation and RNG counters
 *   h  E2: alloc/free micro-benchmark of every (alignment, size) seen in 'p'
 *   f  E3: allocation trace of one ML-DSA-87 keygen, sign and verify
 *
 * Output lines:
 *   R,cmd,scheme,impl,op,state,n,fail,mean_us,sd_us,median_us,min_us,max_us,mean_cycles
 *   A,cmd,scheme,impl,op,state,n,allocs_per_op,frees_per_op,alloc_us_per_op,free_us_per_op,
 *     rng_calls_per_op,rng_bytes_per_op,rng_us_per_op,alloc_failures,max_request
 *   Q,cmd,scheme,impl,op,state,index,align,size,free_internal_before,largest_internal_before,ok
 *   X,cmd,scheme,impl,op,state,rc                (result code of a traced operation)
 *   Z,sizes,align:size,...                       (distinct requests seen so far)
 *   E,...                                        (environment)
 * state: never (Wi-Fi never started), sar (SAR-ADC entropy on, Wi-Fi never started),
 *        on, on-psnone, off (Wi-Fi stopped after it had been started).
 *
 * Build (see run_probe.sh): build A = library defaults, build B =
 * -DMLKEM_ESP32_USE_STACK -DMLDSA_ESP32_NO_REDUCE_RAM; both link with
 *   -Wl,--wrap=heap_caps_aligned_alloc -Wl,--wrap=heap_caps_free -Wl,--wrap=esp_fill_random
 * The wrappers only count calls made by the probe task while an operation runs.
 *
 * Copyright (c) 2026 The pqc-esp32-experiments authors
 * SPDX-License-Identifier: Apache-2.0
 */

#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_timer.h>
#include <esp_cpu.h>
#include <esp_heap_caps.h>
#include <esp_random.h>
#include <bootloader_random.h>
#include <functional>
#include <MLKEM.h>
#include <MLDSA.h>

#ifndef N_PROBE
#define N_PROBE 200
#endif
#ifndef N_RNG
#define N_RNG 1000
#endif
#ifndef N_HEAP
#define N_HEAP 1000
#endif

static const char *MLDSA_MODE =
#if defined(MLDSA_ESP32_NO_REDUCE_RAM)
    "fast-sign";
#else
    "reduce-ram";
#endif
static const char *MLKEM_MODE =
#if defined(MLKEM_ESP32_USE_STACK)
    "stack";
#else
    "heap";
#endif

static const uint32_t INT_CAPS = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;

// Build "Bp": static padding so that the free internal RAM at boot matches the
// benchmark firmware (142,772 B with Wi-Fi never started), which has larger
// static buffers. PROBE_PAD = bytes of .bss to reserve.
#if defined(PROBE_PAD) && PROBE_PAD > 0
static uint8_t padBuf[PROBE_PAD];
#define PAD_BYTES ((unsigned)sizeof padBuf)
#else
#define PAD_BYTES 0u
#endif

// ---- link-time wrappers ---------------------------------------------------------
extern "C" {
void *__real_heap_caps_aligned_alloc(size_t alignment, size_t size, uint32_t caps);
void __real_heap_caps_free(void *ptr);
void __real_esp_fill_random(void *buf, size_t len);
}

static volatile TaskHandle_t armTask = nullptr;  // count calls of this task only
struct Counters {
  uint32_t nAlloc, nFree, nFail, nRng, rngBytes, maxReq;
  uint64_t cyAlloc, cyFree, cyRng;
};
static Counters C;

struct Req { uint32_t align, size; };
static Req reqs[48];
static int nReqs;

static bool traceOn;
struct TraceEnt { uint32_t align, size, freeInt, largest; uint8_t ok; };
static TraceEnt trace[96];
static int nTrace;

static inline bool IRAM_ATTR armed() { return armTask != nullptr && xTaskGetCurrentTaskHandle() == armTask; }

extern "C" IRAM_ATTR void *__wrap_heap_caps_aligned_alloc(size_t alignment, size_t size, uint32_t caps) {
  if (!armed()) return __real_heap_caps_aligned_alloc(alignment, size, caps);
  TraceEnt *t = nullptr;
  if (traceOn && nTrace < (int)(sizeof trace / sizeof trace[0])) {
    t = &trace[nTrace++];
    t->align = alignment;
    t->size = size;
    t->freeInt = heap_caps_get_free_size(caps);
    t->largest = heap_caps_get_largest_free_block(caps);
  }
  const uint32_t c0 = esp_cpu_get_cycle_count();
  void *p = __real_heap_caps_aligned_alloc(alignment, size, caps);
  C.cyAlloc += esp_cpu_get_cycle_count() - c0;
  C.nAlloc++;
  if (p == nullptr) C.nFail++;
  if (size > C.maxReq) C.maxReq = size;
  if (t) t->ok = p != nullptr;
  int i = 0;
  while (i < nReqs && !(reqs[i].align == alignment && reqs[i].size == size)) i++;
  if (i == nReqs && nReqs < (int)(sizeof reqs / sizeof reqs[0])) reqs[nReqs++] = {(uint32_t)alignment, (uint32_t)size};
  return p;
}

extern "C" IRAM_ATTR void __wrap_heap_caps_free(void *ptr) {
  if (!armed()) {
    __real_heap_caps_free(ptr);
    return;
  }
  const uint32_t c0 = esp_cpu_get_cycle_count();
  __real_heap_caps_free(ptr);
  C.cyFree += esp_cpu_get_cycle_count() - c0;
  C.nFree++;
}

extern "C" IRAM_ATTR void __wrap_esp_fill_random(void *buf, size_t len) {
  if (!armed()) {
    __real_esp_fill_random(buf, len);
    return;
  }
  const uint32_t c0 = esp_cpu_get_cycle_count();
  __real_esp_fill_random(buf, len);
  C.cyRng += esp_cpu_get_cycle_count() - c0;
  C.nRng++;
  C.rngBytes += len;
}

// ---- state ------------------------------------------------------------------------
static bool wifiEverStarted = false, radioOn = false, sarOn = false, psNone = false;
static double cpuMhz = 240.0;

static const char *state() {
  if (radioOn) return psNone ? "on-psnone" : "on";
  if (wifiEverStarted) return "off";
  return sarOn ? "sar" : "never";
}

static void out(const char *fmt, ...) {
  char buf[400];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof buf, fmt, ap);
  va_end(ap);
  Serial.println(buf);
}

// ---- statistics -----------------------------------------------------------------------
struct Acc {
  uint32_t n, fail;
  double us[N_RNG > N_HEAP ? (N_RNG > N_PROBE ? N_RNG : N_PROBE) : (N_HEAP > N_PROBE ? N_HEAP : N_PROBE)];
  double cySum;
};
static Acc acc;
static int64_t t0;
static uint32_t c0;

static void accReset() {
  acc.n = acc.fail = 0;
  acc.cySum = 0;
}
static inline void tic() {
  t0 = esp_timer_get_time();
  c0 = esp_cpu_get_cycle_count();
}
static inline void toc(int rc) {
  const uint32_t c = esp_cpu_get_cycle_count() - c0;
  const int64_t us = esp_timer_get_time() - t0;
  acc.us[acc.n] = (double)us;
  acc.cySum += us < 15000000 ? (double)c : (double)us * cpuMhz;
  acc.n++;
  if (rc != 0) acc.fail++;
}
static int cmpd(const void *a, const void *b) {
  const double x = *(const double *)a, y = *(const double *)b;
  return x < y ? -1 : x > y;
}
static void report(char cmd, const char *scheme, const char *impl, const char *op) {
  const uint32_t n = acc.n;
  double m = 0;
  for (uint32_t i = 0; i < n; i++) m += acc.us[i];
  m /= n;
  double v = 0;
  for (uint32_t i = 0; i < n; i++) v += (acc.us[i] - m) * (acc.us[i] - m);
  const double sd = n > 1 ? sqrt(v / (n - 1)) : 0;
  qsort(acc.us, n, sizeof(double), cmpd);
  const double med = n % 2 ? acc.us[n / 2] : (acc.us[n / 2 - 1] + acc.us[n / 2]) / 2;
  out("R,%c,%s,%s,%s,%s,%u,%u,%.2f,%.2f,%.2f,%.0f,%.0f,%.0f", cmd, scheme, impl, op, state(), (unsigned)n,
      (unsigned)acc.fail, m, sd, med, acc.us[0], acc.us[n - 1], acc.cySum / n);
}
static void reportCounters(char cmd, const char *scheme, const char *impl, const char *op, uint32_t n) {
  const double k = 1.0 / (n * cpuMhz);
  out("A,%c,%s,%s,%s,%s,%u,%.2f,%.2f,%.3f,%.3f,%.2f,%.1f,%.3f,%u,%u", cmd, scheme, impl, op, state(), (unsigned)n,
      (double)C.nAlloc / n, (double)C.nFree / n, C.cyAlloc * k, C.cyFree * k, (double)C.nRng / n,
      (double)C.rngBytes / n, C.cyRng * k, (unsigned)C.nFail, (unsigned)C.maxReq);
}

// ---- buffers --------------------------------------------------------------------------------
static uint8_t pk[2592], sk[4896], ct[1568], ss1[32], ss2[32], sig[4627], msg[32];

// one operation with counters armed (not in the timed region's bookkeeping)
#define ARMED(rc, call)                          \
  do {                                           \
    armTask = xTaskGetCurrentTaskHandle();       \
    tic();                                       \
    rc = (call);                                 \
    toc(rc);                                     \
    armTask = nullptr;                           \
  } while (0)

// ---- E1: RNG --------------------------------------------------------------------------------
static void cmdRng() {
  static uint8_t buf[1024];
  const size_t lens[] = {4, 32, 64, 1024};
  for (size_t len : lens) {
    accReset();
    memset(&C, 0, sizeof C);
    for (int i = 0; i < N_RNG; i++) {
      int rc;
      ARMED(rc, (esp_fill_random(buf, len), 0));
    }
    char op[16];
    snprintf(op, sizeof op, "%uB", (unsigned)len);
    report('g', "RNG", "esp_fill_random", op);
  }
}

// ---- E1/E2: lattice operations ------------------------------------------------------------------
struct KemImpl {
  const char *name;
  int (*kg)(uint8_t *, uint8_t *);
  int (*enc)(uint8_t *, uint8_t *, const uint8_t *);
  int (*dec)(uint8_t *, const uint8_t *, const uint8_t *);
};
static const KemImpl KEMS[] = {
    {"ML-KEM-512", MLKEM512::generateKeypair, MLKEM512::encapsulate, MLKEM512::decapsulate},
    {"ML-KEM-768", MLKEM768::generateKeypair, MLKEM768::encapsulate, MLKEM768::decapsulate},
    {"ML-KEM-1024", MLKEM1024::generateKeypair, MLKEM1024::encapsulate, MLKEM1024::decapsulate},
};
struct DsaImpl {
  const char *name;
  int (*kg)(uint8_t *, uint8_t *);
  int (*sign)(uint8_t *, size_t *, const uint8_t *, size_t, const uint8_t *, const uint8_t *, size_t);
  int (*verify)(const uint8_t *, size_t, const uint8_t *, size_t, const uint8_t *, const uint8_t *, size_t);
};
static const DsaImpl DSAS[] = {
    {"ML-DSA-44", MLDSA44::generateKeypair, MLDSA44::sign, MLDSA44::verify},
    {"ML-DSA-65", MLDSA65::generateKeypair, MLDSA65::sign, MLDSA65::verify},
    {"ML-DSA-87", MLDSA87::generateKeypair, MLDSA87::sign, MLDSA87::verify},
};

// The three operations of a scheme are measured in turn (keygen N times, then
// encaps N times, ...) so that the counters belong to one operation each.
static void cmdLattice() {
  static uint8_t pks[2][2592], sks[2][4896];
  for (const KemImpl &k : KEMS) {
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) { int rc; ARMED(rc, k.kg(pk, sk)); }
    report('p', k.name, MLKEM_MODE, "keygen"); reportCounters('p', k.name, MLKEM_MODE, "keygen", N_PROBE);
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) { int rc; ARMED(rc, k.enc(ct, ss1, pk)); }
    report('p', k.name, MLKEM_MODE, "encaps"); reportCounters('p', k.name, MLKEM_MODE, "encaps", N_PROBE);
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) {
      int rc;
      ARMED(rc, k.dec(ss2, ct, sk));
      if (rc == 0 && memcmp(ss1, ss2, 32) != 0) acc.fail++;
    }
    report('p', k.name, MLKEM_MODE, "decaps"); reportCounters('p', k.name, MLKEM_MODE, "decaps", N_PROBE);
  }
  for (const DsaImpl &d : DSAS) {
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) { int rc; ARMED(rc, d.kg(pk, sk)); }
    report('p', d.name, MLDSA_MODE, "keygen"); reportCounters('p', d.name, MLDSA_MODE, "keygen", N_PROBE);
    size_t sl = 0;
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) {
      esp_fill_random(msg, sizeof msg);  // not armed: input generation
      int rc;
      ARMED(rc, d.sign(sig, &sl, msg, sizeof msg, sk, nullptr, 0));
    }
    report('p', d.name, MLDSA_MODE, "sign"); reportCounters('p', d.name, MLDSA_MODE, "sign", N_PROBE);
    accReset(); memset(&C, 0, sizeof C);
    for (int i = 0; i < N_PROBE; i++) { int rc; ARMED(rc, d.verify(sig, sl, msg, sizeof msg, pk, nullptr, 0)); }
    report('p', d.name, MLDSA_MODE, "verify"); reportCounters('p', d.name, MLDSA_MODE, "verify", N_PROBE);
  }
  (void)pks; (void)sks;
  char line[400];
  int n = snprintf(line, sizeof line, "Z,sizes");
  for (int i = 0; i < nReqs && n < (int)sizeof line - 16; i++) n += snprintf(line + n, sizeof line - n, ",%u:%u",
                                                                             (unsigned)reqs[i].align, (unsigned)reqs[i].size);
  out("%s", line);
}

// ---- E2: allocator micro-benchmark ---------------------------------------------------------------
static void cmdHeap() {
  for (int r = 0; r < nReqs; r++) {
    char op[32];
    Acc *a = &acc;
    static double freeUs[N_HEAP];
    accReset();
    double cyFree = 0;
    uint32_t fails = 0;
    for (int i = 0; i < N_HEAP; i++) {
      tic();
      void *p = heap_caps_aligned_alloc(reqs[r].align, reqs[r].size, INT_CAPS);
      toc(p == nullptr);
      const int64_t f0 = esp_timer_get_time();
      const uint32_t fc = esp_cpu_get_cycle_count();
      heap_caps_free(p);
      cyFree += esp_cpu_get_cycle_count() - fc;
      freeUs[i] = (double)(esp_timer_get_time() - f0);
      if (p == nullptr) fails++;
    }
    snprintf(op, sizeof op, "alloc-%u:%u", (unsigned)reqs[r].align, (unsigned)reqs[r].size);
    report('h', "heap", "internal", op);
    for (int i = 0; i < N_HEAP; i++) a->us[i] = freeUs[i];
    a->n = N_HEAP;
    a->fail = fails;
    a->cySum = cyFree;
    snprintf(op, sizeof op, "free-%u:%u", (unsigned)reqs[r].align, (unsigned)reqs[r].size);
    report('h', "heap", "internal", op);
  }
}

// ---- E3: ML-DSA-87 allocation trace ----------------------------------------------------------------
static void traceOp(const char *op, std::function<int()> fn) {
  nTrace = 0;
  memset(&C, 0, sizeof C);
  traceOn = true;
  armTask = xTaskGetCurrentTaskHandle();
  const int rc = fn();
  armTask = nullptr;
  traceOn = false;
  for (int i = 0; i < nTrace; i++)
    out("Q,f,ML-DSA-87,%s,%s,%s,%d,%u,%u,%u,%u,%d", MLDSA_MODE, op, state(), i + 1, (unsigned)trace[i].align,
        (unsigned)trace[i].size, (unsigned)trace[i].freeInt, (unsigned)trace[i].largest, trace[i].ok);
  out("X,f,ML-DSA-87,%s,%s,%s,%d", MLDSA_MODE, op, state(), rc);
}
static void cmdTrace() {
  size_t sl = 0;
  esp_fill_random(msg, sizeof msg);
  traceOp("keygen", [] { return MLDSA87::generateKeypair(pk, sk); });
  traceOp("sign", [&] { return MLDSA87::sign(sig, &sl, msg, sizeof msg, sk, nullptr, 0); });
  traceOp("verify", [&] { return MLDSA87::verify(sig, sl, msg, sizeof msg, pk, nullptr, 0); });
}

// ---- environment ----------------------------------------------------------------------------------
static void printEnv() {
  out("E,state=%s,mlkem=%s,mldsa=%s,cpu_mhz=%u,idf=%s,free_internal=%u,largest_internal=%u,"
      "min_free_internal=%u,free_total=%u,n_probe=%d,n_rng=%d,n_heap=%d,pad=%u",
      state(), MLKEM_MODE, MLDSA_MODE, (unsigned)getCpuFrequencyMhz(), esp_get_idf_version(),
      (unsigned)heap_caps_get_free_size(INT_CAPS), (unsigned)heap_caps_get_largest_free_block(INT_CAPS),
      (unsigned)heap_caps_get_minimum_free_size(INT_CAPS), (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
      N_PROBE, N_RNG, N_HEAP, PAD_BYTES);
}

static void run(char c) {
  const int64_t s0 = esp_timer_get_time();
  switch (c) {
    case 'e': break;
    case 'w':
    case 'z':
      if (sarOn) { out("ERR,SAR-ADC entropy is on; send b first"); break; }
      WiFi.mode(WIFI_STA);  // station started, never connected
      wifiEverStarted = radioOn = true;
      psNone = c == 'z';
      esp_wifi_set_ps(psNone ? WIFI_PS_NONE : WIFI_PS_MIN_MODEM);
      delay(500);
      break;
    case 'o':
      WiFi.mode(WIFI_OFF);
      radioOn = psNone = false;
      delay(500);
      break;
    case 'a':
      if (wifiEverStarted) { out("ERR,Wi-Fi was started; SAR-ADC entropy only before"); break; }
      bootloader_random_enable();
      sarOn = true;
      break;
    case 'b':
      if (sarOn) bootloader_random_disable();
      sarOn = false;
      break;
    case 'g': cmdRng(); break;
    case 'p': cmdLattice(); break;
    case 'h': cmdHeap(); break;
    case 'f': cmdTrace(); break;
    default: return;
  }
  printEnv();
  out("DONE,%c,%.1f s", c, (esp_timer_get_time() - s0) / 1e6);
}

static QueueHandle_t q;
static void probeTask(void *) {
  for (;;) {
    char c;
    if (xQueueReceive(q, &c, portMAX_DELAY) == pdTRUE) run(c);
  }
}

void setup() {
#if defined(ARDUINO_M5STACK_STICKC_PLUS2)
  pinMode(4, OUTPUT);  // HOLD pin
  digitalWrite(4, HIGH);
#endif
  Serial.begin(115200);
  delay(500);
  cpuMhz = getCpuFrequencyMhz();
#if defined(PROBE_PAD) && PROBE_PAD > 0
  for (unsigned i = 0; i < PAD_BYTES; i += 64) ((volatile uint8_t *)padBuf)[i] = 1;  // keep it linked
#endif
  q = xQueueCreate(16, 1);
  xTaskCreatePinnedToCore(probeTask, "probe", 32 * 1024, NULL, 1, NULL, 1);  // as the benchmark task
  Serial.println("\nREADY pqc-probe");
  printEnv();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c > ' ') xQueueSend(q, &c, 0);
  }
  delay(50);
}
