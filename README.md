# Advance Wars: Days of Ruin / Dark Conflict — Decompilation

[![Progress](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)
[![Functions](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)

A work-in-progress decompilation of **Advance Wars: Days of Ruin** (also known as **Advance Wars: Dark Conflict**) for the Nintendo DS.

The aim is to understand the game's internal systems, reconstruct readable C/C++ source and provide a foundation for a future native port.

## Supported versions

| Version | Game code | Status |
| --- | --- | --- |
| Days of Ruin (USA) | `YW2E` | Supported |
| Dark Conflict (Europe) | — | Not currently supported |

## Project status

Live decompilation progress is available on [ByteMatch](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp). The ARM9 code and tracked data build from C/C++ and assembly, and the verified DS build has reproduced the original USA ROM byte for byte. Some routines and structures still need investigation. ARM7 and the embedded Nintendo Wi-Fi utility are outside the native-port scope; original ARM7 and game assets remain local inputs to ROM packaging.

This is **not a standalone game, a finished native port or a ROM download**.

## Building

See the [build guide](docs/BUILDING.md) for Windows and Linux setup, toolchain requirements and troubleshooting.

1. Clone this repository.
2. Place your legally obtained USA ROM at `extract/baserom.nds`.
3. Configure the project with ds-decomp, CodeWarrior and Clang.
4. Run `ninja prepare`, `ninja` and `ninja verify_link`.

## Repository layout

```text
config/yw2e/arm9/   Symbols, relocations and compiler settings
config/yw2e/clean/  Source-only ARM9 linker configuration
include/            Shared declarations and game structures
src/auto/           Address-based C/C++ sources
src/asm/            ARM/Thumb assembly and data
tools/              Build, comparison and test utilities
docs/               Contributor and technical documentation
```

## Documentation and contributing

- [Build guide](docs/BUILDING.md) — prerequisites, configuration and verification.
- [Architecture](docs/ARCHITECTURE.md) — game systems, source navigation and platform dependencies.
- [Battle system](docs/BATTLE_SYSTEM.md) — units, terrain, movement, commander rules and production.
- [Contributing](docs/CONTRIBUTING.md) — source changes, verification and reporting progress.

Contributions that improve readability, identify functions, document game structures or improve the decompilation are welcome. Open an [issue](https://github.com/Sinon-Hecate-II/awdordc-decomp/issues) to discuss findings or proposed changes.

## AI-assisted development

This decompilation was predominantly AI-assisted (an estimated 90–95%). I want to be transparent about that rather than claim the work was entirely done by hand. I used free trials and limited/free API access, and have not spent money on the decompilation. I intend to share the ChatGPT token count once the work is finished.

<details>
<summary>Models and tools used</summary>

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

</details>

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
