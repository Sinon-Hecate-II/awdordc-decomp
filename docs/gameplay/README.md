# Gameplay completion tracker — checkpoint 29

This is a separate, per-function view of the complete matching ARM9 project. It is the starting point for preparing the core game engine for a native port. The original retail matching build remains canonical: no function, data object, SDK unit, or assembly file is removed. ARM7 and the embedded Wi-Fi utility remain out of scope.

## Baseline

| Review group | Matching C/C++ | Unresolved tracked symbols (including compiler labels) | Other | Total |
|---|---:|---:|---:|---:|
| Game-focused | 4,642 | 404 | 0 | 5,046 |
| Mixed modules | 2,246 | 313 | 0 | 2,559 |
| SDK/library review | 2,493 | 347 | 0 | 2,840 |
| Confirmed assembly retention | 0 | 0 | 54 | 54 |
| Non-function marker | 0 | 0 | 1 | 1 |
| All tracked symbols | 9,381 | 1,064 | 55 | 10,500 |

The initial game-focused review queue is 91.993658% matched C/C++ (4,642 / 5,046). This is not the final core-game completion rate. Group assignments come from the existing scope audit, using function names, entry points, overlay roles and address-region hints; mixed modules and even library-heavy regions can contain game-specific routines. Review these before finalising the denominator. Do not use incoming call counts as proof of reachability or irrelevance. The 54 individually justified assembly retentions are distinct from provisional library candidates.

Of the 4,642 linked C functions in the game-focused queue, 4,453 pass the existing mechanical name-and-comment screen. The other 189 require a readability review. Passing that screen does not prove the comment is correct, the function is fully understood, or its types are portable. Two previously assembly-backed routines are now linked from matching C: CountMovePathSteps and GetSpriteScriptFrameCount. Two adjacent return-only symbols previously counted as C stubs are now metadata-only labels emitted by those bodies. With the earlier MarkUnitMovePath label, three of the 404 remaining tracked symbols are compiler-emitted labels; 401 genuine assembly-backed gameplay candidates remain. The matching C numerator and legacy denominator are unchanged.

## Files

- `all_functions.tsv` — all 10,500 symbols, unique by module/address/name, with active source, objdiff unit, C draft, scope rationale, direct-call snapshot and comment screening.
- `gameplay_review.tsv` — initial game-focused functions, including completed C and remaining candidates.
- `gameplay_remaining.tsv` — 404 unresolved tracked symbols (401 assembly candidates and three compiler labels) in that scope, sorted by existing review priority and recorded references.
- `gameplay_readability_review.tsv` — 189 matched C functions needing further naming/comment review.
- `mixed_review.tsv` — mixed module functions; inspect individually, not excluded.
- `library_review.tsv` — potential SDK, runtime and library code; inspect individually, not excluded.
- `retained_assembly.tsv` — 54 assembly retentions and their documented reasons.
- `non_function.tsv` — one zero-size marker.
- `module_progress.tsv` — counts per module and review group, with module roles.
- `source_unit_map.tsv` — all 2,360 active objdiff units, including units with no tracked function symbols. Mixed-scope objects remain intact.
- `progress.json` — machine-readable baseline and review-group counts.

## Development workflow

Start with the 127 remaining assembly-backed battle/AI overlay routines, then the other game-focused groups and the mixed front-end/save/mode modules. Resolve ownership by reading the body, its callers, its data accesses and callbacks. Recover types and comments before promoting a draft; preserve original compiler assignments and verify instructions, relocations, symbol addresses and the full ROM. Keep required hardware-specific assembly and document native replacement interfaces. Do not simply move an uncertain routine into the library group to improve the game percentage.

Regenerate this tracker from the checkpoint's scope and readability inventories:

```sh
python tools/audit_gameplay_progress.py
```

For future checkpoints use `--scope`, `--readability`, `--config`, and `--out` to supply the current inventories. The tracker checks unique function identities and active objdiff source-path mappings. Regenerate the upstream scope/readability inventories after any real source/linkage changes. Do not edit the full objdiff configuration just to filter gameplay statistics.

## Build and verification

Checkpoint 29 includes two newly promoted C routines, preserved symbol boundaries and new host regression tests. See [reconstruction notes](../GAMEPLAY_MATCHING_29.md) and [verification](../verification_29.txt). The Windows Ninja file retains its explicit LLVM 17 path, frozen clean layout is updated, and the fresh objdiff report covers all 2,360 units. Original PowerShell scripts are unchanged. Incremental Linux compilation, full relink and strict ROM comparison passed; Windows execution was not tested.
