# Checkpoint 15 — C matching milestone work

## Verified results

- 9,372 matching C/C++ functions (+11 since checkpoint 14); 128 short of the 9,500 milestone.
- 1,073 remaining C candidates after excluding the existing 54 reviewed assembly routines and a zero-size marker. No new exclusions or assembly functions counted as C.
- 2,327 source-linked objects, zero original-object fallbacks, all 10,500 tracked symbols and 1,035,416 tracked data bytes source-linked.
- All eleven new C objects rebuilt through their actual Ninja build rules, including seven explicit compiler-emitted section selections. Final incremental Linux build, original module and symbol checks, and strict 67,108,864-byte ROM `cmp` and SHA-256 verification passed. Existing secure-area checksum normalization retained. No clean rebuild of unchanged objects or gameplay/Windows testing claimed.
- Fresh objdiff report: 99.992516% fuzzy matching; 100.0% data match; 2327/2327 complete units. Objdiff includes assembly and section classification artifacts, not just C. The ledger is the authority for C coverage.

## Matching process

Hmac had an independently matching C body, but the next routine has a preceding constants pool. A new assembly range retains that pool with its owner. Seven more functions matched when the surrounding compiler-emitted extra sections were discarded explicitly. `tools/select_compiled_section.py` is an opt-in ELF section selector, configured per source in `file_sections.json`. It retains the complete emitted executable section, its mapping symbols and relocations; it does not rewrite instructions, constants or relocation addends. References to other public definitions are resolved by the regular linker, and local references to discarded sections are rejected. Retained assembly/data/exception metadata is not counted as newly reconstructed C. The final linked ROM check verifies that the selected object content and surrounding sections remain correct. CodeWarrior versions of already matched units remain unchanged; newly promoted candidates use their independently verified revision and flags. All 13 configured versions remain present.

The source-variation pass tested 16,848 trials across 344 candidates and recovered GhiSocketSendTo. The focused manual pass recovered CopySpritePaletteBlock and Sound_DispatchChannelCallback, with comments and readable local names. The additional broad compiler matrix was stopped incomplete after no accepted matches; no result is claimed for untested combinations. Failed source trials remain unlinked. Remaining challenges include register allocation, literal pool placement, compiler-generated code and incomplete structure recovery. The target has not been met.

## New matching functions

| Symbol | Source | Explanation / matching evidence |
| --- | --- | --- |
| `Sound_DispatchChannelCallback` | `src/auto/main_02008EF0_part_020097BC_cp15_020097BC.c` | Dispatch a sound channel callback when the message tag matches. Compiler `2.0/sp1p5`; options `-O4,p`.  |
| `Hmac` | `src/auto/main_0200CD68_cp15_0200CDFC.c` | Compute the keyed message authentication code using the provided hash callbacks; preserve the next function’s pre-entry constant pool separately. Compiler `2.0/sp1`; options `-O4,p`.  |
| `GhiSocketSendTo` | `src/auto/main_020216CC_part_020216CC_cp15_020216CC.c` | inverted branch; verified against original compiled instructions and relocations. Compiler `2.0/sp1p5`; options `-O4,p`.  |
| `func_02026b70` | `src/auto/main_02026164_part_020267CC_cp15_02026B70.c` | Extended Euclidean modular inverse using temporary arrays in the caller-provided big-number workspace. Compiler `1.2/sp4`; options `-O4,p`. Intact compiler section selected. |
| `gpiInfoFreeProfiles` | `src/auto/main_02058CA4_part_0205954C_cp15_0205954C.c` | Report each profile removal, then free and clear the profile vector. Compiler `2.0/sp1p5`; options `-O2,p`. Intact compiler section selected. |
| `DestroyArray` | `src/auto/main_020739F8_part_020741C4_part_020741C4_cp15_020741C4.c` | Destroy array elements in reverse order; original exception metadata is reconstructed separately. Compiler `2.0/sp1p5`; options `-O4,p`. Intact compiler section selected. |
| `CopySpritePaletteBlock` | `src/auto/main_02088044_part_02088774_cp15_02088774.c` | Copy a 32-byte palette block from the current 3D sprite engine. Compiler `2.0/sp1p5`; options `-O4,p -pragma opt_propagation off`.  |
| `IsLinkPacketQueued` | `src/auto/ov009_022222D0_part_02222638_cp14_02222638_cp15_02222638.c` | Walk the pending link queue with interrupts disabled, restoring the previous state through the C++ guard. Compiler `2.0/sp1p6`; options `-O3,p`. Intact compiler section selected. |
| `GetLinkPlayerUnit` | `src/auto/ov009_02224284_part_02224688_cp14_022246AC_cp15_022246AC.c` | Check the peer slot is active and contains a unit record while interrupts are disabled. Compiler `2.0/sp2p2`; options `-O3,p`. Intact compiler section selected. |
| `IsOnlinePacketKindQueued` | `src/auto/ov010_02225F60_part_02226BE8_cp14_02226BE8_cp15_02226BE8.c` | Search pending online packets by kind under the scoped interrupt guard. Compiler `2.0/sp1p5`; options `-O3,p`. Intact compiler section selected. |
| `Ov010Online_GetQueuedPacketSize` | `src/auto/ov010_02228D1C_part_02229850_cp14_022298A0_cp15_022298A0.c` | Return the queued payload size plus its twelve-byte header, or zero for an empty queue. Compiler `2.0/sp1p5`; options `-O4,p`. Intact compiler section selected. |
