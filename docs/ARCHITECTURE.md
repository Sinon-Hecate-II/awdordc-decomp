# Architecture and subsystem guide

## Memory and compilation layout

The main ARM9 image provides shared code and state. ITCM contains code/data intended for tightly coupled instruction memory; DTCM contains low-latency data. Overlays 000–011 are separately loaded modules and can reuse RAM addresses. Identify symbols by **module and address**, not address alone. ARM7 and original ROM assets remain inputs to the rebuild rather than reconstructed code in this project.

| Area | Start reading | What to look for |
|---|---|---|
| Battle map and units | `include/battle_map.h`, `include/unit_sprite.h` | Packed tile/unit records, unit stats, terrain and combat |
| AI | `include/ov000_ai.h`, `include/ov000_unit_move.h` | Turn state, target selection, purchase planning, movement and command phases |
| Menus and drawing | `include/panel.h`, `include/list_widget.h`, `include/sprite.h`, `include/ds3dsprite.h` | Panels, list state, sprite layers, drawing and animation |
| Map selection/editor | `include/map_selection.h`, `include/mapedit.h`, `include/ov007_map_editor.h` | Map previews, selection, editor objects and softkeys |
| Wireless/online | `include/ov009_link.h`, `include/online_link.h`, `include/wfc.h`, `include/ghttp.h` | Packet queues, connection setup, callbacks, voice chat |
| Sound | `include/sound.h` | ARM9 sound command queues, player slots, segments, fades and ARM7 callbacks |
| SDK/runtime | `include/gx.h`, `include/fs.h`, `include/dma.h`, `include/exp_heap.h`, `include/hw_div.h` | Memory, graphics, file archives, DMA, fixed-point arithmetic |

## Battle representation

`BattleMapUnitHead` describes an observed 14-byte unit-record view. It includes x/y coordinates, health and ammo bitfields, fuel, AI state and carried-unit links. Other code uses `BattleMapUnitKindRank` to interpret the first byte as kind/rank. These are views used by existing routines, and not a license to assign an unconfirmed meaning to every bit. The unit ID's upper two bits select the player and lower six bits the slot. `UnitStatBlock` and `CommanderBonus` describe observed stat and availability records. See `battle_map.h` for field offsets.

AI state in overlay 000 is driven by `UpdateAiTurn`. `ProcessAiCommandPhase` handles planning phases; `ProcessAiCommandStep` advances the chosen action frame by frame. `ov000_ai.h` documents the phase values and the packed score byte (seven-bit magnitude plus a priority flag). The linked influence/range buffers are workspace allocations; further typing requires tracing the indexing operations.

## Sound and sprite data

Sound commands and channel callback generations coordinate ARM9 and ARM7. `sound.h` describes an eight-entry callback table (12 bytes per entry) and player-slot stride of `0x174`. Pitch, attenuation and volume lookup tables were reconstructed and checked in checkpoint 05. OAM descriptors and buffers represent hardware sprite storage; the two 1 KiB OAM buffers are BSS, not bytes of initialised graphics data.

## Online and voice chat

Overlay 009 handles link state and command-channel work; overlay 010 contains online session and voice streaming logic. The `Ov010Packet` header is 12 bytes, with magic `0x5F57464D`, kind, channel and payload size. A queued node adds a next pointer. The session queue has head, tail and count fields at offsets `0x60`, `0x64`, `0x68`. Interrupt guards save and restore the DS interrupt-enable register; compiler-emitted guard destructors can add extra sections or duplicate text when a translation unit is split. Preserve the original ordering and verify the whole module.

## Naming conventions and confidence

Use action names for functions (`Load...`, `Update...`, `Get...`, `Is...`), `g...` for shared data, and `s...` for local/static state where established. Keep standard SDK and compiler ABI spellings. Preserve uncertainty: retain address names until callers, instruction patterns or reference implementations establish a role. Some names and field interpretations predate this checkpoint and remain provisional. Cross-game similarity is a clue, not a byte-match result.
