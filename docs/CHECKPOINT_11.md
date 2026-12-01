# Checkpoint 11 — matching C and source readability

| Measure | Checkpoint 10 | Checkpoint 11 |
|---|---:|---:|
| C/C++ function symbols | 9,151 | 9,167 |
| Assembly-side function symbols | 1,349 | 1,333 |
| Total source-linked function symbols | 10,500 | 10,500 |
| Source-linked data layout (including BSS) | 1,035,416 B | 1,035,416 B |
| Original-object fallbacks | 0 | 0 |
| Linked source objects | 2,100 | 2,100 |
| Source-linked C/C++ allocated code bytes | 1,144,940 | 1,148,476 |
| Mixed-language objdiff fuzzy match | 99.992546% | 99.992546% |

Sixteen C replacements (3,536 allocated code bytes) were compiled with their original compiler assignments and matched the original section sizes, nonrelocated bytes, global symbol offsets/sizes, and symbolic relocation targets/types/addends. Their assembly references have been moved outside `src/`. Eighteen canonical function names were updated across source and configuration; five use the CodeWarrior runtime ABI names. Twenty-nine retained assembly functions now have comments about behavior and matching constraints; recompiling the 27 affected files produced byte-identical object binaries. Five C drafts were corrected to use the canonical data symbols, but are still unlinked due to literal-pool layout differences.

The earlier 738 assembly/C draft pairs were compiled and audited. Individual optimiser-pragmas were tested on same-size mismatches; only exact results were retained. Alternate compiler versions were also tested against 140 selected short candidates, with no new exact result (some 1.2/sp4 compilation attempts failed). All existing compiler assignments are unchanged. The remaining drafts require further source work; the 44 multi-routine/low-level assembly units from checkpoint 10 were not individually re-decompiled this checkpoint. See `remaining_assembly_11.json`, `CLEANUP_GUIDE_11.md`, `symbol_renames_11.json` and `c_replacements_11.json`.

## Verification

The integrated incremental build used freshly compiled new C replacements and rebuilt renamed linked sources. ARM9, ITCM, DTCM, all 12 overlays and original symbol addresses passed. The complete 67,108,864-byte ROM passed strict comparison and independent `cmp`; SHA-256 of both original and rebuilt ROMs: `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. Existing secure-area checksum normalisation is retained. The comment-only assembly edits after this link were separately reassembled to identical object binaries. Unchanged linked objects were reused. The unlinked C drafts are not part of the verified ROM. Existing linker warnings about inconsistent TextState declarations remain. No Windows/gameplay testing was performed.

A fresh objdiff-cli 3.8.3 report (`objdiff_report_11.json`) confirms 99.992546% fuzzy match, 10,500/10,501 matched function-classified symbols, 1,867,458/1,867,690 matched code bytes, 1,035,204/1,035,204 matched data bytes and all 2,100 comparison units complete. The only reported mismatch is the same `BuildInfo` embedded data classification (232 bytes), not a binary mismatch. The source-linkage accounting counts 10,500 tracked ELF function symbols and 1,035,416 data bytes including the 212-byte ITCM callback table; it is intentionally different from objdiff's section classification. One of the assembly-side function symbols is a zero-size symbol within a data unit.

This checkpoint does not claim all source is human-readable or all remaining assembly can be represented in matching C. It is a verified incremental improvement.
