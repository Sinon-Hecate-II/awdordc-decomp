# Checkpoint 21 — AI movement, path decoding and sprite timing

## Verified new C implementations

Two formerly assembly-backed gameplay functions now link from C with the original per-file CodeWarrior assignments. Both score 100% in the fresh objdiff report. The retail ROM still compares byte for byte.

| Function | Compiler | Original section bytes | Notes |
|---|---|---:|---|
| `AiRangeReachesAssignedMoveTarget` | 2.0/sp1p5 | 92 | Selected unit's six-bit x/y target; x=63 is the sentinel. Reachable means signed grid value >=0. |
| `AiAssignedTargetInMovementRange` | 2.0/sp1p7 | 132 | If selected unit's target is not reachable, look up the first carried unit record and check its target. This predicate requires a strictly positive grid value. |

`include/ai_movement_map.h` reuses the fourteen-byte `BattleMapUnitHead` for selected and carried units, with a partial map view containing the selected-unit pointer at 0x52d0, row pointers at 0x52e8 and 256 unit records at 0x59a4. Unknown storage stays unnamed. This view is a DS-width layout, not a serializable or 64-bit portable structure. It does not add bounds checks the original lacks. The second object uses the CodeWarrior relocation placeholder for its call; objdiff and final link resolve the same target. No instruction patching was used.

## Improved but not promoted C drafts

- `MoveUnitRecordAlongPath` and `ApplyMovePath`: use named movement commands and coordinate offsets, documented hold-duration consumption, termination, byte wraparound and ignored facing/attack codes.
- `GetSpriteScriptDuration`: only timed entries contribute to duration. Nonterminal zero-duration command IDs are not time. The old draft incorrectly added those IDs.
- `GetSpriteScriptFrameCount`: the original increments its count only for nonterminal zero-duration entries; it skips timed entries. The old draft incremented for every entry. Retain the original name pending further caller analysis.

All four compile with their existing assignments. `tools/test_gameplay_21.py` tests the six actual C bodies on the host, using native populated AI structures and valid command streams. It is not a gameplay/emulator differential test. These four remain assembly-backed because they are not exact compiler matches. The movement switch trials and the corrected frame-count trial reproduced the original instruction stream but emitted an extra return instruction; no compiled instructions were trimmed or patched. `gameplay_trials_21.json` records 2,328 successful candidate compilation trials, including unsuccessful matching experiments. Some trials used alternative compiler versions; the active versions did not change. Some best scores reflect raw bytes including relocation placeholders.

## Progress and scope

The exact linked C/C++ count is now 9,375, including 651 battle/AI overlay functions (131 remaining in that overlay). Of 10,500 tracked symbols, 54 remain individually classified as assembly, one is a non-function marker, and 1,070 potential C candidates remain globally. The 410 candidates in the three game-focused review groups are a triage queue, not a definitive native-port requirement. SDK, runtime, ARM7 and embedded Wi-Fi work are not part of this milestone.

The user requested a 1,000-function milestone. There are already 4,636 matching C functions in the three preliminary game-focused review groups. `tools/audit_game_readability.py` screens those active sources: 4,430 have a non-placeholder name, a located C body and an immediate substantive block comment. Of these, 1,288 are in game-focused overlays (614 battle/AI, 214 map editor, 168 records/results, 127 battle animation, 105 campaign events, 60 intro). This is evidence of existing named/commented C, not an assertion that all these functions have been individually reverse-engineered, or that 1,000 new conversions occurred. Two new functions were promoted in this checkpoint. The machine-readable inventory preserves the actual existing comment for further human review.

## Verification and Windows build

All 2,360 active objects linked. The new C implementations were freshly compiled, and the four drafts were also compiled. Unchanged objects were reused (incremental build). The original 64 MiB ROM and rebuilt ROM compare identically, including strict SHA-256 checks, with the established secure-area normalization. All 15 ARM9 modules and symbol addresses pass. ARM7 untouched. Fresh objdiff: 99.992516% fuzzy, 100% exact data, 10,498 of 10,502 objdiff function entries. Existing classification/reference discrepancies remain unrelated to ROM byte differences.

Regenerated the Windows Ninja file, all 4,720 comparison targets verified, normalized objdiff paths and synchronized frozen clean-link manifests. Preserved the working `C:/Program Files/LLVM/bin/clang.exe` path, original PowerShell scripts and compiler assignments. Windows execution and emulator gameplay were not tested here. No original ROM, proprietary toolchain or extracted assets included.
