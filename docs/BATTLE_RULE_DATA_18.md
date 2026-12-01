# Battle-rule data — checkpoint 18

## Scope

This checkpoint moves 4,940 initialized bytes from overlay 000 symbolic assembly to 25 typed C source units. The original 100% ARM9 source linkage and retail ROM equality remain. ARM7, the embedded Wi-Fi utility and cartridge assets are outside the port-preparation scope and are unchanged. This is not a native port or a claim that every field has been understood.

## Reading the source

- [`include/battle_rule_data.h`](../include/battle_rule_data.h): physical unit record, fixed-width fields, table dimensions and shared declarations. Use these names for new native-facing work rather than repeating hard-coded offsets.
- [`src/auto/battle_data_unit_kind_records.c`](../src/auto/battle_data_unit_kind_records.c): all 27 records (kind 0 is the empty sentinel). Each row has comments identifying fields and primary/secondary damage arrays. Only unit names established in existing headers have been assigned; other rows retain their kind numbers and localized text IDs.
- [`data_c_reconstruction_18.json`](data_c_reconstruction_18.json): exact addresses and sizes of all 25 source units, explanations of the terrain tables and preserved aliases.
- [`reference_data_18/battle_tables_original.s`](reference_data_18/battle_tables_original.s): superseded symbolic layout, retained outside `src/` for review.
- [`data_symbol_index_18.tsv`](data_symbol_index_18.tsv): updated source locations for data symbols. The byte column is the legacy ELF symbol extent, not necessarily the size of a complete C array or logical object.

## UnitKindRecord physical layout

The base is `gUnitKindStats` at `0x021B5BFC` in the USA overlay 000. There are 27 records of 0x70 bytes (3,024 bytes total), ending immediately before `gRecordRankTable` at `0x021B67CC`. `GetUnitKindBuildCost`, `GetUnitKindMoveType`, `GetWeaponDamagePercent`, `DrawLocalizedTextToTilemap` and the load/drop/supply checks establish the fields. The four-byte name is a localized text ID, not a host string pointer. Costs are the raw retail values; no conversion to displayed funds is asserted here.

| Offset | C field | Width/interpretation |
|---|---|---|
| 0x00 | `nameTextId` | u32 localized text ID |
| 0x04 | `buildCost` | u16 retail cost |
| 0x06 | `unknown06` | u16 unresolved |
| 0x08 | `moveRange`, `maxAmmo` | two bytes |
| 0x0A | `unknown0A` | two unresolved bytes |
| 0x0C | `minAttackRange`, `maxAttackRange`, `maxFuel`, `infiniteAmmo` | four bytes |
| 0x10 | `unitClass`, `unknown11`, `movementType`, `capabilityFlags` | four bytes; movement type indexes a 32-byte cost row |
| 0x14 | `aiRole`, `unknown15` | three bytes |
| 0x17 | `damagePercent[2][32]` | weapon index then target damage row, not necessarily raw unit kind |
| 0x57 | `unknown57` | one byte; not included in either 32-entry damage row |
| 0x58 | `propertyMask` | DS-width pointer to a terrain-indexed mask |
| 0x5C | `terrainFuelCost` | DS-width pointer to per-terrain fuel costs |
| 0x60 | `cargoCapacity`, `loadClass`, `loadMask[7]` | nine bytes |
| 0x69 | `canSupply`, `canBeSupplied`, `unknown6B`, `saveFixupFlag`, `statusTile` | five bytes |
| 0x6E | `spriteVariants[2]` | two bytes |

Use the two damage rows with the same target-row remapping as the game (`GetDamageTargetIndex`, `GetSubmergedDamageRow`). Do not assume the target row is always the target unit's kind. Some records point to the BSS symbol `data_ov000_021df5c0` as their fuel table. Its runtime initialization remains to be investigated. Do not substitute zero values permanently just because BSS starts zero-filled.

