# Advance Wars: Days of Ruin / Dark Conflict — Decompilation

[![Progress](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)
[![Functions](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)

A work-in-progress decompilation of **Advance Wars: Days of Ruin** (also known as **Advance Wars: Dark Conflict**) for the Nintendo DS.

This decompilation currently only supports the USA version of **Advance Wars: Days of Ruin (YW2E)**. Support for the European version, **Advance Wars: Dark Conflict**, may be added in the future.

This project aims to reconstruct the game's code in readable C, understand its internal systems, and work towards matching the original compiled binaries as closely as possible. **It is not a completed, standalone game or a ROM download.**

The following decomplication is majority AI assisted (whatever you want to call it), i'll done a write up further down below to explain stuff  

> [!IMPORTANT]
> This repository is a work in progress. The tracked ARM9 code and data can be rebuilt from a mixture of C/C++ and assembly, but not every routine is fully understood or portable. Inactive drafts may be incomplete or nonmatching. A verified Nintendo DS ROM rebuild is not the same thing as a finished native port.

## Project goals and scope

The main goal is to make the **Days of Ruin game engine understandable and maintainable enough for a future native port**, while keeping a verified Nintendo DS matching build as the reference implementation.

- Preserve the existing reconstructed C/C++ functions, recovered names, structures and comments. Do not redo completed functions simply to increase a progress figure.
- Organise game code by subsystem: battle and combat rules, CPU AI, units, movement, terrain, maps, campaign and events, menus, save data and game modes.
- Identify dependencies on graphics, audio, input, memory management and other Nintendo DS platform services so that these can eventually be isolated behind portable interfaces.
- Separate game-specific logic from Nintendo SDK, compiler runtime and library code. Keep the dependencies needed for the original matching build intact.
- Review the remaining assembly-backed routines individually. Focus C reconstruction on genuinely unfinished game logic and routines that block portability, rather than requiring every hardware-specific routine or compiler-generated thunk to become C.
- Keep original ARM7 code and the embedded Nintendo Wi-Fi utility outside the native-port decompilation scope. Local retail ARM7 and other game assets are still needed when packaging the original DS ROM.

The subsystem organisation is an ongoing audit; the existing address-based source layout and retail linker order remain canonical for now. No native port is included in this repository yet.

## AI / Vibing Coding 

Nearly 90-95% of this Decomp was done by AI, i'm not inherently proud of that as i'm usually the type of guy who is pretty against AI But i knew when i saw with all these decomps going out people were just gonna use it to flex saying "They did this" when in reality its just AI i'm not gonna claim i did this as its nearly all AI i'm not gonna go into a whole rant on decomps and AI here seems pointless in Github readme but i'll list down below the models that were used in this decomp and how many tokens were used 

All of the AI models have been free* I haven't spent a single bit of money on this decomp, all of ChatGPT/Codex were through a free trial they had on Plus sub and the team were constantly doing resets every day which has allowed me to progress way quicker this must likely would have taken another month or two using this method considering the weekly resets. All the other models were through some sort of free API or Limited API but tldr i haven't spend a single bit of money

I'll post the token count from ChatGPT mainly once everything has finished

- Gemini 3.8 Flash
- Gemini 3.5 Flash Lite
- ChatGPT Codex (GPT-6.1 Sol Light/Medium)
- ChatGPT 6 Luna High
- ChatGPT 6 (Instant)
- Deepseek 4.1 Flash
- Deepseek 4 Flash 0731-1
- Qwen 3.8 27B
- Nemotron 3 Ultra 550b
- Beam 1.0
- Decomp Autopilot

## Progress and current verification

Decompilation progress is tracked on [ByteMatch](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp). The badges above link to the live public report. The figures below describe the **local Checkpoint 29 baseline**, not necessarily the latest commit reported by ByteMatch.

| Metric | Checkpoint 29 |
| --- | ---: |
| Tracked ARM9 symbols | 10,500 |
| Independently matching C/C++ functions | 9,381 |
| Assembly-backed routines still to review | 1,061 |
| Deliberately retained assembly routines | 54 |
| Compiler-emitted return labels | 3 |
| Non-function marker | 1 |
| Original ARM9 object fallbacks in the active link | 0 |
| Tracked data matching | 100% |
| Retail ROM byte comparison | 100% (67,108,864 bytes) |
| ARM9 module verification | 15/15 passed |
| Objdiff comparison units | 2,360/2,360 |
| CodeWarrior compiler variants preserved | 13 |

The local function inventory counts approximately 89.34% of all tracked symbols as independently matching C/C++. The remaining 1,061 assembly candidates cover the entire tracked ARM9 build, **not just the game engine**. The existing gameplay tracker provisionally classifies 4,642 of 5,046 symbols as matching C/C++, with 401 actual assembly candidates and three compiler labels remaining in that review group. The battle/AI overlay has 127 assembly candidates remaining. These figures are review queues, not a definitive count of functions that must be reconstructed for a native port.

### Understanding the matching figures

- **Exact code matching** measures matched code bytes; large unmatched functions can have a greater effect than many small ones.
- **Matching function count** measures the number of matching functions in the report. The public ByteMatch denominator and classification may differ from our internal symbol inventory.
- **Fuzzy matching** measures instruction similarity, not necessarily exact equality or readability.
- **Data matching** measures the tracked data layouts, not full recovery of every game asset or every C type.
- **ROM byte matching** verifies the complete packaged DS ROM against a local retail reference. Matching assembly and original local packaging inputs can contribute to this result; it does not mean the whole cartridge has been decompiled to C.

Checkpoint 29's local mixed C/C++ and assembly objdiff report recorded 99.96745% matched code, 99.992516% fuzzy matching and 100% data matching. Those mixed-language figures must not be interpreted as C-only completion or substituted for the live ByteMatch badges.

### Most recent verification

Checkpoint 29 passed an incremental Linux compilation, complete relink, full retail ROM comparison, original symbol checks and all 15 module checks. Host regression tests passed for movement-path counting and sprite-script processing. Checkpoint 26 also passed a fresh Linux source rebuild. The latest emulator smoke test was Checkpoint 27: **melonDS 1.1 reached the Days of Ruin (YW2E) title screen**. This is a boot check, not a complete gameplay test.

Windows Ninja syntax was checked at Checkpoint 29; a subsequent Windows build quoting issue was corrected in the generated Ninja file. Windows verification for the entire checkpoint is not independently recorded in the checkpoint logs. Existing compiler declaration and linker warnings remain. See [Checkpoint 29 notes](docs/GAMEPLAY_MATCHING_29.md) and [verification results](docs/verification_29.txt).

A source file existing in the repository does not mean it is fully understood, byte-matching or actively linked. Nonmatching drafts are retained for investigation but are not counted as completed functions.

## Repository layout

```text
awdordc-decomp/
├── config/
│   └── yw2e/
│       ├── arm9/             # Symbols, delinks, compiler and source options
│       └── clean/            # Frozen source-only ARM9 linker layout
├── include/                  # Shared types, structs, and declarations
│   ├── common.h
│   ├── coordinate_bits.h
│   ├── ov000_unit_entry.h
│   └── panel.h
├── src/
│   ├── auto/                 # Address-based C/C++ decompilation sources
│   └── asm/                  # Matching ARM/Thumb assembly and data
├── docs/                     # Architecture, matching guides and function inventories
│   └── gameplay/             # Provisional per-function game/SDK scope tracker
├── tools/
│   ├── configure.py          # Generate build.ninja
│   ├── build_clean.py        # Rebuild ARM9 from active source objects
│   ├── generate_objdiff_report.py # Generate and compress comparison reports
│   ├── audit_gameplay_progress.py # Regenerate the gameplay tracker
│   ├── same.py               # Compare built output against the original
│   ├── transform_dep.py      # Transform compiler dependency files
│   └── ninja_syntax.py       # Ninja file generation helper
├── extract/                  # Local original ROM and extracted inputs (ignored)
├── build/                    # Generated build output (ignored)
├── .gitignore
└── README.md
```

The repository includes the `config/yw2e/arm9/` configuration, including `config.yaml`, `file_compilers.json`, and supporting delink and symbol files. Local ROM inputs belong in `extract/`; the build system generates files such as `build.ninja` and `objdiff.json`, as well as build outputs. Both generated configuration files are local to the toolchain and excluded by `.gitignore`. Regenerate them after cloning or changing source/linkage configuration.

## Building

### Requirements

The build scripts and checked-in game configuration require:

- **Python 3** to run the project scripts.
- **Ninja** to execute generated build rules.
- **Clang** with the ARM target (tested with version 17), for linked assembly code and data. Use `--assembler /path/to/clang` if necessary.
- **[ds-decomp](https://github.com/AetiasHax/ds-decomp)** (`dsd`) to extract and delink Nintendo DS code, generate comparison data, and rebuild the ROM.
- **CodeWarrior for Nintendo DS**, with the required `mwccarm.exe` and `mwldarm.exe` executables. The default compiler selected by `tools/configure.py` is `2.0/sp1p5`; individual sources use versions specified in `file_compilers.json`. Checkpoint 29 uses 13 compiler variants; do not replace them with one compiler version. Per-source optimisation options are stored separately in `file_options.json`.
- **Wibo**, optionally, to run the Windows compiler binaries on Linux or macOS.
- A legally obtained copy of the **matching original Nintendo DS ROM**, for local verification.
- The included `config/yw2e/arm9/config.yaml` and related decompilation configuration files.

**Note:** The `yw2e` configuration is committed to this repository. You still need a matching original ROM and the external toolchain; the presence of configuration files alone does not guarantee a successful build.

### Configure

Clone the repository:

```bash
git clone https://github.com/Sinon-Hecate-II/awdordc-decomp.git
cd awdordc-decomp
```

Place your matching original **USA Days of Ruin (YW2E)** ROM at `extract/baserom.nds`. The repository already includes the `yw2e` configuration under `config/yw2e/arm9/`. The verified reference is 67,108,864 bytes, with ROM header title `ADWARSDS2` and game code `YW2E`. Its SHA-256 is:

```text
aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db
```

Use your own legally obtained original ROM. Dual Strike and European Dark Conflict ROMs are not compatible with this configuration.

Generate the Ninja build file:

```bash
python tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/codewarrior
```

On Linux or macOS, pass a path to Wibo when needed:

```bash
python tools/configure.py yw2e --dsd /path/to/dsd --compilers /path/to/codewarrior --wibo /path/to/wibo
```

The `yw2e` argument selects the configuration included in this repository. Tool paths are examples and must point to your local installations.

### Windows (PowerShell)

Use Windows-native Ninja, DSD, Python, Clang and CodeWarrior executables. Run from the project root and replace the example paths with your own installations. The compiler directory must contain the version subdirectories (for example `2.0/sp1p5/mwccarm.exe`), not just one compiler executable.

```powershell
New-Item -ItemType Directory -Force extract
# Place your original YW2E ROM in extract/baserom.nds first.
Get-FileHash .\extract\baserom.nds -Algorithm SHA256

python tools/configure.py yw2e `
    --dsd "C:/path/to/dsd.exe" `
    --compilers "C:/path/to/mwccarm" `
    --assembler "C:/Program Files/LLVM/bin/clang.exe"

.\ninja.exe prepare
.\ninja.exe
.\ninja.exe verify_link
```

If Ninja is installed on `PATH`, use `ninja` instead of `.\ninja.exe`. If your compiler installation requires a licence, use your own legitimate licence configuration. The generator can set `LM_LICENSE_FILE` to the `license.dat` in the supplied compiler directory on Windows. Do not publish the licence file.

**Common Windows errors:**

| Error | What to check |
| --- | --- |
| `extract/baserom.nds ... missing` | The original ROM must be inside `extract/`, not the project root. |
| CodeWarrior reports `Specified file 'off'' not found` | Regenerate `build.ninja` on Windows. Windows compiler arguments containing spaces require double quotes, e.g. `-pragma "opt_dead_assignments off"`, rather than single quotes. |
| Missing compiler or assembler | Check the configured paths and all required compiler variants. Clang must support the ARM target. |
| Unexpected mismatch after updating | Check the ROM hash, compiler versions and per-source options. Regenerate the local build configuration; do not overwrite matching C with nonmatching drafts. |

### Build targets

Once configuration is available and `build.ninja` has been generated:

| Command | Purpose |
| --- | --- |
| `ninja` | Run the default compilation, comparison-data generation, and ROM verification workflow. |
| `ninja prepare` | Prepare decompilation inputs, comparisons, and source objects. |
| `ninja rom` | Rebuild and compare the ROM against the supplied original. |
| `ninja -k 0 all_source` | Attempt to compile all source files, continuing after errors. |
| `ninja verify_link` | Rebuild and check ROM bytes, modules and original linked symbol addresses. |

Successful ROM verification requires a matching original and compatible compiler/linker configuration. These commands describe what the build script defines; they are **not** a claim that the current checkout builds successfully.

### Clean ARM9 source build

The separate `tools/build_clean.py` workflow uses the frozen layout in `config/yw2e/clean/` to rebuild the active ARM9 sources without original ARM9 object fallbacks or delinking. It requires a fresh build directory and the appropriate compiler/assembler tools. Original ARM7 and game assets are still needed to package a retail DS ROM. See [clean build requirements](docs/BUILD_REQUIREMENTS_16.md) for the workflow and limitations. Use the normal matching build to verify changes and refresh the frozen layout when linkage changes.

## Objdiff and ByteMatch reporting

The generated `objdiff.json` describes the full comparison set. Run `ninja prepare` before generating a report. Keep the full configuration for public progress reporting; use the separate gameplay inventories when reviewing only the game engine.

The included Python report helper can generate and compress comparison reports without needing personal PowerShell scripts. For example, on Windows with the executables in the project directory:

```powershell
python tools/generate_objdiff_report.py generate --ninja .\ninja.exe --objdiff .\objdiff-cli1.exe
python tools/generate_objdiff_report.py compress
python tools/generate_objdiff_report.py check-compressed
```

This produces `build/yw2e/report.json` and `build/yw2e/report.json.gz`. Use your installed compatible Objdiff CLI executable name/path. See the [ByteMatch getting started guide](https://bytematch.dev/docs/getting-started) for report upload setup and authentication. Personal `report.ps1`, `compress.ps1` and `reportupload.ps1` scripts are local-only and not required to be committed.

A report should describe the source commit that was actually compiled. Commit and push the source changes, build that checkout, and use the full commit SHA returned by `git rev-parse HEAD` when uploading. An extracted ZIP without Git history cannot provide a commit SHA. If an upload script reports a null-valued expression or ByteMatch rejects the commit, check that `git rev-parse HEAD` returns a valid SHA and that the corresponding commit exists in the remote repository.

Keep upload credentials private. Do not commit generated reports, compiler licences or personal toolchain paths.

## Developer documentation

- [Developer documentation index](docs/README.md)
- [Architecture](docs/ARCHITECTURE.md) and [matching workflow](docs/MATCHING.md)
- [Assembly retention policy](docs/ASM_POLICY.md) and [data catalog](docs/DATA_CATALOG.md)
- [Native-port preparation](docs/PORT_PREPARATION_17.md) and [game-engine scope audit](docs/GAME_ENGINE_SCOPE_20.md)
- [Battle-rule data](docs/BATTLE_RULE_DATA_18.md) and [gameplay rules](docs/GAMEPLAY_RULES_19.md)
- [Gameplay completion tracker](docs/gameplay/README.md) and [complete function inventory](docs/gameplay/all_functions.tsv)
- [Checkpoint 29 reconstruction notes](docs/GAMEPLAY_MATCHING_29.md) and [verification](docs/verification_29.txt)

The gameplay inventory separates game-focused, mixed-module, SDK/library-review, retained-assembly and non-function groups. Classifications are provisional: mixed or SDK-heavy modules can still contain game-specific code. Review functions and dependencies before deciding what is needed for the native engine.

## Working on the decompilation

Source files under `src/auto/` are predominantly separated by memory address. Names such as `main_02000000.c`, `itcm_01FF8000.c`, and `ov000_02169020.c` identify the original memory region and starting address rather than a fully reverse-engineered subsystem.

When improving code:

1. Check the existing function inventory and comments first. Prefer subsystem classification and dependency documentation for already completed functions; select genuinely unfinished or unclear game routines for reconstruction. Inspect original objects and disassembly where needed.
2. Replace unclear generated code with readable, behaviorally equivalent C, preserving known addresses and interfaces where relevant.
3. Compile with the configured CodeWarrior version and flags.
4. Compare generated objects to the original with the generated `objdiff.json` and your preferred compatible diff tooling.
5. Check the effect of the change on matching and builds before considering it complete. Run `ninja verify_link` after changes to active source or linkage; use focused host tests and, where appropriate, a Days of Ruin emulator test.
6. Update function names, structures, subsystem ownership and documentation as supported by the evidence. Preserve active matching source and keep inactive drafts, deliberate assembly and compiler labels separate in progress accounting.

Matching the original binary can depend on seemingly minor details such as types, compiler versions, optimization flags, expression order, and structure layouts.

## Contributing

Contributions that improve readability, document game structures, identify functions, or advance matching are welcome.

Please keep changes focused, explain what was identified or fixed, and include any relevant object comparisons or build results. Avoid committing copyrighted ROMs, extracted commercial assets, proprietary compiler binaries, or generated build output.

### Before publishing changes

The project `.gitignore` excludes original ROM inputs, extracted assets, generated build and comparison files, proprietary compiler binaries and licences, local reporting scripts, archives and credentials. Keep source, headers, required configuration and useful documentation in Git. Audit any raw retail-derived material before public redistribution; a file extension or `.gitignore` rule alone is not a rights or security check.

Check that ignored files are not already tracked and review your staged changes before pushing:

```sh
git ls-files -ci --exclude-standard
git add -n .
git status
git diff --cached --stat
```

If files are already tracked, adding ignore rules does not remove them from Git history. Review the files before untracking them, and address any previously committed proprietary material or secrets appropriately. Contributors should generate `build.ninja` and `objdiff.json` locally rather than committing machine-specific copies.

You can open an [issue](https://github.com/Sinon-Hecate-II/awdordc-decomp/issues) to discuss findings or propose a change.

## Legal notice

This is an **unofficial fan reverse-engineering project**. It is not affiliated with, endorsed by, or supported by Nintendo, Intelligent Systems, or any other rights holder.

**Advance Wars**, **Days of Ruin**, and **Dark Conflict**, together with the original game's code, artwork, music, and other assets, belong to their respective rights holders. This repository is intended for research, preservation, and technical understanding. No original ROM is provided. You are responsible for obtaining any required tools and game files legally and complying with applicable law.

## License

Original material in this project that its contributors have the rights to dedicate is made available under [CC0 1.0 Universal](https://creativecommons.org/publicdomain/zero/1.0/).

Attribution is not required, but credit to the project and its contributors is always appreciated.

This dedication does not apply to Nintendo or Intelligent Systems intellectual property, third-party code, proprietary tools, or other material that contributors do not have the rights to license.

Advance Wars: Days of Ruin and its original game code and assets remain the intellectual property of their respective rights holders.

## Credits

- **[Sinon-Hecate-II](https://github.com/Sinon-Hecate-II)** — project repository and decompilation work.
- **[ds-decomp](https://github.com/AetiasHax/ds-decomp)** — Nintendo DS decompilation tooling used by the project.
- **[ByteMatch](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)** — public matching-progress tracking.
- **Nintendo / Intelligent Systems** — original game and intellectual property.

---

*This project is a work in progress; progress and build compatibility may change as the decompilation develops.*

## Checkpoint history

<details>
<summary>Archived development milestones (Checkpoints 01–29)</summary>

### Checkpoint 01 — initial linkage

See [checkpoint 01](docs/CHECKPOINT_01.md) for the initial archived matching metrics, staged C linkage and verification workflow. Historical generated report files listed below may be available only in local checkpoint archives.

### Checkpoint 02 — verified mixed C/retail linkage

See [checkpoint 02](docs/CHECKPOINT_02.md) and [verified link units](docs/verified_link_units.json). 104 source objects (including a DTCM data unit) now participate in a byte-identical USA ROM rebuild; remaining original delinked objects are still required. `ninja verify_link` verifies the ROM, each module, and symbol addresses. This is not a claim of full source reconstruction or a newly measured global matching percentage.

### Checkpoint 03 — strict verified C linkage

See [checkpoint 03](docs/CHECKPOINT_03.md), [current linked units](docs/verified_link_units.json), `docs/objdiff_report_03.json` (local report) and [compiler usage](docs/compiler_usage_03.json). 126 source objects (117 code and 9 data units) are linked into a strictly byte-identical ROM. All 550 source files compile; original fallback objects remain for unlinked units. The build uses per-source compiler versions; `ninja verify_link` now enforces equal ROM length and bytes.

### Checkpoint 04 — 3,182 verified linked functions

See [checkpoint 04](docs/CHECKPOINT_04.md), [linked units](docs/verified_link_units.json), [split unit inventory](docs/split_units_04.json), and `docs/objdiff_report_04.json` (local report). 181 compiled source objects are linked; 3,182 functions (30.30%) and 388,752 code bytes are reconstructed and linked. The full ROM remains strictly byte-identical. All 623 source files compile, and all 13 compiler variants remain configured. Use a fresh source directory when updating.

### Checkpoint 05 — 5,444 verified linked functions

See [checkpoint 05](docs/CHECKPOINT_05.md), [linked units](docs/verified_link_units.json), [split inventory](docs/split_units_05.json), and `docs/objdiff_report_05.json` (local report). 387 C/C++ objects are linked, covering 5,444 functions, 612,712 code bytes, and 21,924 data bytes (including BSS). All 904 sources compile, and all 13 compiler versions remain configured. The complete ROM is strictly byte-identical. Extract into a fresh directory.

### Checkpoint 06 — 9,027 verified linked functions

See [checkpoint 06](docs/CHECKPOINT_06.md), [linked units](docs/verified_link_units.json), [split inventory](docs/split_units_06.json) and [compiler usage](docs/compiler_usage_06.json). 1,027 C source objects link from reconstructed source, covering 9,027 functions (85.97%), 1,137,520 code bytes and 21,924 data bytes. All 13 compiler variants remain configured. Strict verification of every ROM byte and all original symbol addresses passed. Remaining original delinked objects are still required. Extract into a fresh directory when updating.

### Checkpoint 07 — 9,150 verified linked functions, 171,784 linked data bytes

See the new [developer documentation index](docs/README.md), [architecture guide](docs/ARCHITECTURE.md), [matching workflow](docs/MATCHING.md), [data catalog](docs/DATA_CATALOG.md), [function guide](docs/FUNCTION_GUIDE.md) and [checkpoint 07](docs/CHECKPOINT_07.md). This checkpoint adds 123 linked functions and 149,860 bytes of data (including BSS), with 1,191 actual source-linked objects and all 13 compiler variants retained. Every ROM byte and original symbol address matches. The remaining portions still use original delinked objects. Extract into a fresh directory when updating.

### Checkpoint 08 — 10,153 linked functions, 50.99% linked data

The verified build links 9,151 C/C++ functions and 1,002 interim or low-level assembly functions, plus 527,924 data bytes including BSS. All original C drafts and all 13 CodeWarrior versions are retained. The mixed-language matching score is not a C-only score. The complete ROM passed strict byte comparison and original symbol checks. See [checkpoint 08](docs/CHECKPOINT_08.md) and [assembly and data guide](docs/ASSEMBLY_AND_DATA.md). Original delinked objects are still required for the remaining units.

### Checkpoint 09 — complete tracked data-layout linkage

All 1,035,416 tracked ARM9 data bytes (including BSS) now link from C or symbolic assembly source. The integrated build of 2,056 source objects and 44 original code fallbacks passes strict ROM and symbol verification. Code and compiler assignments are unchanged. See [checkpoint 09](docs/CHECKPOINT_09.md), [data layout guide](docs/DATA_LAYOUTS_09.md), and [data symbol index](docs/data_symbol_index_09.tsv). This is layout reconstruction, not fully typed C or whole-cartridge source recovery.

### Checkpoint 10 — all tracked ARM9 objects source-linked

The final 44 code fallbacks have been replaced with matching ARM/Thumb assembly. The tracked build now links 2,100 source objects and zero original objects, with 10,500 function symbols (9,151 C/C++, 1,349 assembly) and 100% tracked data layout coverage. Full ROM verification passes byte-for-byte. This is not a claim of 100% C decompilation or complete ARM7/filesystem reconstruction. See [checkpoint 10](docs/CHECKPOINT_10.md) and [final code guide](docs/FINAL_CODE_GUIDE_10.md).

### Checkpoint 11 — readable C and semantic cleanup

The tracked ARM9 build still matches the original ROM byte for byte. Sixteen assembly functions were replaced with matching C, increasing the count to 9,167 C/C++ function symbols and leaving 1,333 assembly-side symbols. Eighteen canonical function names were recovered/standardised, and 29 retained assembly functions have additional behavior comments. All 13 compiler versions and existing per-file assignments remain. See [cleanup guide](docs/CLEANUP_GUIDE_11.md), [checkpoint 11](docs/CHECKPOINT_11.md), and `docs/remaining_assembly_11.json`. This is a verified incremental readability improvement, not completion of the high-level decompilation.

### Checkpoint 12 — per-function assembly classification

The tracked ARM9 build remains byte-identical. `LoadWordsBigEndian` is now linked from matching C, bringing the count to 9,168 C/C++ function symbols. A conservative language ledger identifies 54 deliberate assembly retentions and one zero-size marker, giving a current high-level target of 10,445 and leaving 1,277 C/C++ candidates. The ledger keeps potentially compiler-generated thunks and other low-level candidates in the target. Fourteen additional readable C drafts compile but remain unlinked because their code does not yet match. See [assembly policy](docs/ASM_POLICY.md), [checkpoint 12](docs/CHECKPOINT_12.md), and `docs/function_language_ledger_12.tsv` for the complete symbol-by-symbol inventory. All 13 compiler versions remain assigned as before.


### Checkpoint 13

9,183 verified matching C/C++ functions; 54 reviewed assembly routines, one marker and 1,262 remaining C/C++ candidates. Full ROM byte comparison passed. See [checkpoint notes](docs/CHECKPOINT_13.md), [function ledger](docs/function_language_ledger_13.tsv) and `docs/objdiff_report_13.json` (local report).


### Checkpoint 14

9,361 matching C/C++ functions, 54 reviewed assembly routines, one marker and 1,084 remaining C/C++ candidates. Full ROM comparison passed. See [checkpoint notes](docs/CHECKPOINT_14.md), [function ledger](docs/function_language_ledger_14.tsv) and `docs/objdiff_report_14.json` (local report).


### Checkpoint 15

9,372 matching C/C++ functions, 54 reviewed assembly routines, one marker and 1,073 remaining C/C++ candidates. Full ROM comparison passed. See [checkpoint notes](docs/CHECKPOINT_15.md), [function ledger](docs/function_language_ledger_15.tsv) and `docs/objdiff_report_15.json` (local report).

### Checkpoint 16 — clean ARM9 build from source

All 10,500 tracked ARM9 symbols already link, including 9,372 matching C/C++ routines, 54 reviewed assembly routines, 1,073 other assembly-backed candidates, and one non-function marker. No additional C conversions are required for ARM9 linkage. `tools/build_clean.py` builds only the 2,327 active sources with their existing compiler settings and a checked-in, fixed link layout; it does not require the original ARM9 modules, delinked objects or original ROM. Local ARM7 and game assets are still needed for ROM packaging. See [clean build requirements](docs/BUILD_REQUIREMENTS_16.md), [function build inventory](docs/function_build_inventory_16.tsv) and [ARM7 layout](docs/arm7_layout_16.json). The earlier cartridge-completeness proposal has been superseded: ARM7 and the embedded Wi-Fi utility are out of scope for the future native-port goal. No commercial ROM, extracted assets or proprietary tools are included.

### Checkpoint 17 — native-port preparation (ARM9 only)

The ARM9 game code and data remain fully source-linked and byte-identical to retail. Five read-only tables (108 bytes) have moved from assembly to typed C; five assembly-backed game-function drafts are cleaned and compile but remain inactive. The new dependency audit prioritises battle, AI, campaign, movement, save and presentation functions. ARM7 and the embedded Wi-Fi utility will remain untouched. See [port preparation guide](docs/PORT_PREPARATION_17.md) and [checkpoint 17](docs/CHECKPOINT_17.md).

### Checkpoint 18 — typed battle-rule data

All 27 unit kind records, four movement-cost matrices and twenty other terrain/AI lookup tables now compile from C (4,940 additional bytes). The 28 legacy field aliases are exported through metadata-only tooling; all ARM9 module hashes, symbols and the complete ROM match. See [battle data guide](docs/BATTLE_RULE_DATA_18.md), [checkpoint 18](docs/CHECKPOINT_18.md) and `tools/test_battle_rule_data.py`. ARM7 remains out of scope.

### Checkpoint 19 — gameplay rules and production

The full commander rule table (28 rows, 2,016 bytes) now links from readable C. `ProduceUnit` is exact matching C with the correct current-player argument. See [gameplay rules](docs/GAMEPLAY_RULES_19.md). Full ROM equality and 100% data matching remain; the supplied Windows Ninja file uses the explicit LLVM 17 path and the current objdiff configuration covers all 2,359 units. Original PowerShell reporting workflow is unchanged. ARM7 remains outside scope.

### Checkpoint 20: game-engine scope

See [game-engine scope and AI structures](docs/GAME_ENGINE_SCOPE_20.md). The new scope ledger separates game-facing review priorities from SDK/runtime and mixed modules without claiming a final engine-only percentage. The full ROM remains byte-identical; 792 bytes of AI target-group storage now have a typed C definition. No newly promoted C functions in this checkpoint. The supplied Windows Ninja/objdiff files include the new data object and preserve the explicit LLVM path.

### Checkpoint 21: AI movement and gameplay reconstruction

See [gameplay matching and readability](docs/GAMEPLAY_MATCHING_21.md). Both AI movement-range predicates now compile from matching C with a shared typed map view, and four additional gameplay/presentation drafts have clearer names, comments and corrected semantics. Host tests pass; the full ROM is still byte-identical. Updated Windows Ninja, objdiff and clean-link manifests are included. `docs/game_readability_21.tsv` inventories existing named/commented C bodies without claiming a complete semantic review.

### Checkpoint 22: independent gameplay progress

See [gameplay completion tracker](docs/gameplay/README.md). All 10,500 tracked ARM9 symbols are partitioned into game-focused, mixed, library review, retained assembly and non-function groups. The provisional game-focused baseline is 4,636 matching C/C++ functions out of 5,046, with 410 candidates remaining; 206 linked C functions also require readability review. The scope is provisional, not a proof that other functions are unnecessary. All 2,360 objdiff units remain in the full comparison. This metadata-only checkpoint preserves the working Windows Ninja file, source layout and reporting scripts; no gameplay code or data was changed.

### Checkpoint 23: AI unit ordering and battle readability

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_23.md): `MoveSelectedAiUnitLast` now matches from readable C, two further AI drafts were corrected and tested, and twelve active battle functions received reviewed comments. The independent gameplay tracker reports 4,637 / 5,046 matching C functions (409 provisional candidates remain). All 2,361 objdiff units are included; the rebuilt ROM still matches byte-for-byte. The Windows Ninja configuration retains the explicit LLVM path and the original report scripts are unchanged.

### Checkpoint 24: naval-threat and map-order AI

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_24.md): two new matching C functions, 654 / 782 battle/AI functions and 4,639 / 5,046 provisional gameplay functions now matched. The complete ROM is byte-identical. All 2,361 comparison units and the Windows LLVM 17 build configuration are current.

### Checkpoint 25: game projection and battle documentation

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_25.md): `ProjectPoint` is now matching C, and nine battle/AI functions have clearer documentation. The provisional gameplay tracker is 4,640 / 5,046 matching C functions; battle/AI remains at 654 / 782. The ROM is byte-identical, objdiff and Windows Ninja are updated, and original reporting scripts are unchanged.

### Checkpoint 26: AI range draft safety and clean rebuild

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_26.md): two inactive AI range drafts have unsigned packed-field extraction and host regression tests; earlier near-match bodies are retained for compiler investigation. No new exact C replacement was found. A fresh Linux rebuild of the unchanged active layout reproduced the retail ROM byte-for-byte. The provisional gameplay and battle/AI matching counts remain 4,640 / 5,046 and 654 / 782 respectively.

### Checkpoint 27: message-box teardown and emulator boot

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_27.md): one new exact C routine replaces message-box teardown assembly. Gameplay 4,641 / 5,046, battle/AI 654 / 782. Incremental link and strict retail ROM comparison passed. melonDS 1.1 reached the YW2E Days of Ruin title screen. See [verification](docs/verification_27.txt).

### Checkpoint 28: matching move-path C

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_28.md): `MarkUnitMovePath` now links from matching C. Its trailing compiler-generated epilogue retains the original symbol boundary using metadata only and is not counted as another C function. Gameplay 4,642 / 5,046; battle/AI overlay 654 / 782. Full incremental link, strict ROM comparison, module and symbol checks passed. See [verification](docs/verification_28.txt) and `tools/test_gameplay_28.py`.

### Checkpoint 29: movement step and sprite script counting

[Gameplay matching notes](docs/GAMEPLAY_MATCHING_29.md): two previously assembly-backed functions now link from matching C, including one battle/AI overlay routine. Two old return-only C stubs are preserved as compiler-emitted labels, so the independent C count remains unchanged while real assembly candidates fall to 401 gameplay / 127 battle. The rebuilt ROM is byte-identical; module and symbol verification passed. `docs/objdiff_report_29.json` (local report) covers all 2,360 units. See [verification](docs/verification_29.txt) and `tools/test_gameplay_29.py`.

</details>
