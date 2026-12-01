# Battle system and game data

Start with [`battle_map.h`](../include/battle_map.h), [`battle_rule_data.h`](../include/battle_rule_data.h), [`ov000_ai.h`](../include/ov000_ai.h) and [`ov000_unit_move.h`](../include/ov000_unit_move.h). Unit-kind records are defined in [`battle_data_unit_kind_records.c`](../src/auto/battle_data_unit_kind_records.c). The following notes document observed retail layouts and behavior; unresolved fields retain their original placeholders.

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

The opt-in `file_data_aliases.json` manifest and `tools/export_data_aliases.py` append ELF symbol/string metadata to the CodeWarrior-generated data object. The original legacy base extent of 4 bytes is also restored in the ELF symbol table because the old linker rejects overlapping extents. The actual compiler-emitted C array still occupies 3,024 bytes. The tool checks that the legacy extents exactly partition the full array. It does not alter allocated bytes, pointer relocations or their addends and does not read a ROM or original delinked object at build time. Both `tools/configure.py` (Ninja) and `tools/build_clean.py` support this opt-in manifest. 

## Native-port use and limits

Use normal C field access: `gUnitKindStats[kind].moveRange`, `.buildCost`, `.damagePercent[weapon][targetRow]`. On a 64-bit host the two pointers naturally grow; **do not** reuse the retail 112-byte stride or serialize the host struct as DS memory. A host memory model must handle those pointers explicitly. `tools/test_battle_rule_data.py` compiles the actual C data with a host compiler, checks layout invariants supported by the host and selected values/relationships, and provides a test-only stand-in for the land fuel-table BSS. This is a smoke test, not a gameplay or runtime initialization test.

## CommanderBonus: 28 records, 72 bytes each

`src/auto/battle_data_commander_rules.c` defines the entire 2,016-byte table from `0x0211FBEC` to `0x021203CC` (exclusive). `include/battle_map.h` defines its fixed-width `CommanderBonus` layout. `GetCoZoneBonusIndex` selects `(commander - 1) * 2 + (powerActive != 0)` when army mode is enabled and the commander is not unset. Rows are labelled by numerical commander ID and power state, not guessed character names. The next 56 bytes are a sprite descriptor layout, not part of the CO table. All 23 legacy interior symbols are preserved; the last legacy extent is shortened at the newly discovered boundary and a new symbol names the adjacent layout. The original surrounding assembly data remains in two pieces.

| Physical offset | Member | Meaning/evidence |
|---|---|---|
| 0x00 | `base.stat[0]` | Upper luck bonus, `GetUnitMaxLuckBonus` |
| 0x01 | `base.stat[1]` | Lower damage-variance roll, `GetUnitDamageVarianceMin` |
| 0x02 | `base.stat[2]` | Movement bonus, `GetUnitMoveBonus` / `gCoZoneMoveBonus` |
| 0x03 | `base.stat[3]` | Capture bonus, `GetUnitCaptureBonus` |
| 0x04 | `base.stat[4]` | Veteran-level bonus, `GetUnitVeteranLevelBonus` |
| 0x05 | `base.stat[5]` | Terrain bonus, `GetUnitTerrainBonus` |
| 0x06 | `base.stat[6]` | Range bonus, `GetUnitAttackRangeBonus` |
| 0x07 | `base.pad` | Preserved byte |
| 0x08 | `base.value8` | First signed halfword bonus, alias `gCoZoneAttackPct` |
| 0x0A | `base.valueA` | Second signed halfword bonus, alias `gCoZoneDefensePct` |
| 0x0C | `zoneRadius` | Base radius before charged power levels, `GetCommanderMoveRange` |
| 0x0D–0x10 | `unknown0D` | Unknown, preserved |
| 0x11–0x2B | `kindEnabled[27]` | Receives zone bonus |
| 0x2C–0x46 | `kindSelectable[27]` | Selectable for orders |
| 0x47 | `pad47` | Preserved byte |

Existing legacy CO-zone offset constants use a base two bytes into the physical record; do not add them directly to `gCommanderBonusTable`. The named aliases and the stat-block consumer have differing terminology for the two signed halfwords; preserve the actual offsets and verify the combat formula before changing those names. `BuildUnitStatBlock` now names the eligibility field accurately. No gameplay values were changed. The compiler emits the actual typed C table; `export_data_aliases.py` adds only legacy symbol metadata, not original bytes or code.

## ProduceUnit (0x020A67FC, 216 bytes)

Implemented in `src/auto/main_020A67FC_part_020A67FC.c` using its existing CodeWarrior 2.0/base assignment. `CreateOwnedMapUnit` receives the current player as its fourth argument and returns a unit pointer. The raw table price is multiplied by ten. Insufficient funds and failed allocation return NULL before spending funds, changing records or refreshing the view. A successful build pays the current player's funds, increments the per-kind human production record if applicable, refreshes the map view and returns the unit pointer. AI callers and menu callers share this operation. Legacy caller prototypes in other files remain to be reconciled before 64-bit porting.

## Focused tests

- `python tools/test_battle_rule_data.py` checks data layouts, table relationships and sample values.
- `python tools/test_produce_unit.py` checks unit production with mocked gameplay dependencies.

Host tests require a compatible C compiler. They supplement rather than replace DS ROM verification.
