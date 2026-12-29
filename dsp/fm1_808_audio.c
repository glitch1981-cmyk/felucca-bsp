/* SPDX-License-Identifier: GPL-3.0-only */
#include "fm1_808_audio.h"
#include "fm1_808_track.h"

static int32_t add_sat_i32(int32_t a, int32_t b)
{
    if (b > 0 && a > INT32_MAX - b) return INT32_MAX;
    if (b < 0 && a < INT32_MIN - b) return INT32_MIN;
    return a + b;
}
static int32_t float_to_q15(float x, uint16_t gain)
{
    float y = x * (float)gain * 8.0f; /* Q12 gain * Q15 scale / 4096 */
    if (y >= 2147483520.0f) return INT32_MAX;
    if (y <= -2147483648.0f) return INT32_MIN;
    /* NaN must never reach a float-to-integer conversion in the audio ISR. */
    if (!(y >= -2147483648.0f && y <= 2147483520.0f)) return 0;
    return (int32_t)y;
}
int fm1_808_audio_mix_q15(fm1_808_track_t *track, int32_t *mix_l, int32_t *mix_r,
                          int32_t *send_rev, int32_t *send_dly,
                          float *scratch_l, float *scratch_r,
                          float *scratch_rev, float *scratch_dly,
                          int n, uint16_t level_q12,
                          uint16_t reverb_q12, uint16_t delay_q12)
{
    int i;
    if (!track || !mix_l || !mix_r || !send_rev || !send_dly ||
        !scratch_l || !scratch_r || !scratch_rev || !scratch_dly ||
        n < 1 || n > D8_MAX_BLOCK || level_q12 > 16384u ||
        reverb_q12 > 16384u || delay_q12 > 16384u)
        return -1;
    if (fm1_808_track_render(track, scratch_l, scratch_r, scratch_rev, scratch_dly, n))
        return -1;
    for (i = 0; i < n; ++i) {
        mix_l[i] = add_sat_i32(mix_l[i], float_to_q15(scratch_l[i], level_q12));
        mix_r[i] = add_sat_i32(mix_r[i], float_to_q15(scratch_r[i], level_q12));
        send_rev[i] = add_sat_i32(send_rev[i], float_to_q15(scratch_rev[i], reverb_q12));
        send_dly[i] = add_sat_i32(send_dly[i], float_to_q15(scratch_dly[i], delay_q12));
    }
    return 0;
}
