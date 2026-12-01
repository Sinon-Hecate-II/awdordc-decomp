/* Split from itcm_01FFADA0.c; original range 0x01FFADA0–0x01FFB114. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

static inline s16 SearchMovementFlags(s8 *state) { return M2C_FIELD(state,s16*,0x22); }
static inline u8 *SearchPlayerRecords(void *map) { return (u8*)map+0x67a4; }
static inline s32 RejectSearchCell(s8 *state,u8 *map,s32 x,s32 y) {
s32 index;u32 cell;s32 owner;u8 *unit;u16 unitFlags;
if(M2C_FIELD(state,s16*,0x22)&13){
index=x+M2C_FIELD(map+y*2,u16*,0x3758);cell=map[index];
if(cell){
if(M2C_FIELD(state,s16*,0x22)&2){if(!((u8)(M2C_FIELD(map+((u32)index>>3),u8*,0x5160)&(1<<(index&7))))){
if(!((u32)(M2C_FIELD(map+cell*14,u8*,0x59af)<<25)>>31))return 0;
}}
owner=((s32)cell>>6)+1;
if((u8)state[0x26]==M2C_FIELD(SearchPlayerRecords(map)+owner*140,u8*,0x26))return 0;
unit=map+0x59a4+cell*14;unitFlags=M2C_FIELD(unit,u16*,4);
if(unitFlags&32){
if((unitFlags&128)&&(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&2))goto unit_checks;
if(!(unitFlags&64))return 0;
if(!(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&1))return 0;
}
unit_checks:
if((M2C_FIELD(state,s16*,0x22)&1)||M2C_FIELD(map,u16*,0x52a4)!=owner)return 1;
if((M2C_FIELD(state,s16*,0x22)&4)&&(unitFlags&1))return 1;
if((M2C_FIELD(state,s16*,0x22)&8)&&((u32)(unit[10]<<24)>>31))return 1;
}}

return 0;
}
typedef struct PlayerArmyBits { u32 army : 8; u32 rest : 24; } PlayerArmyBits;

/* Flood-fill the tiles a unit of `kind` at (x,y) can reach within the cost
 * budget `value`: seed the two ping-pong search queues, write the accumulated
 * cost into the map's per-cell score layer and expand each node into its
 * neighbours. `moveRange` carries the search's behaviour flags. */
void FloodFillUnitRange(s32 x, s32 y, s32 kind, s32 value, s32 moveRange) {
    extern void **gCurrentMap;
    extern s8 *gMoveSearchState;
    extern s32 gMoveSearchCount;
    extern s8 gMoveSearchBuffer;
    extern void *gMoveSearchWrite;
    extern void *gMoveSearchCurrent;
    extern u8 gMovementTypeTable[];
    void FillMapLayer(s8);
    void LoadUnitMovementCosts(s32);
    void LoadSpecialMovementCosts(s32);
    void func_01ffb114(s32, s32, s32);
    s32 func_020a85b8(s32);
    s8 *base;
    MoveSearchNode *node;

    base = gMoveSearchState;
    gMoveSearchCount = 0;
    gMoveSearchBuffer = 0;
    gMoveSearchWrite = base + MOVE_SEARCH_QUEUE_A;
    gMoveSearchCurrent = base + MOVE_SEARCH_QUEUE_B;
    M2C_FIELD(base, u16 *, MOVE_SEARCH_COST_LIMIT) = (u16)value;
    M2C_FIELD(gMoveSearchState, u16 *, MOVE_SEARCH_MOVE_RANGE) = (u16)moveRange;

    M2C_FIELD((u8 *)gMoveSearchState, u8 *, MOVE_SEARCH_MOVEMENT_TYPE) =
        M2C_FIELD((u8 *)*gCurrentMap + M2C_FIELD(*gCurrentMap, u16 *, 0x52b6) * 0x8c, u8 *, 0x67ca);

    if (kind < 0x1b) {
        if (func_020a85b8(kind)) {
            M2C_FIELD(gMoveSearchState, s16 *, MOVE_SEARCH_MOVE_RANGE) &= ~0xd;
        }
        if (gMovementTypeTable[kind * 0x70] == 6) {
            if (!(M2C_FIELD(gMoveSearchState, s16 *, MOVE_SEARCH_MOVE_RANGE) & 0x20)) {
                M2C_FIELD(gMoveSearchState, s16 *, MOVE_SEARCH_MOVE_RANGE) |= 0x10;
            }
        }
        FillMapLayer(-1);
        LoadUnitMovementCosts(kind);
    } else {
        FillMapLayer(-1);
        LoadSpecialMovementCosts(kind);
    }

    ((MoveSearchNode *)gMoveSearchWrite)->x = (u8)x;
    ((MoveSearchNode *)gMoveSearchWrite)->y = (u8)y;
    ((MoveSearchNode *)gMoveSearchWrite)->dir = MOVE_SEARCH_DIR_START;
    ((MoveSearchNode *)gMoveSearchWrite)->cost = 0;
    M2C_FIELD(*(u8 **)((u8 *)*gCurrentMap + 0x52e8 + y * 4), u8 *, x) = 0;
    gMoveSearchWrite = (u8 *)gMoveSearchWrite + 4;
    ((MoveSearchNode *)gMoveSearchWrite)->dir = 0;

    for (;;) {
        if (!gMoveSearchBuffer) {
            base = gMoveSearchState;
            gMoveSearchWrite = (u8 *)base + MOVE_SEARCH_QUEUE_B;
            gMoveSearchCurrent = (u8 *)base + MOVE_SEARCH_QUEUE_A;
            gMoveSearchBuffer = 1;
            gMoveSearchCount = 0;
        } else {
            base = gMoveSearchState;
            gMoveSearchWrite = (u8 *)base + MOVE_SEARCH_QUEUE_A;
            gMoveSearchCurrent = (u8 *)base + MOVE_SEARCH_QUEUE_B;
            gMoveSearchBuffer = 0;
            gMoveSearchCount = 0;
        }
        node = gMoveSearchCurrent;
        if (node->dir == 0) break;
        while (node->dir != 0) {
            switch (node->dir) {
            case MOVE_SEARCH_DIR_START:
                func_01ffb114(MOVE_SEARCH_DIR_UP, 0, 0xff); func_01ffb114(MOVE_SEARCH_DIR_DOWN, 0, 1);
                func_01ffb114(MOVE_SEARCH_DIR_LEFT, 0xff, 0); func_01ffb114(MOVE_SEARCH_DIR_RIGHT, 1, 0);
                break;
            case MOVE_SEARCH_DIR_UP:
                func_01ffb114(MOVE_SEARCH_DIR_UP, 0, 0xff); func_01ffb114(MOVE_SEARCH_DIR_LEFT, 0xff, 0);
                func_01ffb114(MOVE_SEARCH_DIR_RIGHT, 1, 0);
                break;
            case MOVE_SEARCH_DIR_DOWN:
                func_01ffb114(MOVE_SEARCH_DIR_DOWN, 0, 1); func_01ffb114(MOVE_SEARCH_DIR_LEFT, 0xff, 0);
                func_01ffb114(MOVE_SEARCH_DIR_RIGHT, 1, 0);
                break;
            case MOVE_SEARCH_DIR_LEFT:
                func_01ffb114(MOVE_SEARCH_DIR_UP, 0, 0xff); func_01ffb114(MOVE_SEARCH_DIR_DOWN, 0, 1);
                func_01ffb114(MOVE_SEARCH_DIR_LEFT, 0xff, 0);
                break;
            case MOVE_SEARCH_DIR_RIGHT:
                func_01ffb114(MOVE_SEARCH_DIR_UP, 0, 0xff); func_01ffb114(MOVE_SEARCH_DIR_DOWN, 0, 1);
                func_01ffb114(MOVE_SEARCH_DIR_RIGHT, 1, 0);
                break;
            }
            ((MoveSearchNode *)gMoveSearchWrite)->dir = 0;
            gMoveSearchCurrent = (u8 *)gMoveSearchCurrent + 4;
            node = gMoveSearchCurrent;
        }
    }
}

