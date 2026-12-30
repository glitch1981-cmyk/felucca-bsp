#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
CC=${CC:-cc}
"$CC" -std=c99 -O2 -Wall -Wextra -Werror -pedantic -DD8_TAIL_DB=0 \
  -I"$ROOT/dsp" -I"$ROOT/dsp/grids" \
  "$ROOT/dsp/drum808.c" \
  "$ROOT/dsp/fm1_808_track.c" \
  "$ROOT/dsp/fm1_808_grids.c" \
  "$ROOT/dsp/grids/grids.c" \
  "$ROOT/dsp/grids/grids_resources.c" \
  "$ROOT/tests/fm1_808_grids_test.c" -lm -o "$TMP/test"
"$TMP/test"
