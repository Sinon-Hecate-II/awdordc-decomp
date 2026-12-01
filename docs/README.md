# Developer documentation — Days of Ruin (YW2E)

This is a guide to the reconstructed ARM9 program, not a standalone game engine. The US retail ROM is the reference for all addresses and matching claims. Names are reverse-engineering names, not guaranteed original developer identifiers.

## Start here

- [Architecture and subsystem guide](ARCHITECTURE.md): where to find battle rules, AI, UI, sound, networking and SDK code.
- [Matching and contribution workflow](MATCHING.md): how to compile and verify a source change with the correct compiler.
- [Data catalog](DATA_CATALOG.md): newly reconstructed data, addresses, sizes, and what is known about each allocation.
- [Function guide](FUNCTION_GUIDE.md): explanations of the new function-linking work and selected entry points.
- [Checkpoint 07](CHECKPOINT_07.md): measured progress, rejected candidates, and verification evidence.
- `verified_link_units.json`: machine-readable inventory of source objects actually linked. The `objdiff_report_*.json` files measure comparison results, which are not the same as linkage.

## Reading the source

Start with the header for the relevant subsystem under `include/`, then find the function name in `config/yw2e/arm9/**/symbols.txt`. The `delinks.txt` in that same module identifies the owning source range. `src/auto/` files use original addresses because ordering and placement are part of the matching target. A fragment may contain declarations of functions whose definitions belong to other fragments; only the definitions compiled into the linked object count.

A `func_...` or `data_...` name means the identity is not yet settled. `M2C_UNK` is a placeholder, not proof that a field is a signed integer. A named `u8` storage array may only have a verified extent, not a fully recovered struct layout. Do not infer semantics from a successful binary match alone.

## Checkpoint 08

- [Assembly and data guide](ASSEMBLY_AND_DATA.md): new ARM/Thumb source linkage, interim assembly versus C, data-layout regions and replacement workflow.
- [Checkpoint 08](CHECKPOINT_08.md): current measured progress and verification.
- `assembly_code_map_08.json`: maps all 738 linked code assembly units to retained C drafts.
- `remaining_units_08.json`: remaining original-object entries.

## Checkpoint 09

- [Checkpoint 09](CHECKPOINT_09.md): full data-layout linkage and integrated verification.
- [Data layout guide](DATA_LAYOUTS_09.md): game tables, callers, field offsets, and all new section ranges.
- `data_symbol_index_09.tsv`: searchable symbol/address/source inventory.
- `data_link_units_09.json`: new source ranges and relocation counts.
- `remaining_units_09.json`: the 44 original code fallback objects.

## Checkpoint 10

- [Checkpoint 10](CHECKPOINT_10.md): zero original code/data object fallbacks and exact integrated verification.
- [Final code guide](FINAL_CODE_GUIDE_10.md): startup, BIOS, interrupt, runtime and wireless assembly units; legacy relocation adapter.
- `assembly_code_map_10.json`: new source mappings, original ranges and relocation audit.
- `function_index_10.tsv`: all 346 function symbols in the final replacement units.
- `remaining_units_10.json`: empty original-object fallback inventory.

## Checkpoint 11 — human-readable C reconstruction

- [Cleanup guide](CLEANUP_GUIDE_11.md): new C functions, behavior, compiler-runtime ABI names and future matching workflow.
- [Checkpoint 11](CHECKPOINT_11.md): progress, verification and limitations.
- `remaining_assembly_11.json`: current assembly-side function inventory, C-draft paths and comparison failures.
- `function_index_11.tsv`: complete current 10,500-symbol function inventory (section-relative offsets).
- `c_replacements_11.json`, `symbol_renames_11.json`, `assembly_comments_11.json`: concrete changes.
- `reference_assembly_11/`: previous assembly for the 16 C replacements, not compiled.
- `objdiff_report_11.json`: fresh mixed-language comparison report.

## Checkpoint 12 — language coverage and assembly retention

- [Assembly policy](ASM_POLICY.md): deliberate assembly, possible compiler-generated code, the adjusted C/C++ denominator, and how to maintain the classification.
- [Checkpoint 12](CHECKPOINT_12.md): verified C replacement, cleanup work, matching results and limitations.
- `function_language_ledger_12.tsv` / `.json`: all 10,500 symbols, addresses, categories, draft paths and reasons.
- `remaining_assembly_12.json`: remaining assembly symbols grouped by owning source unit.
- `assembly_classifications_12.json`: reasons and descriptive names for reviewed low-level routines and thunks.
- `language_summary_12.json`: current counts and C/C++ target.
- `c_replacements_12.json` and `c_draft_cleanup_12.json`: matched replacement and unlinked draft cleanup, tracked separately.

- [Checkpoint 14](CHECKPOINT_14.md) — C matching, source splits and per-function verification.

- [Checkpoint 15](CHECKPOINT_15.md) — C matching, opt-in compiler-emitted section selection and per-function verification.

## Checkpoint 16 — clean build and remaining cartridge dependencies

- [Build requirements and ARM7 investigation](BUILD_REQUIREMENTS_16.md): exact build inputs, remaining non-ARM9 dependencies, how to build without original ARM9 binaries.
- `function_build_inventory_16.tsv`: module-qualified build status of every tracked symbol, including direct reference counts.
- `source_build_inventory_16.tsv`: active source files versus inactive drafts.
- `c_reconstruction_priorities_16.tsv`: optional high-level work, ranked by known relocation references (not reachability).
- `arm7_layout_16.json` and `embedded_utility_16.json`: measured ARM7 layout and embedded NDS header metadata.
- [Checkpoint 16](CHECKPOINT_16.md): clean build results and remaining dependencies.

## Checkpoint 17 — native-port preparation

- [Port preparation guide](PORT_PREPARATION_17.md): priority game subsystems, hardware boundaries and DS layout hazards.
- [Checkpoint 17](CHECKPOINT_17.md): exact verification and status.
- `port_function_priorities_17.tsv`, `port_entrypoints_17.tsv`, `arm9_direct_calls_17.tsv`: conservative direct-call inventory.
- `data_symbol_index_17.tsv`, `source_build_inventory_17.tsv`: updated source and data mappings.
- `function_cleanup_17.json`, `data_c_reconstruction_17.json`, `game_draft_tests_17.txt`: draft and typed data work.

## Checkpoint 18

[Battle rule data](BATTLE_RULE_DATA_18.md): typed unit-kind records, movement matrices, terrain flags, exact legacy alias layout and native-port limitations. [Checkpoint 18](CHECKPOINT_18.md) records matching evidence.

- [Checkpoint 19: gameplay rules and production](GAMEPLAY_RULES_19.md)
