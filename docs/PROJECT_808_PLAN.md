# 808 Project — Master Plan and Work Log

**Working branch:** `808`  
**Repository:** `glitch1981-cmyk/felucca-bsp`  
**Rule:** all project changes, tests, and commits stay on branch `808`. Do not modify `main`, other branches, or create a PR/merge unless explicitly requested.

This document is the single progress index for the project. Update it when a phase changes status or a decision is confirmed. Keep detailed technical findings in focused documents under `docs/`.

## Product definition — agreed

Build a multi-engine generative drum machine / dual acid voice instrument on the FM-1 BSP. Port the selected source implementations faithfully to the target engine and Felucca-derived UI. The selected source projects are the technical references; **analog hardware A/B comparison is not required**.

“Faithful port” means preserve source algorithms, behavior, modes, parameters, defaults, parameter curves and interactions, timing, triggers, gates, resets, retrigger, slide, tie, accent, and DSP signal/state structure. Do not silently omit source features. Where target precision, sample rate, or floating-point behavior forces differences, document and quantify them rather than claiming bit identity.

### Agreed generator topology

- **Grids A:** one software instance, three trigger channels, assigned only to TR-909 voices.
- **Grids B:** a second independent software instance, three trigger channels, assigned only to TR-808 voices.
- Each Grids instance has independent enable/disable and voice assignments. Preserve the source 2-D rhythm maps, X/Y blending/interpolation, density, randomness/Chaos, accents, clock/reset and swing behavior.
- **One shared Marbles engine** serves two independent TB-303 streams: TB-303 A and TB-303 B. Do not instantiate two full Marbles engines. Preserve the original common random-source/algorithmic resources while maintaining independent per-303 sequence state and event output. Determine and document which controls are shared and which are per voice.
- Preserve relevant Marbles T/X/Y streams, quantization/scales, Deja Vu and source modes (including Bernoulli, Clusters, Drums, Divider and Markov) in the dual-303 adaptation.

### Agreed sound engines

- TR-808: selected **8W8** source implementation.
- TR-909: selected **9W9** source implementation (hybrid analog synthesis + samples).
- TB-303 A and B: two independent sound-engine instances based on **Open303**.
- Do not port the Felucca custom drum engine as a substitute for 8W8/9W9.
- Open303 sequencing is not used; Marbles is the agreed generative source. Audit all other Open303 DSP features before deciding how they are exposed.

### Clock, effects, modulation and UI

- One global Master Clock: BPM and Swing are shared. Include Start/Stop/Reset/Tap Tempo. Research and confirm available external MIDI clock paths (USB/TRS) before specifying support.
- Fixed FX scope: **Reverb** (Room and Plate, Decay/Damping/Mix, per-track send); **Delay** (Master Clock sync, Time/Feedback/Mix, Stereo/Ping-Pong); **Overdrive/Saturation** (Drive/Tone/Mix, soft/hard). Do not add other FX families without approval. The TB-303 voice filter is part of its engine, not a global FX.
- No separate LFO subsystem. Motion comes from Grids, Marbles, accents/slides/density/chaos and the Master Clock.
- Use Felucca as a UI/interaction reference, not as a drum-engine or sequencer-workflow source. Preserve access to every retained engine feature in the adapted UI.
- Presets/storage are **not yet approved as a product requirement**; do not treat them as committed scope without confirmation.

## Progress statuses

Use only: **Не начато / В работе / На проверке / Завершено / Заблокировано**.

| # | Phase | Status | Exit deliverable / acceptance criteria |
|---|---|---|---|
| 1 | FM-1 BSP and hardware audit | **В работе** | Verified audio/DMA callback and deadline; sample format/rate; LCD/input/ADC ownership; timer behavior; MIDI and connector paths; memory map, linker, stack/heap, flash/RAM; toolchain/build procedure; known hardware limitations documented. |
| 2 | Source specifications and licensing | **В работе** | Per-file/source-revision inventory for Grids, Marbles, 8W8, 9W9, Open303 and required assets; exact licenses/notices/attribution obligations; complete parameter/mode/state/event/DSP maps; unresolved items explicitly listed. |
| 3 | Firmware architecture and module APIs | Не начато | Written module boundaries, data flow, clock/event model, audio-thread rules, ownership, memory budget, interfaces and failure handling approved before implementation. |
| 4 | Generators: Grids and shared Marbles | Не начато | Two isolated Grids instances mapped to 909/808; one Marbles engine feeding two independent 303 event streams; deterministic host tests cover all source modes and event semantics. |
| 5 | Sound engines: 8W8, 9W9, dual Open303 | Не начато | Faithful source ports; all source functions and controls accounted for; deterministic reference tests; sample assets and their rights resolved; CPU/RAM/flash costs measured. |
| 6 | Mixer, routing and clock integration | Не начато | Stable voice-to-channel routing, shared Master Clock, per-track level/pan/send as specified, event scheduling and no cross-engine state leakage; timing tests pass. |
| 7 | Agreed FX implementation | Не начато | Reverb Room/Plate, clocked Delay with Stereo/Ping-Pong, Overdrive/Saturation; parameter mapping and signal order documented; real-time budget met. |
| 8 | Felucca-derived UI and control mapping | Не начато | Screen/navigation map; every retained source parameter and mode reachable; encoder/button behavior documented; no inaccessible or silently omitted features. |
| 9 | Integration, target performance and reliability | Не начато | Target build verified with the actual toolchain; measured worst-case audio load, memory headroom, DMA underruns, input/MIDI timing; soak and stress tests pass. |
| 10 | Final validation and release readiness | Не начато | Reference-vs-port regression suite passes; documented numeric deviations; license/NOTICE package complete; known limitations and reproducible build/test instructions recorded. |

## Phase gates — do not skip

1. **No implementation before phases 1 and 2 are closed.** Hardware constraints and exact source/licensing requirements must be known first.
2. Phase 3 architecture must be reviewed against the measured target budget before coding the engines.
3. Generator and sound-engine ports must have host-side reference tests wherever source code can be built on host.
4. Do not claim a successful FM-1 build until it has actually been run with the correct JieLi toolchain and AC79 SDK.
5. Do not assume CPU1, accelerators, or a nominal 44.1 kHz rate solve performance constraints; benchmark on the target.
6. All source-derived features must be accounted for in the source-to-port matrix and UI map.

## Validation standard — agreed

No analog-hardware comparison is planned. The selected original source implementations are the reference.

- Build a host reference harness from the pinned source revisions where feasible.
- Use identical parameter streams, clock, triggers, resets and deterministic random seeds.
- Compare generator events and timestamps, velocity/accent/gate/slide/tie behavior, random sequences and state transitions.
- Compare DSP outputs and internal state where observable; use time-domain and spectral metrics with identical sample rate/precision where possible.
- Exercise every mode, parameter boundary, default, parameter curve and cross-parameter interaction.
- Run the same tests on FM-1 and document differences caused by sample rate, precision, floating point, compiler and target constraints. Do not promise bit-for-bit identity unless demonstrated.
- Keep regression fixtures and test instructions with the project.

## Known BSP facts and constraints (audit notes)

- FM-1 audio path: stereo signed Q23 in interleaved int32 L/R, DMA double buffering, ALNK0 I2S to external codec. Nominal 44.1 kHz; documented clock division yields approximately 44,117.647 Hz. Stock audio PLL must not be retuned.
- Audio DMA ownership and half-buffer sizing must be respected; underrun behavior can repeat stale samples, so explicit deadline/underrun instrumentation is required.
- LCD: ST7789, 240×240 RGB565; drawing/transfer is blocking and there is no full-framebuffer driver.
- Input: 11×6 diode matrix via 2×74HC595; buttons/keys/encoders/LEDs; scan is 10 kHz, one column per tick, with debounce. ADC is shared with input scanning; do not concurrently read it from the main loop while scan owns it.
- TIMER4 is a free-running 24 MHz counter; wrap is about 178.9 s. Use unsigned-difference timing.
- COPEX math/FFT/vector resources share registers and allow one task at a time. Do not assume accelerators are faster; benchmark.
- CPU1 is experimental; do not rely on the second core until independently proven stable.
- Full combined load (two Grids, one Marbles, 8W8, 9W9, two Open303 voices and FX) has not yet been benchmarked.
- A target build has not yet been verified for this project.

