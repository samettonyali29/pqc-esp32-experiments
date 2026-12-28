/*
 * battery-check - prints the M5StickC PLUS2 battery voltage once per second.
 * GPIO38 reads the battery through a 1:2 divider (as M5Unified: _adc_ratio 2.0).
 * Each line: B,<seconds>,<battery_mV>,<adc_mV>   (mean of 64 calibrated readings)
 * Display, Wi-Fi and Bluetooth stay off, so the supply current is that of an idle ESP32.
 *
 * Copyright (c) 2026 The pqc-esp32-experiments authors
 * SPDX-License-Identifier: Apache-2.0
 */
#include <Arduino.h>

void setup() {
  pinMode(4, OUTPUT);  // HOLD pin: keep the PLUS2 powered
  digitalWrite(4, HIGH);
  Serial.begin(115200);
  analogSetPinAttenuation(38, ADC_11db);
  delay(200);
  Serial.println("\nREADY battery-check");
}

void loop() {
  static uint32_t t0 = millis();
  uint32_t sum = 0;
  for (int i = 0; i < 64; i++) sum += analogReadMilliVolts(38);
  const float adc = sum / 64.0f;
  Serial.printf("B,%.1f,%.0f,%.0f\n", (millis() - t0) / 1000.0f, adc * 2.0f, adc);
  delay(1000);
}
