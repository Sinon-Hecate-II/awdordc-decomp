# Advance Wars: Days of Ruin / Dark Conflict — Decompilation

[![Progress](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)
[![Functions](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/Sinon-Hecate-II/awdordc-decomp)

I'm pausing work on doing the decomp right now as i'm working on Native port of Advance Wars: Days of Ruin / Dark Conflict as we have enough of the code decomped majority of the code is above 95% and its mainly registers left

I'll keep the decomp open for anyone who wants to work on it they can do 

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

Nearly 90-95% of this Decomp was done by AI, i'm not inherently proud of that as i'm usually the type of guy who is pretty against AI But i knew when i saw with all these decomps going out people were just gonna use it to flex saying "They did this" when in reality its just AI i'm not gonna claim i did this as its nearly all AI i'm not gonna go into a whole rant on decomps and AI here seems pointless in Github readme but i'll list down below the models that were used in this decomp and how many tokens were used

All of the AI models have been free* I haven't spent a single bit of money on this decomp, all of ChatGPT/Codex were through a free trial they had on Plus sub and the team were constantly doing resets every day which has allowed me to progress way quicker this most likely would have taken another month or two using this method considering the weekly resets. All the other models were through some sort of free API or Limited API but tldr i haven't spend a single bit of money

<details>
<summary>Models and tools used</summary>

- Gemini 3.8 Flash
- Gemini 3.5 Flash Lite
- ChatGPT Codex (GPT-6.1 Sol Light/Medium)
- ChatGPT-6.2 Sol Light/Medium
- ChatGPT 6 Luna
- ChatGPT 6 Luna (Polishing Code)
- ChatGPT 6 (Instant)
- MiniMax M3.1 Flash
- MiniMax M2.7 Flash (Polishing Code)
- Deepseek 4.1 1017 Flash
- Deepseek 4.1 1017 Flash (Polishing Code)
- Deepseek 4.1 Flash
- Deepseek 4.1 Flash (Polishing Code)
- Deepseek 4 Flash 0731-1
- DeepSeek-V4-Flash-0731 (Polishing Code)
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
