# YW2E checkpoint 01 — symbol recovery and staged C linkage

Status: source edits and archived-object checks completed; **fresh compilation and final ROM verification are pending**. Do not publish a new matching percentage from this checkpoint.

## Baseline (archived `.decomp-wtf/report.json`)

- Fuzzy match: 96.24844%; exact matched functions: 9,353 / 10,500 (89.076195%).
- Exact matched code: 1,166,674 / 1,867,478 bytes (62.473236%).
- 544 units: 531 C/C++ comparison units and 13 automatically generated gap objects. None was marked complete. `build/yw2e/objects.txt` pointed entirely at original delinked objects. 112 source units had all three archived matching metrics at 100%; this is a candidate pool, not proof of link readiness.

## Changes

- `docs/symbol_changes.json` records 17 canonical names, evidence, 247 file/symbol substitutions (664 occurrences across 84 C/header files), and a deferred comment-only alias. Symbol kind, address, size and module are preserved. Existing canonical names are reused when supported by the original object's symbol table and unique address mapping; unqualified overlapping overlay addresses are not guessed.
- Recovered names cover startup memory initialization, fixed-point 4x3 matrix operations and vector normalization, sine/cosine table slices, and texture VRAM mapping fields.
- `MTX_Scale43` is now explicitly compiled as Thumb, consistent with its original symbol and instruction stream, and has the void return type used by its callers. Added a declaration for `Vec3Normalize`.
- Two original text-only units are marked `complete` so ds-decomp will request the compiled C object rather than the original object. This is an initial, **unverified enrollment**, not a claim that the new ROM has been built. Existing data remains in the original gap objects; this connects compiled consumers to that data without duplicating it or changing addresses.

| Source unit | Archived code check | Original data targets |
|---|---|---|
| `src/auto/main_020AD74C.c` | 64 bytes; only three branch relocation placeholders differ; all 4 relocation names/types/addends/offsets match | `gScreenTransition` (0x0215c428, main BSS) |
| `src/auto/ov003_022066A8.c` | 48 bytes identical when compiled text sections are concatenated; 3 ABS32 relocations match after accounting for section offsets | `gUnitListRowGroups` (0x0220f21d), `gUnitListLayouts` (0x0220f238), `gMenuLayoutField01s` (0x0220f239), all in overlay 3's original data gap |

The original and archived compiled objects exported the same relevant function names, and their data targets exist as global object symbols in `_dsd_gap@main_4.o` and `_dsd_gap@ov003_2.o`. The source of the two enrolled units was not changed in this pass. Linked ordering, alignment and the final ROM must still be checked with the real toolchain. If either enrollment fails, remove its single `complete` line from the corresponding delinks file and regenerate the build; do not revert the unrelated symbol improvements.

- `tools/configure.py` uses platform-appropriate shell quoting and exposes `ninja verify_link` to check the ROM, original module hashes and the final ELF symbol table. Requires a ds-decomp version with `check symbols` support. The old Windows-generated build files must be regenerated.

## Next build

The input archive supplied original ROM, original objects, compiled objects and disassembly. No need to supply those again. This source-only checkpoint intentionally omits the ROM, extracted data, compiled objects, and caches. Keep the existing original checkout and apply the source/config/tool changes from this checkpoint. In Linux, install Ninja and Python (already available in the analysis environment), then supply:

- `dsd` Linux x86_64 executable (preferably the same version used by the original project).
- `wibo` Linux x86_64 executable.
- CodeWarrior for DS compiler directory with matching executables and any required legitimately obtained license. Default linker: `2.0/sp1p5/mwldarm.exe`. The full build needs `mwccarm.exe` for `1.2/sp4`, `2.0/base`, `2.0/sp1`, `2.0/sp1p2`, `2.0/sp1p5`, `2.0/sp1p6`, `2.0/sp1p7`, `2.0/sp2`, `2.0/sp2p2`, `2.0/sp2p3`, `2.0/sp2p4`, `dsi/1.1`, `dsi/1.2p1`.

```sh
python3 tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/codewarrior --wibo /path/to/wibo
ninja -k 0 all_source
ninja verify_link
```

Before accepting an enrollment, inspect the regenerated `build/yw2e/objects.txt` to confirm the two C objects are actually linked. Verify modules and ROM byte-for-byte and check the linked symbol addresses. If verification fails, isolate one unit at a time. Use fresh objdiff results for progress; do not count intentional retail no-op stubs as unfinished just because they are empty. The 13 gap objects still require ownership analysis and eventual data reconstruction. Preserve overlapping overlay addresses, interior labels in tables, `.init`/`.ctor` ordering, BSS alignment, and relocations/addends.

## Reference projects

- https://github.com/sturmds/advance-wars-dual-strike-decomp — related game code and naming.
- https://github.com/Yokimitsuro/khdays-port — SDK, platform and audio behavior reference.
- https://github.com/AetiasHax/ds-decomp/blob/main/docs/delinks.md — `complete` file option.

The public repository pages were accessible via web lookup, but the Linux container could not resolve GitHub for `git clone` / `git ls-remote`; no cross-project code or symbol names were imported as verified matches. A source ZIP for each reference project would enable local comparison and signature analysis. Existing naming decisions use the supplied Days of Ruin disassembly/relocation information, not guessed cross-game equivalence.
