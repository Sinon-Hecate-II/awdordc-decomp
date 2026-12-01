/* Split from ov000_02179E48.c; original range 0x0217A59C–0x0217AB10. */
#include "common.h"
#include "battle_map.h"
static inline s32 MapSearchDistance(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 distance = 0;
    if (x0 - x1 > 0) distance += x0 - x1;
    else distance += x1 - x0;
    if (y0 - y1 > 0) distance += y0 - y1;
    else distance += y1 - y0;
    return distance;
}

#pragma opt_strength_reduction off
/* Moves `pos` to the nearest free tile inside the selected unit's attack ring
 * (closer tiles win, then cheaper terrain); returns 0 when no tile is found.
 * Direct-only and non-attacking units leave the position unchanged. */
s32 FindAttackPosition(void *pos);
#pragma opt_strength_reduction off
/* True when a friendly unit within 4 tiles of the target would damage it better than the selected unit. */
s32 HasBetterAttackerNearby(void *target);
#pragma opt_strength_reduction reset
/* Expand one neighbour (in direction dir) of the current node of the movement
 * flood fill: enqueue the tile when it is on the map, within the cost limit and
 * cheaper than the tile was reached before. */
void ExpandMoveSearchNode(s32 dir);

void func_ov000_0217a59c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void FillMapLayer(s32);
    void SelectMapLayer(void *);
    u16 GetUnitMoveRange(u16, s32);
    extern void **gCurrentMap;
    void LoadUnitMovementCosts(s32);
    extern s8 gMoveSearchBuffer;
    extern void *gMoveSearchState;
    extern void *gMoveSearchCount;
    extern void *gMoveSearchWrite;
    extern void *gMoveSearchCurrent;
    void *base;
    u8 *q;

    SelectMapLayer((u8 *)(*gCurrentMap) + 0x2338);
    FillMapLayer(-1);
    SelectMapLayer((u8 *)(*gCurrentMap) + 0x1E30);
    FillMapLayer(-1);

    gMoveSearchBuffer = 0;
    base = gMoveSearchState;
    gMoveSearchCount = 0;
    gMoveSearchWrite = (u8 *)base + 0x28;
    gMoveSearchCurrent = (u8 *)base + 0x5A0;
    *(u16 *)((u8 *)base + 0x20) = (u16)arg3;

    *(u16 *)((u8 *)gMoveSearchState + 0x22) =
        GetUnitMoveRange(*(u16 *)((u8 *)(*gCurrentMap) + 0x52A4), arg2);
    LoadUnitMovementCosts(arg2);

    M2C_FIELD(gMoveSearchWrite, u8 *, 0) = (u8)arg0;
    M2C_FIELD(gMoveSearchWrite, u8 *, 1) = (u8)arg1;
    M2C_FIELD(gMoveSearchWrite, u8 *, 2) = 1;
    M2C_FIELD(gMoveSearchWrite, u8 *, 3) = 0;

    M2C_FIELD(*(u8 **)((u8 *)(*gCurrentMap) + 0x52E8 + arg1 * 4), u8 *, arg0) = 0;
    M2C_FIELD((u8 *)(*gCurrentMap) +
              (arg0 + M2C_FIELD((u8 *)(*gCurrentMap) + arg1 * 2, u16 *, 0x3758)),
              u8 *, 0x2338) = 0;

    gMoveSearchWrite = (u8 *)gMoveSearchWrite + 4;
    M2C_FIELD(gMoveSearchWrite, u8 *, 2) = 0;

    for (;;) {
        if (!gMoveSearchBuffer) {
            base = gMoveSearchState;
            gMoveSearchWrite = (u8 *)base + 0x5A0;
            gMoveSearchCurrent = (u8 *)base + 0x28;
            gMoveSearchBuffer = 1;
            gMoveSearchCount = 0;
        } else {
            base = gMoveSearchState;
            gMoveSearchWrite = (u8 *)base + 0x28;
            gMoveSearchCurrent = (u8 *)base + 0x5A0;
            gMoveSearchBuffer = 0;
            gMoveSearchCount = 0;
        }

        q = gMoveSearchCurrent;
        if (M2C_FIELD(q, u8 *, 2) == 0) {
            break;
        }
        while (M2C_FIELD(q, u8 *, 2) != 0) {
            switch (M2C_FIELD(q, u8 *, 2)) {
            case 1: ExpandMoveSearchNode(2); ExpandMoveSearchNode(3); ExpandMoveSearchNode(4); ExpandMoveSearchNode(5); break;
            case 2: ExpandMoveSearchNode(2); ExpandMoveSearchNode(4); ExpandMoveSearchNode(5); break;
            case 3: ExpandMoveSearchNode(3); ExpandMoveSearchNode(4); ExpandMoveSearchNode(5); break;
            case 4: ExpandMoveSearchNode(2); ExpandMoveSearchNode(3); ExpandMoveSearchNode(4); break;
            case 5: ExpandMoveSearchNode(2); ExpandMoveSearchNode(3); ExpandMoveSearchNode(5); break;
            }
            M2C_FIELD(gMoveSearchWrite, u8 *, 2) = 0;
            gMoveSearchCurrent = (u8 *)gMoveSearchCurrent + 4;
            q = gMoveSearchCurrent;
        }
    }

    M2C_FIELD(gMoveSearchState, u8 *, 0x25) = (u8)*(u16 *)((u8 *)(*gCurrentMap) + 0x5146);
    M2C_FIELD(gMoveSearchCurrent, u8 *, 0x24) = (u8)*(u16 *)((u8 *)(*gCurrentMap) + 0x5144);
}

