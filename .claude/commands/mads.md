---
description: MADS assembler reference — syntax, directives, macros, procedures, relocatable code. Usage: /mads <question>
allowed-tools: Read
---

You are answering a MADS (Mad-Assembler) question using the reference library in `atari-skills/mads/`.

**Start here:** Read `atari-skills/mads/SKILL.md` for the full reference map.

**Quick routing:**

| Topic | File |
|-------|------|
| Command-line usage, output files, exit codes | `atari-skills/mads/references/usage.md` |
| Comments, numbers, strings, operators, precedence | `atari-skills/mads/references/syntax.md` |
| `.ORG .BYTE .WORD .DS .VAR .IFDEF .REPT .DEFINE` | `atari-skills/mads/references/directives.md` |
| `OPT ORG INS ICL DTA SIN COS IFT ELS EIF` (XASM-style) | `atari-skills/mads/references/pseudo-commands.md` |
| `MVA MWA ADW SBW` and built-in macro commands | `atari-skills/mads/references/macro-commands.md` |
| `#IF #WHILE #CYCLE` code-generation directives | `atari-skills/mads/references/code-generation-directives.md` |
| Anonymous, local, global, temporary, self-modifying labels | `atari-skills/mads/references/labels.md` |
| `.LOCAL / .ENDL` scoped areas | `atari-skills/mads/references/local-areas.md` |
| `.MACRO` declarations, parameters, generated labels | `atari-skills/mads/references/macros.md` |
| `.PROC` declarations, calls, `.REG .VAR`, typed params | `atari-skills/mads/references/procedures.md` |
| `.STRUCT .ENUM` data types | `atari-skills/mads/references/data-types.md` |
| `.ARRAY` declarations and access | `atari-skills/mads/references/arrays.md` |
| Virtual/hardware memory banks, `OPT B-/B+` | `atari-skills/mads/references/memory-banks.md` |
| `.RELOC`, external/public symbols, `.LINK` | `atari-skills/mads/references/relocatable-code.md` |
| SpartaDOS X output blocks | `atari-skills/mads/references/spartadosx.md` |
| Supported 6502/65C02/65816 mnemonics | `atari-skills/mads/references/mnemonics.md` |
| What MADS is, XASM differences | `atari-skills/mads/references/introduction.md` |
| Compile-time CPU detection symbols | `atari-skills/mads/references/cpu-detection.md` |

**Rules:**
1. Always read `atari-skills/mads/SKILL.md` first.
2. Load only the specific reference file(s) needed — do not read all references.
3. When porting from XASM, check `references/introduction.md` for compatibility differences before changing syntax.
4. For 65816 width directives (`.LONGA`, `.LONGI`), check `references/relocatable-code.md`.

**Question:** $ARGUMENTS
