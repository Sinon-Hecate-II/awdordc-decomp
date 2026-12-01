# Checkpoint 16: what is actually required for a clean ROM build?

## Scope and definition

A byte-identical cartridge cannot have arbitrary unused functions removed: its original code, data, addresses, padding and asset bytes must be retained. A playable, nonmatching reimplementation is a different target. A function compiled from matching assembly is just as valid a linker input as matching C. Converting it into C is a readability/reverse-engineering task, not a prerequisite for this matching ARM9 build.

The previous build used the original ROM at configuration time for DSD's delinking and layout generation. The new `tools/build_clean.py` uses a frozen, reviewed linker script, ordered source-object list and module metadata from checkpoint 15. It recompiles only the 2,327 active sources and requires no original ARM9 objects, original ARM9 executable, or base ROM for the ARM9 build. It refuses to reuse an existing build directory. No changes to function implementations or compiler assignments were made in checkpoint 16. This fixed-layout workflow is intended for this matching checkpoint, not arbitrary changes to overlay layout or new source units. The regular `tools/configure.py`/Ninja verification workflow remains available for changing the layout and generating objdiff reports.

## Function inventory

| Classification | Count | Build status |
| --- | ---: | --- |
| Verified matching C/C++ | 9,372 | Already source-linked |
| Reviewed assembly retention | 54 | Already source-linked; retain hardware/ABI behavior |
| Ordinary C candidates | 1,018 | Already source-linked in assembly |
| Compiler-generated thunk candidates | 44 | Already source-linked in assembly |
| Other low-level candidates | 11 | Already source-linked in assembly |
| Zero-size non-function marker | 1 | Retain layout, not a routine |
| Total | 10,500 | No unresolved ARM9 function linkage |

Of the 3,085 source files, 2,327 are active (1,413 C files, 788 code assembly files and 126 assembly data files); 758 are inactive drafts or superseded units. Do not delete the drafts merely because they are not needed for the current build: they are the starting point for future C reconstruction. No active assembly source uses an `.incbin` directive (checked by scanning active `.s` files).

`function_build_inventory_16.tsv` lists every tracked symbol, module, address, size, language, source, C draft, reason for assembly and build status. `source_build_inventory_16.tsv` lists the actual active/inactive files. `c_reconstruction_priorities_16.tsv` ranks the 1,073 non-excluded assembly-backed candidates by recorded incoming relocations to their exact module/address (with the Thumb low bit masked). This is a heuristic for code understanding, NOT a sound reachability or dead-code analysis: callbacks, interrupts, computed branches, function pointers, static initialisers, overlay loading and calls within an object may not appear as external relocations. A zero count is not evidence that a function can be removed. No functions were eliminated.

### Recommended optional high-level reconstruction priorities

| Symbol | Recorded incoming relocation references | Why study it |
| --- | ---: | --- |
| `MI_CpuCopy8` | 293 | Shared memory copy |
| `MI_CpuFill8` | 231 | Shared memory fill |
| `HeapFreeBlock` | 194 | Heap management |
| `MI_CpuCopy32` | 107 | Shared word copy |
| `InitUnitSprite` | 105 | Unit sprite initialisation |
| `HeapAllocBlock` | 66 | Heap allocation |
| `MI_CpuFill32` | 65 | Shared word fill |
| `RuntimeDoubleMultiply` | 63 | Compiler-runtime arithmetic |
| `SetMapCursor` | 63 | Battle-map cursor |
| `_ll_udiv` | 53 | Compiler ABI division helper |

These are not outstanding build blockers. Preserve compiler ABI and reviewed hardware assembly instead of forcing every routine into C. Continue treating exact C coverage separately from total source linkage.

## Remaining cartridge inputs outside the tracked ARM9 program

1. Main ARM7 executable: `extract/yw2e/arm7/arm7.bin` (159,160 bytes). It is copied locally when packaging the ROM, not produced by the ARM9 project. ARM7's function count is unknown; it is not part of the 10,500 count.
2. NitroFS assets: 3,698 files, 49,493,389 bytes of extracted payload (not ROM allocation/padding). Includes graphics, audio, maps, scripts and other data.
3. `dwc/utility.bin` (929,892 bytes, counted among NitroFS assets) contains an embedded valid NDS header at offset `0x8cc6c` with title NINTENDO, game code NTRJ and valid header CRC. Its header declares ARM9 size 124,064 and ARM7 size 155,644. These are separate advertised program sizes, not yet reconstructed code or verified directly extractable ROM ranges; the utility may use packing/encoding. See `embedded_utility_16.json`. The scan for matching header-logo bytes is not exhaustive for compressed/encoded executables.
4. Cartridge header, logo, banner, file ordering and the local ARM9 HMAC key file are packaging inputs. The secure-area checksum is normalised only after verifying the secure-area SHA-256 against the reference. The final ROM length and digest must match.

