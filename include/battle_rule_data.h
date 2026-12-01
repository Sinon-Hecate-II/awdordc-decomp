#ifndef BATTLE_RULE_DATA_H
#define BATTLE_RULE_DATA_H
#include "common.h"
#ifndef __MWERKS__
#include <stddef.h>
#endif

/* Physical record offsets measured from gUnitKindStats, not the +4 cost alias.
 * Do not reinterpret a 64-bit host record as the 32-bit DS memory image. */
#define BATTLE_UNIT_KIND_COUNT 27
#define BATTLE_TERRAIN_COUNT 32
#define BATTLE_MOVEMENT_ROWS 10
#define BATTLE_WEAPON_COUNT 2
#define BATTLE_DAMAGE_TARGET_ROWS 32

typedef struct UnitKindRecord {
    u32 nameTextId;               /* 0x00 localized name ID */
    u16 buildCost;                /* 0x04 raw retail cost units */
    u16 unknown06;
    u8 moveRange;                 /* 0x08 */
    u8 maxAmmo;
    u8 unknown0A[2];
    u8 minAttackRange;            /* 0x0C */
    u8 maxAttackRange;
    u8 maxFuel;
    u8 infiniteAmmo;
    u8 unitClass;                 /* 0x10 */
    u8 unknown11;
    u8 movementType;
    u8 capabilityFlags;
    u8 aiRole;                    /* 0x14 */
    u8 unknown15[2];
    u8 damagePercent[BATTLE_WEAPON_COUNT][BATTLE_DAMAGE_TARGET_ROWS]; /* 0x17 */
    u8 unknown57;
    s8 *propertyMask;             /* 0x58, DS-width pointer */
    s8 *terrainFuelCost;          /* 0x5C, DS-width pointer */
    u8 cargoCapacity;            /* 0x60 */
    u8 loadClass;
    u8 loadMask[7];
    u8 canSupply;                /* 0x69 */
    u8 canBeSupplied;
    u8 unknown6B;
    u8 saveFixupFlag;
    u8 statusTile;
    u8 spriteVariants[2];        /* 0x6E */
} UnitKindRecord;

#define BATTLE_LAYOUT_ASSERT(name, expression) typedef char name[(expression) ? 1 : -1]
#ifndef __MWERKS__
BATTLE_LAYOUT_ASSERT(BattleUnitDamageOffset, offsetof(UnitKindRecord, damagePercent) == 0x17);
BATTLE_LAYOUT_ASSERT(BattleUnitPropertyOffset, offsetof(UnitKindRecord, propertyMask) == 0x58);
#endif
/* Pointer width changes naturally for native builds; these checks apply to DS. */
BATTLE_LAYOUT_ASSERT(BattleUnitRetailSize, sizeof(void *) != 4 || sizeof(UnitKindRecord) == 0x70);
#ifndef __MWERKS__
BATTLE_LAYOUT_ASSERT(BattleUnitRetailCargoOffset, sizeof(void *) != 4 || offsetof(UnitKindRecord, cargoCapacity) == 0x60);
#endif
#undef BATTLE_LAYOUT_ASSERT

/* Legacy byte-offset users still refer to interior symbols in the DS build.
 * New code should access this typed array instead. */
extern UnitKindRecord gUnitKindStats[BATTLE_UNIT_KIND_COUNT];
extern s8 data_ov000_021df5c0[]; /* referenced as a turn-fuel table by land units; BSS initialization requires review */
extern s8 data_ov000_021b5480[BATTLE_TERRAIN_COUNT];
extern s8 gUnitProductionTerrain[BATTLE_TERRAIN_COUNT];
extern s8 gTerrainIsProperty[BATTLE_TERRAIN_COUNT];
extern s8 gSpecialMoveTerrain[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5500[BATTLE_TERRAIN_COUNT];
extern s8 gPropertyIncomeKinds[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5540[BATTLE_TERRAIN_COUNT];
extern s8 gTerrainDefenseStars[BATTLE_TERRAIN_COUNT];
extern s8 gProductionSiteTerrain[BATTLE_TERRAIN_COUNT];
extern s8 gTerrainPropertyType[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b55c0[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b55e0[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5600[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5620[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5640[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5660[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5680[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b56a0[BATTLE_TERRAIN_COUNT];
extern s8 gTerrainPropertyFlags[BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b56e0[BATTLE_MOVEMENT_ROWS][BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5820[BATTLE_MOVEMENT_ROWS][BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5960[BATTLE_MOVEMENT_ROWS][BATTLE_TERRAIN_COUNT];
extern s8 data_ov000_021b5aa0[BATTLE_MOVEMENT_ROWS][BATTLE_TERRAIN_COUNT];
extern u8 gUnitKindTargetClass[28];
#endif
