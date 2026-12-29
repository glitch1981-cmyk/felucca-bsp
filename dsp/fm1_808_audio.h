/* SPDX-License-Identifier: GPL-3.0-only
 * Q15 bridge for the Felucca-style int32 mixer buses.
 */
#pragma once
#include <stdint.h>
#include "fm1_808_track.h"

/* Caller owns scratch buffers. n is 1..D8_MAX_BLOCK.
 * Mix buses are signed Q15 in int32_t (Felucca's pre-DAC mix domain).
 * level/reverb/delay are Q12 gains: 4096 = unity, 0 = off.
 * Adds this 808 block into existing buses; does not clear or master the mix.
 * No allocation, locks, libm or persistent hidden buffers.
 */
int fm1_808_audio_mix_q15(fm1_808_track_t *track, int32_t *mix_l, int32_t *mix_r,
                          int32_t *send_rev, int32_t *send_dly,
                          float *scratch_l, float *scratch_r,
                          float *scratch_rev, float *scratch_dly,
                          int n, uint16_t level_q12,
                          uint16_t reverb_q12, uint16_t delay_q12);