void func_01ffb114(s32 arg0,s32 arg1,s32 arg2);

/* Fill every cell of the map's grid value layer (MAP_GRID) with `value`. */
void FillMapLayer(s8 value);

/* Copy the 32 per-terrain movement costs unit kind `kind` pays under the
 * active player's army and weather into the movement search's cost table.
 * Maps that leave army-specific movement off use army 0's table. */
void LoadUnitMovementCosts(s32 kind);

#pragma opt_peephole off
/* Fill the movement search's per-terrain cost table for a unit kind outside the
 * normal range: cost 1 for the terrains gSpecialMoveTerrain flags, 255 (blocked)
 * for every other.  Every such kind shares this one table, so `kind` is unused. */
void LoadSpecialMovementCosts(s32 kind);
#pragma opt_peephole reset
/* Point the movement search at a per-cell byte layer of the map: MAP_GRID's row
 * pointers (+0x52e8, one s32 per row) are set to `layer` plus the map's per-row
 * offsets (MAP_ROW_OFFSETS, +0x3758, one u16 per row), and the search state
 * records the map's width and height. */
void SelectMapLayer(s32 layer);

void FillMapGridDiamondByRows(s32 cx,s32 cy,s32 radius,s8 value);

#pragma common_subs off
void func_01ffb734(int cx,int cy,int radius,s8 value);
#pragma common_subs reset
/* Write `value` along the line an order covers, downward from (x, y) in the map's
 * selected cell layer: direction 0 steps down-left, 2 down-right, 1 and 3 straight
 * down; it stops at the map's left/right or bottom edge. */
void FillMapLine(s32 x, s32 y, s32 direction, s8 value);

/* Paint `value` down every row of the map's selected cell layer in the column
 * band centred on x: three columns wide, five when `wide` is set, clamped to the
 * map's width.  y and right are ignored. */
void FillMapColumn(s32 x,s32 y,s32 right,s8 value,u8 wide);

/* Paint `mark` onto every still-unvisited (negative) orthogonal neighbour of a
   cell that already holds a non-negative value other than `mark` itself. */
void MarkAdjacentCells(s8 mark);

/* Extend the movement-range overlay: for every cell the flood fill reached, bump
 * its four neighbours into the range and flag them taken; then drop every cell
 * that was not flagged (set it to -1, impassable). */
void MarkUnitMoveRangeCells(void);

