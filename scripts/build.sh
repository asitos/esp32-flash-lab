#!/usr/bin/env bash
# Builds every lesson in src/ into a single merged .bin under site/firmware/.
# Requires: arduino-cli (with esp32:esp32 core installed) and esptool (pip install esptool).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
FQBN="${FQBN:-esp32:esp32:esp32}"
LESSONS=(blink wifi-portal sketch-1 sketch-2 sketch-3)

if command -v esptool >/dev/null 2>&1; then
  ESPTOOL=(esptool)
else
  ESPTOOL=(python3 -m esptool)
fi

mkdir -p "$ROOT/site/firmware"

for lesson in "${LESSONS[@]}"; do
  echo "==> Building $lesson"
  out="$ROOT/build/$lesson"
  rm -rf "$out"

  arduino-cli compile --fqbn "$FQBN" --output-dir "$out" "$ROOT/src/$lesson"

  bootloader=$(ls "$out"/*.bootloader.bin)
  partitions=$(ls "$out"/*.partitions.bin)
  app=$(ls "$out"/*.ino.bin)

  "${ESPTOOL[@]}" --chip esp32 merge-bin \
    -o "$ROOT/site/firmware/$lesson.bin" \
    --flash-mode dio --flash-freq 40m --flash-size 4MB \
    0x1000 "$bootloader" \
    0x8000 "$partitions" \
    0x10000 "$app"

  echo "    -> site/firmware/$lesson.bin"
done

echo "Done. Firmware ready in site/firmware/"