## Source references currently selected

Pin exact commits and per-file licensing in the phase-2 source inventory before porting.

- Grids / Marbles: https://github.com/pichenettes/eurorack/tree/f4cfa7697095a28d292bff758beb51deb49b5a86
- 8W8: https://github.com/athousanddetails/schwung-8W8
- 9W9: https://github.com/athousanddetails/schwung-9W9
- Open303: https://github.com/RobinSchmidt/Open303
- Felucca UI reference: https://github.com/hugelton/Felucca

**Licensing is a release gate.** In particular, verify the exact Grids/Marbles file-level license split, the 8W8/9W9 additional NOTICE conditions, and the independent rights for 9W9 sample assets. Do not assume a repository-level license automatically covers every asset.

## Immediate next actions

1. Finish the FM-1 audit: inspect `docs/BOARD_IO.md`, linker scripts and memory map, build scripts/toolchain requirements, USB/MIDI and TRS jack routing; record exact findings.
2. Close source licensing: inspect exact Grids/Marbles files at the pinned commit and confirm applicable license; inspect 8W8/9W9 NOTICE and each bundled sample's provenance/license.
3. Complete source-to-port matrices for Open303, 8W8 and 9W9: controls/defaults/ranges/curves, processing order, state, trigger/retrigger/choke behavior, and any source features not yet mapped.
4. Publish the architecture/API proposal and measured resource budget.
5. Only after phase gates 1–3, begin implementation.

## Work log

- Initial project scope and topology recorded from the user's confirmed decisions.
- Existing BSP review indicates substantial hardware documentation and tests already exist; their presence is not proof that this project's firmware builds or meets real-time load.
- Branch `808` confirmed present. At the time this plan was created, its head was `5e54988edf17cb2c189de1c1abbfcbbc92541824`.


## Phase 1 audit progress — 2026-12-30

Status remains **В работе**; this is a source/documentation audit, not a target validation.

### Confirmed from `docs/BOARD_IO.md`, linker example and build scripts- The DMA audio contract is stereo signed Q23 in interleaved int32 L/R. The physical frame period is 544 ticks of the 24 MHz reference (about 44,117.647 Hz). A 256-frame half-buffer is about 5.803 ms; the application must finish each refill inside that deadline, including interrupt latency.
- The checked audio initializer validates SRAM range, alignment, capacity, sample-rate request, IRQ wrapper and stock PLL. Startup clears both halves. The driver itself does not convert float/PCM16, resample or saturate.
- There is no built-in underrun silence/counter. DMA loops continuously; delayed refills can replay stale samples or race the DMA. Application-level timing/late-refill instrumentation is required.
- LCD drawing is blocking and shares SPI1/static staging storage. Serialize panel operations; keep them out of audio ISR and concurrent core activity.
- ADC is shared with input scanning. Do not add an independent polling path that races the scan owner.
- The example linker script places XIP code at `0x02000120`, defines a 24 KiB RAMTEXT window at `0x01C00000`, a 96 KiB RAM region beginning at `0x01C08000`, and a NOINIT region at `0x01C7C000`. It separately fixes guarded user/supervisor stack addresses near the top of SRAM and reserves the boot-info/mailbox/vector area. These are example linker reservations, not yet a complete measured free-memory budget for this instrument; section sizes and actual link map must be measured.
- The example target build requires `JIELI_TOOLCHAIN` with `pi32v2/bin/clang`, `pi32v2/bin/ld`, and `common/bin/objcopy`. `tools/get_sdk.sh` pins AC79 SDK revision `d179b4484759423312073f5fbb232501aa491047` (AC79NN SDK V1.2.1, 2023-12-13) and verifies selected SDK file hashes. This describes the expected toolchain; no project firmware build has been run or verified.
- `fm1_perf.h` exposes CPU cycle and stall counters, but enabling them writes debug control bits whose safety during normal application operation is explicitly unknown. Prefer TIMER4 timing first; use the performance counters only after their target behavior/safety is independently confirmed.
- CPU1 is explicitly not a dependable baseline: the BSP documents shared-RAM misreads on some units and failure/restart behavior. Do not allocate essential audio work to CPU1 in the initial design.

### MIDI / external sync findings

- `chip/usb.c` implements USB-MIDI device mode (FM-1 connected to a computer/controller host). It also has an opt-in USB-MIDI host mode behind `FELUCCA_USB_HOST=1`.
- USB host mode has a main-loop enumeration/task contract and 2 kHz poll ISR ownership. Its documentation says physical input/output, powered-hub, simultaneous duplex, reconnect and return-to-device validation are still pending. Host mode is experimental and cannot yet be promised as a reliable external synth/MIDI-clock interface.
- The BSP does not document a TRS-MIDI jack or DIN-MIDI port on FM-1. `boards/fm1/fm1_jack.h` is only a headphone-detect switch on PB5. Code search did not locate a TRS-MIDI/UART-MIDI implementation. Treat TRS MIDI as **unsupported/unconfirmed on this board** unless a verified hardware pinout or add-on interface is provided.
- MIDI clock and transport support exist in the USB device code, but the final firmware must define ownership, timestamping, clock priority, Start/Continue/Stop/Reset handling and behavior on host disconnect.

### Remaining phase 1 work

1. Establish exact free SRAM/XIP budgets from the actual target link map and stack/heap reservations; confirm whether any memory regions are discontinuous or reserved by ROM/boot.
2. Inspect the full FM-1 connector/pinout evidence and decide whether an external MIDI DIN/TRS interface is physically available; do not infer it from USB support.
3. Verify the build toolchain and SDK availability in the actual build environment, then build the untouched BSP hardware test only when the target toolchain is available. Record the result; do not claim a build based on script inspection.
4. Define a target audio profiling fixture that measures worst-case render time for increasing block sizes and reports late refills/underruns without disturbing DMA.
5. Keep phase 1 open until these items are resolved and the resulting memory/audio budget is written down.


### Phase 1 audit — memory and build details (continued)

- The example linker script declares XIP `0x02000120..0x0208FFDC` (length `0x8DFBC`), RAMTEXT `0x01C00000..0x01C06000` (24 KiB), and a 96 KiB general RAM region beginning at `0x01C08000`. It also declares a NOINIT window `0x01C7C000..0x01C7FD50`.
- The script places guarded user/supervisor stacks at fixed addresses around `0x01C74000..0x01C7C000`; these are explicit symbols, not ordinary linker-allocated .bss. The audio DMA validator permits the broader ordinary SRAM interval `0x01C00000..0x01C7FD50`, but that is only a range check, **not an allocator**. It does not prevent overlap with RAMTEXT, .data/.bss, stacks, NOINIT or other runtime reservations.
- Therefore the instrument must have an explicit SRAM map and allocator plan before choosing a DMA buffer or engine arenas. We must not treat the 96 KiB linker RAM region as the total physical SRAM, nor treat the DMA validator's broad interval as all free memory. Resolve all reserved/usable regions from the boot/runtime memory contract and confirm with a real link map.
- `examples/hwtest/build.sh` is a destructive-to-output-directory script for its own `examples/hwtest/build/` artifacts (it removes that directory); it is not a firmware build for the 808 instrument. It uses the JieLi pi32v2 Clang/ld/objcopy and emits safe/experimental hardware-test binaries. No toolchain invocation or target build has been performed in this audit.
- `tools/get_sdk.sh` fetches the pinned AC79NN SDK V1.2.1 revision `d179b4484759423312073f5fbb232501aa491047` from JieLi's Gitee repository and verifies several SDK blob hashes. This pins a reproducible SDK input; it does not itself install the matching compiler toolchain.
- The current board HAL gives the audio engine no conversion layer: the application must render signed Q23 interleaved stereo, clip before writing, and keep DMA storage in ordinary SRAM. This means source engines should render into an internal float/fixed-point mix bus and use one explicitly tested final conversion/saturation stage; do not scatter format conversion across voices.

