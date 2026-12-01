# Checkpoint 20 — game-engine scope and AI structures

## Completion target

The goal is readable, portable C/C++ for the game engine, with a byte-identical retail ARM9 build. SDK, hardware, compiler runtime and network transports do not need exhaustive high-level reconstruction merely to reach a global percentage. Keep their verified retail implementations; document the interfaces needed by a future native backend. ARM7 and the embedded Wi-Fi utility remain out of scope. No code may be dropped from the matching ROM.

## Scope inventory

`game_scope_20.tsv` covers all 10,500 tracked symbols from checkpoint 19, with module-qualified addresses, actual linked implementation, preliminary scope, reason, source paths, C draft, direct-call references and priority. `game_remaining_20.tsv` contains the 1,072 unresolved C candidates, ordered for review. Regenerate them with `python tools/audit_game_scope.py`.

The classification is conservative triage, not a confirmed SDK/game boundary or a runtime reachability proof. The earlier call inventory is a checkpoint-17 snapshot; indirect calls and callbacks are incomplete. Names and module placement are clues, not evidence sufficient to exclude a function. The 54 individually justified assembly retentions and one zero-size marker are separate from these candidates. All 9,373 previously matched C/C++ functions remain linked. Some already matched functions still need readable types/names.

| Review group | Existing matching C | Unresolved C candidates |
|---|---:|---:|
| Explicit game-facing names and entry points | 397 | 28 |
| Game-focused overlays (battle/AI, battle animation, campaign events, results, editor, intro) | 1,150 | 199 |
| Game-heavy main region | 3,087 | 185 |
| SDK/library-style names | 1,061 | 78 |
| Early main library-heavy region | 1,432 | 269 |
| Mixed overlays and ITCM | 2,246 | 313 |

The first three groups (412 unresolved candidates) are a starting review queue, not the final game-engine denominator. In particular the battle/AI overlay ov000 alone has 649 matched C functions and 133 unresolved candidates. Inspect its static constructor as well as battle behavior. Menus, saves, game rendering and game-specific audio still matter even when they touch SDK services. Mixed online/menu modules must be classified individually. Do not treat a low reference count or an unnamed function as proof it is dispensable.

## Typed AI target groups

`include/ai_target_records.h` defines `AiTargetGroupRecord`, eight bytes: signed score, claim state, property count, flags, direct/indirect/submarine committed counts, and one unknown byte. `src/auto/battle_data_ai_target_groups.c` defines the whole zero-initialised allocation at ov000 0x021DFD94–0x021E00AC (792 bytes, 99 physical records). This capacity comes from the allocation span; it does not establish the runtime maximum target count. The existing `BuildAiTargetGroups` and `ReleaseAiTargetGroups` consumers establish the field offsets and stride. Preserve aliases at +4/+5/+6 (`gAiGroupDirectUnits`, `gAiGroupIndirectUnits`, `gAiGroupKind26Units`) and their original non-overlapping symbol extents. The old raw declarations in other translation units are deliberately unchanged; reconcile those consumers before integrating a shared typed header broadly. The separate residual BSS keeps every subsequent address unchanged.

This adds 792 bytes of C-defined data (BSS); total C-defined data is 179,640 bytes of 1,035,416 tracked bytes. It is a semantic improvement, not new ROM payload or gameplay behavior. The data object's fresh objdiff reports 792/792 matching bytes.

## Function work

- `GetMapEventScript`: 96 source variants (original compiler). No exact match; early-return and address-calculation instruction layout differs.
- `AiGroupDirectCountWithinLimit`: 288 initial variants across three compiler revisions and 200 successful additional trials with the original assignment. Closest output has correct size and three different register allocation words. No compiler assignment changed.
- `PopCarriedUnitMenuState`: 336 compiled variants; closest screened candidate differs in two instruction words. The existing draft now accesses the named `CarriedUnitMenuState` fields rather than raw offsets. `entries` is still a DS-width address. Compiled successfully, remains assembly-backed.
- `func_020d0a08`: 108 compiled variants. The C draft now documents that it tests the attacker's ability to damage a concrete target, preserves the original kind and flag accesses, primary-weapon eligibility and 16-bit damage truncation. Compiled successfully, remains assembly-backed. Keep its original symbol name until all reference declarations and related functions are reconciled.

Trial screening uses instruction-word comparisons, normalizing branch immediates where noted. It is not a substitute for checking relocation identity or full ROM verification. No new functions have been promoted to C in this checkpoint. Failed variants are not included as active source.

## Build and verification

The new BSS data unit and residual assembly object were freshly built. DSD delinks were regenerated; the normal linker, packaging and check commands ran against all 2,360 active objects, reusing unchanged checkpoint-19 objects. The attempted full Ninja rebuild was interrupted by the execution limit; this is an incremental verification, not a newly completed clean compile. All 15 ARM9 modules and symbol addresses pass; independent cmp of the 64 MiB ROM and SHA-256 pass. Existing TextState warnings remain. No Windows or emulator gameplay test claimed.

The Windows Ninja and objdiff configurations were regenerated together. The explicit `C:/Program Files/LLVM/bin/clang.exe` path is retained in the assembly and reconfigure rules. Every 4,720 source/reference object target and all 2,360 source paths validate. The alias exporter now normalizes backslashes in source manifest keys for Windows. No changes to the original three PowerShell scripts or compiler assignments. The full checkpoint includes the Windows configuration; use the normal `ninja.exe verify_link`, `ninja.exe prepare`, and separate report/compress/upload workflow.
