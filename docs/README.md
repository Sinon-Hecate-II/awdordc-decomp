# Developer documentation

These guides describe the source tree and how to work on it. Addresses refer to the USA (`YW2E`) version. Recovered names and field interpretations are not necessarily the original developer names.

| Guide | Contents |
| --- | --- |
| [Building](BUILDING.md) | Toolchains, Windows/Linux setup and verification |
| [Architecture](ARCHITECTURE.md) | Memory layout, subsystem entry points and platform boundaries |
| [Battle system](BATTLE_SYSTEM.md) | Unit and terrain data, movement, commander bonuses and production |
| [Contributing](CONTRIBUTING.md) | Source navigation, verification and progress reporting |

Start with the appropriate header in `include/`. Search for a function or data symbol in `config/yw2e/arm9/**/symbols.txt`, then consult the corresponding `delinks.txt` to identify its owning source range. Source files remain address-based to preserve compilation and link order.
