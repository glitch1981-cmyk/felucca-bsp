# Mutable Instruments GRIDS core

This directory contains the original Mutable Instruments Grids pattern-generation algorithm ported to C for Felucca.

- Original author: Emilie Gillet.
- Original project: https://github.com/pichenettes/eurorack
- Original source revision referenced by the Felucca port: `f4cfa7697095a28d292bff758beb51deb49b5a86`.
- Imported from `glitch1981-cmyk/felucca`, branch `feature/fm1-grids-integration`.
- Files in this directory are GPL-3.0-or-later; they are a separately licensed component and do not relicense the MPL-2.0 BSP files.
- The drum-map node tables and 1024-entry Euclidean lookup table are retained as source data. Do not regenerate or simplify them without a comparison against the upstream reference.

This is the algorithm core only. FM-1 clock scheduling, track ownership, event routing, UI and audio-block integration are application-layer work and are not claimed to be integrated by this import.
