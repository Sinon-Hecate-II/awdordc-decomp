# Assembly and data linkage

## Why assembly is separate from C matching

Hand-written assembly, CPU register routines and compiler ABI helpers may need to remain assembly to preserve their exact semantics and instruction ordering. Checkpoint 08 also introduces **interim** symbolic assembly implementations for nonmatching C drafts. The two are not assumed to be the same category: a successful assembly match does not establish that a routine is impossible to express in C.

The new `.s` files are assembled with Clang targeting ARM946E-S/ARMv5TE. The original CodeWarrior linker accepts older ARM relocations, so `tools/assemble_arm.py` adapts ordinary ARM B/BL relocations only. It rejects unsupported BLX relocations. No original-object data is consulted by this build step. Original symbols and literal-pool references are retained. Consult the C draft identified by `assembly_code_map_08.json` when working towards a readable C implementation. Original C compiler assignments are preserved.

## Five newly linked data layouts

| Source | Address range (end exclusive) | Section | Bytes |
|---|---|---|---:|
| `src/asm/data/main_53_data.s` | `0x020FB1E4–0x02127884` | `.data` | 181,920 |
| `src/asm/data/main_54_data.s` | `0x021278A4–0x021279D8` | `.data` | 308 |
| `src/asm/data/main_34_bss.s` | `0x02150214–0x02156CDC` | `.bss` | 27,336 |
| `src/asm/data/ov004_1_rodata.s` | `0x02218BAC–0x02218BDC` | `.rodata` | 48 |
| `src/asm/data/ov004_1_data.s` | `0x02218BE0–0x0223C840` | `.data` | 146,528 |
| **Total** | | | **356,140** |

These layout reconstructions preserve symbols, data contents, pointer relocations and the original section boundaries. Some symbols identify known game data; others are address-based placeholders. A `.byte`, `.word` or `.zero` directive is a storage declaration, not a recovered high-level field definition. BSS counts toward memory-layout linkage but does not add initialised payload bytes to the ROM. Do not treat these data objects as fully understood C structures. Continue to infer fields from original callers and convert to C data declarations only when both layout and references match.

## Example workflow for replacing interim assembly with C

1. Look up the `.s` file and its C draft using `assembly_code_map_08.json`.
2. Compile the draft with the preserved compiler version and flags. Compare it to the corresponding original delinked object (including relocations, function order and padding).
3. Change the relevant `delinks.txt` entry back to the C source once the replacement is confirmed; remove the superseded `.s` from the build or retain it as non-built reference material outside `src/`.
4. Regenerate the build and run `ninja verify_link`, `cmp`, and a fresh objdiff report. Update the separate C/assembly coverage counts.
