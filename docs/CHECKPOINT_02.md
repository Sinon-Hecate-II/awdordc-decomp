# YW2E checkpoint 02 — verified mixed reconstruction

## Verified result

`ninja verify_link` completed successfully with ds-decomp 0.12.1, Wibo 1.2.0 and the supplied CodeWarrior collection. Both ROM files were exactly 67,108,864 bytes, with identical SHA-256:

`aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`

ARM9 main, ITCM, DTCM, overlays 0–11, and ds-decomp's linked-symbol address check all passed. `verified_link_units.json` enumerates the 104 completed source units (103 code, one data); 301,792 bytes of original .text ranges and 96 bytes of DTCM .data are replaced by compiler outputs. The archived function inventory counts 1,898 functions in these code units. This is linked coverage, not a new global objdiff score. Remaining code/data still use original delinked fallback objects. The ROM, compiler executables, and reference repositories are excluded from this source-only checkpoint.

## Fixes

- Enabled 102 additional source units including one data unit, after fresh compilation and repeated module/hash/symbol checks. Excluded candidates with reordered functions, mismatching local rodata, or unresolved ITCM table.
- `ov000_021743F0.c`: turn timer references `Divide`, `gMapConfig`, `gSpriteDesc32x8`, `gSpriteDesc8x8`, matching original relocations. `ov000_021AA3FC.c`: `IsCellVisibleToCurrentTeam`, `IsSameTeam`, `gAreaEffectCallbacks` replace misleading names; exact original relocation targets verified.
- `ov010_0222A9DC.c`: `Ov010Online_DismissNetError` now calls `ClearNetErrorVeneer` at 0x02228320 rather than `ClearNetError`. Original call at 0x0222b9a0; the prior ROM differed in three bytes there.
- `dtcm_sprite_descriptors.c`: C definitions of 12 eight-byte sprite descriptors, derived from OAM shape/size fields, covering 0x027e005c–0x027e00bc. CodeWarrior's placement of independent initialized objects requires the specified declaration order. Original gap split; linked DTCM and all consumers verified.
- Runtime ABI symbols standardized: `U64Divide` -> `_ll_udiv` (0x02072088), `.L_02072094` -> `_ull_mod` (shared interior entry), `U32DivideRem` -> `_u32_div_f` (0x020722fc), `RuntimeDoubleAdd` -> `_dadd`, `RuntimeDoubleSubtract` -> `_dsub`; `func_020705dc` -> `_dflt` (signed int to double), `func_02071148` -> `_dgr` (double greater-than), `func_020711e0` -> `_dleq` (double less-than-or-equal). Original call relocations in the timer, networking, MAC display, radix formatter and power implementation establish the targets. The radix formatter uses unsigned division of its magnitude, so compiler-generated calls use `_u32_div_f` rather than `_s32_div_f`. These names do not claim that the runtime helper bodies are complete: those still fall back to originals.
- `data_020f522c` -> `gMD5PaddingStart`: original byte 0x80; original relocation from MD5Final at 0x0200c610, and source passes its address to MD5Update for one byte. `func_020720d0` -> `RuntimeMultiply64`: UMULL and two MLA instructions compute the low 64 bits of the product from two register pairs.
- Resolved conflicting declarations in MD5Final and AllocSocketObject; both affected units now compile, but neither is enrolled as complete. No claim of matching their functions.
- `configure.py`: module verification depends on generated ROM configuration rather than merely the linked ELF, avoiding a parallel-build race that could check stale extracted module files.

## Reference evidence

- Advance Wars Dual Strike mainline: `config/AWRE/arm9/symbols.txt`, `config/AWRE/asm_functions.txt`, hardware division sources. Confirms ABI naming and identifies runtime shared-entry/flag-sensitive helpers that cannot safely be treated as ordinary C functions.
- Super Mario 64 DS: `src/_ll_udiv.c`, `src/_ull_mod.c`, `src/_s32_div_f.c`, `config/arm9/itcm/symbols.txt`, `src/engine/fx/FX_mtx43.c`. Confirms shared quotient/remainder runtime structure and provides SDK naming references. Do not transfer addresses across games.
- Kingdom Hearts Re:coded: `README.md`, `src/itcm/library_nitro_fx`, `src/arm9/library_msl_c` provide fixed-point SDK and runtime references, and the project's distinction between matched C, verified library code and reconstructed data is a useful model for tracking progress. No cross-game source copied into Days of Ruin.

## Remaining limitations / next targets

The all-source compilation sweep was interrupted by the execution time limit. The two observed compiler errors were corrected and the affected objects compiled separately. The complete set of unlinked source units has not been freshly compiled, so no new global match percentage is claimed. Focus on the remaining link candidates: the ITCM animation-state table referenced by `Update3DSpriteState`; function ordering in `main_020AD4A0`, `main_020AD594`, `main_020C5D0C`, `ov000_0218A9AC`; local rodata ownership in `ov001_0217FB68`; then further gap data, SDK/runtime stubs and unfinished game functions. Do not blindly enable 100% objdiff units, because relocations and object ordering can differ even when fuzzy/function matches are 100%.

## Build commands

Apply this source-only checkpoint onto the original working tree (keep the original ROM locally in `extract/baserom.nds`). Regenerate Ninja and run:

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/mwccarm --wibo /path/to/wibo
ninja verify_link
ninja -k 0 all_source
ninja objdiff.json
objdiff-cli report generate -o report.json
```

For strict full-ROM equality, also compare `sha256sum extract/baserom.nds build/yw2e/yw2e.nds` or `cmp extract/baserom.nds build/yw2e/yw2e.nds`. A fresh complete report requires all comparison objects to compile. The 104 verified source objects do not require completion of the other sources for `verify_link`.
