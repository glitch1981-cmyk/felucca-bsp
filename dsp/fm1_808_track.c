/* SPDX-License-Identifier: GPL-3.0-only */
#include "fm1_808_track.h"
void fm1_808_track_init(fm1_808_track_t *track)
{
    if (track) drum808_init(&track->dsp);
}
int fm1_808_track_trigger(fm1_808_track_t *track, int track_id, float velocity)
{
    if (!track || track_id < 0 || track_id >= D8_NUM) return -1;
    if (velocity < 0.0f) velocity = 0.0f;
    if (velocity > 1.0f) velocity = 1.0f;
    drum808_trigger(&track->dsp, track_id, velocity);
    return 0;
}
int fm1_808_track_set(fm1_808_track_t *track, int track_id, int parameter, int value)
{
    if (!track || track_id < 0 || track_id > D8_KIT ||
        parameter < 0 || parameter >= drum808_nparams(track_id)) return -1;
    drum808_set(&track->dsp, track_id, parameter, value);
    return 0;
}
int fm1_808_track_get(const fm1_808_track_t *track, int track_id, int parameter)
{
    if (!track || track_id < 0 || track_id > D8_KIT ||
        parameter < 0 || parameter >= drum808_nparams(track_id)) return -1;
    return drum808_get(&track->dsp, track_id, parameter);
}
int fm1_808_track_render(fm1_808_track_t *track, float *dry_l, float *dry_r,
                         float *reverb_send, float *delay_send, int n)
{
    int i;
    if (!track || !dry_l || !dry_r || !reverb_send || !delay_send ||
        n < 1 || n > D8_MAX_BLOCK) return -1;
    for (i = 0; i < n; ++i)
        dry_l[i] = dry_r[i] = reverb_send[i] = delay_send[i] = 0.0f;
    drum808_render_st(&track->dsp, dry_l, dry_r, reverb_send, delay_send, n);
    return 0;
}
