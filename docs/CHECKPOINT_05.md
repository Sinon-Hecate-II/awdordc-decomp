# YW2E checkpoint 05 — 5,444 verified source functions linked

## Verification

`ninja -j 8 -k 0 verify_link` passed all module checks (main ARM9, ITCM, DTCM and 12 overlays) and symbol-address verification. Independent `cmp` and SHA-256 checks passed for all 67,108,864 bytes. SHA-256: `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`. Existing secure-area checksum normalization is unchanged. All 904 configured source files compiled via `ninja -j 8 -k 0 all_source objdiff.json` (incremental; every new fragment was freshly compiled). All 13 compiler variants were retained. See `verification_05.txt`, `compiler_usage_05.json` and `verified_link_units.json`.

| Metric | Linked/matched | Total | Remaining |
|---|---:|---:|---:|
| Functions linked | 5,444 | 10,500 | 5,056 |
| Code bytes linked | 612,712 | 1,867,478 | 1,254,766 |
| Data bytes linked | 21,924 | 1,035,416 | 1,013,492 |
| C/C++ source objects linked | 387 | 904 | 517 |
| Exact function matches (normalized) | 9,346 | 10,500 | 1,154 |
| Exact code matches (normalized) | 1,164,898 | 1,867,478 | 702,580 |

Fresh fuzzy match: 96.23303%. Raw objdiff counts the 212-byte ITCM callback table as one code symbol; normalized metrics classify it as data. Data includes BSS; 2,048 linked bytes are BSS, and 19,876 are initialized data (including the ITCM callback table). The denominator covers configured ARM9 modules, not ARM7 or retail assets. Code counts include literal pools/padding. Compared with checkpoint 04, overall fuzzy score decreased marginally, and normalized exact matches decreased by one function and 416 bytes of code; the linked coverage increase comes from enrolling already matching code, not completing those unmatched functions.

## Changes

- Split 73 incomplete translation units into 347 address-contiguous fragments, preserving existing implementations, declarations and compiler assignments. 197 new code fragments (2,262 functions, 223,960 code bytes) link from C. Each has 100% objdiff fuzzy match and exact function match. 150 new fragments still use original fallback objects. One nine-function candidate failed the final byte comparison and was returned to fallback. Added a missing `CreateSpriteObject` declaration to an overlay 6 fragment.
- Added four 4,096-byte Q12 sine/cosine arrays, generated mathematically from the 4096-angle circle. Corrected eight false data-as-pointer relocations in `relocs.txt`, confirmed against the original packed sine/cosine values. Split the arrays into separate source files to preserve linker ordering. Original bytes and symbol addresses remain unchanged.
- Added three sound data units (256-byte linear-volume attenuation table, 1,536-byte fractional-octave pitch table, and 724-byte channel amplitude table). The attenuation and amplitude arrays were compared with the supplied Kingdom Hearts Re:coded reference (`eu/src/data/sdk/gSndVolumeToDecibel.c`, `gSndDecibelToChannelVolume.c`); pitch values were calculated as round(65536*(2^(index/768)-1)) and compared with the original. All three have 100% data match. Added the `gSoundPitchTable` label at 0x020e9da0, separating it from the previous oversized voice volume symbol.
- Identified the DTCM 1 KiB sub and main OAM buffers by their assignments in `main_02082340.c`, renamed them to `gSubSpriteOamBuffer` and `gMainSpriteOamBuffer`, and added C BSS definitions at the original addresses. Both match exactly in objdiff; symbol and ROM checks pass.
- Nine newly linked data objects account for 20,948 additional bytes (18,900 initialized, 2,048 BSS). No raw ROM or extracted game asset is included.

## Reproduce

Extract into a fresh source directory; 73 previous source units were superseded. Supply your original USA YW2E ROM at `extract/baserom.nds` and tool paths.

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/mwccarm --wibo /path/to/wibo
ninja -k 0 all_source objdiff.json
ninja verify_link
objdiff-cli report generate -o report.json
cmp extract/baserom.nds build/yw2e/yw2e.nds
sha256sum extract/baserom.nds build/yw2e/yw2e.nds
```

Remaining original delinked objects are still necessary; this is a verified hybrid build, not a finished decompilation.