### Hardware audit conclusions (provisional)

- **USB MIDI:** BSP has a device mode and opt-in host mode. Device-mode MIDI clock/transport is present in source; host mode is not physically qualified. It can be investigated as a potential external sync/control path, not yet specified as release-ready.
- **TRS/DIN MIDI:** no board-level TRS/DIN MIDI port or UART-MIDI path has been identified in the FM-1 BSP. The documented PB5 jack signal is headphone insertion detect only. A dedicated external interface/add-on and pinout evidence would be required.
- **Audio:** one fixed 44.1-kHz-family hardware path, physically ~44.118 kHz on the documented clock. No exact 44.1/48-kHz contract. The application owns buffering and real-time deadlines.
- **Memory:** exact free SRAM remains unresolved; phase 1 stays open.
- **Build:** expected compiler/SDK versions are pinned/documented, but actual toolchain presence and successful target compilation remain unverified.



## Phase 2 source and licensing audit — first confirmed results (2026-12-30)

### Grids and Marbles: the license split is file-level and materially different

Pinned upstream revision: `pichenettes/eurorack` at `f4cfa7697095a28d292bff758beb51deb49b5a86`.

- The upstream README states AVR projects are GPL-3.0 and STM32F projects are MIT. This is not a blanket MIT grant for every module in the repository.
- The selected Grids implementation is the AVR-oriented source: `grids/clock.cc`, `grids/grids.cc` and `grids/pattern_generator.cc` carry explicit GPL-3.0-or-later headers. The implementation includes AVR-specific EEPROM/PROGMEM and avrlib dependencies. Therefore the Grids code selected for a faithful port is **GPL-3.0-or-later**, not MIT.
- The selected Marbles core is the STM32F implementation: `marbles/marbles.cc`, `marbles/random/t_generator.cc`, `marbles/random/x_y_generator.cc` and `marbles/random/random_sequence.h` carry explicit MIT headers. The source uses STM32F4/stmlib infrastructure. The audited Marbles files are **MIT**, subject to preserving their copyright and license notice.
- Do not copy Grids' AVR hardware/UI/EEPROM shell wholesale. Port the algorithmic core while keeping its GPL obligations and replace platform-specific dependencies with FM-1 adapters. Confirm every additional included Grids resource/header before implementation; this is not yet a complete transitive file inventory.

**Project consequence:** the planned Grids port introduces GPL-3.0-or-later code into the firmware. Before public binary distribution, confirm the product's distribution model and corresponding-source delivery obligations. This is a legal/product release gate, not a reason to mislabel the source as MIT.

### 8W8 and 9W9: GPL-3.0 plus explicit section-7 terms

- Both selected repositories declare GPL-3.0 and provide a separate `NOTICE` with additional GPLv3 section-7 terms.
- Attribution must remain exactly:
  - `8W8 by A Thousand Details - https://github.com/athousanddetails/schwung-8W8`
  - `9W9 by A Thousand Details - https://github.com/athousanddetails/schwung-9W9`
- Their NOTICE requires the attribution in source, documentation and appropriate legal notices/credits, and requires modified versions to be marked as changed and not presented as the original or as endorsed by A Thousand Details. Preserve source copyright notices.
- 8W8 README describes 16 synthesized voices and no sample assets. Its code has explicit GPL-3.0/additional-terms notices.
- 9W9 README describes synthesized kick/snare/toms/rim/clap and bundled sampled hats/ride/crash. The WAV assets are separate binary files; the repository NOTICE/README inspected so far does not establish their independent provenance or license. **Do not ship the 9W9 samples until their rights are verified** or the user explicitly chooses a separately cleared replacement/sample source. This is currently a release blocker for the 9W9 sample voices, not a reason to replace their DSP algorithm.
- Both engines include extensive per-voice and master distortion/drive, send FX and other controls in their current upstream implementations. These are source features and must be included in the source-to-port matrix; they are not automatically the same as the project's separately agreed global FX scope. Any decision to preserve or omit embedded engine FX must be explicitly resolved before porting. Do not silently discard them.

### Current phase 2 open items

1. Complete transitive file-level license inventory for every Grids and Marbles source/header/resource copied or adapted, including stmlib dependencies.
2. Verify 9W9 WAV sample ownership/license/provenance from the author or a license statement; no assumption from the code's GPL license.
3. Inspect 8W8/9W9 exact parameter tables, defaults, ranges, curves, state serialization, per-voice signal order, choke and velocity/accent semantics.
4. Pin exact commits for 8W8, 9W9 and Open303 (do not rely on moving `HEAD`); inspect Open303 file-level notices and feature map.
5. Decide distribution/corresponding-source and legal-notice presentation for GPL-derived Grids, 8W8 and 9W9 code before release packaging.

**Phase 2 status remains В работе.** These are verified source-header/NOTICE findings, not legal advice or a final license opinion.


### Source-engine resource findings — early feasibility warning

- 8W8 defines `W8_DLY_MAX = 88,200` and stores its delay line as `float buf[W8_DLY_MAX]` inside the engine's delay state: **352,800 bytes per 8W8 instance** at 4 bytes/float.
- 9W9 defines the same `W9_DLY_MAX = 88,200` and an equivalent embedded float delay buffer: **352,800 bytes per 9W9 instance**.
- Together those two unmodified engine delay buffers alone require **705,600 bytes**, before reverb buffers, voices, two Open303 instances, sample data, DMA audio, stacks, UI and application state. The FM-1 SRAM address window exposed by the BSP is approximately 512 KiB total. Thus a literal in-memory port with both full-size delay arrays cannot fit in on-chip SRAM.
- This is a real architecture gate, not a reason to silently shorten the delay. Investigate whether the two source delay implementations can be represented by a single shared global delay engine while preserving the audible/parameter behavior expected by the agreed product, whether their buffers can live in verified external memory (if any exists), or whether the product scope must explicitly change. Any shared implementation must preserve independent sends and the source delay state semantics as far as the agreed routing allows. Do not change maximum delay/time divisions without approval.
- Both engines also embed four-comb/two-allpass reverb state. Their send effects and master stages must be budgeted, not treated as negligible.
- 8W8's parameter header defines 110 pots and 20 enums, including per-voice Drive/Distortion, per-voice Rev/Dly sends, hat choke, master distortion/compressor, volume, velocity depth and note-map selection. Pot positions are 0–127; linear/exponential mappings and engineering ranges/defaults are explicitly defined in the source header. Preserve this table and curves rather than inventing simplified controls.
- 9W9 likewise exposes a large per-voice parameter surface, sample playback voices, per-voice sends, master distortion and a `master_comp` control. Its public API expects a module directory for WAV assets; `module_dir == NULL` leaves samplers silent. The sample-loader performs heap allocation and file I/O during initialization, so the embedded port needs an explicit storage/asset loading plan and must keep all file operations/allocation out of the audio callback.
- This confirms a scope tension: the agreed global FX list excludes a separate compressor collection, while 8W8/9W9 source implementations expose engine-native master compression. The user requirement to preserve selected-source functions points toward retaining these source-native controls, but the earlier fixed FX scope points away from adding a compressor. Mark this as an explicit product decision before implementation; do not silently remove the source control or silently add a new global compressor.
- The selected source FX also do not map one-to-one onto the agreed global FX labels: their reverbs are source-specific send algorithms, their delays use host-tempo divisions and a slewed delay line, and their distortion stages are per-voice plus master. The final routing/API spec must state whether these are preserved as engine-native processing or unified into the global buses. This decision affects memory, UI and sound behavior.

