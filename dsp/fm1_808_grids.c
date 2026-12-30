/* SPDX-License-Identifier: GPL-3.0-only */
#include "fm1_808_grids.h"

static const int8_t grids_to_808_lane[3] = {D8_BD, D8_SD, D8_CH};

void fm1_808_grids_init(fm1_808_grids_t *generator,
                        const grids_settings_t *settings)
{
    if (!generator) return;
    grids_init(&generator->core);
    if (settings) grids_set_settings(&generator->core, settings);
}

void fm1_808_grids_reset(fm1_808_grids_t *generator)
{
    if (generator) grids_reset(&generator->core);
}

int fm1_808_grids_set_settings(fm1_808_grids_t *generator,
                               const grids_settings_t *settings)
{
    if (!generator || !settings) return -1;
    grids_set_settings(&generator->core, settings);
    return 0;
}

uint8_t fm1_808_grids_clock_pulse(fm1_808_grids_t *generator,
                                  fm1_808_track_t *drums)
{
    uint8_t state, lane;
    if (!generator || !drums) return 0u;

    state = grids_tick(&generator->core, 1u);
    for (lane = 0u; lane < 3u; ++lane) {
        uint8_t hit = (uint8_t)(1u << lane);
        uint8_t accent = (uint8_t)(1u << (lane + 3u));
        float velocity;
        if (!(state & hit)) continue;

        /* In DRUMS mode bits 3..5 are accents. In EUCLIDEAN mode those
         * bits are pattern-reset markers, never velocity accents. */
        velocity = generator->core.settings.mode == GRIDS_MODE_DRUMS &&
                   (state & accent) ? 1.0f : D8_VEL_NORMAL;
        (void)fm1_808_track_trigger(drums, grids_to_808_lane[lane], velocity);
    }
    return state;
}
