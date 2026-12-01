# Checkpoint 16 — clean source build and dependency audit

No C function conversions or changes to the game implementation in this checkpoint. The 9,372 verified C/C++ functions, 54 deliberately retained assembly routines, 1,073 unresolved high-level candidates and one non-function marker remain as in checkpoint 15. All 13 existing compiler versions and per-source configuration remain unchanged. The 99.992516% mixed-language objdiff result is carried forward from checkpoint 15, not a fresh objdiff run.

## Verification

A fresh directory was extracted from checkpoint 15. A preliminary build attempt was stopped to avoid unnecessary Python interpreter startup overhead; the final test started from an empty build directory. All 2,327 active objects were compiled anew using `tools/build_clean.py`, which groups C by compiler, language and exact flags, assembles each `.s` through the existing adapter, and applies the configured seven opt-in compiler section selections. No original delinked object, original ARM9 binary, original overlay binary or base ROM was present in that directory. Only the local ARM7 image, filesystem assets and cartridge metadata were copied into its extraction tree. The newly built 15 ARM9 modules matched the checkpoint's expected SHA-256 values. DSD packaged the ROM from the fresh modules and local assets, with secure-area checksum normalisation guarded by an exact SHA-256. Independent `cmp` against the original located outside the build directory passed; `dsd check symbols` with the original project configuration also passed against the new ELF. The linker continues to emit the pre-existing inconsistent `TextState`/`TextState0209` structure-name warnings. No Windows or gameplay test was performed.

- Complete ROM: 67,108,864 bytes.
- ROM SHA-256: `aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`.
- Original-object fallbacks: 0 for tracked ARM9.
- Differing ROM bytes: 0.
- Original ARM7 still required for packaging: 159,160 bytes.
- Embedded utility remains an opaque local asset; its executable content is outside the current ARM9 decompilation.

See [build requirements](BUILD_REQUIREMENTS_16.md) for exact invocation, scope, remaining work and all inventories. `config/yw2e/clean/` contains the frozen link layout and digest metadata, not original executable objects. Do not use this frozen layout for a different link inventory without reviewing and regenerating it. Original retail assets and toolchain binaries are excluded from the archive.
