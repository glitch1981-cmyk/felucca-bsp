# TR-808 hook into Felucca fx.c mix_block()

This is the exact source-level insertion point for the FM-1 application port. The upstream Felucca source is not copied into this BSP repository; this note is the integration patch specification to apply when assembling the Felucca application layer.

## Existing Felucca order

In `firmware/src/fx.c`, `mix_block(int32_t *out, uint32_t n)`:

1. Clears `send_c`, `send_d`, `send_r`, `mix_l`, `mix_r`.
2. Calls `events_block(n)`.
3. Renders Felucca parts using `mix_part()` (or the CPU2 split path).
4. Calls `perf_pre()` when active.
5. Calls `fx_buses(send_c, send_d, send_r, wet, n)`.
6. Applies stereo reverb side, master processing and writes interleaved stereo Q15 output.

The 808 must be mixed after the normal part-rendering block and before `perf_pre()` / `fx_buses()`. At that point the dry stereo sums and delay/reverb sends are ready, and the existing Felucca effects and master remain downstream.

## Hook shape

Include `fm1_808_audio.h` in the Felucca application unity build. Keep the 808 state and four scratch arrays in static application memory (not on the audio ISR stack):

```c
static fm1_808_track_t fm1_808;
static float fm1_808_l[CTL], fm1_808_r[CTL];
static float fm1_808_rev[CTL], fm1_808_dly[CTL];
static uint16_t fm1_808_level_q12 = 4096;
static uint16_t fm1_808_reverb_q12 = 4096;
static uint16_t fm1_808_delay_q12 = 4096;
```

Initialise `fm1_808` once during application audio startup, before enabling ALNK0 interrupts:

```c
fm1_808_track_init(&fm1_808);
```

Insert after the existing `#endif` that closes the one-core / CPU2 part-render path and before `if (perf) perf_pre(...)`:

```c
if (fm1_808_audio_mix_q15(&fm1_808,
                          mix_l, mix_r, send_r, send_d,
                          fm1_808_l, fm1_808_r,
                          fm1_808_rev, fm1_808_dly,
                          (int)n,
                          fm1_808_level_q12,
                          fm1_808_reverb_q12,
                          fm1_808_delay_q12) != 0) {
    /* Increment a lock-free diagnostic counter; do not print from the ISR. */
}
```

The argument order intentionally maps the 808 reverb and delay sends to Felucca's `send_r` and `send_d`. There is no 808 chorus send in this first hook. The existing `fx_buses()` still owns chorus/delay/reverb processing and wet summing. Do not call master processing in the hook; Felucca applies it later.

## Trigger and parameter control

- GRIDS / MIDI / UI must enqueue or stage trigger and parameter changes outside the middle of a render call.
- Apply staged changes at a defined audio-block boundary. Do not call `drum808_trigger()` or `drum808_set()` concurrently with `drum808_render_st()`.
- For GRIDS accents, convert the accent state into the original 8W8 velocity convention; an unaccented trigger uses `D8_VEL_NORMAL`, and an accented trigger uses the full accent velocity. Do not replace the original 808 accent law with a new gain curve.
- Parameter writes should be range-checked against the per-lane parameter count before becoming visible to the audio block.

## Constraints and checks before applying

- The current hook is a Q15 bridge, matching Felucca's internal `mix_l/mix_r/send_*` domain. Felucca's `audio_block()` subsequently performs the existing Q15-to-24-bit conversion; do not add a second DAC conversion here.
- `CTL` must be no greater than `D8_MAX_BLOCK`; validate this at compile time in the application integration.
- The scratch arrays must be static or otherwise guaranteed to fit the CPU1 stack budget.
- Confirm that the actual upstream TR-808 output peak is within the expected float range; the bridge saturates 32-bit accumulator addition but does not act as a master limiter.
- Run host tests, then target compile/map/stack checks and measure worst-case ALNK0 ISR time with all 808 voices active. Only after these pass can the hook be considered integrated.
- This note is not evidence that the Felucca application has been compiled or that the device produces sound.
