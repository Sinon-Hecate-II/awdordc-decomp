# Checkpoint 17 — native-port readiness

Scope decision: ARM9 game logic, readable data, game-facing function cleanup and hardware-interface investigation; ARM7 and embedded Nintendo Wi-Fi utility excluded. This supersedes the cartridge-completeness recommendation in checkpoint 16.

| Measure | Result |
|---|---:|
| Verified C/C++ functions | 9,372 |
| Confirmed assembly retention | 54 |
| Other assembly candidates | 1,073 |
| Non-function marker | 1 |
| Total tracked symbols | 10,500 |
| Active source objects | 2,331 |
| Original ARM9 object fallbacks | 0 |
| Source-linked data (including BSS) | 1,035,416 B |
| C-defined data (previous inventory + 108 B) | 171,892 B |
| Data remaining as symbolic assembly | 863,524 B |

Changes: five typed C data units (108 bytes) replace a single symbolic assembly unit. Five game-facing C drafts cleaned, corrected and compiled, three host-tested. None of those drafts replace active assembly yet. 23 direct-call audit entry points, 53 assembly-side routines in a two-hop window. The 13 CodeWarrior versions and existing compiler assignments are preserved; the new data units use the default 2.0/sp1p5.

Verification: all five new C data objects freshly compiled; other source objects reused from checkpoint 16's fresh clean build. Both the frozen layout and ordinary matching delink configuration list 2,331 objects and no original-object fallbacks. All 15 module SHA-256 hashes passed, original symbol-address checks passed, full ROM comparison and independent `cmp` passed for all 67,108,864 bytes. Existing secure-area checksum normalization retained. Header additions introduce only a macro used by the inactive drafts and a comment correction. A fresh full-source clean compile and a new objdiff report were not performed. The last measured objdiff score is checkpoint 15's 99.992516%; no new fuzzy score is claimed. Windows and gameplay testing remain outstanding.

Known limitations: DS-width pointers and bitfields require further investigation; the existing duplicate fuel-cost macro and TextState/TextState0209 linker type warnings remain. Consumer declarations for the new data tables require reconciliation. Direct-call graph is not a complete reachability proof. No native runtime implementation was started.

See [port preparation guide](PORT_PREPARATION_17.md), `function_cleanup_17.json`, `data_c_reconstruction_17.json`, `game_draft_tests_17.txt`, `port_function_priorities_17.tsv`, and `verification_17.txt`.
