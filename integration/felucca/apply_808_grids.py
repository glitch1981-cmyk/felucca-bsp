#!/usr/bin/env python3
"""Apply the BSP-owned 8W8 + GRIDS audio overlay to the pinned Felucca app tree."""
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: apply_808_grids.py FELUCCA_APP_DIR")

root = Path(sys.argv[1]).resolve()

def patch(rel, old, new, label):
    path = root / rel
    text = path.read_text(encoding="utf-8")
    if new in text:
        return
    count = text.count(old)
    if count != 1:
        raise SystemExit(f"{rel}: expected one {label} anchor, found {count}")
    path.write_text(text.replace(old, new, 1), encoding="utf-8")

patch(
    "tools/build.py",
    '    flags = [*CFLAGS, *HAL_INC, "-Ifirmware/src", "-Ibuild/gen"]',
    '    flags = [*CFLAGS, "-mcpu=r3", "-mfprev1", "-ffp-contract=off", *HAL_INC, "-Ifirmware/src", "-Ibuild/gen"]',
    "FM-1 single-precision FPU compiler flags"
)

patch(
    "firmware/src/felucca.c",
    '#include "core.h"\n#include "engines.c"',
    '#include "core.h"\n'
    '#include "../bsp/dsp/fm1_808_audio.h"\n'
    '#include "../bsp/dsp/fm1_808_grids.h"\n'
    '_Static_assert(CTL <= D8_MAX_BLOCK, "FM-1 808 block exceeds DSP limit");\n'
    '#include "engines.c"',
    "DSP headers"
)

patch(
    "firmware/src/felucca.c",
    '#include "voice.c"\n#include "slicer.c"',
    '#include "voice.c"\n'
    '/* Namespace 8W8 private symbols that collide in Felucca\'s unity build. */\n'
    '#define sd_reset d8_sd_reset\n'
    '#define lane_mix d8_lane_mix\n'
    '#include "../bsp/dsp/drum808.c"\n'
    '#undef lane_mix\n'
    '#undef sd_reset\n'
    '/* Keep 8W8 parameter-table macros out of Felucca\'s unity translation unit. */\n'
    '#undef PP\n'
    '#undef P_DRIVE\n'
    '#undef P_DIST\n'
    '#undef P_REV\n'
    '#undef P_DLY\n'
    '#undef TRK\n'
    '#include "../bsp/dsp/fm1_808_track.c"\n'
    '#include "../bsp/dsp/fm1_808_audio.c"\n'
    '#include "slicer.c"',
    "808 DSP implementation"
)

patch(
    "firmware/src/felucca.c",
    '#include "grids_resources.c"    /* original Mutable Instruments Grids lookup tables */\n'
    '#include "grids.c"              /* original Grids pattern generator, C port */\n'
    '#include "seq.c"',
    '#include "../bsp/dsp/grids/grids_resources.c"\n'
    '#include "../bsp/dsp/grids/grids.c"\n'
    '#include "../bsp/dsp/fm1_808_grids.c"\n'
    '#include "seq.c"',
    "BSP-owned GRIDS core and 808 trigger adapter"
)

patch(
    "firmware/src/fx.c",
    "/* SPRING (see the top), added to out */",
    '/* BSP-owned 8W8 instrument state and block scratch. Kept out of the ISR stack. */\n'
    'static fm1_808_track_t fm1_808;\n'
    'static float fm1_808_l[CTL], fm1_808_r[CTL];\n'
    'static float fm1_808_rev[CTL], fm1_808_dly[CTL];\n'
    'static uint16_t fm1_808_level_q12 = 4096u;\n'
    'static uint16_t fm1_808_reverb_q12 = 4096u;\n'
    'static uint16_t fm1_808_delay_q12 = 4096u;\n'
    'static volatile uint32_t fm1_808_mix_errors;\n\n'
    '/* SPRING (see the top), added to out */',
    "persistent 808 state"
)

patch(
    "firmware/src/fx.c",
    '#endif\n    if (perf)\n        perf_pre(mix_l, mix_r, send_d, send_r, n);',
    '#endif\n'
    '    /* Add 8W8 after the ordinary part render and before Felucca sends/FX/master. */\n'
    '    if (fm1_808_audio_mix_q15(&fm1_808, mix_l, mix_r, send_r, send_d,\n'
    '                              fm1_808_l, fm1_808_r, fm1_808_rev, fm1_808_dly,\n'
    '                              (int)n, fm1_808_level_q12,\n'
    '                              fm1_808_reverb_q12, fm1_808_delay_q12) != 0)\n'
    '        fm1_808_mix_errors++;\n'
    '    if (perf)\n'
    '        perf_pre(mix_l, mix_r, send_d, send_r, n);',
    "808 mixer insertion point"
)

patch(
    "firmware/src/seq.c",
    "static grids_state_t grids_state;",
    "static fm1_808_grids_t fm1_808_grids;\n"
    "#define grids_state (fm1_808_grids.core)",
    "shared GRIDS core state"
)

