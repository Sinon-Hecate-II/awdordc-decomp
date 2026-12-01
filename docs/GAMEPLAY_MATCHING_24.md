# Checkpoint 24 — battle and AI reconstruction

## Exact C replacements

- `FindNavalThreatBuildCandidate` (ov000, 0x021A66E8, 264 bytes): selects a group with the naval-threat flag and searches for a suitable build target. The previous inactive C draft broke out if no candidate was available. The original instead marks the group claimed and continues. The replacement also uses named group/candidate offsets and map threat-layer constants. The original 2.0/sp1p5 compiler is preserved; the optimization level is 4.
- `func_ov000_02197990` (ov000, 0x02197990, 252 bytes): marks the areas of imminent map orders in the AI indirect-threat layer. The selected unit must be AI-controlled; orders have a signed countdown and a zero-type terminator. It selects enabled, neutral, or opposing-player orders with countdown one, then restores the map-order layer. Uses the existing `MapOrder` structure. The address-based symbol remains unchanged pending a dedicated naming pass.

Both newly compiled units have 100% individual objdiff matching. Their original assembly is preserved for reference but is no longer linked. All original addresses and compiler-version assignments are retained. No object-code patches were used.

## Remaining work

The game-focused review queue is provisional: 4,639/5,046 matching C functions (91.934205%), with 407 candidates remaining. Battle/AI overlay: 654/782 (83.631714%), 128 remaining. Both remain short of 100% C coverage; do not confuse full ROM equality with complete high-level reconstruction. The mechanical comment/name screen finds 4,442 matching gameplay bodies with descriptive names and comments; 197 require further readability review. One of the two new C matches is still address-named. The full ledger covers 10,500 tracked symbols, 9,378 matching C/C++ functions, 1,067 assembly candidates, 54 retained assembly routines, and one marker. The objdiff report uses a separate symbol counting method.

Compiler/pragma sweeps and targeted source variants across remaining battle drafts did not produce additional exact matches. Close candidates include GetAiUnitRange, func_ov000_02179b08, func_ov000_021a7348, IsMoveDestinationAllowed, IsValidMoveCell, and the neighboring func_ov000_0218500c / func_ov000_021851b8 routines. Their active matching assembly is unchanged; speculative trials were not incorporated. Some differences are register allocation or stack-slot layout, which must be resolved without binary patching.

## Verification

Incremental Linux builds freshly compiled both promoted C objects; previously verified objects were reused. All 15 module checks, symbol-address checks, strict ROM comparison, independent cmp and SHA-256 comparison passed. Existing secure-area/header normalization remains enabled. Full ROM size: 67,108,864 bytes; SHA-256 aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db. Existing TextState declaration warnings remain. No new emulator or host behavioral tests were run. Windows execution has not been tested.

The regenerated full objdiff report includes 2,361 units, 99.992516% fuzzy matching, 100% data matching. All 4,722 comparison object paths exist in the Linux build and are declared by the regenerated Windows Ninja configuration. Explicit LLVM 17 path, original 13 compiler versions, PowerShell reporting scripts and the frozen clean-build layout are preserved. ARM7 and Wi-Fi utility are out of scope and unchanged.
