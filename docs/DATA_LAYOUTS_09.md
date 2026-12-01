# Data layouts — checkpoint 09

All remaining tracked data gaps are now symbolic assembly source. These are verified byte layouts and relocations, not fully recovered C types. The symbol index lists original label addresses and ELF extents; many labels are interior fields rather than independent arrays.

## New sections by module

| Module | Bytes | Sections |
|---|---:|---:|
| `dtcm` | 3,456 | 4 |
| `main` | 184,876 | 58 |
| `ov000` | 219,796 | 8 |
| `ov001` | 16,792 | 12 |
| `ov002` | 35,584 | 2 |
| `ov003` | 8,496 | 3 |
| `ov005` | 4,844 | 3 |
| `ov006` | 2,788 | 3 |
| `ov007` | 9,700 | 4 |
| `ov009` | 4,728 | 8 |
| `ov010` | 12,888 | 13 |
| `ov011` | 3,544 | 3 |
| **Total** | **507,492** | **121** |

## Game tables and their callers

### Battle rules and movement (overlay 0)

The largest new source unit is [`cp09_ov000_7_data.s`](../src/asm/data/cp09_ov000_7_data.s), 199,776 bytes. It holds unit movement handlers, unit-kind records, terrain properties, map-related data and resource references. `gUnitMoveStateHandlers` contains six pointers. The third handler is still unnamed; other names are established in the existing source.

`gTerrainDefenseStars` is a 32-byte lookup indexed by terrain kind. The terrain-info routine reads it after `GetTerrainKindFromInfoId` (see [`ov000_02172754_part_02172754.c`](../src/auto/ov000_02172754_part_02172754.c)). Other terrain tables include `gTerrainIsProperty`, `gTerrainPropertyType` and `gProductionSiteTerrain`.

The unit-kind records have a 0x70-byte stride, established by the accessors in [`main_020A7738_part_020A7B24.c`](../src/auto/main_020A7738_part_020A7B24.c). The following are interior labels relative to `gUnitKindStats` at 0x021B5BFC:

| Offset | Symbol | Observed access |
|---|---|---|
| +0x04 | `gUnitKindBuildCosts` | u16 at kind * 0x70 |
| +0x08 | `gUnitKindMoveRange` | u8 at kind * 0x70 |
| +0x0C | `gUnitMinAttackRange` | u8 at kind * 0x70 |
| +0x0D | `gUnitMaxAttackRange` | u8 at kind * 0x70 |
| +0x17 | `gUnitKindDamageTable` | u8 at kind * 0x70 + weaponIndex * 32 + target row |

The damage access is visible in [`main_020A7738_part_020A7738.c`](../src/auto/main_020A7738_part_020A7738.c). A future typed C representation must retain the packed layout and the interior linker symbols; preserve unknown bytes as reserved fields.

### Battle animation (overlay 2)

[`cp09_ov002_1_data.s`](../src/asm/data/cp09_ov002_1_data.s) preserves action and animation-state tables. [`SetBattleUnitAnimation`](../src/auto/ov002_021E7C84_part_021E7C84.c) reads `gUnitActionTable` by unit kind and selects animation states using `gAnimStateTable`, `gActionInfoTable` and random variant tables. The role of those labels is established, not the meaning of every byte.

### Main module and DTCM

[`cp09_main_53_rodata.s`](../src/asm/data/cp09_main_53_rodata.s) contains runtime constants, including character classification tables. The `cp09_main_*_bss.s` files include the remaining download/multiboot state and global work buffers. BSS is memory allocation, not initialised ROM payload.

[`cp09_dtcm_irq_table.s`](../src/asm/data/cp09_dtcm_irq_table.s) contains 22 callback pointers followed by the initial `gCurrentMap` pointer. Timer and DMA stop callbacks use symbolic relocations. The original `data_027e0021` is an interior alias one byte into a pointer; `.set` preserves its address without splitting the relocation. The original `gOsArea` symbol extent does not establish a complete C structure.

The four `cp09_*_constructors.s` files reproduce six static-initializer pointers in `.ctor`. The corresponding `.init` routines remain original-code fallbacks.

## Exact ranges