#pragma opt_common_subs off
u8 func_ov000_0217a8a0(s32 x, s32 y, s32 arg2) {
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];
    extern s32 Divide(s32, s32);
    extern s32 GetPlayerFuelRate(s32);
    extern s32 func_020a86bc(s32, s32);
    void *base;
    u8 *sel;
    u8 attr;
    s8 *row;
    s8 cell;
    s32 t;
    s32 kind;
    s32 w;
    s32 A, B;
    s8 cell2;
    u8 unitByte;
    s32 lhs, rhs;

    base = *gCurrentMap;
    sel = *(u8 **)(base + 0x52D0);
    kind = (s32)(((u32)(sel[0] << 26)) >> 26);
    attr = gUnitKindFlags[kind * 0x70];
    if (!(attr & 0x30)) return 1;
    row = ((s8 **)(base + 0x52E8))[y];
    cell = row[x];
    if (cell == 0) return 1;
    t = Divide(cell - 1, arg2);

    base = *gCurrentMap;
    sel = *(u8 **)(base + 0x52D0);
    kind = (s32)(((u32)(sel[0] << 26)) >> 26);
    attr = gUnitKindFlags[kind * 0x70];

    if (attr & 0x10) goto special;
    if (kind != 0x16) goto normal;
    {
        base = **(void **volatile *)&gCurrentMap;
    special:
        A = GetPlayerFuelRate(*(u16 *)(base + 0x52A4));
        B = func_020a86bc(*(u16 *)(base + 0x52A4), kind);
        row = ((s8 **)(base + 0x52E8))[y];
        cell2 = row[x];
        unitByte = (*(u8 **)(base + 0x52D0))[0xA];
        lhs = (((u32)(unitByte << 25)) >> 25) - cell2 * A;
        rhs = t * (B + 5);
        if (lhs < rhs) return 0;
    } 
    goto done;
    normal: {
        A = GetPlayerFuelRate(*(u16 *)(base + 0x52A4));
        B = func_020a86bc(*(u16 *)(base + 0x52A4), kind);
        row = ((s8 **)(base + 0x52E8))[y];
        cell2 = row[x];
        unitByte = (*(u8 **)(base + 0x52D0))[0xA];
        lhs = (((u32)(unitByte << 25)) >> 25) - cell2 * A;
        rhs = t * (B + 1);
        if (lhs < rhs) return 0;
    }
    done:
    return 1;
}
#pragma opt_common_subs reset
s32 func_ov000_0217aa2c(s32 x,s32 y) {
extern void **gCurrentMap;
register void **state=gCurrentMap;
register s32 left,top,bottom,right;
void *base=*state;
s32 result,i,d,v;
left=x-1;
left=left<0?0:left;
top=y-1;
top=top<0?0:top;
right=M2C_FIELD(base,u16 *,0x5144)-1;
right=(right>x+1)?x+1:right;
bottom=M2C_FIELD(base,u16 *,0x5146)-1;
bottom=(bottom>y+1)?y+1:bottom;
result=111;
for(;top<=bottom;top++){
for(i=left;i<=right;i++){
d=0;
if(x-i>0)d+=x-i;else d+=i-x;
if(y-top>0)d+=y-top;else d+=top-y;
if(d<1)continue;
if(d>1)continue;
v=M2C_FIELD(((s8 **)((u8 *)*state+0x52e8))[top],s8 *,i);
if(v<0)continue;
if(v<result)result=v;
}}
return result;
}

/* Returns 1 when the cell (x, y) holds a unit the viewing player can see (its
 * MAP_CELL_VISIBLE_UNIT id is nonzero) that is not on the current player's team. */
u8 IsEnemyUnitAt(s32 x, s32 y, s32 unused);

/* AI move-search goal: true when the tile (x, y) holds an enemy unit whose kind
 * the moving unit kind `attackerKind` damages for more than a token amount. */
u8 IsAttackableEnemyMoveGoal(s32 x, s32 y, s32 attackerKind);

/* AI move-search goal for property tiles: true for a property cell that holds no
   unit, or holds a unit of the current player that is not a foot unit. */
u8 IsPropertyMoveGoal(s32 x, s32 y);

/* Move-search goal: true when tile (x, y) is a base owned by the current player
 * (its terrain kind is MAP_TERRAIN_BASE and its owner bits are the current
 * player's). */
u8 IsOwnedBaseMoveGoal(s32 x, s32 y);
