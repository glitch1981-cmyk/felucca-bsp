/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdint.h>
#include <stdio.h>
#include "fm1_808_audio.h"
#define N 256
int main(void)
{
    fm1_808_track_t track;
    int32_t l[N] = {0}, r[N] = {0}, rev[N] = {0}, dly[N] = {0};
    float sl[N], sr[N], sv[N], sd[N];
    int i, nonzero = 0;
    fm1_808_track_init(&track);
    if (fm1_808_track_trigger(&track, D8_BD, 1.0f)) return puts("FAIL: trigger"), 1;
    if (fm1_808_audio_mix_q15(&track,l,r,rev,dly,sl,sr,sv,sd,N,4096,2048,1024))
        return puts("FAIL: q15 mix"), 1;
    for (i=0;i<N;i++) {
        if (l[i] || r[i]) nonzero=1;
        if (l[i] > INT32_MAX || l[i] < INT32_MIN ||
            r[i] > INT32_MAX || r[i] < INT32_MIN) return puts("FAIL: range"), 1;
    }
    if (!nonzero) return puts("FAIL: silent q15 bus"), 1;
    if (fm1_808_audio_mix_q15(&track,l,r,rev,dly,sl,sr,sv,sd,N,16385,0,0)==0)
        return puts("FAIL: gain limit"), 1;
    if (fm1_808_audio_mix_q15(&track,l,r,rev,dly,sl,sr,sv,sd,N+1,4096,0,0)==0)
        return puts("FAIL: block limit"), 1;
    l[0]=INT32_MAX; r[0]=INT32_MIN;
    if (fm1_808_audio_mix_q15(&track,l,r,rev,dly,sl,sr,sv,sd,N,4096,0,0))
        return puts("FAIL: saturating add"), 1;
    if (l[0]!=INT32_MAX || r[0]!=INT32_MIN)
        return puts("FAIL: saturating add result"), 1;
    puts("FM-1 808 Q15 bridge: render, gain, sends, bounds and saturation passed");
    return 0;
}
