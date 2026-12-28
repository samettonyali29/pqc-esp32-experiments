#!/bin/bash
# Copyright (c) 2026 The pqc-esp32-experiments authors
# SPDX-License-Identifier: Apache-2.0
#
# Builds pqc-probe twice (build A: library defaults; build B: ML-KEM stack mode,
# ML-DSA fast signing), uploads each to PORT and runs its command sequence with
# ../pqc-benchmark/run_bench.py. Everything goes to OUTDIR.
#
# Usage: bash pqc-probe/run_probe.sh PORT OUTDIR [A] [B]
#
# Build A, one boot:  e g p h f   Wi-Fi never started
#                     a g p       SAR-ADC entropy on (Wi-Fi never started)
#                     b w g p h   Wi-Fi station started (not connected)
#                     z g p       same, power save off (WIFI_PS_NONE)
#                     o g p h f   Wi-Fi stopped
# Build Bp (build B with PROBE_PAD bytes of static padding, so that the free
# internal RAM matches the benchmark firmware): e f, w f, o f
# Build Ap (build A with the same padding): e p h, w p h, o p h
# Build B, one boot:  e f p       Wi-Fi never started
#                     w f p       Wi-Fi started
#                     o f p       Wi-Fi stopped
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
EXP="$(cd "$HERE/.." && pwd)"
LIBS_DIR="${LIBS_DIR:-$EXP/..}"
FQBN="${FQBN:-esp32:esp32:m5stack_stickc_plus2}"
PORT="${1:?usage: run_probe.sh PORT OUTDIR [A] [B]}"
OUT="${2:?usage: run_probe.sh PORT OUTDIR [A] [B]}"
shift 2
BUILDS="${*:-A B}"
WRAP="-Wl,--wrap=heap_caps_aligned_alloc -Wl,--wrap=heap_caps_free -Wl,--wrap=esp_fill_random"
mkdir -p "$OUT/firmware"
OUT="$(cd "$OUT" && pwd)"
LOG="$OUT/probe.log"
note() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*" | tee -a "$LOG"; }
for x in "$@" ${BUILDS}; do :; done
cp "$HERE/pqc-probe.ino" "$OUT/firmware/pqc-probe.${BUILDS// /_}.ino"; cp "$HERE/run_probe.sh" "$OUT/firmware/"
sha256sum "$HERE/pqc-probe.ino" >> "$OUT/firmware/sources.sha256"

build_run() {  # name flags commands
  local name="$1" flags="$2" cmds="$3" b="/tmp/pqc-probe/$1"
  note "build $name (flags: ${flags:-none}; link: $WRAP; FQBN $FQBN)"
  if ! arduino-cli compile -b "$FQBN" --library "$LIBS_DIR/fips203-mlkem-esp32" \
      --library "$LIBS_DIR/fips204-mldsa-esp32" --build-path "$b" \
      --build-property "compiler.c.extra_flags=$flags" --build-property "compiler.cpp.extra_flags=$flags" \
      --build-property "compiler.c.elf.extra_flags=$WRAP" "$HERE" > "$OUT/firmware/$name.build.log" 2>&1 \
    || ! arduino-cli upload -b "$FQBN" -p "$PORT" --input-dir "$b" "$HERE" >> "$OUT/firmware/$name.build.log" 2>&1; then
    note "build $name: BUILD/UPLOAD FAILED"
    return
  fi
  note "build $name: $(grep -h 'Sketch uses\|Global variables' "$OUT/firmware/$name.build.log" | tr '\n' ' ')"
  note "build $name: run '$cmds'"
  python3 "$EXP/pqc-benchmark/run_bench.py" "$PORT" "$OUT/run_$name.log" "$cmds" 1800
  local rc=$?
  if [ $rc -eq 0 ]; then note "build $name: done"; else note "build $name: FAILED (rc $rc)"; fi
}

for x in $BUILDS; do
  case "$x" in
    A) build_run A "" "egphfagpbwgphzgpogphf" ;;
    B) build_run B "-DMLKEM_ESP32_USE_STACK -DMLDSA_ESP32_NO_REDUCE_RAM" "efpwfpofp" ;;
    Ap) build_run Ap "-DPROBE_PAD=${PROBE_PAD_A:-28568}" "ephwphoph" ;;
    Bp) build_run Bp "-DMLKEM_ESP32_USE_STACK -DMLDSA_ESP32_NO_REDUCE_RAM -DPROBE_PAD=${PROBE_PAD:-28568}" "efwfof" ;;
  esac
done
note "probe end"
