# YW2E checkpoint 06 — 9,027 verified source functions linked

## Verification

`ninja -j 12 -k 0 verify_link` passed the complete ROM, all ARM9 modules (main, ITCM, DTCM and all 12 overlays) and symbol-address checks. Independent `cmp` and SHA-256 checks passed for all 67,108,864 ROM bytes. SHA-256: `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. Existing secure-area checksum normalization is retained. Each newly linked object was freshly compiled and independently compared with its delinked original, including instruction bytes, relocation type/target/addend and function ordering. No original code bytes were inserted into the new C source. This is an incremental verified hybrid build, not a full decompilation.

| Metric | Linked | Total | Remaining |
|---|---:|---:|---:|
| Functions | 9,027 | 10,500 | 1,473 |
| Code bytes | 1,137,520 | 1,867,478 | 729,958 |
| Data bytes (including BSS) | 21,924 | 1,035,416 | 1,013,492 |
| Source objects | 1,027 | 1,804 | 777 |

## Changes

- Split 281 incomplete translation units into 1,179 address-contiguous fragments, preserving C implementations, headers, pragmas and compiler assignments. Old-style parameter declarations are preserved in retained definitions; omitted old-style definitions are replaced with non-prototype declarations. Missing function bodies stay on the original-object fallback.
- Enrolled 640 code fragments, covering 3,583 additional functions and 524,808 additional code bytes. Every enrolled fragment passes the independent comparison and the actual final ROM check.
- Removed unused `gGpiInfoXorKey` static declarations from four linked fragments to prevent duplication of the original read-only data. Replaced a local constant mask in `DrawTimerDigits` with an equivalent enum to avoid an unnecessary read-only section. Both changes are verified against original instructions. `DestroyArray` remains on the fallback path because its compiler emitted extra exception metadata and data.
- All 13 CodeWarrior versions remain configured. Compiler inheritance was checked for every split fragment against its original unit.
- No additional data coverage is claimed in this checkpoint; 21,924 bytes remain linked, including 2,048 bytes of BSS and the 212-byte ITCM callback table. Code coverage counts original section ranges, including pools and padding. The denominator covers configured ARM9 modules, not ARM7 or retail assets.
- The initial 3,584-function candidate link failed due to the extra compiler-generated data and exception sections; the corrected 3,583-function batch passed. No failed candidate is counted as linked.

## Reproduction

Extract into a fresh directory: 281 old source units were superseded. Supply the matching USA YW2E ROM at `extract/baserom.nds` and the existing toolchain.

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/mwccarm --wibo /path/to/wibo
ninja -k 0 all_source objdiff.json
ninja verify_link
objdiff-cli report generate -o report.json
cmp extract/baserom.nds build/yw2e/yw2e.nds
sha256sum extract/baserom.nds build/yw2e/yw2e.nds
```

See `verified_link_units.json`, `split_units_06.json`, `compiler_usage_06.json` and `verification_06.txt` for the corresponding inventories and results. Original delinked fallback objects are still required for unfinished portions. No ROM, extracted assets, or proprietary compiler binaries are included.

## Fresh comparison report

All 1,804 configured source files compiled (`ninja -j 12 -k 0 all_source objdiff.json`, exit 0, incremental). Fresh `objdiff-cli report generate` succeeded; every complete unit reports 100% fuzzy match. Overall fuzzy match is 96.23306%. Normalizing the ITCM callback table as data rather than code gives 9,346/10,500 exactly matched functions (89.01%) and 1,164,898/1,867,478 exactly matched code bytes (62.38%). The exact-match counts are unchanged from checkpoint 05: this milestone promotes previously matching functions into the real link, rather than claiming those functions were newly decompiled.
