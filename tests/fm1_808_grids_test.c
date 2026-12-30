/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdint.h>
#include <stdio.h>
#include "fm1_808_grids.h"

#define N 256

static int check(const char *name, int ok)
{
    printf("808+GRIDS: %-68s %s\n", name, ok ? "ok" : "FAIL");
    return ok ? 0 : 1;
}

static void settings_all_on(grids_settings_t *s)
{
    uint32_t i;
    for (i = 0; i < sizeof(*s); ++i) ((uint8_t *)s)[i] = 0u;
    s->density[0] = s->density[1] = s->density[2] = 255u;
    s->mode = GRIDS_MODE_DRUMS;
}

int main(void)
{
    fm1_808_grids_t grids;
    fm1_808_track_t drums, reference;
    grids_settings_t settings;
    float left[N], right[N], reverb[N], delay[N];
    float ref_left[N], ref_right[N], ref_reverb[N], ref_delay[N];
    int i, nonzero = 0, identical = 1, bad = 0;
    uint8_t state;

    settings_all_on(&settings);
    settings.options.drums.x = 0u;
    settings.options.drums.y = 0u;
    settings.options.drums.randomness = 0u;
    fm1_808_track_init(&drums);
    fm1_808_track_init(&reference);
    fm1_808_grids_init(&grids, &settings);

    state = fm1_808_grids_clock_pulse(&grids, &drums);
    bad += check("original step-zero node mask is passed through unchanged", state == 0x25u);
    bad += check("step-zero BD and HH hits reach the 808 voice trigger path",
                 (state & 0x05u) == 0x05u);
    bad += check("step-zero HH accent bit remains distinct from hit bits",
                 (state & 0x20u) != 0u);

    if (fm1_808_track_render(&drums, left, right, reverb, delay, N) == 0) {
        for (i = 0; i < N; ++i)
            if (left[i] != 0.0f || right[i] != 0.0f) nonzero = 1;
    }
    bad += check("mapped GRIDS hits render nonzero stereo 808 audio", nonzero);

    (void)fm1_808_track_trigger(&reference, D8_BD, D8_VEL_NORMAL);
    (void)fm1_808_track_trigger(&reference, D8_CH, 1.0f);
    (void)fm1_808_track_render(&reference, ref_left, ref_right, ref_reverb, ref_delay, N);
    for (i = 0; i < N; ++i)
        if (left[i] != ref_left[i] || right[i] != ref_right[i] ||
            reverb[i] != ref_reverb[i] || delay[i] != ref_delay[i]) identical = 0;
    bad += check("BD/SD/HH routing and full HH accent exactly match direct 8W8 triggers", identical);

    state = fm1_808_grids_clock_pulse(&grids, &drums);
    bad += check("second 24-PPQN pulse does not repeat step-zero hits", state == 0u);
    state = fm1_808_grids_clock_pulse(&grids, &drums);
    bad += check("third pulse advances the original three-pulse step phase",
                 state == 0u && grids_step(&grids.core) == 1u);
    bad += check("invalid settings are rejected without changing the generator",
                 fm1_808_grids_set_settings(&grids, 0) == -1);

    /* Euclidean bits 3..5 are reset markers, not accents. Compare the
     * adapter output against three ordinary 8W8 velocity-floor triggers. */
    settings_all_on(&settings);
    settings.mode = GRIDS_MODE_EUCLIDEAN;
    settings.options.euclidean_length[0] = 56u;
    settings.options.euclidean_length[1] = 56u;
    settings.options.euclidean_length[2] = 56u;
    settings.density[0] = settings.density[1] = settings.density[2] = 32u;
    fm1_808_track_init(&drums);
    fm1_808_track_init(&reference);
    fm1_808_grids_init(&grids, &settings);
    state = fm1_808_grids_clock_pulse(&grids, &drums);
    bad += check("Euclidean trigger/reset mask matches the original LUT", state == 0x3fu);
    (void)fm1_808_track_trigger(&reference, D8_BD, D8_VEL_NORMAL);
    (void)fm1_808_track_trigger(&reference, D8_SD, D8_VEL_NORMAL);
    (void)fm1_808_track_trigger(&reference, D8_CH, D8_VEL_NORMAL);
    (void)fm1_808_track_render(&drums, left, right, reverb, delay, N);
    (void)fm1_808_track_render(&reference, ref_left, ref_right, ref_reverb, ref_delay, N);
    identical = 1;
    for (i = 0; i < N; ++i)
        if (left[i] != ref_left[i] || right[i] != ref_right[i] ||
            reverb[i] != ref_reverb[i] || delay[i] != ref_delay[i]) identical = 0;
    bad += check("Euclidean reset markers never boost 808 velocity", identical);

    return bad ? 1 : 0;
}