**Phase 2 remains В работе.** Exact target feasibility cannot be declared until the source feature map and memory strategy are reconciled and tested.


### Upstream revisions pinned for reproducible audit

The following upstream branch heads were resolved on 2026-12-30. Treat these as the audit baselines; do not build from a moving `main`/HEAD reference.

- 8W8: `athousanddetails/schwung-8W8` — `1dbef27e13a6c63cb1fc078dd9b4d86172237c51`
- 9W9: `athousanddetails/schwung-9W9` — `a9e030d9bad46e3e53aafce92c7104b8e7bba47f`
- Open303: `RobinSchmidt/Open303` — `313bf0d9ade7c1dcb6b3a74f5ea1780a29d70074`

These are the observed branch heads during this audit; if any source is updated or a different revision is selected, update the pin and re-run the source inventory before porting.

### 9W9 bundled sample asset inventory

The 9W9 repository tree contains these separate WAV files:

- `src/samples/hh.wav` — 65,536 bytes
- `src/samples/ride.wav` — 94,042 bytes
- `src/samples/crash.wav` — 86,644 bytes

Total bundled WAV size: 246,222 bytes. These are separate from the engine source license. No independent sample license/provenance statement was identified in the inspected README/NOTICE, so sample rights remain unresolved. Do not package them into the instrument firmware until clarified.

### Open303 source feature map — initial

- Open303's `License.txt` states MIT and requires the copyright/license notice to be included in copies or substantial portions.
- The core `Open303` voice exposes saw↔square waveform blend, tuning, cutoff, resonance, filter-envelope modulation, normal/accent decay and attack behavior, accent, output level, amplitude envelope sustain/decay/release, slide time and pitch bend.- Additional source controls include pre-filter HPF, feedback-loop HPF, post-filter HPF, square phase shift, and square-wave tanh-shaper drive/offset. These are part of the selected source's DSP API and must be accounted for rather than silently discarded.
- The source sets oscillator and main filter processing at **4× sample rate** in `setSampleRate`; the input/output path includes anti-alias filtering and additional pre/post shaping. Preserve the oversampling/filter order unless a measured target limitation forces an explicitly documented change.- The Open303 class includes an `AcidSequencer` (16 patterns, OFF/KEY_SYNC/HOST_SYNC, step length, note/octave/accent/slide/gate, key permissibility). The agreed product topology assigns generation to the single shared Marbles engine, not to two additional Open303 sequencers. Therefore the Open303 voice wrapper should keep its internal sequencer OFF and feed its note/gate/accent/slide events from Marbles. This is an explicit architecture exception; do not accidentally run both sequencers.
- Each 303 must have independent voice DSP/envelope/filter/oscillator state. The shared Marbles engine must not imply shared Open303 voice state.
- Full transitive license inventory of Open303's included DSP dependencies and any bundled third-party components is still required before the port.

### Source feature conflict to resolve before implementation

The selected source engines are not merely bare voice oscillators:
- 8W8 exposes its own per-voice and master distortion, per-voice Reverb/Delay sends, Reverb and Delay buses, and a master compressor/glue stage.
- 9W9 exposes per-voice distortion, per-voice sends, Reverb/Delay buses, master distortion and `master_comp`.
- Open303 has additional DSP parameters beyond the conventional 303 panel.

