/* SPDX-License-Identifier: GPL-3.0-only */
#include <math.h>
#include <stdio.h>
#include "fm1_808_track.h"
#define N 256
int main(void)
{
    fm1_808_track_t track;
    float l[N], r[N], rev[N], dly[N];
    int i, block, nonzero_l = 0, nonzero_r = 0;
    fm1_808_track_init(&track);
    if (fm1_808_track_set(&track, D8_BD, 0, 100) != 0 ||
        fm1_808_track_get(&track, D8_BD, 0) != 100) return puts("FAIL: parameter adapter"), 1;
    if (fm1_808_track_set(&track, D8_NUM + 1, 0, 1) == 0 ||
        fm1_808_track_trigger(&track, D8_NUM, 1.0f) == 0) return puts("FAIL: invalid lane accepted"), 1;
    if (fm1_808_track_trigger(&track, D8_BD, 1.0f) != 0) return puts("FAIL: trigger adapter"), 1;
    for (block = 0; block < 8; ++block) {
        if (fm1_808_track_render(&track, l, r, rev, dly, N) != 0) return puts("FAIL: render adapter"), 1;
        for (i = 0; i < N; ++i) {
            if (!isfinite(l[i]) || !isfinite(r[i]) || !isfinite(rev[i]) || !isfinite(dly[i]))
                return puts("FAIL: non-finite bus sample"), 1;
            if (l[i] != 0.0f) nonzero_l = 1;
            if (r[i] != 0.0f) nonzero_r = 1;
        }
    }
    if (!nonzero_l || !nonzero_r) return puts("FAIL: stereo dry output silent"), 1;
    if (fm1_808_track_render(&track, l, r, rev, dly, 0) == 0 ||
        fm1_808_track_render(&track, l, r, rev, dly, N + 1) == 0 ||
        fm1_808_track_render(0, l, r, rev, dly, N) == 0) return puts("FAIL: invalid render accepted"), 1;
    puts("FM-1 808 adapter: parameter, trigger, stereo render and bounds passed");
    return 0;
}
