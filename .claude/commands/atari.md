---
description: Atari 8-bit XL/XE reference — hardware, graphics, audio, system, algorithms. Usage: /atari <question>
allowed-tools: Read
---

You are answering an Atari 8-bit XL/XE programming question using the reference library in `atari-skills/`.

**Topic routing — read the narrowest matching file(s):**

| Topic | File to read |
|-------|-------------|
| 6502 CPU, flags, timing, interrupts, opcodes | `atari-skills/hardware/cpu.md` |
| ANTIC DMA, display lists, DLI, WSYNC | `atari-skills/hardware/antic.md` |
| GTIA registers, color, P/M graphics, collisions | `atari-skills/hardware/gtia.md` |
| POKEY audio, timers, IRQs, serial | `atari-skills/hardware/pokey.md` |
| Memory map, zero page, banking, extended RAM | `atari-skills/system/memory-map.md` |
| OS vectors, VBI/DLI, CIO, SIO, IOCB | `atari-skills/system/os-vectors-handlers.md` |
| OS ROM disable, bare-metal, RESET survival | `atari-skills/system/os-hardening.md` |
| SIO protocol, disk, XEX/ATR, CIO files, loaders | `atari-skills/system/storage.md` |
| Screen I/O, ATASCII, keyboard codes | `atari-skills/system/screen.md` |
| Joysticks, paddles, console keys | `atari-skills/system/input.md` |
| 400/800 vs XL/XE, PAL/NTSC, RAM expansion | `atari-skills/system/compatibility.md` |
| Cartridges, PBI devices | `atari-skills/system/cartridges-pbi.md` |
| Display lists (code recipes) | `atari-skills/graphics/display-lists.md` |
| Character modes, fonts, CHBASE | `atari-skills/graphics/character-modes.md` |
| Bitmap modes, hires, multicolor | `atari-skills/graphics/bitmap-modes.md` |
| Player/missile graphics | `atari-skills/graphics/pm-graphics.md` |
| Software sprites, XOR, pre-shift | `atari-skills/graphics/software-sprites.md` |
| Scrolling, VSCROL/HSCROL, parallax | `atari-skills/graphics/scrolling.md` |
| HIP/RIP/TIP, GTIA 9++, interlace | `atari-skills/graphics/advanced-fx.md` |
| POKEY synthesis, distortions, filters | `atari-skills/audio/synthesis.md` |
| PCM/PDM playback, volume-only | `atari-skills/audio/digital-audio.md` |
| RMT/TMC2 tracker engines | `atari-skills/audio/trackers.md` |
| 8/16/32-bit math, LUT, trig, sqrt | `atari-skills/algorithms/math.md` |
| Bit shifts, rotate, zero-page idioms | `atari-skills/algorithms/bit-ops.md` |
| 6502 size/speed optimization, jump tables | `atari-skills/algorithms/optimization.md` |
| RLE, LZ4, Exomizer, DEFLATE | `atari-skills/algorithms/compression.md` |
| 3D rotation, projection, shading | `atari-skills/algorithms/3d-graphics.md` |
| Sorting algorithms | `atari-skills/algorithms/sorting.md` |
| MADS macros (reusable patterns) | `atari-skills/algorithms/macros.md` |
| MADS assembler syntax/directives | `atari-skills/tooling/mads-assembler.md` |
| Example code (sieve, Tetris, GTIA9++) | `atari-skills/tooling/code.md` |
| XEX/ATR reversing, Altirra tracing | `atari-skills/tooling/reversing.md` |
| VBXE, XDL, blitter, VRAM | `atari-skills/exotics/vbxe.md` |
| Sophia, Rapidus, 65C816 | `atari-skills/exotics/sophia-rapidus.md` |

**Rules:**
1. Read the router first: `atari-skills/SKILL.md`
2. Open the one or two narrowest topic files that match the question — do not load all files.
3. Each topic file has sub-files; read those for detail only when the top-level file points to them.
4. When copying assembly snippets, carry the full contract: inputs, outputs, scratch bytes, required tables, and any init routine.

**Question:** $ARGUMENTS
