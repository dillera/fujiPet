# fujinet-pet

A virtual pet (Tamagotchi-style) app for the Atari 8-bit XL/XE platform, distributed via FujiNet.

## Build

```
make          # builds all targets (Atari)
make clean
make disk     # produces ATR disk image in dist/
make release
```

Target platform: Atari XL/XE  
Compiler: cc65 (C with inline assembly)  
FujiNet library version: 4.7.4 (set in Makefile)

## Source layout

```
src/
  main.c / main.h          -- entry point
  atari/
    fujipet.c / .h         -- main pet logic
    pet_tiles.c / .h       -- tile graphics (3x3 custom tiles)
    pet_effects.c / .h     -- visual effects
```

## Atari 8-bit reference library

All Atari XL/XE hardware, OS, graphics, audio, algorithm, and MADS assembler
reference material lives in `atari-skills/`. Use the custom slash commands to
tap into it:

| Command | Use for |
|---------|---------|
| `/atari <question>` | Hardware registers, graphics, audio, OS, algorithms, optimization |
| `/mads <question>` | MADS assembler syntax, directives, macros, procedures, relocatable code |

Both commands use progressive disclosure: they read only the narrowest relevant
topic file from `atari-skills/` rather than loading everything.

## Key conventions

- Screen output uses CIO (IOCB channel 0) — no direct ANTIC manipulation for text
- Graphics tiles are 3×3 character-cell blocks stored in `pet_tiles.c`
- Colors follow the Atari GTIA luminance+hue model ($00–$FF)
- The project targets NTSC by default; PAL timing differences are in `atari-skills/system/compatibility.md`
