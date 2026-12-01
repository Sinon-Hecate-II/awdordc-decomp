# YW2E checkpoint 03 — strict byte-identical mixed reconstruction

## Verification

`ninja verify_link` succeeded; ARM9 main, ITCM, DTCM, overlays 0–11 and linked symbol addresses passed. The original and rebuilt ROM each contain 67,108,864 bytes. Independent `cmp` returned 0. Both SHA-256 hashes are `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`.

`ninja -k 0 all_source objdiff.json` completed successfully and all 550 source files have compiled objects. This is an incremental build, not a fresh-from-empty-tree rebuild. `objdiff-cli report generate` produced the included `objdiff_report_03.json`. The 126 linked C objects were counted independently from the generated linker object list; unlinked objects remain original delinks. The existing header normalization restores the original encrypted secure-area checksum only if the secure-area bytes match, and recalculates header CRC. Module checks and independent strict ROM comparison pass.

`tools/same.py --strict` is now used by Ninja's ROM check; unlike its legacy mode, it rejects differences in trailing padding and prints length and SHA-256 on success. A negative padding test returned exit 1 and produced no success stamp. `verify_link` requests ROM, module and symbol checks. Compiler versions are preserved per source in `file_compilers.json` (13 variants total, see `compiler_usage_03.json`). Split files inherit their original unit's compiler setting.

## Coverage

| Metric | Linked/matched | Total | Remaining |
|---|---:|---:|---:|
| Source functions linked | 2,062 | 10,500 | 8,438 |
| Code bytes linked | 315,720 | 1,867,478 | 1,551,758 |
| Data bytes linked | 976 | 1,035,416 | 1,034,440 |
| C/C++ source files linked | 126 | 550 | 424 |
| Exact function matches (normalized) | 9,347 | 10,500 | 1,153 |
| Exact code matches (normalized) | 1,165,314 | 1,867,478 | 702,164 |

Objdiff reports 96.23346% fuzzy similarity. Its raw measures count the 212-byte dispatch table as a code symbol because it is in ITCM `.text`: 10,501 function symbols, 9,348 matched, 1,867,690 code bytes and 1,165,526 matched code bytes. For semantic coverage, subtract the table from those code/function counts and add its bytes to the data count. The reported data total includes BSS; the adjusted data total is not a count of physical ROM asset bytes. Fuzzy similarity is the raw tool score, not a byte coverage ratio. Do not compare the archived higher fuzzy score as if it were a fresh measurement. The raw report is provided unaltered for inspection.

## Changes

- Music records (`gRecordTracks`, 612 bytes), `gScriptSoundIds` (32 bytes), MD5 padding (4 bytes), and four map background extension strings (20 bytes) reconstructed from their original layouts.
- ITCM animation dispatch table `g3DSpriteStateHandlers` at 0x01ffa068–0x01ffa13c: 53 symbolic references to named animation handlers, including repeated entries, in original order. Kept in `.text` with the CodeWarrior section pragma documented in Dual Strike's reference headers. Added explicit load relocations for the table entries and the consuming literal at 0x01ffa1e8. Both neighboring ITCM code ranges are compiled using their original 2.0/sp1p6 configuration.
- Restored original function placement for records and map menus and AI code by splitting affected source units; preserved assigned compiler versions. Reordered the capture, missile and attack eligibility functions before the other map commands in `main_020C5D0C.c`, preserving their original link order.
- Changed the option-page fade duration in `ov001_0217FB68.c` from a local const object to an enum constant to avoid an unwanted four-byte `.rodata` emission. The full overlay and ROM pass verification.
- Fixed remaining conflicting source declarations discovered in the compilation sweep. Compilation alone does not imply a match. No other original fallback units are promoted solely on fuzzy similarity.

## Next targets

Prioritize additional original `.rodata`, `.data` and BSS gaps and the partially matched source units. Preserve symbolic relocations, exact layout and per-source compiler settings. Rebuild and compare after each promotion batch. Remaining original code and data are required; the source archive does not contain the retail ROM, extracted assets, proprietary compilers or reference repositories. ARM7 and the rest of the original ROM are retained by the rebuild pipeline; the coverage statistics describe ARM9 configured units, not an independent reconstruction of the entire DS game.

## Reproduce

Use the original ROM locally at `extract/baserom.nds`, then:

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/mwccarm --wibo /path/to/wibo
ninja -k 0 all_source objdiff.json
ninja verify_link
objdiff-cli report generate -o report.json
cmp extract/baserom.nds build/yw2e/yw2e.nds
sha256sum extract/baserom.nds build/yw2e/yw2e.nds
```

Apply the source-only archive to the working tree, keeping local original ROM and tools. Use a fresh source directory or remove the superseded `src/auto/main_020AD4A0.c`, `src/auto/main_020AD594.c`, and `src/auto/ov000_0218A9AC.c` when updating an older working tree; they were replaced by split source files and must not be left alongside them. Regenerate Ninja after updating.
