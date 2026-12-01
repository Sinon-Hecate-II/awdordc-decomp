# Final source-linkage units — developer guide

Use `assembly_code_map_10.json` to locate the 44 new assembly files and their earlier C drafts, and `function_index_10.tsv` to find function addresses and sizes. Address-based names are retained when their meanings are not established. The assembly source uses symbolic external calls and pointers, ordinary assembler mnemonics where they reproduce the original instruction, and annotated `.inst` encodings for exact local branches or legacy opcodes. Encoded branches inside a unit assume the fixed original section layout. Do not move these instructions without rechecking their offsets.

## Startup and CPU-specific routines

- `cp10_main_02000000.s`: BIOS software-interrupt wrappers, startup entry point, memory protection configuration, backward decompression, autoload copying, and matrix math. The initial secure-area filler and embedded build information are preserved but are not reverse-engineered game logic.
- `cp10_itcm_01FF8000_part_01FF8000.s`: IRQ dispatch and context/interrupt handling in tightly coupled memory. Includes banked-register operations that require exact ARM instructions.
- `cp10__dsd_gap_main_0.s`, `cp10__dsd_gap_ov000_0.s`, `cp10__dsd_gap_ov009_0.s`, `cp10__dsd_gap_ov010_0.s`: static initialization routines. Their `.init` code is linked separately from `.ctor` pointer tables reconstructed in checkpoint 09. These run during initialization, not normal per-frame battle processing.

## Compiler runtime

- `cp10_main_02070B70.s` and `cp10_main_02071A64.s`: software floating-point and integer arithmetic, including division and multiplication helpers and embedded lookup tables. Do not rename standard compiler ABI symbols without checking compiler-generated references.
- `RuntimeDiv64SignedEntry` at `0x02071ed8`: signed 64-bit division entry path; shares the implementation beginning in the preceding routine. Formerly `.L_02071ed8`.
- `RuntimeU32DivNonzeroEntry` at `0x02072304`: shared unsigned 32-bit divide path after the divisor-zero guard; formerly `.L_02072304`.
- `cp10_main_02028038_part_0202827C.s`: population count (clears the highest set bit each iteration) and count-leading-zero helper.
- `cp10_main_0206DF88_part_0206E350.s`: decimal digit increment with carry propagation. Its high-level draft describes the decimal representation and can be used for future matching.

## Wireless overlay and interworking

The `cp10_ov001_0216AD74.s` through `cp10_ov001_02170830.s` units contain remaining Thumb routines related to room state, allocation hooks, message packing/unpacking and session progression. Known symbols such as `Ov001_AllocRoomBuffer`, `Ov001_FreeRoomBuffer`, `Ov001_SwapHalves`, `WhConnTaskAdvance` and `Ov001_SetRoomError` provide navigation anchors. The unidentified routines remain address-named; this guide does not assign unsupported packet semantics.

## Legacy relocation compatibility

The modern ARM ELF format marks Thumb function symbols with an odd value. This project's original linker uses even symbol addresses with instruction-set mapping symbols, and expects the original explicit RELA addends for branch relocations. `tools/assemble_arm.py` uses a source marker for the new compatibility path. It clears the Thumb symbol low bit and converts the new code's relocations to explicit RELA form. Ordinary ARM PC24 branch addends, Thumb call addends and ABS32 pointers are derived from the assembled ELF, without consulting the original ROM or original objects. The existing assembly path remains unchanged for earlier units.

The first integrated attempt exposed odd Thumb function addresses and wrong Thumb branch offsets. The corrected adapter resolves those defects; all original symbol addresses and full ROM bytes now match. When replacing a unit with C, use its original `file_compilers.json` version and verify `ninja verify_link` and `cmp`. Do not treat assembly linkage as completed C reconstruction.
