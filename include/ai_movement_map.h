#ifndef AI_MOVEMENT_MAP_H
#define AI_MOVEMENT_MAP_H
#include "common.h"
#include "battle_map.h"

/* Partial retail ARM9 map layout used by the movement-range planners. Unknown
 * storage remains unnamed. The pointer slots are DS-width, and the packed unit
 * bitfields follow CodeWarrior's ABI. Do not use this as a 64-bit native map. */
typedef struct AiMovementMapView {
    u8 precedingFields[MAP_CURSOR_UNIT];
    BattleMapUnitHead *selectedUnit;
    u8 interveningFields[MAP_GRID - MAP_CURSOR_UNIT - 4];
    s8 *rows[64];
    u8 beforeUnitRecords[MAP_UNIT_RECORDS - MAP_GRID - 64 * 4];
    BattleMapUnitHead units[MAP_UNIT_COUNT];
} AiMovementMapView;

typedef char AiMapUnitStrideCheck[(sizeof(BattleMapUnitHead) == 14) ? 1 : -1];
/* The DS field offsets are independently checked by the original object and
 * linked ROM comparisons. The host build must not assume the same offsets. */
#endif
