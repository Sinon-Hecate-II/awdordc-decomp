# Native-port preparation (ARM9 only)

## Goal and scope

Prepare a maintainable decompilation that can serve as the basis of a future native port. This is not the native port itself. The existing matching build remains the reference; preserve the original compiler versions and original ARM9 addresses, and require a strict retail ROM comparison for active changes. ARM7 and the embedded Wi-Fi utility are out of scope. They are retained locally for retail ROM packaging, not decompiled.

## First priorities

| Area | Entry points / files | What to recover or isolate |
|---|---|---|
| Battle rules | `BeginPlayerTurn`, `AdvanceMapTurn`, `ApplyBattleDamage`, `LoadBattleMap`; `include/battle_map.h` | Turn progression, damage, property ownership, unit and map state. Preserve integer rounding and packed record semantics. |
| AI | `UpdateAiTurn`, `ProcessAiCommandPhase`, `ProcessAiCommandStep`, `ProduceUnit`; `include/ov000_ai.h` | AI state transitions, group counters, move scoring and production. Keep decision logic separate from sprite animation and wireless packet calls. |
| Movement | `UpdateMapCursor`, `SetMapCursor`, `UnitMove_ReadCommand`, `CountMovePathSteps`, `CopyMovePath`; `include/ov000_unit_move.h` | Distinguish tile movement, facing-only commands and hold timers. Map cursor and animation interfaces require separation from the underlying movement rules. |
| Campaign | `GetMapEventScript`, `EvalScriptConditions`, `IsMapEventConditionMet` | Preserve script opcodes, event lookup by map ID and trigger order; investigate `StartDialogSequence` as a presentation boundary. |
| Maps | `LoadMapTileData`, `RebuildMapPropertyCells`, `include/map_selection.h`, `include/mapedit.h` | Map and terrain record widths, bounds, and ownership. Separate file loading from interpretation of map data. |
| Save compatibility | `SaveManager_ScanArchive`, `StoreSaveSlotProgress`, `VerifySaveBlock`, `SaveDevice_Transfer` | Keep archive format and integrity checks distinct from the DS card/backup-memory transport. A native file backend must not silently change serialization. |
| Rendering/audio | `InitUnitSprite`, `DrawTextSprite`, `ApplyScreenMode`, `Sound_DispatchChannelCallback` | Document sprites, tiles, palettes, frame timing, fixed-point coordinates and sound command interfaces; retain DS implementation in matching build. |

The table is a starting set, not an exhaustive list of required functions. `port_entrypoints_17.tsv` gives module-qualified addresses for 23 roots. `arm9_direct_calls_17.tsv` records 39,031 resolved direct-call relocations, while 29 records could not be mapped to a function start or owning range. `port_function_priorities_17.tsv` lists 1,127 assembly-side routines with review suggestions and the shortest recorded distance from a root, limited to two calls. 53 fall in that window: 48 C candidates, four deliberate assembly retentions and one low-level review. These are candidates, not a proven minimal native-port function set. Indirect callbacks, virtual methods, jump tables and non-relocated calls are not fully represented. Re-run `python tools/audit_port_dependencies.py` to regenerate this checkpoint's inventory; the tool uses the checkpoint 16 function ledger, whose function mappings remain unchanged in 17.

## Native replacement boundaries (design investigation only)

- CPU startup, BIOS calls, interrupt masking, scheduler/context switching and cache operations are DS-specific interfaces. They need host equivalents where called, not literal instruction translations. Retain the verified assembly for the retail target.
- SDK memory primitives and heap helpers should preserve allocation failure behavior, alignment, overlap restrictions and initialization. They may use host libraries in a later port only after their contracts are established.
- DS display registers, VRAM banks, DMA and OAM belong behind a renderer/graphics resource boundary. Preserve original screen-space geometry and resource identifiers; do not assume that a native sprite is a DS OAM record.
- Audio FIFO messages and ARM7 communication should eventually map to a native audio backend. ARM7 is not a prerequisite to reconstruct ARM9 audio intent.
- Save/device I/O and NitroFS/NARC access need host storage and asset interfaces. Keep the parser and retail save format intact.
- Online or local wireless calls are a separate transport/presentation concern. Do not simply delete them or assume they are unreachable; the AI/end-turn code also contains packet calls. Isolate their semantics and determine optional modes later.

## Data layout hazards for a 64-bit port

The DS is little-endian with 32-bit pointers. Many `M2C_FIELD` accesses and struct offsets in this project rely on that ABI. `MAP_CURSOR_UNIT` at `0x52D0` and `MAP_GRID` at `0x52E8` are examples; the latter stores 64 DS-width row pointers. Do not compile the same offsets into an arbitrary native 64-bit struct. Preserve fixed-width serialized records, resolve pointer references through explicit native structures, and add layout assertions when interfaces become understood.

`BattleMapUnit`/`BattleMapUnitHead` expose 14-byte records, but the alternate interpretations of bits 6–7 of the first byte (rank or owner) and bits 11–15 of the health word (facing or capture) need reconciliation from callers. Do not assign conflicting meanings globally. The packed move target at +8 uses six bits each for x/y; original range checking tests the x=63 sentinel. `gAiGroupDirectUnits`, `gAiGroupIndirectUnits` and `gAiGroupKind26Units` are interior field aliases in the same 8-byte group stride, not three disjoint allocations. Keep those relationships when recovering the array type. Existing duplicate `UNIT_KIND_STATS_FUEL_COST` macros (`0x56` and `0x58`) also require an evidence-based audit before host use.

## Function cleanup in this checkpoint

All five drafts compile using their configured compiler versions. They remain inactive because the C instructions do not yet match; original verified assembly is still used. No new C matches are claimed.

| Function | Recovered / clarified contract |
|---|---|
| `GetMapEventScript` | Return NULL outside campaign battle rules, otherwise load by the map ID halfword at byte offset `MAP_ID` (`0x5142`). Fixed a scaled `s32 *` pointer offset in the old draft. |
| `CountMovePathSteps` | Count commands 0–3, ignore facing-only 5–8, skip the payload of hold command 9, stop on -1, 4 or 10. |
| `CopyMovePath` | Copy through -1 or 4, preserving the terminator and command 9's payload; attack 10 does not stop copying. |
| `AiRangeReachesAssignedMoveTarget` | Read packed x/y from the selected unit, reject x=63, and test the signed movement-grid value at the selected row/column. |
| `AiGroupDirectCountWithinLimit` | If other indirect units exist, count kind-26 units at half weight; otherwise count them in full. Compare the direct count to twice the adjusted indirect count. |

`tools/test_game_drafts.py` extracts and host-compiles the actual three small pure C drafts for movement and group composition. It tests valid command streams and exhausts valid 8-bit group counts. These tests are contract checks derived from the original assembly, not emulator or retail differential tests. `GetMapEventScript` and the range check are not host-tested because their pointer representation is DS-specific. Compiler-generated instruction order and allocation are still unresolved.

## Typed data reconstruction

The 108-byte overlay 005 read-only range `0x02220018–0x02220084` is now defined in five C source files. Their existing global names and addresses are retained to avoid guessing their full meanings. The two display-layout tables and panel interpolation targets are described in comments; unknown fields remain numeric. Separating the five objects avoids CodeWarrior's reordering of multiple global arrays in a single object. Individual object section bytes match the previous assembly; the integrated ROM also matches. Existing consumer declarations still need consistent shared types. See `data_c_reconstruction_17.json` and `reference_data_17/` for exact source mapping and old assembly.
