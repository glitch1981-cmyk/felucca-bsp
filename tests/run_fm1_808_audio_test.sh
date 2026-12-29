#!/bin/sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
OUT="/tmp/fm1-808-audio-test"
mkdir -p "$OUT"
cc -std=c99 -O2 -Wall -Wextra -Werror -pedantic -DD8_TAIL_DB=0 -I"$ROOT/dsp" \
  "$ROOT/dsp/drum808.c" "$ROOT/dsp/fm1_808_track.c" "$ROOT/dsp/fm1_808_audio.c" \
  "$ROOT/tests/fm1_808_audio_test.c" -lm -o "$OUT/test"
"$OUT/test"
