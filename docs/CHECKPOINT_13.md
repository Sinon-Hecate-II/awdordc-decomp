# Checkpoint 13 — matching C functions

## Verified results

- 9,183 matching C/C++ functions (+15); 1,262 further C candidates after excluding 54 deliberate assembly routines and a zero-size marker.
- 317 functions short of the requested 9,500 milestone. This is an incremental checkpoint, not completion of that request.
- 2,114 source-linked objects, zero original-object fallbacks, all 10,500 tracked function symbols and all 1,035,416 tracked data bytes source-linked.
- Full 64 MiB ROM `cmp` and SHA-256 verification passed after recompiling the changed objects. All module and symbol checks passed. Existing secure-area checksum normalization retained. Existing `TextState` linker warnings remain. No clean rebuild of unchanged objects or gameplay/Windows testing claimed.
- 99.992546% objdiff fuzzy score, 100% reported data matching. The remaining discrepancy is `BuildInfo`, data in `.text`. Objdiff counts the newly named 32-byte ITCM constants as another function; this is an ELF data object, excluded from the 10,500-function ledger. Objdiff also now accounts for these bytes in its code denominator because the data is in its own `.text` unit.

## Newly promoted functions

| Original symbol | Source | Reason/behavior |
| --- | --- | --- |
| `func_020be1dc` | `src/auto/main_020BDA88_part_020BE1DC.c` | For record types 2–4, prune to one record. For other types, find and delete the newest record of the requested type. Matching options: `-O2,p`. |
| `func_020c4de4` | `src/auto/main_020C4D28_part_020C4DE4.c` | Select the newest type-2 save record using the stored timestamp comparison, then load and initialize its date/time fields. Matching options: `-O2,p`. |
| `func_ov002_021e8738` | `src/auto/ov002_021E7C84_part_021E8738.c` | Allocate and initialize unit-model objects for the battle animation, using the selected effect variants and formation positions. Matching options: `-O2,p`. |
| `func_ov003_021ebca4` | `src/auto/ov003_021EAED0_part_021EBCA4.c` | Set an indexed 24-byte record value; wrap it into the stored inclusive bounds if wrapping is enabled, otherwise clamp it. Matching options: `-O4,p -pragma opt_common_subs off`. |
| `func_ov010_02225640` | `src/auto/ov010_02224F94_part_02225640.c` | Validate the voice session configuration and buffer alignment, then initialize link/voice state and its packet pool. Matching options: `-O4,s`. |
| `DS3D_AddSpriteQuad` | `src/auto/itcm_01FF8F90_part_01FF90E4.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Apply3DSpriteBankIrqConfig` | `src/auto/itcm_01FF8F90_part_01FF9AB4.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Apply3DSpriteBanks` | `src/auto/itcm_01FF8F90_part_01FF9B38.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Is3DSpriteWholeLayer` | `src/auto/itcm_01FF8F90_part_01FF9B70.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Is3DSpriteSplitLayer` | `src/auto/itcm_01FF8F90_part_01FF9BCC.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Clear3DSpriteLayer` | `src/auto/itcm_01FF8F90_part_01FF9CE8.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Clear3DSpriteLayerMain` | `src/auto/itcm_01FF8F90_part_01FF9D38.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Clear3DSpriteLayerSub` | `src/auto/itcm_01FF8F90_part_01FF9D88.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `Clear3DSpriteLayerVram` | `src/auto/itcm_01FF8F90_part_01FF9DD8.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |
| `ClearAll3DSpriteLayers` | `src/auto/itcm_01FF8F90_part_01FF9E00.c` | Existing C body matches independently; split from nonmatching ITCM neighbors. |

## Matching process and blockers

713 existing drafts were tested under ten optimization configurations, using the assigned CodeWarrior version throughout. Five objects passed strict allocated-byte and relocation comparisons and were recompiled with explanatory comments. `file_options.json` records only the verified compiler optimization overrides; `file_compilers.json` remains the separate version authority. All original assignments are unchanged; ten new ITCM files inherit the original `2.0/sp1p6` assignment. The generated Ninja commands were checked for the new overrides.

Ten ITCM functions were independently compiled from the existing C draft, with neighboring nonmatching bodies reduced to declarations. Four other routines remain assembly-backed. The split exposed an existing 32-byte constants table at `0x01ff9b50`; this is preserved as a symbolic data object `gItcmSpriteBankConstants` in the original executable section. It does not count as a function. The first split rebuild failed because an anonymous constants section was omitted by the linker, shifting subsequent ITCM addresses by 32 bytes. Giving the table a named object symbol restored every original address and the full ROM comparison.

Twelve near-matching functions were tested with source expression/order and optimization variants; no additional exact matches were obtained. The online queue pair has matching individual C bodies but the combined C++ object emits an unused 24-byte destructor. One queue routine also compiled as an independently matching unit, but neither was enrolled in the final verified build. These remain candidates, not confirmed ASM-only routines. `candidate_function_audit_13.json` is a snapshot of the pre-promotion audit, not a new final object report. `optimization_sweep_13.txt`, `near_match_trials_13.txt`, and `online_queue_trials_13.txt` preserve experimental results. No failed trials were installed in the active sources.

The next matching work should focus on individually matching functions with only one or two instruction differences, recovering typed structures and reducing the remaining compiler-generated thunks through accurate C++ object layouts. Retain meaningful comments and the conservative assembly classification policy.