Original commercial assets and proprietary toolchains must be supplied locally and are not distributed in the source archive.

## ARM7 investigation

The ARM7 startup uses ARM7TDMI instructions and its module-parameter pointer at file offset `0x184` points to `0x023801d0`. The autoload table is at file offset `0x26da0`, length 24 bytes. Parsing its two entries gives:

| Region | Runtime address | File offset | Initialised bytes | BSS bytes |
| --- | --- | --- | ---: | ---: |
| Static startup | `0x02380000` | `0x0` | 488 | 0 |
| WRAM autoload | `0x037f8000` | `0x1e8` | 62,340 | 15,984 |
| Main RAM autoload | `0x027e0000` | `0xf56c` | 96,308 | 6,504 |

Initialised regions plus the autoload table account for all 159,160 bytes. BSS is not file payload. The initial startup disassembly confirms entry/setup at `0x02380000` (sets CPSR modes and stacks), autoload copy/zero at `0x02380118` (called from entry), and a RAM probing routine at `0x0238018c` (called after initialisation). These names describe observed operations, not the exact original SDK symbol spellings. The remaining ARM7 functions and data boundaries are not yet catalogued.

The supplied Dual Strike reference (`docs/issues/0013-arm7-from-objects.md`, `docs/issues/0042-arm7-decompilation.md`, `tools/arm7.py`, `tools/arm7_init.py`, `config/AWRE/arm7/`) documents a similar three-region ARM7 arrangement and a workaround for DSD 0.12.1's ARM9-only tooling. Its ARM7 parameters differ (e.g. main RAM at `0x027c0000`, startup parameters at `0x158`); do not copy its addresses, function count or compiler assignments. Use it to build YW2E-specific ARM7 discovery/delinking, then validate ARM7 independently. Sound, PXI, wireless, touch/power, interrupt handlers and startup are useful candidate areas to investigate against the reference, not an already confirmed YW2E function classification.

Historical recommendation (superseded by checkpoint 17): full cartridge source completeness would require ARM7 and embedded utility reconstruction. For the actual native-port objective, these are out of scope; preserve them only for retail packaging and concentrate on ARM9 game logic and platform boundaries. See [port preparation](PORT_PREPARATION_17.md).

## Clean Linux build instructions

Extract this checkpoint into a fresh directory. Use the same supplied CodeWarrior collection and Wibo as before; Clang assembles ARM/Thumb files. `--compilers` must point at the directory containing `2.0/sp1p5/mwccarm.exe` and the other configured compiler versions. No DSD or ROM is needed for the ARM9-only target:

```sh
python3 -S tools/build_clean.py \
  --compilers /path/to/mwccarm \
  --wibo /path/to/wibo --jobs 4
```

Outputs are `build/yw2e/arm9.o` and the 15 binary modules in `build/yw2e/build/`. The script compares SHA-256 of all those modules with the verified checkpoint. The per-source compiler version, optimisation flags and selected function sections are read from the existing configuration.

To also build the cartridge, locally extract assets from your own matching ROM into `extract/yw2e` once:

```sh
/path/to/dsd rom extract --rom /path/to/your/baserom.nds --output-path extract/yw2e
```

In a fresh build directory run:

```sh
python3 -S tools/build_clean.py \
  --compilers /path/to/mwccarm --wibo /path/to/wibo \
  --dsd /path/to/dsd --rom --jobs 4
```

The only required local extraction inputs for that packaging step are `arm7/arm7.bin`, `arm7/arm7.yaml`, `arm9/hmac_sha1_key.bin`, `header.yaml`, `header_logo.png`, `path_order.txt`, `banner/`, and `files/`. The new build does not read extracted ARM9 executable modules, extracted overlays or `extract/baserom.nds`; these need not be present. The output is `build/yw2e/yw2e.nds`. ROM hash validation is strict and uses a fixed reference SHA-256 and size; for changed game builds use an appropriately reviewed verification workflow instead. The original matching build and objdiff remain available.

This build path is tested on Linux only; no emulator/gameplay or Windows test is claimed. The fixed metadata must be regenerated when the active link layout changes. No new C coverage or fuzzy matching percentage is claimed.