The older `UNIT_KIND_STATS_*` macros in `common.h` and `ov000_ai.h` have inconsistent base conventions. Some existing code starts from `gUnitKindBuildCosts` (+4), other code starts at `gUnitKindStats` (+0). For example the physical fuel pointer is +0x5C, while the `0x58` macro is consistent with the +4 cost alias. The older `0x56` macro has not been validated. The physical typed layout is verified here; old callers have not been globally rewritten, and macro numeric values are intentionally unchanged.

## Terrain and movement

The terrain arrays have 32 entries, indexed by the low five bits of the tile byte. `gTerrainDefenseStars` contains the defense rating; `gPropertyIncomeKinds` is the mask tested when awarding income; `gProductionSiteTerrain` and `gTerrainPropertyType` identify production sites and their categories. `gTerrainPropertyFlags` is distinct from `gTerrainIsProperty` (the latter includes a missile-silo entry). Despite its legacy name, `gUnitProductionTerrain` is tested by `CanDropCarriedUnit` for carriers of movement type 7; it is not the same as the production-site mask.

The four 320-byte movement-cost tables are `data_ov000_021b56e0`, `data_ov000_021b5820`, `data_ov000_021b5960`, `data_ov000_021b5aa0`. They are now signed `s8[10][32]` matrices. `LoadUnitMovementCosts` and `CanDropCarriedUnit` establish movement type as row, terrain as column and -1 as blocked. Exact weather/army variant identities still require tracing the per-army table at `gMovementCostTable` and `GetPlayerArmyVariant`. The last two rows are retained even when entirely blocked. Do not assign a weather name based only on similarity to another table.

The nineteen 32-byte terrain arrays have individual descriptions; some remain address-named because their full meaning is not yet established. `gUnitKindTargetClass` has 28 entries, distinct from the 27-record stats array. Preserve the final extra byte. New code must not assume all such tables have equal lengths.

## Legacy symbol preservation

The original object partitions the array into 29 symbol extents, not 27 independent records. `gUnitKindInfo` is at +0x70 (record 1), and the misleadingly named `gAiTargetValueTable` is at +0x300 (record 6 +0x60). Both are aliases, not independent allocations. The 28 interior symbol addresses and legacy extents must remain for existing callers and relocation checks.

The opt-in `file_data_aliases.json` manifest and `tools/export_data_aliases.py` append ELF symbol/string metadata to the CodeWarrior-generated data object. The original legacy base extent of 4 bytes is also restored in the ELF symbol table because the old linker rejects overlapping extents. The actual compiler-emitted C array still occupies 3,024 bytes. The tool checks that the legacy extents exactly partition the full array. It does not alter allocated bytes, pointer relocations or their addends and does not read a ROM or original delinked object at build time. Both `tools/configure.py` (Ninja) and `tools/build_clean.py` support this opt-in manifest. The normal Ninja alias-producing rule was executed successfully in a separate directory. The full integrated verification used the checked-in clean layout and incrementally rebuilt data objects.

## Native-port use and limits

Use normal C field access: `gUnitKindStats[kind].moveRange`, `.buildCost`, `.damagePercent[weapon][targetRow]`. On a 64-bit host the two pointers naturally grow; **do not** reuse the retail 112-byte stride or serialize the host struct as DS memory. A host memory model must handle those pointers explicitly. `tools/test_battle_rule_data.py` compiles the actual new C data with a host compiler, checks layout invariants supported by the host and selected values/relationships, and provides a test-only stand-in for the land fuel-table BSS. This is a smoke test, not a gameplay or runtime initialization test.

## Next work

1. Recover CO/army records and their movement-table selectors, including weather rules.
2. Recover the CO-zone bonus records and unit eligibility flags.
3. Convert map headers, property records, AI group records and save data into explicit fixed-width types.
4. Migrate callers from legacy address aliases to shared type-safe interfaces, checking compiler output and retail ROM equality each time.
5. Resolve unknown fields using actual callers and compare behavior, without inventing names or interpreting unknown bytes as padding.
