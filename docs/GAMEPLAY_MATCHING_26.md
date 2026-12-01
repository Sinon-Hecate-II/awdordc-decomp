# Checkpoint 26 — AI range draft safety and clean rebuild

## Matching status

No new exact C/C++ replacements qualified during this checkpoint. The previous ledger remains authoritative: 654/782 battle/AI (128 remaining); 4,640/5,046 provisional gameplay (406 remaining); 9,379 matching C/C++ functions across tracked ARM9. The 54 retained assembly routines and original-object fallback classifications remain unchanged. The 4,452 named/commented linked gameplay functions are unchanged. This checkpoint does not claim a matching progress increase.

## AI range reconstruction

The inactive drafts `GetAiUnitRange` and `func_ov000_02179b08` now use unsigned packed-field extraction, existing map/command constants, and comments distinguishing the cursor-based and explicit-unit forms. Casting before the left shift avoids signed-overflow undefined behavior. Command mode bit 5, unit category flags, AI-state bit 7, the foot-unit minimum, AI-state bit 4 scale selection, and the final cap are documented. The cursor reload is preserved.

`tools/test_gameplay_26.py` extracts the actual C bodies and checks the disabled mode, flag bypasses, packed kind, minimum budget, two scale bytes, target-bit independence, exact and exceeding cap, zero scale, explicit-unit movement budget, and cursor reload. The host executable passed with undefined-behavior sanitizer enabled. These are host tests with synthetic field data and stubs, not retail emulator tests.

Both revised drafts compile under their original CodeWarrior 2.0/sp1p5 configuration. The unsigned extraction improves portable C semantics but changes emitted instruction layout: 256 vs 260 bytes for GetAiUnitRange, 212 vs 216 for func_ov000_02179b08. Previous near-match bodies are preserved in `ai_range_near_match_25.c.txt` for further compiler work. Those old bodies had a one-byte non-relocation difference at the final range-cap compare (`cmp r1,#110` instead of `cmp r0,#110`); they are not safe ISO C reference implementations. Neither version is linked into the game. The original assembly remains the active implementation.

## Candidate screening

`game_candidate_screen_26.tsv` records 401 successfully scored candidate symbols from a broader compile scan. Scores combine size differences, differing bytes outside relocation words, and relocation offset/type/symbol differences. This is a prioritization heuristic only, not objdiff, a semantic test, or proof of exact matching. No zero-score candidate was found. Further targeted compiler/source variants also produced no qualifying replacements. In addition to the range routines, the remaining close candidates include property capture `func_020bb110`, `SetFaceSpritePose`, `func_020cae2c`, `GetSpriteScriptFrameCount` and `MarkUnitMovePath`. The latter two have four extra bytes in their compiler output; their function boundaries and shared epilogues require review. Unsuccessful speculative variants are excluded.

## Verification

A fresh Linux build of checkpoint 25's active layout completed 2,369 Ninja steps, strict ROM verification, symbol verification and 15 module checks. Independent cmp and SHA-256 confirmed all 67,108,864 bytes against the original YW2E ROM. After the inactive draft changes the C comparison object was compiled separately; `ninja rom verify_link` had no pending work and independent ROM comparison still passed. The original Windows Ninja and objdiff configuration, compiler assignments, reporting scripts, ARM7 and Wi-Fi utility are retained. Objdiff 99.992516% fuzzy and 100% data are **recorded checkpoint 25 figures**, not a fresh report for the changed inactive drafts. Windows execution and emulator gameplay were not tested. Existing TextState linker and conflicting UNIT_KIND_STATS_FUEL_COST macro warnings remain; resolving these requires a separate layout audit.

See `verification_26.txt` for the build and test record. The ZIP is source-only, without ROM, extracted ROM, build objects, or proprietary tools.
