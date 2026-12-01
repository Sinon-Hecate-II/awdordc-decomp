# Checkpoint 09 — complete tracked data-layout linkage

| Measure | Checkpoint 08 | Checkpoint 09 |
|---|---:|---:|
| C/C++-linked functions | 9,151 | 9,151 |
| Assembly-linked functions | 1,002 | 1,002 |
| Source-linked functions | 10,153 | 10,153 |
| Data bytes linked (including BSS) | 527,924 | 1,035,416 |
| Data coverage | 50.99% | 100.00% |
| Source-linked objects | 1,935 | 2,056 |
| Original-object fallbacks | 137 | 44 |

All 121 new source units reconstruct 507,492 bytes: 322,516 initialised `.data`, 63,812 `.rodata`, 121,140 `.bss` and 24 `.ctor`. The cumulative data inventory is 651,744 bytes `.data`, 93,868 `.rodata`, 289,568 `.bss`, 24 `.ctor` and 212 bytes of ITCM callback data stored in `.text`. The C/C++ data contribution remains 171,784 bytes; assembly data layouts account for 863,632 bytes. These are source layout coverage figures, not fully understood C types.

The new data contains 5,901 original symbolic relocation entries and preserves the original symbols. The final DTCM table uses an interior symbol alias to preserve an odd-address label without splitting a 32-bit callback pointer. Constructor pointer tables are linked from source while their startup code stays on the original fallback. No function implementation or compiler assignment was changed.

## Verification

The initial 116 new layouts passed a full ROM build with unchanged code represented by original objects. The subsequent cumulative data-only test included all 281 source-linked data objects and passed. Finally, all 1,775 previously source-linked code objects were freshly compiled, the full configuration restored, and the integrated build passed strict byte equality and original symbol checks. Both ROMs are exactly 67,108,864 bytes with SHA-256 `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. See `verification_09.txt`, `compilation_09.txt` and `verification_09_data_only.txt`. Existing secure-area checksum normalization and linker warnings regarding inconsistent TextState definitions remain. No Windows build or runtime gameplay test was performed.

The final inventory shows 44 original-object fallbacks: 68,596 bytes of `.text` and 1,144 bytes of `.init`, 69,740 allocated bytes in total. This actual allocated-section figure differs from the prior objdiff-adjusted code metric (67,606 remaining bytes); the latter uses a different counting scope and should not be conflated with ELF section extents. Function counts and the previous mixed-language fuzzy score (98.315765%) are inherited from checkpoint 08, not freshly recalculated; no code changed. Unlinked C drafts were not recompiled.

## Documentation

- [Data layout guide](DATA_LAYOUTS_09.md): subsystem explanations and ranges.
- `data_link_units_09.json`: new data object manifest.
- `data_symbol_index_09.tsv`: searchable symbol index.
- `remaining_units_09.json`: actual remaining code fallback objects.
- `verified_link_units.json`: cumulative linked source object inventory.

The scope is the tracked ARM9 main, ITCM, DTCM and all 12 overlays, not ARM7 or filesystem assets. The next data task is semantic structure recovery and conversion to C where practical; 100% data layout linkage is not 100% high-level decompilation.
