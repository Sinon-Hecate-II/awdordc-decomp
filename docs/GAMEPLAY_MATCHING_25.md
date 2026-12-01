# Checkpoint 25 — gameplay projection and battle documentation

## Exact C replacement

`ProjectPoint` (ARM9 main, 0x0207D820, 316 bytes) transforms a Q12 point by a 4x4 matrix and divides the resulting coordinates by the homogeneous w component. The old inactive C body used ordinary signed 64-bit division; the compiler emitted calls to `_ll_sdiv`, whereas the retail code calls `RuntimeDiv64SignedEntry`. Explicit calls to the original runtime entry yield identical instructions and relocation targets with CodeWarrior 2.0/sp2p2. The source is formatted and commented, including the truncation order and the native-port requirement to check division-by-zero semantics. Its active linker input is C; original assembly is retained for reference. Individual objdiff matching: 100%.

## Battle and AI readability

Nine already-matching routines received reviewed comments: `ScrollListNavigate`, `ScoreMoveTile`, `CountAdjacentAccessibleCells`, `SelectAiRole6Unit`, `SelectAiRole6UnitRunAction`, `SelectAiRole6UnitByStep`, `ProcessAiCommandDelay`, `UpdateAiCandidateCosts`, and `ScoreAreaEffectCell`. The cargo-accessibility routine now uses existing `MAP_UNIT_RECORDS`, `MAP_CURSOR_UNIT`, `MAP_UNIT_FIRST_CARRIED`, `MAP_UNIT_NEXT_CARRIED`, and `MAP_UNIT_STRIDE` constants and distinguishes the second carried kind and first carried record offset in local names. The full linked ROM confirms these changes preserve compiled behavior.

Compiler trials in this pass: 3,632 configurations of remaining non-ov000 gameplay drafts; 860 targeted battle source variants; additional targeted property capture, face pose and battle initialization trials. No new ov000 function qualified as matching C. The closest battle drafts still include GetAiUnitRange and func_ov000_02179b08 (one differing non-relocation byte each in prior verified comparisons), func_ov000_021a7348 (two register-encoding bytes), and the two distance-ring routines with stack-slot allocation differences. `func_020bb110` (property capture) differs by two register-encoding bytes; `InitBattleUnit` differs in initial instruction scheduling. No speculative variant was promoted. No binary patching or counting inactive drafts as matches.

## Progress and verification

- Game-focused review group: 4,640/5,046 matching C/C++ (91.954023%), 406 candidates remain.
- Battle/AI overlay: 654/782 (83.631714%), 128 remain. No increase in matching battle functions in this checkpoint.
- Named and commented gameplay functions: 4,452/4,640 linked C; 188 require readability review. This is a mechanical screen, not a complete semantic audit.
- All tracked ARM9: 9,379 matching C/C++, 1,066 candidates, 54 retained assembly routines, one non-function marker.
- Fresh objdiff: 2,361 units; 99.992516% fuzzy, 100% data matching. The individual ProjectPoint unit is 100%.
- Incremental Linux compilation of all changed C units, complete link and ROM package, 15 module checks, symbol check, strict ROM verification, independent cmp and SHA-256 passed. ROM: 67,108,864 bytes; SHA-256 aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db.
- Frozen source-only link layout, full objdiff config and Windows Ninja file updated; all 4,722 comparison object targets exist on Linux and are declared on Windows. Explicit LLVM 17 path, original compiler versions and PowerShell scripts retained. ARM7 and Wi-Fi utility untouched. Windows execution, a fresh full rebuild and emulator gameplay have not been tested in this pass. Existing declaration warnings remain.
