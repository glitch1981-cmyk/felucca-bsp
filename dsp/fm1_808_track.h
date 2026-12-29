/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 live-instrument adapter; wraps the imported TR-808 DSP without changing it.
 */
#pragma once
#include "drum808.h"
typedef struct { drum808_t dsp; } fm1_808_track_t;
void fm1_808_track_init(fm1_808_track_t *track);
int fm1_808_track_trigger(fm1_808_track_t *track, int track_id, float velocity);
int fm1_808_track_set(fm1_808_track_t *track, int track_id, int parameter, int value);
int fm1_808_track_get(const fm1_808_track_t *track, int track_id, int parameter);
/* Clears and renders stereo dry plus mono reverb/delay sends. n: 1..D8_MAX_BLOCK. */
int fm1_808_track_render(fm1_808_track_t *track, float *dry_l, float *dry_r,
                         float *reverb_send, float *delay_send, int n);