| Source | Section | Start | End (exclusive) | Bytes |
|---|---|---|---|---:|
| [`cp09_dtcm_1_bss.s`](../src/asm/data/cp09_dtcm_1_bss.s) | `.bss` | `0x027E00E0` | `0x027E028C` | 428 |
| [`cp09_dtcm_3_bss.s`](../src/asm/data/cp09_dtcm_3_bss.s) | `.bss` | `0x027E0A8C` | `0x027E15E0` | 2,900 |
| [`cp09_dtcm_irq_table.s`](../src/asm/data/cp09_dtcm_irq_table.s) | `.data` | `0x027E0000` | `0x027E005C` | 92 |
| [`cp09_dtcm_2_data.s`](../src/asm/data/cp09_dtcm_2_data.s) | `.data` | `0x027E00BC` | `0x027E00E0` | 36 |
| [`cp09_main_56_bss.s`](../src/asm/data/cp09_main_56_bss.s) | `.bss` | `0x0212DBC0` | `0x0212DCB4` | 244 |
| [`cp09_main_1_bss.s`](../src/asm/data/cp09_main_1_bss.s) | `.bss` | `0x0212DD74` | `0x0212E080` | 780 |
| [`cp09_main_2_bss.s`](../src/asm/data/cp09_main_2_bss.s) | `.bss` | `0x0212FAE8` | `0x0212FB00` | 24 |
| [`cp09_main_3_bss.s`](../src/asm/data/cp09_main_3_bss.s) | `.bss` | `0x0212FB60` | `0x0212FB68` | 8 |
| [`cp09_main_4_bss.s`](../src/asm/data/cp09_main_4_bss.s) | `.bss` | `0x0212FBE8` | `0x0212FC14` | 44 |
| [`cp09_main_5_bss.s`](../src/asm/data/cp09_main_5_bss.s) | `.bss` | `0x0212FC70` | `0x02130420` | 1,968 |
| [`cp09_main_6_bss.s`](../src/asm/data/cp09_main_6_bss.s) | `.bss` | `0x02130640` | `0x02131100` | 2,752 |
| [`cp09_main_7_bss.s`](../src/asm/data/cp09_main_7_bss.s) | `.bss` | `0x02131180` | `0x021311A0` | 32 |
| [`cp09_main_8_bss.s`](../src/asm/data/cp09_main_8_bss.s) | `.bss` | `0x021311E0` | `0x02136D80` | 23,456 |
| [`cp09_main_9_bss.s`](../src/asm/data/cp09_main_9_bss.s) | `.bss` | `0x02136E68` | `0x02137390` | 1,320 |
| [`cp09_main_10_bss.s`](../src/asm/data/cp09_main_10_bss.s) | `.bss` | `0x021375B8` | `0x02138BBC` | 5,636 |
| [`cp09_main_11_bss.s`](../src/asm/data/cp09_main_11_bss.s) | `.bss` | `0x02138CC0` | `0x02138CC8` | 8 |
| [`cp09_main_12_bss.s`](../src/asm/data/cp09_main_12_bss.s) | `.bss` | `0x02138E38` | `0x0213B2C4` | 9,356 |
| [`cp09_main_13_bss.s`](../src/asm/data/cp09_main_13_bss.s) | `.bss` | `0x0213B704` | `0x0213B724` | 32 |
| [`cp09_main_14_bss.s`](../src/asm/data/cp09_main_14_bss.s) | `.bss` | `0x0213BB84` | `0x0213BB94` | 16 |
| [`cp09_main_15_bss.s`](../src/asm/data/cp09_main_15_bss.s) | `.bss` | `0x0213BBD4` | `0x0213BC5C` | 136 |
| [`cp09_main_16_bss.s`](../src/asm/data/cp09_main_16_bss.s) | `.bss` | `0x0213C250` | `0x0213C2C0` | 112 |
| [`cp09_main_17_bss.s`](../src/asm/data/cp09_main_17_bss.s) | `.bss` | `0x0213C908` | `0x0213C92C` | 36 |
| [`cp09_main_18_bss.s`](../src/asm/data/cp09_main_18_bss.s) | `.bss` | `0x0213D100` | `0x0213D200` | 256 |
| [`cp09_main_19_bss.s`](../src/asm/data/cp09_main_19_bss.s) | `.bss` | `0x0213D380` | `0x0213D3C4` | 68 |
| [`cp09_main_20_bss.s`](../src/asm/data/cp09_main_20_bss.s) | `.bss` | `0x0213DAF4` | `0x0213DBE0` | 236 |
| [`cp09_main_21_bss.s`](../src/asm/data/cp09_main_21_bss.s) | `.bss` | `0x0213DC60` | `0x0213DD10` | 176 |
| [`cp09_main_22_bss.s`](../src/asm/data/cp09_main_22_bss.s) | `.bss` | `0x0213E110` | `0x0213E158` | 72 |
| [`cp09_main_23_bss.s`](../src/asm/data/cp09_main_23_bss.s) | `.bss` | `0x0213E358` | `0x0213E370` | 24 |
| [`cp09_main_24_bss.s`](../src/asm/data/cp09_main_24_bss.s) | `.bss` | `0x0213E4B0` | `0x0213E4D4` | 36 |
| [`cp09_main_25_bss.s`](../src/asm/data/cp09_main_25_bss.s) | `.bss` | `0x0213E5D4` | `0x0213E61C` | 72 |
| [`cp09_main_26_bss.s`](../src/asm/data/cp09_main_26_bss.s) | `.bss` | `0x0213E6C4` | `0x0213EA18` | 852 |
| [`cp09_main_27_bss.s`](../src/asm/data/cp09_main_27_bss.s) | `.bss` | `0x02140F70` | `0x02140F88` | 24 |
| [`cp09_main_28_bss.s`](../src/asm/data/cp09_main_28_bss.s) | `.bss` | `0x02144CBC` | `0x02144CE0` | 36 |
| [`cp09_main_29_bss.s`](../src/asm/data/cp09_main_29_bss.s) | `.bss` | `0x02144D60` | `0x02144D64` | 4 |
| [`cp09_main_30_bss.s`](../src/asm/data/cp09_main_30_bss.s) | `.bss` | `0x0214BFA4` | `0x0214BFAC` | 8 |
| [`cp09_main_31_bss.s`](../src/asm/data/cp09_main_31_bss.s) | `.bss` | `0x0214C0C0` | `0x0214C0E4` | 36 |
| [`cp09_main_32_bss.s`](../src/asm/data/cp09_main_32_bss.s) | `.bss` | `0x0214C18C` | `0x0214C1BC` | 48 |
| [`cp09_main_33_bss.s`](../src/asm/data/cp09_main_33_bss.s) | `.bss` | `0x0214C20C` | `0x0214ECDC` | 10,960 |
| [`cp09_main_34_bss.s`](../src/asm/data/cp09_main_34_bss.s) | `.bss` | `0x02156E24` | `0x02156E64` | 64 |
| [`cp09_main_35_bss.s`](../src/asm/data/cp09_main_35_bss.s) | `.bss` | `0x02157634` | `0x02157678` | 68 |
| [`cp09_main_36_bss.s`](../src/asm/data/cp09_main_36_bss.s) | `.bss` | `0x02157718` | `0x02157880` | 360 |
| [`cp09_main_37_bss.s`](../src/asm/data/cp09_main_37_bss.s) | `.bss` | `0x02157910` | `0x02157918` | 8 |
| [`cp09_main_38_bss.s`](../src/asm/data/cp09_main_38_bss.s) | `.bss` | `0x02157F98` | `0x021580A8` | 272 |
| [`cp09_main_39_bss.s`](../src/asm/data/cp09_main_39_bss.s) | `.bss` | `0x021581A8` | `0x021583E0` | 568 |
| [`cp09_main_40_bss.s`](../src/asm/data/cp09_main_40_bss.s) | `.bss` | `0x0215BDE0` | `0x0215BE10` | 48 |
| [`cp09_main_41_bss.s`](../src/asm/data/cp09_main_41_bss.s) | `.bss` | `0x0215C2C8` | `0x0215C45C` | 404 |
| [`cp09_main_42_bss.s`](../src/asm/data/cp09_main_42_bss.s) | `.bss` | `0x0215D848` | `0x0215D8A8` | 96 |
| [`cp09_main_43_bss.s`](../src/asm/data/cp09_main_43_bss.s) | `.bss` | `0x0215D990` | `0x0215DA2C` | 156 |
| [`cp09_main_44_bss.s`](../src/asm/data/cp09_main_44_bss.s) | `.bss` | `0x0215DBA4` | `0x0215DEEC` | 840 |
| [`cp09_main_45_bss.s`](../src/asm/data/cp09_main_45_bss.s) | `.bss` | `0x0215E5E4` | `0x02163EF0` | 22,796 |
| [`cp09_main_46_bss.s`](../src/asm/data/cp09_main_46_bss.s) | `.bss` | `0x02163F30` | `0x02163FDC` | 172 |
| [`cp09_main_47_bss.s`](../src/asm/data/cp09_main_47_bss.s) | `.bss` | `0x0216408C` | `0x02164D64` | 3,288 |
| [`cp09_main_48_bss.s`](../src/asm/data/cp09_main_48_bss.s) | `.bss` | `0x02167FC0` | `0x02168F90` | 4,048 |
| [`cp09_main_58_bss.s`](../src/asm/data/cp09_main_58_bss.s) | `.bss` | `0x02168FD0` | `0x02169020` | 80 |
| [`cp09_main_constructors.s`](../src/asm/data/cp09_main_constructors.s) | `.ctor` | `0x020F51EC` | `0x020F51F8` | 12 |
| [`cp09_main_56_data.s`](../src/asm/data/cp09_main_56_data.s) | `.data` | `0x020F5200` | `0x020F522C` | 44 |
| [`cp09_main_52_data.s`](../src/asm/data/cp09_main_52_data.s) | `.data` | `0x020F5230` | `0x020FB0E4` | 24,244 |
| [`cp09_main_57_data.s`](../src/asm/data/cp09_main_57_data.s) | `.data` | `0x021279EC` | `0x0212DBC0` | 25,044 |
| [`cp09_main_49_rodata.s`](../src/asm/data/cp09_main_49_rodata.s) | `.rodata` | `0x020E9B30` | `0x020E9CA0` | 368 |
| [`cp09_main_50_rodata.s`](../src/asm/data/cp09_main_50_rodata.s) | `.rodata` | `0x020EA674` | `0x020EAC40` | 1,484 |
| [`cp09_main_53_rodata.s`](../src/asm/data/cp09_main_53_rodata.s) | `.rodata` | `0x020EAD40` | `0x020F4AB8` | 40,312 |
| [`cp09_main_55_rodata.s`](../src/asm/data/cp09_main_55_rodata.s) | `.rodata` | `0x020F4D1C` | `0x020F51EC` | 1,232 |
| [`cp09_ov000_7_bss.s`](../src/asm/data/cp09_ov000_7_bss.s) | `.bss` | `0x021DF5C0` | `0x021DF604` | 68 |
| [`cp09_ov000_1_bss.s`](../src/asm/data/cp09_ov000_1_bss.s) | `.bss` | `0x021DF644` | `0x021DF7E4` | 416 |
| [`cp09_ov000_2_bss.s`](../src/asm/data/cp09_ov000_2_bss.s) | `.bss` | `0x021DFA60` | `0x021DFBA8` | 328 |
| [`cp09_ov000_3_bss.s`](../src/asm/data/cp09_ov000_3_bss.s) | `.bss` | `0x021DFD94` | `0x021E0A58` | 3,268 |
| [`cp09_ov000_8_bss.s`](../src/asm/data/cp09_ov000_8_bss.s) | `.bss` | `0x021E1468` | `0x021E1500` | 152 |
| [`cp09_ov000_constructors.s`](../src/asm/data/cp09_ov000_constructors.s) | `.ctor` | `0x021AE94C` | `0x021AE950` | 4 |
| [`cp09_ov000_7_data.s`](../src/asm/data/cp09_ov000_7_data.s) | `.data` | `0x021AE960` | `0x021DF5C0` | 199,776 |
| [`cp09_ov000_7_rodata.s`](../src/asm/data/cp09_ov000_7_rodata.s) | `.rodata` | `0x021AAB78` | `0x021AE920` | 15,784 |
| [`cp09_ov001_2_bss.s`](../src/asm/data/cp09_ov001_2_bss.s) | `.bss` | `0x02191800` | `0x02191840` | 64 |
| [`cp09_ov001_3_bss.s`](../src/asm/data/cp09_ov001_3_bss.s) | `.bss` | `0x02191AC0` | `0x02191EC8` | 1,032 |
| [`cp09_ov001_4_bss.s`](../src/asm/data/cp09_ov001_4_bss.s) | `.bss` | `0x02192560` | `0x02192600` | 160 |
| [`cp09_ov001_5_bss.s`](../src/asm/data/cp09_ov001_5_bss.s) | `.bss` | `0x021926E0` | `0x02192740` | 96 |
| [`cp09_ov001_6_bss.s`](../src/asm/data/cp09_ov001_6_bss.s) | `.bss` | `0x02192768` | `0x02192790` | 40 |
| [`cp09_ov001_7_bss.s`](../src/asm/data/cp09_ov001_7_bss.s) | `.bss` | `0x021927E0` | `0x02193CD0` | 5,360 |
| [`cp09_ov001_8_bss.s`](../src/asm/data/cp09_ov001_8_bss.s) | `.bss` | `0x02193D10` | `0x02193D2C` | 28 |
| [`cp09_ov001_9_bss.s`](../src/asm/data/cp09_ov001_9_bss.s) | `.bss` | `0x02193D4C` | `0x02193E70` | 292 |
| [`cp09_ov001_2_data.s`](../src/asm/data/cp09_ov001_2_data.s) | `.data` | `0x0218FD40` | `0x0218FE68` | 296 |
| [`cp09_ov001_11_data.s`](../src/asm/data/cp09_ov001_11_data.s) | `.data` | `0x0218FEA8` | `0x02191800` | 6,488 |
| [`cp09_ov001_2_rodata.s`](../src/asm/data/cp09_ov001_2_rodata.s) | `.rodata` | `0x0218C9B4` | `0x0218CA78` | 196 |
| [`cp09_ov001_10_rodata.s`](../src/asm/data/cp09_ov001_10_rodata.s) | `.rodata` | `0x0218F278` | `0x0218FD2C` | 2,740 |
| [`cp09_ov002_1_bss.s`](../src/asm/data/cp09_ov002_1_bss.s) | `.bss` | `0x021F2F40` | `0x021F3180` | 576 |
| [`cp09_ov002_1_data.s`](../src/asm/data/cp09_ov002_1_data.s) | `.data` | `0x021EA680` | `0x021F2F40` | 35,008 |
| [`cp09_ov003_2_bss.s`](../src/asm/data/cp09_ov003_2_bss.s) | `.bss` | `0x022111C0` | `0x02211200` | 64 |
| [`cp09_ov003_2_data.s`](../src/asm/data/cp09_ov003_2_data.s) | `.data` | `0x0220F340` | `0x022111C0` | 7,808 |
| [`cp09_ov003_2_rodata.s`](../src/asm/data/cp09_ov003_2_rodata.s) | `.rodata` | `0x0220F0B8` | `0x0220F328` | 624 |
| [`cp09_ov005_2_bss.s`](../src/asm/data/cp09_ov005_2_bss.s) | `.bss` | `0x02221300` | `0x02221320` | 32 |
| [`cp09_ov005_2_data.s`](../src/asm/data/cp09_ov005_2_data.s) | `.data` | `0x022200A0` | `0x02221300` | 4,704 |
| [`cp09_ov005_2_rodata.s`](../src/asm/data/cp09_ov005_2_rodata.s) | `.rodata` | `0x02220018` | `0x02220084` | 108 |
| [`cp09_ov006_2_bss.s`](../src/asm/data/cp09_ov006_2_bss.s) | `.bss` | `0x02218E00` | `0x02218E40` | 64 |
| [`cp09_ov006_2_data.s`](../src/asm/data/cp09_ov006_2_data.s) | `.data` | `0x022183C0` | `0x02218E00` | 2,624 |
| [`cp09_ov006_2_rodata.s`](../src/asm/data/cp09_ov006_2_rodata.s) | `.rodata` | `0x02218340` | `0x022183A4` | 100 |
| [`cp09_ov007_3_bss.s`](../src/asm/data/cp09_ov007_3_bss.s) | `.bss` | `0x02221A00` | `0x02221A84` | 132 |
| [`cp09_ov007_1_bss.s`](../src/asm/data/cp09_ov007_1_bss.s) | `.bss` | `0x02221DA4` | `0x02221E10` | 108 |
| [`cp09_ov007_3_data.s`](../src/asm/data/cp09_ov007_3_data.s) | `.data` | `0x0221F5C0` | `0x02221A00` | 9,280 |
| [`cp09_ov007_3_rodata.s`](../src/asm/data/cp09_ov007_3_rodata.s) | `.rodata` | `0x0221F500` | `0x0221F5B4` | 180 |
| [`cp09_ov009_0_bss.s`](../src/asm/data/cp09_ov009_0_bss.s) | `.bss` | `0x02226960` | `0x022269E0` | 128 |
| [`cp09_ov009_1_bss.s`](../src/asm/data/cp09_ov009_1_bss.s) | `.bss` | `0x02226A40` | `0x02226A80` | 64 |
| [`cp09_ov009_2_bss.s`](../src/asm/data/cp09_ov009_2_bss.s) | `.bss` | `0x02226D80` | `0x02226FE0` | 608 |
| [`cp09_ov009_3_bss.s`](../src/asm/data/cp09_ov009_3_bss.s) | `.bss` | `0x022270B0` | `0x022270E0` | 48 |
| [`cp09_ov009_8_bss.s`](../src/asm/data/cp09_ov009_8_bss.s) | `.bss` | `0x02227CA4` | `0x022286A0` | 2,556 |
| [`cp09_ov009_constructors.s`](../src/asm/data/cp09_ov009_constructors.s) | `.ctor` | `0x022263C8` | `0x022263CC` | 4 |
| [`cp09_ov009_7_data.s`](../src/asm/data/cp09_ov009_7_data.s) | `.data` | `0x022263E0` | `0x022268E0` | 1,280 |
| [`cp09_ov009_7_rodata.s`](../src/asm/data/cp09_ov009_7_rodata.s) | `.rodata` | `0x022262EC` | `0x02226314` | 40 |
| [`cp09_ov010_12_bss.s`](../src/asm/data/cp09_ov010_12_bss.s) | `.bss` | `0x0222C960` | `0x0222C998` | 56 |
| [`cp09_ov010_1_bss.s`](../src/asm/data/cp09_ov010_1_bss.s) | `.bss` | `0x0222CB54` | `0x0222CFA0` | 1,100 |
| [`cp09_ov010_2_bss.s`](../src/asm/data/cp09_ov010_2_bss.s) | `.bss` | `0x0222D6B8` | `0x0222D8B4` | 508 |
| [`cp09_ov010_3_bss.s`](../src/asm/data/cp09_ov010_3_bss.s) | `.bss` | `0x0222D8D8` | `0x0222D974` | 156 |
| [`cp09_ov010_4_bss.s`](../src/asm/data/cp09_ov010_4_bss.s) | `.bss` | `0x0222DDB4` | `0x0222EDD8` | 4,132 |
| [`cp09_ov010_5_bss.s`](../src/asm/data/cp09_ov010_5_bss.s) | `.bss` | `0x0222EDF8` | `0x0222EE14` | 28 |
| [`cp09_ov010_6_bss.s`](../src/asm/data/cp09_ov010_6_bss.s) | `.bss` | `0x0222EE70` | `0x0222EEE0` | 112 |
| [`cp09_ov010_7_bss.s`](../src/asm/data/cp09_ov010_7_bss.s) | `.bss` | `0x0222EF08` | `0x0222EFC0` | 184 |
| [`cp09_ov010_8_bss.s`](../src/asm/data/cp09_ov010_8_bss.s) | `.bss` | `0x0222EFEC` | `0x0222F02C` | 64 |
| [`cp09_ov010_13_bss.s`](../src/asm/data/cp09_ov010_13_bss.s) | `.bss` | `0x0222F1DC` | `0x02230000` | 3,620 |
| [`cp09_ov010_constructors.s`](../src/asm/data/cp09_ov010_constructors.s) | `.ctor` | `0x0222BFF4` | `0x0222BFF8` | 4 |
| [`cp09_ov010_12_data.s`](../src/asm/data/cp09_ov010_12_data.s) | `.data` | `0x0222C000` | `0x0222C960` | 2,400 |
| [`cp09_ov010_12_rodata.s`](../src/asm/data/cp09_ov010_12_rodata.s) | `.rodata` | `0x0222BD5C` | `0x0222BF68` | 524 |
| [`cp09_ov011_2_bss.s`](../src/asm/data/cp09_ov011_2_bss.s) | `.bss` | `0x02228CE0` | `0x02228D00` | 32 |
| [`cp09_ov011_2_data.s`](../src/asm/data/cp09_ov011_2_data.s) | `.data` | `0x02227FA0` | `0x02228CE0` | 3,392 |
| [`cp09_ov011_2_rodata.s`](../src/asm/data/cp09_ov011_2_rodata.s) | `.rodata` | `0x02227F08` | `0x02227F80` | 120 |
