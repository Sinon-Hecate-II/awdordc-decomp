## Building

### Requirements

The build scripts and checked-in game configuration require:

- **Python 3** to run the project scripts.
- **Ninja** to execute generated build rules.
- **Clang** with the ARM target (tested with version 17), for linked assembly code and data. Use `--assembler /path/to/clang` if necessary.
- **[ds-decomp](https://github.com/AetiasHax/ds-decomp)** (`dsd`) to extract and delink Nintendo DS code, generate comparison data, and rebuild the ROM.
- **CodeWarrior for Nintendo DS**, with the required `mwccarm.exe` and `mwldarm.exe` executables. The default compiler selected by `tools/configure.py` is `2.0/sp1p5`; individual sources use versions specified in `file_compilers.json`. The project uses 13 compiler variants; do not replace them with one compiler version. Per-source optimisation options are stored separately in `file_options.json`.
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

Successful ROM verification requires a matching original and compatible compiler/linker configuration. Toolchain paths and compiler variants must match your local installation.

### Clean ARM9 source build

The separate `tools/build_clean.py` workflow uses the frozen layout in `config/yw2e/clean/` to rebuild the active ARM9 sources without original ARM9 object fallbacks or delinking. It requires a fresh build directory and the appropriate compiler/assembler tools. Original ARM7 and game assets are still needed to package a retail DS ROM. On Linux, run `python3 -S tools/build_clean.py --compilers /path/to/mwccarm --wibo /path/to/wibo --jobs 4` in a fresh checkout. For ROM packaging, supply the original local extraction inputs and add `--dsd /path/to/dsd --rom`. Use the normal matching build to verify changes and refresh the frozen layout when linkage changes.
