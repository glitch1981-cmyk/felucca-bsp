#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
CC=${CC:-cc}
"$CC" -std=c99 -O2 -Wall -Wextra -Werror -pedantic \
  -I"$ROOT/dsp/grids" \
  "$ROOT/tests/grids_core_test.c" \
  "$ROOT/dsp/grids/grids.c" \
  "$ROOT/dsp/grids/grids_resources.c" \
  -o "$TMP/grids_core_test"
"$TMP/grids_core_test"
