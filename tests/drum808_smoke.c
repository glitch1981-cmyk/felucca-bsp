/* SPDX-License-Identifier: GPL-3.0-only */
/* Standalone smoke test for the imported FM-1 TR-808 DSP. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include "drum808.h"

#define BLOCK 256
#define SAMPLE_RATE 44100
#define RENDER_SAMPLES SAMPLE_RATE

static int test_parameters(void)
{
    drum808_t d;
    int track, i;
    drum808_init(&d);
    for (track = 0; track <= D8_KIT; ++track) {
        int count = drum808_nparams(track);
        if (count <= 0) {
            printf("FAIL: track %d has no parameter descriptors\\n", track);
            return 1;
        }
        for (i = 0; i < count; ++i) {
            const x0x_param_t *p = drum808_param(track, i);
            int value;
            if (!p) {
                printf("FAIL: track %d parameter %d missing\\n", track, i);
                return 1;
            }
            value = p->def;
            drum808_set(&d, track, i, value);
            if (drum808_get(&d, track, i) != value) {
                printf("FAIL: track %d parameter %d does not round-trip\\n", track, i);
                return 1;
            }
        }
    }
    puts("PASS: every drum and kit parameter descriptor/set/get");
    return 0;
}

static int test_voice(int track)
{
    drum808_t d;
    float dry[BLOCK], rev[BLOCK], dly[BLOCK];
    uint64_t energy = 0;
    float peak = 0.0f;
    int rendered = 0;
    int block, i;

    drum808_init(&d);
    drum808_trigger(&d, track, 1.0f);

    for (block = 0; rendered < RENDER_SAMPLES; ++block) {
        int n = RENDER_SAMPLES - rendered;
        if (n > BLOCK) n = BLOCK;
        for (i = 0; i < n; ++i) dry[i] = rev[i] = dly[i] = 0.0f;
        drum808_render(&d, dry, rev, dly, n);
        for (i = 0; i < n; ++i) {
            float a = dry[i] < 0.0f ? -dry[i] : dry[i];
            if (!isfinite(dry[i]) || !isfinite(rev[i]) || !isfinite(dly[i])) {
                printf("FAIL: track %d produced non-finite audio\\n", track);
                return 1;
            }
            if (a > peak) peak = a;
            energy += (uint64_t)(a * 1000000.0f);
        }
        rendered += n;
    }
    if (peak < 1.0e-7f || energy == 0) {
        printf("FAIL: track %d produced silence (peak %.9g)\\n", track, (double)peak);
        return 1;
    }
    printf("PASS: track %d renders finite audio (peak %.6f)\\n", track, (double)peak);
    return 0;
}

int main(void)
{
    int track;
    int failures = test_parameters();
    for (track = 0; track < D8_NUM; ++track)
        failures += test_voice(track);
    printf("TR-808 DSP smoke: %s\\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
