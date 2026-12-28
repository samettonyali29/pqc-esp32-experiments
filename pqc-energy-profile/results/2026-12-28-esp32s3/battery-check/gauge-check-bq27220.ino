/*
 * gauge-check-bq27220 - read-only battery check for boards with a TI BQ27220
 * fuel gauge (Pentrix ESP32-S3 board: I2C SDA IO8, SCL IO18, address 0x55).
 *
 * Prints once per second (standard commands only, nothing is written to the
 * gauge apart from the register pointer):
 *   G,<s>,<voltage_mV>,<current_mA>,<avg_current_mA>,<soc_%>,<remaining_mAh>,
 *     <full_mAh>,<temp_C>,<status_hex>,FC=<0|1>,DSG=<0|1>,TCA=<0|1>,BATTPRES=<0|1>
 * (TI SLUUBD4A, BatteryStatus(): FC bit 9, TCA bit 6, BATTPRES bit 3, DSG bit 0;
 * Current() is signed: > 0 charging, < 0 discharging; DSG clear while charging.)
 * A first line "I2C,..." lists the addresses that answer on the bus.
 *
 * Copyright (c) 2026 The pqc-esp32-experiments authors
 * SPDX-License-Identifier: Apache-2.0
 */
#include <Wire.h>

#ifndef GAUGE_SDA
#define GAUGE_SDA 8
#endif
#ifndef GAUGE_SCL
#define GAUGE_SCL 18
#endif
static const uint8_t ADDR = 0x55;

static bool rd16(uint8_t reg, uint16_t &v) {
  Wire.beginTransmission(ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)ADDR, 2) != 2) return false;
  v = Wire.read();
  v |= (uint16_t)Wire.read() << 8;
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(GAUGE_SDA, GAUGE_SCL, 100000);
  Serial.print("\nI2C");
  for (uint8_t a = 0x08; a < 0x78; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) Serial.printf(",0x%02x", a);
  }
  Serial.println();
}

void loop() {
  static uint32_t s = 0;
  uint16_t v, cur, avg, soc, rem, full, temp, st;
  bool ok = rd16(0x08, v) && rd16(0x0C, cur) && rd16(0x14, avg) && rd16(0x2C, soc) &&
            rd16(0x10, rem) && rd16(0x12, full) && rd16(0x06, temp) && rd16(0x0A, st);
  if (ok)
    Serial.printf("G,%lu,%u,%d,%d,%u,%u,%u,%.1f,0x%04x,FC=%d,DSG=%d,TCA=%d,BATTPRES=%d\n",
                  (unsigned long)s, v, (int16_t)cur, (int16_t)avg, soc, rem, full,
                  temp / 10.0 - 273.15, st, (st >> 9) & 1, st & 1, (st >> 6) & 1, (st >> 3) & 1);
  else
    Serial.printf("G,%lu,read failed\n", (unsigned long)s);
  s++;
  delay(1000);
}
