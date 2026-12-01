# Checkpoint 19 — commander rules and unit production

Scope: portable ARM9 gameplay code. No ARM7 or Wi-Fi utility changes. The active retail ROM still builds from source, with locally extracted assets/ARM7. The next priorities are AI decisions, map properties, campaign and save structures.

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

Now active matching C in `src/auto/main_020A67FC_part_020A67FC.c` using its existing CodeWarrior 2.0/base assignment. The old draft had a three-argument declaration for `CreateOwnedMapUnit`, even though the original passes the current player in r3. The corrected fourth argument and pointer return type reproduce the original instructions and relocation targets. The raw table price is multiplied by ten. Insufficient funds and failed allocation return NULL before spending funds, changing records or refreshing the view. A successful build pays the current player's funds, increments the per-kind human production record if applicable, refreshes the map view and returns the unit pointer. AI callers and menu callers share this operation. Legacy caller prototypes in other files remain to be reconciled before 64-bit porting.

## Verification and remaining work

- `tools/test_battle_rule_data.py`: host checks on the complete new table, layout, flag domains and sample values; existing unit/terrain checks also pass.
- `tools/test_produce_unit.py`: compiles the actual matched C function with mocked gameplay dependencies; tests insufficient funds, allocation failure, correct owner argument, human/AI record accounting and exact-funds purchase.
- 128 CopyMovePath source variations compiled with its original CodeWarrior version; none matched. Its verified assembly remains active. No candidate is counted as C on behavioral tests alone.
- All 15 ARM9 module hashes, symbol addresses, and independent full ROM cmp passed. Fresh objdiff: 99.992516% fuzzy, 100% data; both new gameplay units 100% individually. Incremental Linux verification, reusing unchanged checkpoint 18 objects. No Windows build execution or gameplay emulation claimed; existing TextState and fuel-offset declaration warnings remain.
- 9,373 verified C/C++ functions; 54 confirmed assembly routines, one marker, 1,072 remaining C candidates. 178,848 bytes defined in C; all tracked data linked. Do not conflate source-language coverage with binary match.

## Windows workflow

The supplied `build.ninja` retains the user's working explicit `C:/Program Files/LLVM/bin/clang.exe` path in both the assembly rule and configure command. All 4,718 source/reference object targets are present for the 2,359 objdiff units. `objdiff.json` uses relative project paths, and the clean build manifest agrees with the regenerated DSD layout. Keep the original report/compress/upload PowerShell scripts separate from compilation. Extract into a fresh repository, restore the locally obtained base ROM and local toolchain, then `ninja.exe verify_link` and `ninja.exe prepare` before running the report scripts. If Ninja or DSD regenerates the config, the same source units are selected. Do not copy an old build.ninja or old objdiff.json over this checkpoint. Ninja target coverage is validated on Linux; Windows execution must be verified locally.
