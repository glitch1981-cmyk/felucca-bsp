# FM-1 TR-808 + GRIDS integration audit

Status: source/dependency audit, not an implementation-complete firmware.

Target branch: `feature/custom-808-drum-prototype`
Base audited: `d0a5fc0df767fee7e0d3deb82b51eb0b3a2b5d45`

## Product boundary

Use Felucca as the application reference and preserve its FM-1 interaction model and general-purpose infrastructure: display and drawing, navigation, buttons/encoders/LEDs, settings and persistence, MIDI/USB, audio output, mixer, master controls and effects.

Do not carry over Felucca's stock sound engines, sequencer, song/song-chain behavior or pattern-bank system. The first instrument stage is one TR-808 track driven by one original Mutable Instruments GRIDS. Do not add MARBLES in this stage. Add tracks 2 and 3 only after the first track is integrated and verified.

## Confirmed source layout

### Current BSP branch

- `boards/fm1/fm1_audio.h`: FM-1 stereo audio DMA contract; signed Q23 samples.
- `boards/fm1/fm1_input.h`, `fm1_lcd.h`, `fm1_led_anim.h`: hardware input, panel and LED drivers.
- `chip/`: chip, interrupt, USB, flash, timer and boot support.
- `examples/hwtest/`: the only complete example application/build recipe currently in this BSP.
- `dsp/drum808.c/.h`: imported TR-808 DSP prototype.
- `tests/drum808_smoke.c`: host-side smoke test only; it does not exercise FM-1 audio output.

### Felucca application reference

- `firmware/src/main.c`: boot sequence, fault handling, timer and application startup.
- `firmware/src/audio.c`: ALNK0 ISR and audio block conversion.
- `firmware/src/fx.c`: track processing, sends, shared chorus/delay/reverb buses and master mix.
- `firmware/src/ui.c` plus `ui_*.c`, `gfx.c`, `icons.c`, `panel.c`: UI and navigation.
- `firmware/src/settings_persist.c`, `storage.c`, `project.c`, `upreset.c`: persistence and storage.
- `firmware/src/seq.c`, `song_chain.c`, `project.c` pattern/song sections: excluded behavior to remove or replace, not to expose in the product.
- `firmware/src/eng_*.c`, `engines.c`, `voice.c`: stock sound-engine implementation and engine registry; do not bring the stock engines into the instrument.

Felucca is not a drop-in UI library: `core.h` defines a four-part track model and imports the separate Felucca-Engines interface. The UI and FX sources refer to Felucca's track, song, sequencer and engine state. Preserving the UI therefore requires an application-layer adaptation, not copying selected files into the BSP unchanged.

## Audio facts and constraints

- The BSP FM-1 output is stereo Q23 over ALNK0 DMA.
- The board's nominal 44.1 kHz setting is physically clocked at 24 MHz / 544, approximately 44,117.647 Hz. It is not an exact 44,100 Hz stream. DSP timing must use the measured/declared hardware rate consistently; do not silently assume exact 44,100 Hz in the output path.
- TR-808 currently renders floating-point dry/reverb/delay buffers; the application adapter must explicitly mix/scale/limit and convert them to the BSP's Q23 output without clipping or ISR deadline overruns.
- TR-808 control calls are documented to occur between render blocks. UI/MIDI parameter writes must be synchronized to that boundary.
- Felucca FX uses shared delay/reverb memory and a dedicated pool. Porting it requires a memory-map and RAM-budget audit against this BSP; copying `fx.c` alone is unsafe.
- The existing TR-808 smoke test is not evidence of successful audio integration or device playback.

## Implementation order

1. Establish a minimal application target on the BSP that builds and starts safely on FM-1, retaining the existing boot, fault and update paths.
2. Build a dependency map for Felucca's UI, panel, input, MIDI, settings, storage, mixer and FX modules. Replace references to excluded sequencer/song/pattern/stock-engine state with a small live-instrument state model.
3. Add a block-safe TR-808 audio adapter: persistent DSP state, all voices, per-voice parameters, stereo pan, mixer levels and sends, float-to-Q23 conversion, clipping protection and overload diagnostics.
4. Port the original Mutable Instruments GRIDS algorithm and maps with attribution and licence review. Connect its clock/trigger/accent outputs to the TR-808 voices; verify timing and accent behavior independently before full UI wiring.
5. Reintroduce Felucca UI surfaces and controls against the new live state while retaining the original layout and interaction behavior.
6. Port mixer and effects in stages, validating RAM, CPU budget and audible output after each stage.
7. Build and inspect a real `.fwsc`; only then proceed to on-device testing. Do not treat host smoke tests as a firmware milestone.

