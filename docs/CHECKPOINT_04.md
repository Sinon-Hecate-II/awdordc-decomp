# YW2E checkpoint 04 — 3,182 verified source functions linked

## Verification

`ninja -j 5 -k 0 verify_link` completed with exit 0. All ARM9 modules (main, ITCM, DTCM and overlays 0–11) and symbol addresses passed. Independent `cmp` returned 0; the original and rebuilt ROM are both 67,108,864 bytes, SHA-256 `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. Existing secure-area checksum normalization is unchanged. `ninja -j 5 -k 0 all_source objdiff.json` completed with exit 0: all 623 C/C++ source files have compiled objects. This was an incremental build, with all new source units freshly compiled, not a from-empty-tree build. See `verification_04.txt`.

| Metric | Linked/matched | Total | Remaining |
|---|---:|---:|---:|
| Functions linked | 3,182 | 10,500 | 7,318 |
| Code bytes linked | 388,752 | 1,867,478 | 1,478,726 |
| Data bytes linked | 976 | 1,035,416 | 1,034,440 |
| C/C++ source objects linked | 181 | 623 | 442 |
| Exact function matches (normalized) | 9,347 | 10,500 | 1,153 |
| Exact code matches (normalized) | 1,165,314 | 1,867,478 | 702,164 |

Fresh objdiff fuzzy similarity: 96.233444%. Exact matching is distinct from actual linking. As in checkpoint 03, the raw report counts the 212-byte ITCM dispatch table as one code symbol; normalized coverage moves it into data. The data denominator includes BSS. These metrics cover configured ARM9 units, not ARM7 or retail assets.

## Changes

- Split 22 partially matching original C translation units into 95 address-contiguous source fragments, retaining original function implementations, includes, declarations and compiler pragmas. Out-of-fragment function definitions become declarations; some explanatory comments are repeated across fragments as a result.
- Promoted 55 new source fragments containing 1,120 functions and 73,032 bytes of code. Each new fragment has 100% fuzzy match and all functions match exactly in the fresh objdiff report. Candidate screening also checked function sizes, non-relocated bytes, relocation type, addend and target names, and code ordering. The final full-ROM check is the authoritative acceptance gate.
- The remaining 40 fragments compile but still use original delinked objects for ROM linkage. One additional unit (`main_020A67FC.c`) was restored unchanged after its K&R declaration prevented safe automatic splitting. A nested-call parsing issue in the overlay 11 split was corrected before verification.
- Preserved all 13 configured compiler variants and inherited each original file's assignment when splitting. See `compiler_usage_04.json` and `split_units_04.json`.
- Updated the actual linked-object inventory; no original source units from checkpoint 03 were dropped from linkage. No new data units or semantic symbol renames are claimed in this checkpoint.

## Reproduce

Extract this checkpoint into a fresh source directory; do not overlay the 22 superseded source files onto an existing checkout. Supply the original YW2E ROM at `extract/baserom.nds` and your local compiler/DSD/Wibo paths.

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/mwccarm --wibo /path/to/wibo
ninja -k 0 all_source objdiff.json
ninja verify_link
objdiff-cli report generate -o report.json
cmp extract/baserom.nds build/yw2e/yw2e.nds
sha256sum extract/baserom.nds build/yw2e/yw2e.nds
```

Remaining original delinked objects are still required. The archive contains source/configuration/documentation only, not the ROM, extracted binaries, or proprietary tools. The 3,000-function target is met; future work should continue promoting matching fragments, fixing their nonmatching neighbors and reconstructing data sections.
