/*
 * charger-check-bq25896 - read-only register dump of a TI BQ25896 charger
 * (I2C address 0x6B; Pentrix ESP32-S3 board: SDA IO8, SCL IO18), with the
 * BQ27220 gauge (0x55) current and voltage alongside.
 *
 * Only reads (register pointer writes). Note (TI SLUSC76C, REG0C): the fault
 * register latches faults until the next read, so the first line shows any
 * fault latched before this firmware started, later lines show new faults.
 *
 * Prints once per second:
 *   C,<s>,<REG00>,...,<REG14>     21 registers, hex
 *   G,<s>,<gauge_mV>,<gauge_mA>,<status_hex>
 *
 * Copyright (c) 2026 The pqc-esp32-experiments authors
 * SPDX-License-Identifier: Apache-2.0
 */
#include <Wire.h>

static const uint8_t CHG = 0x6B, GAUGE = 0x55;

static bool rd(uint8_t dev, uint8_t reg, uint8_t *buf, uint8_t n) {
  Wire.beginTransmission(dev);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)dev, (int)n) != n) return false;
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(8, 18, 100000);
}

void loop() {
  static uint32_t s = 0;
  char line[160];
  int n = snprintf(line, sizeof line, "C,%lu", (unsigned long)s);
  bool ok = true;
  for (uint8_t r = 0; r <= 0x14; r++) {  // one register per transaction
    uint8_t v;
    if (!rd(CHG, r, &v, 1)) { ok = false; break; }
    n += snprintf(line + n, sizeof line - n, ",%02x", v);
  }
  Serial.println(ok ? line : "C,read failed");
  uint8_t g[2], c[2], st[2];
  if (rd(GAUGE, 0x08, g, 2) && rd(GAUGE, 0x0C, c, 2) && rd(GAUGE, 0x0A, st, 2))
    Serial.printf("G,%lu,%u,%d,0x%04x\n", (unsigned long)s, g[0] | g[1] << 8,
                  (int16_t)(c[0] | c[1] << 8), st[0] | st[1] << 8);
  s++;
  delay(1000);
}
