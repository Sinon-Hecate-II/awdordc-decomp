# Human-readable reconstruction — checkpoint 11

The tracked ARM9 program already links entirely from source. The goal of this phase is **readable, behaviorally understood C where practical**, not more assembly linkage or a higher reported fuzzy score. A readable C draft that does not yet match stays outside the linker input list. A successful C replacement must reproduce the original allocated section bytes, original symbol sizes/offsets, and symbolic relocation types, targets and addends, then pass the integrated ROM and symbol checks.

## Newly matched C functions

| Function | What it does | Matching detail |
|---|---|---|
| `RandomRange` | Returns a value in a half-open integer interval; does not advance the RNG for an empty interval. | Uses the original signed division/remainder helper. |
| `RandomSelectableMapId` | Counts eligible maps, chooses one using the RNG and walks the same map IDs a second time to return it. | Uses the same signed division/remainder helper. |
| `IsSaveArchiveUnusable` | Reads the unusable flag byte at `gSaveListState + 0x52`. | The original relocation identifies the list-state base, not the adjacent archive-buffer base. |
| `StringToDouble` | Parses a string using the existing stream reader, updates an optional end pointer and sets ERANGE for out-of-range values. | Original double comparison runtime entries use their compiler ABI names. |
| `ScaleDoubleByExp` | Scales a double by a power of two, handling zero, special values, subnormals, overflow and underflow. | Preserve the original bit manipulations and soft-float helpers. |
| `DoubleToDecimal` | Converts a binary floating-point value into the library's decimal representation; handles zero, NaN and infinity first. | Original compiler comparison helper names. |
| `SBServerListCompareFloat` | Compares server-list sort fields, reverses the difference when requested, and tests the sign after narrowing to float. | The final single-precision comparison uses `_fls`. |
| `GsCryptSetKey` | Mixes challenge bytes with the configured game key, then initialises the existing eight-byte stream-cipher seed. | Original signed division helper. |
| `AdvancePlayerSpriteState` | Increments the four-bit packed player sprite state up to 10 without modifying its other flags. | Disabling propagation reproduces the original instruction sequence. |
| `MoveMapCursorWithSound` | Moves the map cursor's target by D-pad steps on each axis, clamps to valid tiles by rejecting out-of-range steps, and plays a sound for an accepted nonzero step. | Disabling propagation reproduces the original load sequence. |
| `SelectCapturablePropertyDestination` | Examines reachable property tiles, filters by threat and reachability, and resolves the selected destination. | Disabling propagation retains the original repeated accesses. |
| `Ov001_LoadSpriteObjLayout` | Expands each packed six-byte sprite layout entry into an eight-byte record with two zero padding bytes. | Common-subexpression optimisation disabled to preserve the load sequence. |
| `DrawVersusPanelArt` | Draws the versus panel background as two rows of nine 8x32 textured quads. | Disabling propagation preserves the original loop. |
| `Ov003_SelectSetupMenuEntry` | Stores ordinary entry selections; entry 8 updates two positions using the saved index modulo four, then caches the selected object. | Common-subexpression optimisation disabled to preserve both original loads. |
| `MapEditorKeyboard_HandleGridInput` | Handles character selection and movement within the map-editor keyboard's 15-column grid. | Common-subexpression optimisation disabled to preserve original behavior at the code generation level. |
| `VoiceChat_InitState` | Resets timer and packet state, prepares three link contexts and initialises the activity window and voice codec. | Common-subexpression optimisation disabled to preserve the original sequence. |

Each original assembly implementation is retained as a non-build `.s.txt` reference in `reference_assembly_11/`. `c_replacements_11.json` records the exact source file and compiler. No compiler version assignment changed.

## Runtime symbol naming

The original division and floating-point routines now expose the names expected by CodeWarrior's generated calls: `_s32_div_f` (signed 32-bit quotient/remainder), `_fls` (single-precision less-than), `_dneq` (double not-equal), `_dls` (double less-than), and `_deq` (double equal). These are ABI names, not arbitrary readability aliases. The original addresses and references remain unchanged. This allows the matching C implementations to call them normally. `symbol_renames_11.json` maps all 18 old names to the new names.

## Assembly which should remain readable

- `CountLeadingZeroBits`, `DrainWriteBuffer`, `SaveContext`, `RestoreContext`, `TimerInterruptPreserveR0` and semihosting wrappers document their register contracts and hardware operations. Portable C is not a suitable replacement for many of these operations; exact compiler intrinsics or small assembly routines are acceptable.
- `Sound_StartHandleFade`, `ResetSlotSoundDelays`, `CopySpritePaletteBlock`, `AiGroupDirectCountWithinLimit` and `Ov001_WriteIndexedHalfword` describe behavior confirmed by the instruction sequence and symbolic references. Names do not claim unknown field meanings.
- Five C drafts now directly use the appropriate canonical global symbols (`gHostRecord`, `gWfcFriendRoster`, `gOv001SpriteArena`, `gOv001TextContext`, `gOv001ConnectionState`). They are **not linked** yet: CodeWarrior combines original duplicate literal-pool entries when these expressions use the same symbol. Do not reintroduce misleading adjacent-object pointer arithmetic just to reproduce a pool. Preserve the verified assembly until a clean matching representation is available.

## How to continue

Use `remaining_assembly_11.json` to find all 1,333 remaining assembly-side tracked function symbols, the owning assembly, an earlier C draft where available, and the most recent comparison failure category. The set includes one zero-size function symbol in an assembly data unit (`func_ov004_02227ecc_unk`), not necessarily a standalone routine. The 766 assembly code units contain the other 1,332 symbols. Forty-four multi-routine/low-level units were not individually audited in this pass.

For a candidate: inspect the original and assembled source, establish its calling contract and meaningful local names, correct the C draft, compile with the per-file CodeWarrior version and existing build flags, and compare the object's allocated bytes and relocations. Preserve explicit compiler pragmas where a controlled experiment proves they are needed. Only then replace the owning entry in `delinks.txt`, regenerate the configuration, and run `ninja verify_link` followed by a direct full-ROM `cmp`.

The current audit failure categories describe the compared objects, not whether the C implementation is semantically correct. A register allocation difference is still a real binary mismatch; an incomplete body is not rescued by matching its symbol address. Assembly-specific and ambiguous routines should have honest comments, not speculative names. The target is a readable codebase with exact matching, not forcing all 10,500 tracked symbols into C regardless of their nature.
