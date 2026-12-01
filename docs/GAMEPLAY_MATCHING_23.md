# Checkpoint 23 — AI unit order and battle readability

## Verified active change

`MoveSelectedAiUnitLast` (ov000, 0x0219CDF4, 156 bytes) now compiles from C using CodeWarrior 2.0/sp1p6, with the original `ScoreAiUnitsByProperty` assembly preserved as a separate 232-byte object. The C helper performs a stable move of the first selected unit ID to the end of the zero-terminated AI list. The old draft incremented its destination before storing the next ID and used scaled pointer arithmetic on the current map. The new code indexes the real 14-byte unit array at offset 0x59A4. It uses a partial map view, not a proposed native structure. The historical `s32` declaration for `IsUnitSelected` is retained in this translation unit for the verified ABI/compilation; the actual implementation returns a boolean byte (0 or 1). Normalize shared prototypes in a separately verified pass.

The declaration/initialization order is intentional for CodeWarrior register allocation. No compiled instructions have been patched to obtain the match. Both units score 100% in objdiff. The full linked retail image is unchanged.

## Inactive C drafts

- `ScoreAiUnitsByProperty`: use typed map unit records and named row-offset and terrain constants. Six score levels reflect production terrain and the two cargo-link bytes, as in the original assembly. Sort the parallel arrays best-first. Do not infer that all units are transports.
- `EnemyHasSeaUnit`: scan only active opposing players, from base+1 up to but excluding base+0x33, masking the kind byte before checking the naval flag. Friendly, allied, inactive and empty slots are ignored.

Both drafts compile and pass targeted host tests but have not been promoted: active assembly remains authoritative. The CopyMovePath and EnemyHasSeaUnit compiler trials yielded no exact C replacement. The isolated queue-helper trial succeeded after correcting declaration order; the final checked-in C was built normally through Ninja and verified separately.

## Readability

Twelve already matching battle/AI functions received specific explanatory comments, including GetCaptureTurnsLeft, ScoreAiUnitsByMoveRange, RunAiRole2CargoCaptureAction, IsKind12UnitRatioOk and FillUnitKindInfo. The movement-controller reset uses named offsets and state constant without altering access widths. All 12 edited active objects score 100% in the new comparison report. Unresolved function names remain in the review list rather than being falsely marked complete.

## Tests

Run `python tools/test_gameplay_23.py` for host tests of the actual source: stable queue movement (first, middle, last, absent, empty), naval scan team filters, packed unit kind and exclusive group bounds, and all six property/cargo scores. These tests are not emulator differential tests. Existing conflicting `UNIT_KIND_STATS_FUEL_COST` macros and TextState declarations remain; these were not changed in this focused checkpoint.

The incremental Linux link passed 15 module checks, symbol-address verification, independent full-ROM cmp and SHA-256 equality. All modified objects were freshly compiled, other previously verified objects were reused. Existing secure-area checksum normalization remains. Windows Ninja is regenerated with the explicit LLVM 17 path; all 4,722 comparison targets are present. Windows execution was not tested. Original PowerShell report scripts remain unchanged. Frozen clean-build manifest and LCF were refreshed from the verified link. ARM7 and the Wi-Fi utility are unchanged and remain outside scope.

## Progress

- 4,637 / 5,046 game-focused functions matching C (91.89457%); 409 candidates remain.
- Battle/AI overlay: 652 / 782 matching C; 130 candidates remain.
- 4,441 named and commented C bodies pass mechanical screening, up 11; 196 remain for review. This is not a semantic proof.
- All ARM9 tracked function and data linkage remains 100%; 9,376 C/C++ functions across the full ledger; 54 confirmed assembly retentions and 1 marker.
- 2,361 active objdiff units, fuzzy score 99.992516%, exact data matching 100%.

See `gameplay/progress.json`, `gameplay/gameplay_remaining.tsv`, `verification_23.txt`, and the updated ledger for evidence. The gameplay scope is provisional and does not exclude objects from the full matching build.
