# Assembly retention and the C/C++ completion target

The tracked YW2E ARM9 build contains 10,500 function symbols. One of these is a zero-length unknown marker in an overlay data section rather than an executable routine. All tracked objects are source-linked and the ROM is byte-identical, but that is a different measure from readable C/C++ recovery.

## Classification rules

The ledger assigns one status per tracked symbol:

| Status | Meaning | Count at checkpoint 12 |
| --- | --- | ---: |
| `matched_c` | Linked C/C++ object with verified matching bytes. Readability may still need work. | 9,168 |
| `retain_asm` | Deliberate assembly implementation of a CPU-specific instruction, entry sequence, or special register/calling contract. Excluded from the current high-level target. | 54 |
| `review_low_level` | Hardware-adjacent or compiler-runtime code where C, an intrinsic, or a small assembly helper might still be appropriate. Not excluded. | 11 |
| `review_compiler_thunk` | Observed adjusted-`this` tail-call thunk. Investigate class layout and compiler emission rather than hand-writing an independent C body. Not excluded. | 44 |
| `c_candidate` | Remaining assembly-backed routine; further matching or reverse engineering needed. Not excluded. | 1,222 |
| `nonroutine_marker` | Zero-length unknown symbol at `ov004:0x02227ecc`; no separate executable body. Excluded from the high-level target. | 1 |

A retained assembly routine is not a claim that *every* compiler or extension is incapable of reproducing it. It means that ordinary portable C cannot express the machine-level contract or that the project deliberately retains the verified low-level interface. A compiler intrinsic or appropriately emitted C/C++ helper could justify revisiting this decision. The original source, instruction details, and reason are recorded per routine. We do not classify a function as impossible merely because a compiler attempt failed, because the function is long, or because it lacks a readable draft.

## Current denominator

- Raw function-symbol total: 10,500.
- Deliberate assembly retention: 54.
- Nonroutine marker: 1.
- Adjusted C/C++ target: **10,445**.
- Verified linked C/C++: **9,168 / 10,445 (87.77%)**.
- Outstanding adjusted target: **1,277**.

Raw C/C++ coverage is 87.31% (9,168 / 10,500), while source linkage of the tracked program remains 100%. Neither figure means that every linked C function is already clean or fully understood. Objdiff's raw function denominator includes the separate `.text`-resident `BuildInfo` classification discrepancy; do not use that figure for the language ledger.

## Which routines are deliberately retained?

The reviewed set includes BIOS SVC wrappers (18), processor startup and protection setup, cache maintenance and CP15 control, IRQ/FIQ masking, processor-state and context save/restore, the interrupt-preserving timer wrapper, IRQ dispatch and continuation, and semihosting. Specific instructions and addresses are recorded in `assembly_classifications_12.json` and the full function ledger. Descriptive names proposed for address-named routines in the ledger are annotations, not global symbol renames.

In contrast, CLZ usage in otherwise ordinary logic, decompression routines that use SWPB, a timed loop, compiler-generated-style veneers and adjusted-`this` thunks remain review candidates. The linker/compiler can potentially emit some of these from higher-level constructs. Do not exclude an entire unit because one of its routines needs assembly.

## Maintaining the ledger

`function_language_ledger_12.tsv` is the spreadsheet-friendly view; the JSON file is the equivalent machine-readable snapshot. `remaining_assembly_12.json` groups the still-assembly-backed symbols by owning source and records known C drafts. A body-located status is only a navigation hint from a source-pattern scan, not a semantic or matching guarantee. A mapped draft may contain only declarations or differently named code. Start with the original symbol address, inspect the function's callers and instructions, and then recover its C interface and field meanings.

When promoting a candidate, keep the original per-file CodeWarrior version and reproduce exact instruction bytes, relocations and layout. Preserve the old assembly as a reference if useful, regenerate the delink/build configuration, and rerun strict ROM comparison and symbol checks. For a new retention decision, write an instruction-level rationale and update the count without deleting the symbol or its matching source. Keep source linkage, language coverage, and readability progress separate.
