# TR-808 DSP prototype — source and licence notices

This prototype imports only the standalone C99 sound engine and its direct helper
headers from the FM-1 X0X project. It does not import X0X's sequencer, pattern
system, song mode, user interface, mixer, or effects.

## Imported files

- `dsp/drum808.c` and `dsp/drum808.h`: port by Charles Vestal from the 8W8
  TR-808 circuit models for the M-VAVE FM-1.
- `dsp/fastmath.h` and `dsp/x0x_param.h`: direct DSP dependencies from FM-1 X0X.

The imported files retain their original SPDX notices and are licensed
GPL-3.0-only. They are combined with this repository's MPL-2.0 BSP files under
the terms permitted by MPL-2.0 section 3.3. The full GPL-3.0 text is in
`LICENSES/GPL-3.0-only.txt`.

## Required upstream attribution

8W8 by A Thousand Details - https://github.com/athousanddetails/schwung-8W8

8W8 is Copyright (C) 2026 A Thousand Details and is GPL-3.0 with additional
terms under section 7. Those terms require the attribution above to remain
unaltered in source, documentation, and appropriate legal notices wherever
the product displays credits or legal notices. Modified versions must be
marked as changed and must not be presented as the original or endorsed by
A Thousand Details.

The X0X FM-1 port also identifies the sc808 Rim/Clave model by Yoshinosuke
Horiuchi (MIT), and the metal-bank optimisations derived from Optimist
(GPL-3.0-only). See the upstream headers and notices:
- https://github.com/charlesvestal/fm1-x0x
- https://github.com/athousanddetails/schwung-8W8
- https://github.com/w0ts/optimist

This prototype is an imported, unmodified DSP port at this stage. Any later
changes to the imported engine must be marked as modified and documented.
