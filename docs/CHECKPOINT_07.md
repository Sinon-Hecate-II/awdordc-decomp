# Checkpoint 07 — 9,150 source-linked functions and 171,784 data bytes

This checkpoint is a verified hybrid build, not a finished decompilation. The remaining original delinked objects and retail assets are still required. All newly enrolled units are compiled from source and the full rebuilt USA YW2E ROM matches the original.

| Metric | Linked | Total | Remaining |
|---|---:|---:|---:|
| Functions | 9,150 | 10,500 | 1,350 |
| Code bytes | 1,144,852 | 1,867,478 | 722,626 |
| Data bytes including BSS | 171,784 | 1,035,416 | 863,632 |
| Linked source objects | 1,191 | 1,970 configured comparison units | 779 |

## Work completed

- 123 additional functions and 7,332 code bytes are source-linked. 27 new code objects include corrected WFC, palette, unit-kind and menu veneer references and previously matching local-link/online/voice-chat functions.
- 137 additional data objects: 139,044 B of BSS, 10,496 B of read-only tables, 320 B of initialised data. The BSS declarations recreate verified storage extents, not complete typed structures. AES/MD5/ASCII tables are independently derived and byte-checked.
- Six canonical data symbols renamed to `gAesTd0` through `gAesTd3`, `gAesInvSbox` and `gAsciiUpper` with original addresses preserved.
- All 13 compiler versions remain configured. New split fragments inherit their parent source's compiler.
- New developer documentation covers the architecture, matching workflow, data catalog and function guide. See [docs index](README.md).

## Verification and comparison

All 1,191 complete comparison units report 100% fuzzy matching. The fresh overall fuzzy score is 96.23306%; exact function matches are 9,346/10,500 and exact code bytes are 1,164,898/1,867,478 after excluding the 212-byte ITCM callback table from the report's code/function totals and treating it as data. 196 exact-matching functions remain unlinked by this accounting. 1,154 functions are not yet exactly matched. All 1,972 source files compile, of which 1,970 have configured comparison units. The report includes 101 original-only gaps in addition to the 1,970 configured source units.

The full ROM comparison, module checks and original symbol-address checks passed. SHA-256 of each 67,108,864-byte ROM: `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. Incremental build with fresh compilation of new/changed units and the existing secure-area checksum normalization. The source comparison report alone is not used to prove actual linkage.

## Rejected work / limitations

Five split candidate objects stay on original fallback: four emit duplicate C++ interrupt guard destructors and one emits exception metadata. Nine unsuccessful experimental source edits were reverted. The remaining matched-but-unlinked functions need relocation, section ordering, or compiler-generated helper fixes. Human-readable names and source comments are reverse-engineering interpretations, and not all fields or functions are fully understood.

Use a fresh directory when extracting: older source files were superseded by new fragments. See [matching workflow](MATCHING.md) for reproduction. No ROM, extracted assets, or proprietary toolchain is packaged.
