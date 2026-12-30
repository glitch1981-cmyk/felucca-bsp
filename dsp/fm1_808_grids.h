/* SPDX-License-Identifier: GPL-3.0-only
 * Mutable Instruments GRIDS event adapter for the 8W8 TR-808 DSP.
 * The Grids core remains independently usable and keeps its GPL-3.0-or-later
 * upstream license; see dsp/GRIDS-NOTICE.md.
 */
#pragma once
#include <stdint.h>
#include "drum808.h"
#include "fm1_808_track.h"
#include "grids/grids.h"

typedef struct {
    grids_state_t core;
} fm1_808_grids_t;

void fm1_808_grids_init(fm1_808_grids_t *generator,
                        const grids_settings_t *settings);
void fm1_808_grids_reset(fm1_808_grids_t *generator);
int fm1_808_grids_set_settings(fm1_808_grids_t *generator,
                               const grids_settings_t *settings);
/* Call once for each incoming 24-PPQN clock pulse, between 808 render blocks.
 * Grids' three lanes map to 8W8 BD, SD and closed HH. Returns the original
 * Grids state byte (hit bits 0..2, accent/reset bits 3..5).
 */
uint8_t fm1_808_grids_clock_pulse(fm1_808_grids_t *generator,
                                  fm1_808_track_t *drums);