The product's earlier fixed FX scope named Reverb Room/Plate, clocked Delay, and Overdrive/Saturation, and explicitly excluded a separate compressor collection. At the same time, the user requires all selected-source functions to be accounted for. Before coding, the architecture must explicitly distinguish:
1. source-native controls that remain in each engine;
2. shared global effects/routing;
3. source functions deliberately excluded by an agreed architecture exception (Open303's internal AcidSequencer is already such an exception).

Do not silently strip the engine-native FX or silently add a global compressor. The current plan records this as an unresolved decision because it changes the UI, memory footprint and audio behavior.



## Shared FX architecture proposal — awaiting user confirmation

**Recommendation:** use common mixer-level Reverb and Delay buses for all instrument channels, with independent per-channel send levels. This is compatible with the agreed topology and removes duplicate FX state from individual drum engines.

### Why this is source-compatible

- The 8W8 source explicitly describes its send FX as ported from 9W9 (via 6W6).
- The inspected 8W8 and 9W9 delay implementations have matching core behavior: input high-pass, tempo-derived target time, smoothed delay-time changes, interpolated read, damped feedback, 12-bit truncation on writes and denormal-tail clearing.
- Both use the same 88,200-sample mono delay capacity and broadly matching comb/allpass reverb topology. This makes a common implementation feasible, subject to a complete comparison of all constants, initialization, retiming and parameter mapping.
- The engines already expose independent per-voice Reverb/Delay send controls. Preserve those controls and route their outputs to shared buses rather than retaining one full bus per engine.
- Two 303 voices can also send independently to the same global buses; do not add sends to the source voice DSP itself if the original Open303 does not contain them—implement them in the mixer.

### Memory impact and remaining constraint

- Replacing the two duplicated mono delay lines with one shared mono line reduces delay storage from 705,600 bytes to 352,800 bytes (saves 352,800 bytes).
- A single 8W8/9W9-style reverb state is approximately 6,536 floats / 26,144 bytes, instead of duplicating it per drum engine (exact compiler layout may add small padding).
- **This still does not prove the design fits.** One 352.8 KB mono delay line consumes most of the FM-1's approximately 512 KiB SRAM address space before DMA, voice states, sample data, stacks, UI and application memory. The memory map and actual linker map remain mandatory.
- A true stereo delay with independent left/right feedback requires more delay storage than the shared mono line. Stereo output or ping-pong behavior must be specified carefully; do not promise full stereo/ping-pong while allocating only a mono buffer unless the selected topology is explicitly validated.
- Possible memory strategies to evaluate without changing the delay's maximum time: verified external RAM (if present and sufficiently fast), compact fixed-point storage with a measured numerical-difference report, or a different storage/streaming design. Do not silently shorten the 2-second source delay.

### Shared-bus parameter ownership proposal

- Each instrument/voice retains its own send amount.
- Global Reverb controls own the active algorithm (Room/Plate), Decay, Damping/Tone and wet Mix; source-specific input HPF/level behavior must be represented in the channel send/filter mapping or documented as a deliberate normalization.
- Global Delay controls own clock division/Time, Feedback, Tone/Damping, wet Mix and stereo routing mode. Master Clock is the only tempo source.
- Keep voice-local distortion/drive and engine-specific master processing separate from the shared Reverb/Delay buses unless the user approves a separate redesign.
- One common FX state means the reverb/delay tails are shared across all instruments, which is the intended common-send behavior. Sends remain independently adjustable.

### Fidelity caveat

The common buses can preserve the inspected 8W8/9W9 shared FX algorithms closely because their code is substantially aligned. However, unifying parameter values, adding Room/Plate selection, and implementing stereo/ping-pong may change behavior relative to each source engine's standalone defaults. The source-to-port matrix must distinguish unchanged DSP code from deliberate global-mixer adaptations and validate both.

**Decision status: proposal only; not treated as approved until the user confirms.**

## X0X platform-reuse investigation — exploratory, not yet adopted

The user raised the possibility of using Charles Vestal's X0X firmware as the implementation foundation and integrating the project's agreed generators. Initial source review supports a serious feasibility study.

Reference repository: https://github.com/charlesvestal/fm1-x0x

### What X0X already provides

- It is itself a Felucca fork for M-VAVE FM-1 and preserves/adapts the platform, loader, installer and storage.
- Four relevant sound parts are already present: 9W9-based 909, 8W8-based 808, and two independent Open303-derived 303 voices. It additionally includes a breakbeat part.
- A complete stereo audio engine, mixer, per-part/per-drum send controls, shared FX bus, master stage, USB MIDI/audio, project storage and substantial UI are present.
- It has a host simulator for the whole application (UI, sequencer and engines), scripted scenarios, engine-vs-reference tests, profiling screens and an overload guard.
- The audio render path is isolated from main-loop changes through a command queue; render stages are separately profiled.

### Generator replacement concept

- Keep X0X platform, audio engine, 8W8/9W9/Open303 DSP ports, mixer/master, USB and tested host/device infrastructure, subject to source audit and measured compatibility.
- Replace or bypass X0X's conventional pattern sequencer and TB-3PO note generators as the primary rhythm/303 event sources.
- Connect two independent Grids instances to the 909 and 808 trigger interfaces, retaining the agreed three-channel mapping per instance.
- Connect the shared Marbles generator to the two independent Open303 voice states, retaining independent A/B event queues/sequence states.
- Remove or disable the breakbeat part, song/pattern workflow, TB-3PO and other unneeded features only after a feature-by-feature dependency map. Preserve useful infrastructure such as host simulator, profiling, tests and recovery/update mechanisms.
- Redesign the UI around Grids/Marbles controls and Felucca panel conventions rather than retaining X0X's step/pattern-first interaction model.

### Critical cautions

- This is not a drop-in generator plug-in: X0X's sequencer currently owns transport, pattern changes, swing, note events, automation/motion, MIDI routing and UI state. These responsibilities need explicit reassignment to Grids, Marbles and the global clock before removing it.
- X0X currently uses a shared Reverb/Delay bus. That is an implementation choice, not a user-approved 808 requirement. The user's stated principle is independence and individuality; do not adopt shared FX merely because X0X uses them. Evaluate isolated per-engine/per-part FX and memory/performance alternatives.
- X0X's own README labels it beta and warns that dense simultaneous patterns can reach its CPU limit. Its overload guard can reduce 303 oversampling and 808 tail quality. Do not treat this as proof that our target combination will meet real-time deadlines.
- X0X uses its own optimized DSP ports and build-time assets. Compare its exact 8W8/9W9/Open303 revisions and modifications against the already pinned project sources, including numerical/output differences and all license obligations.
- X0X is GPL-3.0-only and includes upstream GPL components plus separately licensed components/credits. Any derivative firmware distribution must comply with GPL-3.0-only and preserve required notices. Confirm compatibility of every proposed generator source and transitive dependency before choosing this baseline.
- X0X's current public branch is a moving reference; pin a specific commit before any implementation decision.
- No code has been copied or changed in the 808 firmware. This investigation does not change the agreed generator topology or authorize a platform migration.

### Proposed decision gate

1. Pin a current X0X commit and compare its platform/BSP changes against the existing Felucca BSP branch 808.
2. Diff its 8W8, 9W9 and Open303 ports against the project's pinned source revisions; identify changes, tests and licensing.
3. Map all X0X sequencing responsibilities and define exact Grids/Marbles integration APIs.
4. Audit memory, DMA, CPU profiling, dual-core use and overload behavior against our target requirements.
5. Estimate UI rewrite scope and identify which X0X UI/platform components can be retained.
6. Compare two paths: (A) port X0X infrastructure into the existing 808 branch, or (B) use X0X as a new implementation base while preserving the 808 product specification and its history. No branch migration, merge, or code implementation until the user explicitly approves.

**Status:** exploratory architecture option; not adopted. The existing 808 project plan and all previous product decisions remain authoritative.


## Architecture refinement — dual operating modes (2026-12-30)

**User-proposed simplification:** retain the X0X conventional sequencer and pattern system. Add a mutually exclusive Generative Mode rather than deleting/replacing the sequencer.

### Mode A — Native X0X
- Existing X0X sequencer, patterns, song/motion workflow and native instrument event routing remain available and behave as before.
- Breakbeat is not a required 808 product feature; its removal remains an option and must be evaluated separately from retaining the sequencer/pattern system.

### Mode B — Generative
- Selecting Generative Mode prevents the native sequencer from dispatching events to the 909, 808 and 303 sound engines.
- Grids A dispatches events to 9W9/909; Grids B dispatches events to 8W8/808.
- One Marbles engine supplies two independent event/sequence states to Open303-derived 303 A and B.
- Existing X0X sound engines, audio render path, mixer/master and platform services remain in use.
- Native patterns and sequencer data are retained; they are inactive as instrument event sources while Generative Mode owns event dispatch.

### Required engineering design (not yet implemented)
- Implement a single explicit event-source arbiter/ownership state so native sequencer and generators can never double-trigger an instrument.
- Define mode-switch behavior at a safe transport/audio-block boundary: stop or hand off event generation deterministically, clear or preserve pending events by policy, and avoid stuck gates/notes.
- Specify clock, start/stop/reset, swing, tempo and external MIDI-clock ownership in each mode. Reuse one master transport where possible, while preserving each generator's original timing semantics.- Define whether pattern playback position/state is frozen or continues silently while Generative Mode is active; default proposal is freeze native sequencer progression to avoid hidden state changes.
- Ensure mode transitions send appropriate note-off/gate-low/all-sounds-off handling and restore the previous native sequencer state when returning to X0X Mode.
- Keep UI mode indication explicit and expose generator pages only when Generative Mode is selected; preserve existing X0X pages in Native Mode.- Retain the previously stated independence of 303 A/B event states and instrument character. Do not assume that shared FX returns satisfy the desired instrument independence.

### Status
- This dual-mode approach supersedes the earlier assumption that the native sequencer and pattern system must be removed.
- Preferred architecture direction, pending source-level event-routing implementation study, clock/MIDI ownership analysis, memory/CPU budget and complete license audit.
- Breakbeat is not part of the required product scope; decide whether to remove it after its dependencies are mapped.
- No firmware source has been modified and no build or target test has been run. All project changes remain restricted to branch `808`.

 
## X0X source-level event-routing audit — pinned snapshot 71ecee9 (2026-12-30)

Reference: `charlesvestal/fm1-x0x`, commit `71ecee94916d5b3b7f498083303d015361fe338d`. Files inspected: `firmware/src/app/engine.c`, `firmware/src/app/engine.h`, `firmware/src/seq/sequencer.c`, `firmware/src/seq/sequencer.h`, and `firmware/src/midi_uart.c`. Static source inspection only.

### Verified native event path

- `engine_render()` calls `drain()`, then `motion_tick()`, then `seq_advance(&seq, ..., &SINK)` before and between render segments. Sequencer progression is inside the audio render path, not an independently scheduled foreground task.
- The native sink is a single static `seq_sink_t SINK` in `engine.c`, with callbacks `s_drum_seq`, `s_bon`, `s_boff`, `s_brk`, `s_brkstop`, `s_midi`, and `s_step`.
- `s_drum_seq` applies native probability and calls `s_drum`; `s_drum` directly triggers 9W9 or 8W8. `s_bon`/`s_boff` directly trigger the corresponding Open303 voice. `s_midi` forwards sequencer MIDI output. `s_step` updates the UI playhead and motion lanes.
- The sequencer maintains per-track position, step deadlines, bass gate-off deadlines, sounding flags, pattern/song state, swing and direction. `seq_advance()` also handles internal/external clock selection, Start/Continue/Stop/Sync, clock timeout and MIDI clock output.
- `do_stop()` releases native 303 gates through the sink and stops break playback. `bass_release()` is the native 303 gate-off path. Suppressing note-on callbacks without preserving gate-off handling risks stuck notes.

### Other event paths that bypass the native sink

- Main-loop commands enter a single-producer/audio-consumer command queue. `drain()` dispatches `C_DRUM` directly to `s_drum()`, `C_BON`/`C_BOFF` directly to Open303 note-on/off, and `C_BRK` to the break player. Public `engine_drum()`, `engine_bass_on()`, and `engine_bass_off()` APIs therefore bypass `SINK`.
- MIDI input is drained from the platform MIDI queue inside `drain()`. `midi_in()` directly calls `seq_ext_clock()`, `seq_start()`, `seq_continue()`, and `seq_stop()` for realtime messages. It also directly triggers 909/808 hits and 303 notes on configured MIDI channels; these paths do not pass through `SINK`.
- TRS MIDI UART feeds the same MIDI input queue as USB MIDI. The inspected source comment documents PH8/UART1 RX at 31,250 baud and realtime Start/Continue/Stop/Clock handling. Both input transports therefore reach the same engine-side MIDI handler in this snapshot.

### Implications for dual modes

- `SINK` is a useful interception point for native sequencer-originated events, but it is not a complete event arbiter.
- Suppressing sink callbacks while continuing `seq_advance()` would still advance native playheads, patterns/song state, swing deadlines, gate timers and native transport/MIDI-clock behavior. That conflicts with the current default proposal to freeze native sequencer progression.
- To freeze native state, the render path must avoid advancing the native sequencer while Generative Mode owns transport, or explicitly snapshot/restore all affected runtime state. Skipping `seq_advance()` is the simpler direction to investigate, but native MIDI transport requests and gate cleanup must first be reconciled.
- Mode transition must occur at a defined audio-block boundary and release currently sounding native 303 notes before native advancement is suspended.
- Native MIDI note input currently targets engines directly. Product behavior must decide whether incoming MIDI notes remain playable in Generative Mode, are routed to generators, or are blocked.
- Native step/motion callbacks and MIDI note/clock output are coupled to sequencer advancement. If Generative Mode freezes the sequencer, its playhead and motion lanes stop; global MIDI clock output then needs an explicitly assigned transport owner.
- The audio renderer continues rendering sound engines and mixer independently of event generation. Initial mode work should focus on event/transport ownership, not replacing DSP render stages.

### Current conclusion and next audit

The dual-mode architecture remains feasible in principle and has a concrete native interception point, but correct exclusivity requires an arbiter covering native sink callbacks, queued/manual engine commands, MIDI note input and generator dispatch. MIDI transport must be assigned separately.

Next: enumerate all callers of `engine_drum()`, `engine_bass_on()`, `engine_bass_off()` and transport APIs; trace queue overflow/order; inspect native UI play/record/key paths and project-load/restore behavior; then specify the arbiter state machine and transition cleanup. Clock owner, generator scheduling, Grids/Marbles gate semantics and external MIDI routing remain unresolved.

No firmware source was modified. No build, simulator scenario, audio test or hardware test was run.


## Architecture decision study — Generative-first product vs Native Sequencer retention (2026-12-30)

The user's current priority is a primarily generative instrument. This changes the cost comparison: retaining the complete X0X pattern/song sequencer solely for a secondary Native mode may impose unnecessary architecture and UI complexity.

### Source evidence from pinned X0X snapshot 71ecee9

- Sequencer time advancement is embedded in `engine_render()`: `seq_until_event()` and `seq_advance()` divide rendering into event-aligned segments. The audio renderer and mixer do not inherently require pattern playback, but the current scheduling loop does.
- `seq_t` and pattern/song data are consumed throughout `engine.c`, `ui.c`, and the project model. UI helpers such as `pat_of()`, step views, pattern cue/chain, song selection, recording/preview, mute, per-pattern swing and playhead are coupled to this data.
- Motion is a distinct module, but its current playback is sequencer-driven: `motion_step()` is called from sequencer sink events, `motion_tick()` is called per render block, and motion release is keyed to `seq.playing`. If native patterns are removed, motion playback/recording must either be deliberately removed or redesigned around generator/transport events. It is not safe to leave the existing motion module half-connected.
- The existing FX bus obtains tempo using `seq_tempo_steady(&seq)`; a generative-only design needs a transport/clock service that owns stable BPM independently of the pattern sequencer.
- Breakbeat has its own DSP stage and direct live-input path, but also depends on pattern data, project loop slots, storage/editor code, UI pages, and sequencer sink callbacks. Since Breakbeat is outside required 808 scope, it is a strong candidate for removal after dependency closure.
- Native MIDI transport is currently wired to `seq_start()`, `seq_continue()`, `seq_stop()`, and `seq_ext_clock()`; MIDI notes are routed directly to engines. A new transport abstraction must retain any desired MIDI clock/Start/Stop functionality without retaining the pattern sequencer.
- Direct manual drum/303 commands are used by UI key/preview paths and enter the engine command queue. A generative-only UI may still need manual audition/keyboard play, but those commands should be intentionally retained as audition/live-play APIs, not accidentally inherited as sequencer bypasses.

### Cost comparison — preliminary engineering judgement

**Option 1: keep full Native Sequencer and add Generative Mode**
- Retains pattern/song project structures, native sequencer runtime state, UI pages, record/preview/step editing, motion lanes, transport coupling and dual-mode arbitration.
- Requires a comprehensive source ownership arbiter across native sink, command queue, UI live input, MIDI input and generator events.
- Requires mode-transition cleanup and freeze/restore semantics, even though Native mode is not the product priority.
- Lower initial disruption to existing X0X behavior, but higher permanent complexity and larger verification matrix.

**Option 2: remove Native Sequencer and build a generator-first event scheduler**
- Removes native pattern/song scheduling and its UI/data dependencies from the product path.
- Still requires a small, explicit Master Transport/Clock service: BPM, swing policy, Start/Stop/Reset, internal/external clock, MIDI clock handling and sample-accurate/block-safe event scheduling.
- Grids A/B and Marbles A/B event streams become the only automatic instrument event sources. Manual keyboard/drum audition can remain as a separate explicit live-input facility if desired.
- Requires a deliberate decision about motion lanes: remove them from scope or replace them with generator-controlled modulation/parameter events.
- Requires removal of pattern-specific Breakbeat, TB-3PO/native bass pattern dispatch, song/chain/pattern editor and project serialization fields only after all consumers and tests are mapped.
- Larger one-time deletion/refactor and UI/project migration, but a simpler final runtime model and no Native-vs-Generative event arbiter.

### Preferred direction (recommendation, not yet user-approved)

For a generative-first 808 product, prefer **Option 2: remove the Native Sequencer as a product subsystem**, while retaining and extracting reusable platform/audio infrastructure. Do not delete the entire timing layer: replace sequencer-owned tempo/clock duties with a compact Master Transport service consumed by Grids, Marbles, FX sync and MIDI. Keep the event-aligned render/scheduling boundary, but have it consume generator event queues/deadlines instead of native pattern events.

Do not remove useful UI live audition, MIDI input, sound-engine command queue, audio renderer, mixer/master, FX, project storage infrastructure or platform services merely because they share files with the sequencer. Separate reusable services from pattern-specific features first.

### Required dependency-removal map before any code deletion

1. Inventory all types, fields and functions from `sequencer.[ch]`, `pattern.[ch]`, song/arrangement/project serialization and their consumers across firmware, host simulator, tests, storage and UI.
2. Trace motion lanes and decide remove vs redesign; do not assume motion is independent of native sequencer.
3. Trace tempo consumers (FX sync, MIDI clock, UI tempo display/tap tempo, generator clock) and define the replacement Master Transport API.
4. Trace direct live drum/303 input and MIDI note handling; decide which audition/performance features remain in Generative mode.
5. Map Breakbeat DSP, samples, loop-slot storage/editor, UI, tests and second-core scheduling before removing it.
6. Preserve the audio renderer, engine instances, mixer/master, FX and profiling/test infrastructure wherever they are not genuinely sequencer-specific.
7. Update host simulator and regression tests so the generator-first runtime can be validated without native pattern fixtures.

**Status:** strategic recommendation only; not an implementation authorization. User confirmation is required before changing the previously documented dual-mode preferred direction. No firmware code changed, built or tested.


## User-confirmed architecture direction — generator-first / SEQ becomes generator UI (2026-12-30)

The user confirmed the recommendation to remove the Native Sequencer as a product subsystem and make generative operation the primary architecture.

### Confirmed product/UI direction

- Remove the conventional Native Sequencer product workflow (pattern/song playback and its editing workflow) after completing the dependency and data-migration audit.
- Retain the **SEQ** navigation area as the dedicated generator-control section; do not delete the section merely because native sequencing is removed.
- Reuse the freed SEQ pages/navigation space for generator pages and controls:
  - Grids A → TR-909;
  - Grids B → TR-808;
  - shared Marbles engine with independent A/B event streams → Open303 A and Open303 B;
  - global generator/clock controls where appropriate.
- The SEQ section is therefore redefined from a pattern sequencer interface into a generative sequencer/control interface. Exact page layout, parameter grouping, encoder focus and navigation remain to be designed in the UI architecture phase.
- The intended benefit is to remove obsolete pattern/song runtime and UI overhead and make room for the generator controls. Any RAM, Flash, CPU or UI-space savings are expected opportunities, **not measured results**; quantify them after dependency mapping and target profiling.

### Required replacement infrastructure and cautions

- Keep a compact Master Transport/Clock service for BPM, Swing policy, Start/Stop/Reset, tap tempo, internal/external clock ownership and MIDI clock handling.
- Preserve event-aligned audio rendering, but source automatic instrument events from Grids/Marbles queues/deadlines rather than pattern playback.
- Decide motion-lane disposition (remove or redesign as generator-sourced modulation) during dependency mapping.
- Remove TB-3PO/native bass pattern dispatch and pattern/song/arrangement UI/data only after all consumers, tests and project-storage migration requirements are mapped.
- Preserve reusable audio/DSP, mixer/master, FX, platform, storage/update, MIDI and host-test infrastructure unless proven sequencer-specific.
- Continue the full licensing, BSP/memory and architecture gates. This confirmation authorizes the generator-first direction, **not immediate firmware deletion or implementation**.
### Status

- Generator-first / Native Sequencer removal: **user-confirmed product direction**.
- SEQ retained and repurposed for generator pages/controls: **user-confirmed UI direction**.
- Dependency closure, migration plan, motion decision, exact page design and resource savings: **not yet completed**.
- No firmware source changed, built or hardware-tested as part of this decision. All changes remain restricted to branch `808`.


## UI clarification — preserve existing interactions; generator controls on ARP page (2026-12-30)

The user clarified and superseded the earlier proposed SEQ-page repurposing:

- **Do not redesign the existing interface or change established interaction patterns.**
- Keep the existing SEQ section/pages/navigation and their current interaction model unchanged at the UI level. (The Native Sequencer product runtime/workflow is still slated for removal; this does not authorize retaining native pattern playback.)
- Add a dedicated generator-control page under **ARP**, not under SEQ.
- The ARP generator page will expose the agreed generator controls: Grids A (909), Grids B (808), and the shared Marbles engine with independent A/B event streams for Open303 A/B. Exact control layout and parameter mapping will be specified later while following the existing UI conventions.
- Do not move existing ARP functions or alter existing encoder/button behavior without separate approval.

## User-confirmed generator timing decision — remove native drum LENGTH/RATE (2026-12-30)

The user confirmed that the legacy 909/808 SEQ-page `LENGTH` and `RATE` controls are not needed in the generator-first instrument. The generators themselves own rhythm structure, event density and timing behavior.

### Confirmed behavior

- Remove the Native Sequencer's per-drum-voice `LENGTH` and `RATE` controls together with native pattern-step playback/editing as part of the already-approved Native Sequencer retirement.
- Do **not** recreate these controls as Grids parameters or add generic replacement Length/Rate controls. Grids A/B determine their own generated trigger structure and density according to the original Grids algorithm and exposed source controls.
- Grids A remains assigned to TR-909; Grids B remains assigned to TR-808. Their own generator controls are exposed on the new generator page under **ARP**.
- The shared Marbles engine continues to generate two independent event streams for Open303 A/B. Its original generator controls and timing semantics are to be preserved and mapped on that same ARP generator page.
- The Master Clock remains the global timing reference/service (BPM, Swing, Start/Stop/Reset, Tap Tempo and any external MIDI clock path that is actually supported and validated). It does not reintroduce per-voice Native Sequencer Length/Rate controls.
- Preserve the existing ALGORITHM part selection, black-key 909/808 voice selection, drum sound EDIT pages, KIT access, navigation and established encoder/button interactions. Removing native step editing must not remove the ability to select and edit an individual drum sound.
- Keep the existing SEQ UI area and its established navigation/interactions intact as previously specified; do not move generator controls there. The new generator page belongs under ARP, without changing existing ARP functions or their controls.

### Dependency and implementation implications

- The earlier X0X SEQ inspection's open question about mapping `LENGTH`/`RATE` to generator clock/stream configuration is now resolved: **no mapping; these are retired native-sequencer controls**.
- White-key native step display/edit behavior is also sequencer-specific and is removed with native pattern-step editing; black-key voice selection and sound-edit workflows remain.
- During dependency mapping, identify and remove all consumers/state/serialization/tests specific to drum pattern length, rate and step editing. Do not remove unrelated voice selection, sound parameters, kit behavior, live audition or reusable input handling.
- Do not implement firmware changes yet. Complete dependency closure, project-data migration analysis, UI mapping, source/license audit and BSP/resource gates before firmware implementation, as already required by the project phase gates.

### Status

- Generator-owned rhythm structure/density/timing: **user-confirmed**.
- Native drum `LENGTH`/`RATE` and native step editing: **confirmed for retirement with Native Sequencer**.
- Generator page placement under ARP and preservation of existing interactions: **user-confirmed**.
- This is a product/architecture decision recorded in the plan, not evidence of code changes. No firmware source was changed, no build was run and no hardware test was performed. All changes remain on branch `808`.

## X0X sequencer dependency map — pass 1 (2026-12-30)

Reference source inspected: `charlesvestal/fm1-x0x`, pinned commit `71ecee94916d5b3b7f498083303d015361fe338d`. This is a static source audit, not a build or runtime test.

Important repository boundary: the current `glitch1981-cmyk/felucca-bsp` branch `808` tree contains the FM-1 BSP, tests, loader and only a small Felucca OTA example; it does **not** currently contain the X0X application firmware tree (`firmware/src/app`, `firmware/src/seq`, etc.). The findings below describe the pinned X0X reference implementation. They do not mean those files have already been ported into branch `808`.

### 1. Native sequencer runtime ownership

Verified in `firmware/src/seq/sequencer.h/.c`:

- `seq_t` owns much more than step playback: pattern/song pointers, playing state, per-part active/cued pattern, chain range, song record/play state and position, external-clock state and measured tempo, MIDI clock/note output flags and channels, mute state, drum accent, BPM, per-part step deadlines/swing/gate-off state, clock deadlines, transport requests, TB-3PO mutation RNG and bass MIDI note-off tracking.
- `seq_sink_t` dispatches drum hits, 303 gate-on/off, Breakbeat triggers/stop, MIDI output and UI step/playhead callbacks.
- `seq_until_event()` / `seq_advance()` form the event-aligned audio-render scheduler. The scheduler boundary is reusable; its pattern/track state machine is not automatically reusable.
- `seq_tempo()`, `seq_tempo_steady()`, `seq_ext_clock()`, Start/Continue/Stop and MIDI clock generation are transport responsibilities that need an explicit replacement service, not deletion with the pattern engine.
- `seq_step_q8()`, `seq_part_len()`, `seq_next_step()`, per-track `pos/to_next/step_len/to_off/sounding`, swing offsets, song/chain/cue state and pattern mute logic are native sequence-specific unless a separate consumer is proven.

### 2. Pattern model and exact LENGTH/RATE removal scope

Verified in `firmware/src/seq/pattern.h` and `pattern.c`:

- `pattern_t` contains two `dpart_t` drum machines, two `bpart_t` bass lines, a Breakbeat part and per-pattern swing.
- Each drum `dpart_t` stores 11 voice step bitmaps, accent bitmap, `len` and `rate`. These drum `len/rate` fields are exactly the native controls the user has retired; do not map them into Grids.
- Each bass `bpart_t` stores 64 note/gate/accent/slide steps, `len`, `rate`, direction, transpose and TB-3PO configuration. This entire native bass-pattern/TB-3PO data path is superseded by the agreed Marbles A/B event streams; retain no TB-3PO fallback.
- Breakbeat pattern state contains trigger-step bitmap, generator settings, loop-slot references and per-step slice selections. It is outside required product scope and must be removed only after storage/UI/DSP dependencies are closed.
- The 909 pattern's swing is currently the shared native pattern groove. The product's global Swing policy must be assigned to Master Clock/generator integration; do not carry pattern-owned swing as a hidden second owner.
- Drum voice selection and sound parameters are not stored in this pattern model. They live in UI selection and sound/mixer state and must remain available.

### 3. UI dependency map and preservation boundary

Verified in `firmware/src/app/ui.c`:

- `V_SEQ` is a contextual pattern-step editor. For drum parts it creates a `SEQUENCE` page with only `R_DLEN` and `R_DRATE`; for 303 parts it exposes native bass `LENGTH/RATE/DIR/TRANSP` plus step-note editing; Breakbeat has its own native pattern controls.
- `steps_view()` treats `V_PART` and `V_SEQ` as step-key views. The white-key step drawing/editing and held-step note-length/parameter paths are tied to native pattern data.
- `V_PART` is the actual sound editor. For 909/808 it builds pages for the selected drum voice and a separate KIT page. The black-key voice selection is independent of the native drum step editor.
- `V_GEN` is the current TB-3PO generator screen, with GENERATE and SCALE pages (density/accent/slide/octaves/root/scale/base octave/mutate). It is a candidate integration point to replace with the agreed Grids/Marbles controls, but exact ARP navigation and page ownership must be reconciled with the Felucca panel map before UI coding.
- The existing UI has separate SONG, PERF, FX, MIX, GLOBAL, PART, SEQ and GEN views. Pattern/song list, cue/chain/record, song controls and playhead are native-workflow dependencies.
- Preserve ALGORITHM part selection, the 11 black-key drum voice selection, 909/808 sound EDIT pages, KIT, mixer, FX, global controls, live audition and the established navigation/encoder/button conventions. Remove only native-pattern-specific controls and actions. The ARP generator page is additive at the agreed location; do not move or redesign unrelated pages.

### 4. Motion lanes — dependency confirmed, disposition still open

Verified in `firmware/src/seq/motion.h/.c`, `engine.c` and `project.c`:

- Motion is a 160-lane pool; each lane is keyed by pattern, part, target, voice and parameter, and stores one value per native step.
- Runtime calls `motion_step()` from sequencer step callbacks, `motion_tick()` during audio rendering and `motion_release()` on stop/disable. Motion therefore depends on native pattern identity and part-step events even though its DSP/application code is a separate module.
- Project save/load stores the lane pool in the same packed stream as patterns and song.
- No motion-lane redesign is approved. During architecture work choose explicitly between removing pattern-recorded motion and designing a new generator-sourced modulation event model. Do not leave the existing lane recorder/playback partially connected or silently bind it to Grids/Marbles.

### 5. Project serialization and flash migration — critical dependency

Verified in `firmware/src/app/project.c`, `x0x.h`, `plat.h` and `storage.c`:

- `project_t` stores settings, sound, 32 patterns and an arrangement containing `song_t` plus 160 motion lanes.
- The current packed stream uses `PROJ_STREAM = 2` and serializes the raw contiguous bytes beginning at `project_t.pat` through the end of `project_t`. The stream spans `OBJ_PAT0`, `OBJ_PAT1`, `OBJ_SONG`, `OBJ_MOTION`; the first object carries format, raw length, CRC and packed length.
- Load requires the stored raw length to equal the current `RAW_LEN`. Simply removing pattern/song/motion fields or changing their structs will make existing format-2 streams fail validation and fall back to defaults. This is a real user-data migration risk, not merely a compile-time cleanup.
- Existing format-1 migration separately converts 16 legacy 32-step patterns and 32-step motion lanes. That migration must not be accidentally broken while introducing a new format.
- Storage object IDs and flash sectors are fixed in the platform/storage map. `OBJ_SONG` and `OBJ_MOTION` occupy dedicated sectors; `OBJ_PAT0/1` share the contiguous pattern-object range. Do not repurpose these IDs or overlap user sample slots/loader staging.
- Required next design: versioned legacy reader for current format-2 (and retained format-1 path if product policy requires it), a new compact generator-project schema, explicit defaults for generator settings and sound state, power-loss-safe save behavior, and a tested migration/rollback policy. The user has not yet approved whether legacy patterns should be discarded after migration or retained as an import-only backup. No data format changes yet.

### 6. Breakbeat dependency closure

Verified initial references across `engine.c`, `ui.c`, `pattern.h`, `project.c`, `storage.c`, `plat.h`, DSP and tests:

- Breakbeat is not an isolated DSP file. It has a render stage and mixer channel, live key/MIDI input, command-queue events, pattern controls, loop-slot selection/editor/storage, user sample-slot API and tooling, second-core scheduling participation, UI part/mute/navigation references, project serialization fields and dedicated host tests/scenarios.
- Removal scope must include DSP state/render/mix/send paths, `T_BRK/PART_BRK/TRK_BRK` mappings, event sink callbacks, live-input/MIDI mappings, sample-slot API and flash ownership decisions, UI pages and tests/tools. Preserve general storage, mixer and audio infrastructure used by the remaining voices.
- The exact second-core job and test/tool dependency closure remains to be enumerated before any removal.

### 7. Next audit tasks

1. Complete caller map for every sequencer public API, direct engine drum/303 commands, MIDI realtime/note paths, queue ordering/overflow and manual audition.
2. Trace all UI event handlers and page transitions for SEQ, SONG, GEN/ARP, white/black keys and encoder focus; reconcile the user-preservation constraint with removal of native step-edit functions.
3. Finish Breakbeat dependency closure, including second-core dispatch, sample-slot flash map, scripts, host tests and documentation.
4. Specify new Master Transport API and event queue/deadline contract for Grids A/B and Marbles A/B, including safe gate-off/reset and audio-block ownership.
5. Specify generator project schema and format-2 migration before touching serialization.
6. Keep motion disposition open until its consumers and target parameter model are mapped.
7. Continue BSP memory/performance and complete source/transitive licensing audits. No implementation gate has been closed by this pass.

**Status:** dependency map pass 1 **На проверке**. This is a source audit of the pinned X0X reference only. No firmware source, UI, project format or storage code was modified; no build, simulator or hardware test was run. All project documentation changes remain restricted to branch `808`.
