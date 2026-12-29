#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
OUT="${TMPDIR:-/tmp}/fm1-drum808-smoke"
mkdir -p "$OUT"
"${CC:-cc}" -std=c99 -O2 -ffp-contract=off -Wall -Wextra -Wdouble-promotion -Werror \
  -DD8_TAIL_DB=0 -I"$ROOT/dsp" \
  "$ROOT/dsp/drum808.c" "$ROOT/tests/drum808_smoke.c" -lm \
  -o "$OUT/drum808-smoke"
"$OUT/drum808-smoke"