## Required verification gates

- BSP host tests and TR-808 DSP tests pass.
- Target application compiles and links for FM-1 with RAM/stack/map reports.
- Audio render has deterministic nonzero output for each TR-808 voice and no NaN/Inf, overflow or buffer overrun.
- Trigger, accent, choke, parameter changes and simultaneous voice cases are covered.
- UI controls reach the DSP state only at safe block boundaries.
- Mixer levels, pan, sends, each enabled FX path and master output are tested.
- Real package identity, size and checksum are recorded.
- Physical-device sound, controls, display and install are marked unverified until actually tested.

## Provenance

The TR-808 prototype imports GPL-3.0-only code and contains third-party attribution in `dsp/drum808.h` and `dsp/DRUM808-NOTICE.md`. Preserve upstream notices and review redistribution obligations before producing a distributable firmware package. GRIDS source provenance and licence must be checked before import.


## Current implementation status — 2026-12-30

The target branch now contains the following additional DSP work:

- `dsp/grids/`: original Mutable Instruments Grids C core and resource tables, including the 5×5 drum-map data and full 1024-entry Euclidean LUT. Source attribution and the separate GPL-3.0-or-later notice are retained in `dsp/GRIDS-NOTICE.md`.
- `dsp/fm1_808_grids.c/.h`: a block-safe trigger adapter. Its caller supplies one 24-PPQN clock pulse at a time, outside the 808 render call. The three Grids lanes map to 8W8 BD, SD and closed HH. DRUMS accent bits map to the 8W8 full-accent velocity; ordinary and Euclidean hits use `D8_VEL_NORMAL`. Euclidean reset markers are not interpreted as accents.
- `tests/grids_core_test.c`: deterministic checks of the original drum-map/LFSR and Euclidean core behavior.
- `tests/fm1_808_grids_test.c`: verifies the step-zero trigger mask, pulse phase and nonzero audio through the 808 render path.
- `tests/run_fm1_808_grids_test.sh` is now included in the TR-808 DSP smoke workflow.

Verification boundary:
- The standalone GRIDS core CI run on commit `d6f6f55` completed successfully.
- The existing TR-808 DSP smoke workflow on that commit completed successfully.
- The new combined 808+GRIDS adapter test and its updated workflow have been committed after that run, but a CI execution for the latest adapter commit has not yet been observed. Do not treat the adapter test as passed until that run is available.
- The application-level Felucca integration, independent internal/MIDI clock scheduler, live UI, persistent settings, target audio timing and flashable `.fwsc` are still outstanding. The existing Felucca application is a separate source tree whose BSP submodule is pinned to an older BSP commit; this BSP branch alone is not yet a complete application build.


## Felucca application overlay

A reproducible application-layer overlay now lives in `integration/felucca/apply_808_grids.py`. It applies the BSP-owned implementation to a pinned Felucca application source revision without writing to the Felucca repository:

- Adds the 8W8 DSP, track wrapper and Q15 mixer bridge to the Felucca unity build.
- Replaces the application copy of the Grids core/resources with the BSP-owned, regression-tested copy.
- Routes enabled Grids pulses through `fm1_808_grids_clock_pulse()`. While GRIDS is OFF, the original Grids core still advances on every clock pulse but no 808 trigger is emitted; global BPM/MIDI Clock phase and swing scheduling remain unchanged.
- Mixes the 8W8 stereo output and its reverb/delay sends into Felucca's existing buses before shared FX and master processing.
- Initializes the 808 state before ALNK0 audio starts.

The build workflow `.github/workflows/felucca-808-grids-build.yml` checks out pinned application and engine revisions, substitutes this working BSP branch for the app's older BSP submodule pin, applies the overlay, runs host tests, and attempts a complete FM-1 build with a `.fwsc` artifact.

This is an integration path, not a verified build result. The overlay has been committed but has not yet been executed by a full Felucca target build. The 808 parameter editor/UI, full 11-channel control surface, target ISR/stack/Flash budget, and physical FM-1 validation remain open gates.


The overlay's OFF path was corrected on 2026-12-30 to preserve the original clock phase without sounding the 808 while the generator is disabled. The integrated build workflow now also watches `tests/**` and this integration status document. No workflow execution or `.fwsc` artifact has yet been confirmed for these latest commits.
