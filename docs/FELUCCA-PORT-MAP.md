# Felucca application-layer port map for the FM-1 live drum instrument

This document records the next implementation boundary after the initial integration audit. It is a source-level dependency map, not a claim that the application has already been ported or built.

## Important build architecture finding

Felucca's application is assembled as a unity translation unit by `firmware/src/felucca.c`. It includes implementation files in a deliberate order. The dependency order is significant: the file includes the hardware/BSP headers and generated tables, then LCD/GFX, `core.h`, engine/parameter/modulation/voice code, FX, USB/MIDI, sequencer/song code, audio, panel/UI, storage/preset/project, OTA/editor/console, master and finally main.

This means the safest route is not to copy arbitrary `.c` files into the BSP and compile them separately. We should create a controlled application unity build (or an equivalent explicit build manifest) with the same proven dependency ordering, then remove excluded modules and satisfy the remaining interfaces with the new live-instrument state.

## Source disposition

| Felucca source | Decision | Reason / adaptation |
|---|---|---|
| `lcd.c`, `gfx.c`, `icons.c` | Keep | Display and drawing infrastructure; verify BSP LCD API compatibility. |
| `panel.c` | Keep | Physical controls and panel scanning; retain original mapping. |
| `ui.c`, `ui_draw.c`, `ui_menu.c`, `ui_input.c`, `ui_layer.c`, `ui_graph.c`, `ui_help.c`, `ui_name.c`, `menu_items.c` | Keep, adapt state bindings | Preserve Felucca's visual organization and navigation. Remove only screens/actions whose sole purpose is excluded sequencer/song/pattern or stock-engine editing. |
| `core.h` | Adapt | It currently defines Felucca's track/voice/engine and sequence-facing state. Split reusable instrument/mixer/FX state from excluded pattern/song state; do not keep stock engine dependencies. |
| `fx.c`, `master.c`, `perform.c`, `click.c` | Keep, adapt | Preserve mixer, sends, buses, master processing and click only if useful. Replace assumptions about sequencer events and stock voices with 808 voice buses. Audit RAM and ISR budget first. |
| `audio.c` | Keep, adapt minimally | Retain original ALNK0/DMA, block scheduling, diagnostics, Q15-to-24-bit output and USB tap behavior. Replace only the source of audio blocks and remove sequencer timing dependencies. |
| `midi_uart.c`, `midi_clock.c`, `midi_control.c`, `midi_learn.c` | Keep, adapt | Retain MIDI I/O, clock and control mapping; remove pattern/song transport semantics not needed by the live instrument. |
| `settings_persist.c`, `storage.c`, `storage_hw.c`, `upreset.c` | Keep, adapt | Retain settings and preset persistence; define a new versioned instrument state payload, without importing pattern/song project data. |
| `main.c`, `timer5.c`, `felucca.c` | Keep as integration reference | Preserve boot, timer, fault and startup sequence, adapting module initialization and removing excluded modules. |
| `seq.c`, `song_chain.c` | Exclude | Explicitly outside the agreed product scope. |
| `project.c`, `editor.c`, `editor_*.c`, `ui_events.c`, `motion.c`, `mod.c`, `slicer.c`, `slice_store.c`, `slicer.c` | Audit individually | These include pattern/event automation, stock voice modulation, sample slicing and project editing. Keep only independent reusable functionality after dependencies are proven; do not carry the old sequencer/project model by default. |
| `engines.c`, `eng_*.c`, `voice.c`, Felucca-Engines submodule | Exclude | These are Felucca stock sound engines/voice system, not the target TR-808 sound source. |
| `ota_hw.c`, BSP `ota.c`, `console.c`, USB support | Keep where compatible | System/update/diagnostic functionality is part of the desired platform, subject to BSP API and memory checks. |

## New application state boundary

The new state model should be deliberately smaller than Felucca's current `core.h` track/song model:

- One 808 instrument instance with persistent DSP state and the complete original voice parameter set.
- One GRIDS instance with its original internal state/maps and clock/trigger/accent outputs.
- A mixer channel for the instrument, plus per-voice level/pan/send controls if the source architecture supports them without changing the original 808 synthesis.
- Felucca's reusable global FX/master state.
- Felucca's settings, MIDI and UI state required to operate those modules.
- No song, pattern bank, step-event list, stock synth voice pool or stock engine registry.

The adapter between GRIDS and 808 must translate GRIDS trigger/accent outputs into voice triggers; it must not introduce a second pattern sequencer. Clock source and reset behavior should be explicit and independently testable.

## Next implementation sequence

1. Inspect the exact Felucca `core.h` state definitions and the FX function contract; write down the smallest state subset needed by the retained modules.
2. Establish the FM-1 application unity build and dependency order using the existing BSP build/test conventions.
3. Add a no-engine audio integration harness that calls the existing 808 DSP from the actual audio block path and outputs safe Q23 stereo samples.
4. Verify the 808 block adapter, mixer path and overload/deadline instrumentation before adding GRIDS.
5. Port GRIDS and verify clock, trigger and accent behavior.
6. Reconnect the original UI and controls to the new live state, then migrate persistence/MIDI and effects incrementally.

## Guardrails

- Preserve the Felucca/X0X nominal DSP constant `FS = 44100.0f` and the FM-1 stock ALNK0 clocking (24 MHz / 544); do not retune the PLL.
- Do not import Felucca's stock engines, sequencer, song chain or pattern-bank behavior.
- Do not replace the Felucca interface with a new UI.
- Keep the implementation on `feature/custom-808-drum-prototype`; never modify `main`.
- A host smoke test is not an audio integration test. A successful compile is not a hardware playback test.
