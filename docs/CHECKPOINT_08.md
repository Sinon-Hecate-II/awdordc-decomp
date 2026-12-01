# Checkpoint 08 — mixed C and assembly linkage

## Verified progress

| Measure | Previous checkpoint | Current checkpoint | Total |
|---|---:|---:|---:|
| Source-linked functions (C/C++ and assembly) | 9,150 | 10,153 | 10,500 |
| C/C++-linked functions | 9,150 | 9,151 | 10,500 |
| Assembly-linked functions | 0 | 1,002 | — |
| Linked code bytes | 1,144,852 | 1,799,872 | 1,867,478 |
| Linked data bytes including BSS | 171,784 | 527,924 | 1,035,416 |
| Linked source objects | 1,191 | 1,935 | 2,072 |

Both requested **source-linkage** milestones were reached: 96.70% of functions and 50.99% of data. The 1,002 assembly functions are newly assembled symbolic disassembly, not newly decompiled high-level C. They are an interim matching implementation and may be replaced with readable C when possible. Some routines, such as hardware-specific or ABI-specific code, can appropriately remain assembly. We have not established that all 1,002 need to remain assembly. Existing C drafts and all 13 per-file CodeWarrior versions remain intact.

The fresh mixed-language objdiff report records 98.315765% fuzzy matching, 10,313/10,501 exact function matches and 1,814,514/1,867,690 exact code bytes. Those raw totals include a 212-byte ITCM callback table in `.text`, counted as a pseudo-function; the project-adjusted totals are 10,312/10,500 exact function matches and 1,814,302/1,867,478 exact code bytes. These are mixed-language comparisons, not a new C-only decompilation score. All 1,935 linked comparison units report 100% matching.

## Implementation changes

- Added `src/asm/code/`: 738 linked ARM/Thumb assembly fragments containing 1,002 functions. Instructions, labels, literal pools, and relocations are assembled into ELF objects; the original C drafts remain in `src/auto/`. See `assembly_code_map_08.json`.
- Fixed one additional C function, `VoiceChat_ConnectPeer`, by correcting its original call target. Its C object now replaces the provisional assembly candidate.
- Added `src/asm/data/`: five symbolic data layout units, 328,756 bytes of initialised data, 48 bytes of read-only data, and 27,336 bytes of BSS. This does not mean the types and meaning of all these data objects are understood. See [assembly and data guide](ASSEMBLY_AND_DATA.md).
- Added `tools/assemble_arm.py`: assembles ARMv5TE with Clang and translates ordinary ARM B/BL relocation types R_ARM_CALL/R_ARM_JUMP24 to legacy R_ARM_PC24 for the CodeWarrior linker. It rejects unsupported branch encodings including BLX. The adapter reads no original ROM or object. C compiler selection is unchanged.
- 137 original-object entries remain in the linker list, containing 347 functions and the remaining data. Of those functions, 159 match according to objdiff but are not yet source-linked; 188 do not exactly match. See `remaining_units_08.json`.

## Verification

Linux incremental build: `ninja -j 12 verify_link objdiff.json all_source` exited successfully; all 1,972 C sources and 743 assembly sources are represented in the build. ARM9, ITCM, DTCM, 12 overlays, original symbol addresses, strict ROM equality and independent `cmp` passed. Both 67,108,864-byte ROMs have SHA-256 `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. The established secure-area checksum normalisation remains in the build. Existing linker warnings about inconsistent TextState definitions remain. Four BLX-containing candidate units were excluded rather than forcing unsupported relocation conversions. The resulting build is still hybrid: it depends on the original ROM and remaining delinked objects. No clean-room C-only reconstruction or independent Windows build was tested.
