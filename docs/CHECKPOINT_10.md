# Checkpoint 10 — complete tracked ARM9 source linkage

The final 44 original-object fallback units have been replaced by symbolic ARM/Thumb assembly, comprising 69,740 allocated code-section bytes, 346 ELF function symbols and 1,540 symbolic relocations. The complete build links 2,100 source objects and **zero original delinked objects**. All original C drafts are retained, with unchanged CodeWarrior compiler assignments.

| Measure | Checkpoint 09 | Checkpoint 10 |
|---|---:|---:|
| C/C++ function symbols | 9,151 | 9,151 |
| Assembly function symbols | 1,003 (recounted) | 1,349 |
| Total source-linked function symbols | 10,154 (recounted) | 10,500 |
| Source-linked data (including BSS) | 1,035,416 B | 1,035,416 B |
| Original-object fallbacks | 44 | 0 |
| Source-linked objects | 2,056 | 2,100 |

The checkpoint 09 published inventory undercounted one existing assembly function. This checkpoint recounts every original ELF function symbol, rather than adding the old reported totals. Allocated code sections total 1,869,856 bytes, including 212 bytes of previously classified ITCM table data and some embedded constants/padding. The inventory's code-only figure is 1,869,612 bytes (1,144,940 C/C++ and 724,672 assembly); it excludes separately tracked data. These section-based counts are distinct from the earlier objdiff-adjusted code-byte denominator. No new fuzzy report was generated; the last report (98.315765%) used the checkpoint 08 comparison scope. Full binary equality and linkage coverage are independently established.

## Verification

All new assembly objects were compiled and compared for section lengths, nonrelocated bytes and each relocation's type, target and explicit addend. The final integrated build passed ARM9, ITCM, DTCM and all 12 overlay checks, original symbol-address checks, strict ROM verification and an independent `cmp` and SHA-256 comparison. Both ROMs are 67,108,864 bytes with SHA-256 `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. See `verification_10.txt`. The build was incremental: all 44 new objects were freshly assembled; previously verified linked objects were reused. Secure-area checksum normalization remains enabled; the final normalized output is compared in full. Existing linker warnings about inconsistent TextState declarations remain. No new Windows or gameplay testing was performed.

## Scope and limitations

100% linkage refers to the tracked ARM9 decompilation. Assembly is not proof of human-understood C; most new units are interim assembly generated from original disassembly, with exact encodings where needed. The secure-area wrappers also preserve unclassified padding and the startup unit preserves its embedded build metadata. Original ROM inputs are still required for assets, ARM7, cartridge metadata, comparison objects and verification; they are not included in the checkpoint. The data coverage is 100% by source layout, not fully typed C data. Remaining work is high-level matching, data structures, semantic naming and source organization rather than eliminating ARM9 original linker inputs.