old_pulse = '''static uint32_t grids_hit_velocity(uint8_t state, uint32_t part)
{
    return grids_state.settings.mode == GRIDS_MODE_DRUMS && (state & (1u << (part + 3u))) ? 127u : 96u;
}

static void grids_clock_pulse(void)
{
    uint32_t step = grids_step(&grids_state);
    uint8_t state = grids_tick(&grids_state, 1u);
    static const uint8_t lane[3] = {0u, 1u, 3u};
    uint32_t i;
    {
        track_t *target = &trk[grids_target_index()];
        if (grids_param[7])
            for (i = 0; i < 3u; i++)
                if (state & (1u << i))
                    trk_note_on(target, DRUM_LANE_NOTE[lane[i]], grids_hit_velocity(state, i));
    }
    /* Use the step before TickClock advances it: the interval after the
     * third pulse still completes the current step's swung duration. */
    grids_phase_to_next = grids_pulse_interval(step);
}'''
new_pulse = '''static uint32_t grids_hit_velocity(uint8_t state, uint32_t part)
{
    return grids_state.settings.mode == GRIDS_MODE_DRUMS && (state & (1u << (part + 3u))) ? 127u : 96u;
}

static void grids_clock_pulse(void)
{
    uint32_t step = grids_step(&grids_state);
    uint8_t state = grids_tick(&grids_state, 1u);
    static const uint8_t lane[3] = {0u, 1u, 3u};
    uint32_t i;
    {
        track_t *target = &trk[grids_target_index()];
        if (grids_param[7])
            for (i = 0; i < 3u; i++)
                if (state & (1u << i))
                    trk_note_on(target, DRUM_LANE_NOTE[lane[i]], grids_hit_velocity(state, i));
    }
    /* Use the step before TickClock advances it: the interval after the
     * third pulse still completes the current step's swung duration. */
    grids_phase_to_next = grids_pulse_interval(step);
}'''
patch("firmware/src/seq.c", old_pulse, new_pulse, "GRIDS-to-808 trigger route")

# Expose the production velocity helper to grids_test.c. The test includes
# hostsim.c, but exporting the symbol also keeps this check valid if hostsim
# is later split into separate translation units.
patch(
    "firmware/src/seq.c",
    "static uint32_t grids_hit_velocity(",
    "uint32_t grids_hit_velocity(",
    "GRIDS velocity helper used by host regression"
)

patch(
    "firmware/src/audio.c",
    "    fm1_audio_init(abuf, HALF_WORDS, isr_alnk0, 3);",
    "    fm1_808_track_init(&fm1_808);\n"
    "    fm1_audio_init(abuf, HALF_WORDS, isr_alnk0, 3);",
    "808 startup initialization"
)

patch(
    "tests/hostsim.c",
    'static void host_tracks_init(void)                /* as felucca_init: defaults, empty patterns */\n{\n    uint32_t i, k;',
    'static void host_tracks_init(void)                /* as felucca_init: defaults, empty patterns */\n{\n    uint32_t i, k;\n    fm1_808_track_init(&fm1_808);',
    "hostsim 8W8 state reset"
)

patch(
    "tests/hostsim.c",
    '    FILE *w = fopen(out, "wb");\n    if (getenv("SECS"))',
    '    FILE *w = fopen(out, "wb");\n    fm1_808_track_init(&fm1_808);\n    if (getenv("SECS"))',
    "hostsim 8W8 startup initialization"
)

patch(
    "tests/hostsim.c",
    '#include "../firmware/src/core.h"',
    '#include "../firmware/src/core.h"\n'
    '#include "../firmware/bsp/dsp/fm1_808_audio.h"\n'
    '#include "../firmware/bsp/dsp/fm1_808_grids.h"',
    "host regression DSP headers"
)

patch(
    "tests/hostsim.c",
    '#include "../firmware/src/voice.c"\n#include "../firmware/src/slicer.c"',
    '#include "../firmware/src/voice.c"\n'
    '/* Keep hostsim on the same BSP-owned 8W8 implementation as firmware. */\n'
    '#define sd_reset d8_sd_reset\n'
    '#define voice_run d8_voice_run\n'
    '#define lane_mix d8_lane_mix\n'
    '#include "../firmware/bsp/dsp/drum808.c"\n'
    '#undef lane_mix\n'
    '#undef voice_run\n'
    '#undef sd_reset\n'
    '#undef PP\n'
    '#undef P_DRIVE\n'
    '#undef P_DIST\n'
    '#undef P_REV\n'
    '#undef P_DLY\n'
    '#undef TRK\n'
    '#include "../firmware/bsp/dsp/fm1_808_track.c"\n'
    '#include "../firmware/bsp/dsp/fm1_808_audio.c"\n'
    '#include "../firmware/src/slicer.c"',
    "host regression 8W8 implementation"
)

patch(
    "tests/hostsim.c",
    '#include "../firmware/src/grids_resources.c"\n#include "../firmware/src/grids.c"',
    '#include "../firmware/bsp/dsp/grids/grids_resources.c"\n'
    '#include "../firmware/bsp/dsp/grids/grids.c"',
    "host regression BSP GRIDS core"
)

patch(
    "tests/hostsim.c",
    '#endif\n#include "../firmware/src/seq.c"',
    '#endif\n'
    '#include "../firmware/bsp/dsp/fm1_808_grids.c"\n'
    '#include "../firmware/src/seq.c"',
    "host regression GRIDS-to-808 adapter"
)

print("Applied BSP 8W8 + Mutable Instruments GRIDS overlay to Felucca application.")
