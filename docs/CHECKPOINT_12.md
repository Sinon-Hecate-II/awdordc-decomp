# Checkpoint 12 — function-language ledger and verified C cleanup

## Results

| Metric | Checkpoint 11 | Checkpoint 12 |
| --- | ---: | ---: |
| Tracked function symbols | 10,500 | 10,500 |
| Matched linked C/C++ | 9,167 | 9,168 |
| Assembly-side symbols (including zero-size marker) | 1,333 | 1,332 |
| Source-linked objects | 2,100 | 2,100 |
| Original-object fallbacks | 0 | 0 |
| Objdiff fuzzy match | 99.992546% | 99.992546% |
| ROM differing bytes | 0 | 0 |

The new adjusted C/C++ target is 10,445 after excluding 54 reviewed assembly routines and the single zero-size marker. 1,277 remain in the adjusted target. See [assembly policy](ASM_POLICY.md).

## Verified C replacement

`LoadWordsBigEndian` (`main:0x020258f0`, 72 bytes), used by SHA-1 message schedule initialization, reads four input bytes per iteration and forms a 32-bit big-endian word. The C implementation names the input, output and byte count explicitly, uses unsigned shifts for defined byte packing, and retains the original loop semantics. The configured CodeWarrior version is 2.0/base. Its allocated section bytes and relocations matched the original delinked object; the integrated link and ROM check also passed. See `c_replacements_12.json` and `reference_assembly_12/`.

## Additional work

- Added a per-function language and matching ledger for all 10,500 symbols, including original module, address, owning file, draft path and exclusion rationale.
- Added instruction- or behavior-level comments to 109 assembly routines in 22 source files, including 54 deliberate assembly retentions, 44 compiler-thunk candidates, and 11 other low-level candidates. All affected assembly objects were rebuilt and compared byte for byte with the prior matching objects.
- Cleaned canonical global references and added explanatory comments in 14 C drafts. All 14 compiled, but they have **not** replaced assembly: the generated code still differs. In particular, `Sound_UpdatePlayerChannels`, `FifoUploadWfcProfile`, and `NatNeg_NewPeer` now have expanded readable bodies with meaningful local names. See `c_draft_cleanup_12.json` for descriptions and comparison status.
- Tested small source-level expression and optimization variations without changing compiler versions. Failed matching attempts were not promoted. The existing 13 CodeWarrior version assignments are unchanged.

## Verification

The incremental Linux build recompiled the changed C replacement and comments-only assembly units, linked all 2,100 reconstructed objects, checked original module and symbol locations, rebuilt the ROM, and passed the independent full-file comparison (`cmp`). SHA-256 of both 64 MiB ROM images:

`aa17e43b468ef525e6e4e634eb02c66e9318a6d808c78107ff5a905900d0b2db`

See `verification_12.txt` and `objdiff_report_12.json`. The single reported objdiff discrepancy remains the previously investigated `BuildInfo` classification issue; exact data matching is 100%. The original secure-area checksum normalization is retained. Existing linker warnings about inconsistent `TextState` struct definitions remain; these were not resolved in this pass. No full clean rebuild of unchanged objects, Windows build, or gameplay testing is claimed.

## Suggested next batch

Prioritize C candidates with complete drafts and small code-generation differences. Work through the 44 adjusted-this thunks as C++ layout recovery rather than automatically excluding them. Continue on the low-level review group only where an intrinsic or a helper can preserve the original contract. Keep the 14 cleaned drafts on the assembly path until exact. Recover descriptive function names with verified caller/data evidence, and keep unknown names as such until confirmed.
