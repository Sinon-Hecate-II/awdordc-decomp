/* Split from ov000_0218D908.c; original range 0x0218D908–0x0218DDA4. */
#include "common.h"
#include "battle_map.h"
typedef struct {u8 pad[0x58];u16 row;} ScanRow;
static inline s32 ScanUnitIndex(u8 *unit,u8 *map){if(unit==0)return 0;return (s32)(unit-(map+0x59a4))/14;}
static inline s32 ScanAdjacentCount(u8 *unit){
extern void **gCurrentMap;s32 ex,ey,xmin,ymin,xmax,ymax,nx,ny,d,count=0;s32 zero=0;void **owner;u8 *map,*other;u32 index;
ex=unit[1];ey=unit[2];xmin=ex-1;if(xmin<0)xmin=0;ymin=ey-1;if(ymin<0)ymin=0;
owner=gCurrentMap;map=*owner;
xmax=M2C_FIELD(map,u16 *,0x5144)-1;if(ex+1<xmax)xmax=ex+1;
ymax=M2C_FIELD(map,u16 *,0x5146)-1;if(ey+1<ymax)ymax=ey+1;
for(ny=ymin;ny<=ymax;ny++)for(nx=xmin;nx<=xmax;nx++){
d=zero;if(ex-nx>0)d+=ex-nx;else d+=nx-ex;if(ey-ny>0)d+=ey-ny;else d+=ny-ey;
if(d<1||d>1)continue;
map=*owner;if(M2C_FIELD(M2C_FIELD(map+ny*4,s8 **,0x52e8),s8 *,nx)<0)continue;
index=M2C_FIELD(map+M2C_FIELD(map+ny*2,u16 *,0x3758)+nx,u8 *,0);
other=map+0x59a4+index*14;
if(((u32)(other[0]<<26)>>26)!=0&&(M2C_FIELD(other,u16 *,4)&1))continue;
count++;
}return count;
}
static inline u16 ScanHeight(void *p){return M2C_FIELD(p,u16 *,0x5146);}

#pragma opt_strength_reduction off
/* Chooses a reachable recovery destination, preferring a suitable transport or a low-score tile. */
void func_ov000_0218d908(void) {
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    extern u8 *gAiUnitTypeTuning;
    extern u8 gUnitKindStats[], gAiRangeBitmap[];
    s32 AiUnitCanAct(void);
    M2C_UNK BuildUnitMoveRange(s32);
    s32 CanKindCarryKind(s32, s32);
    s32 IsCurrentPlayerUnit(s16);
    s32 CanUnitAttackKind(void *, s32);
    s32 IsCaptureTargetAt(void *, s32, s32);
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsAllyUnitAtCell(s16, s16);
    s32 func_ov000_02178778(s16, s16);
    s32 func_ov000_02178e84(s16, s16);
    s32 CellMoveScore(s32, s32, s32, s32);
    void ClearUnitMoveTarget(void);
    M2C_UNK SetMapCursor(s16, s16, M2C_UNK, u8, s32);
    s32 bestX = -1, bestY = -1, bestScore = 0x7fffffff, bestCost = 0x7fff, useTransport = 0;
    u8 *unit;
    s32 y, x;
    void *map;
    s32 score, moveCost;

    if (!AiUnitCanAct()) return;
    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, s32 *, 0x52d0));
    y = 0;
    map = *gCurrentMap;
    while (y < M2C_FIELD(map, u16 *, 0x5146)) {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, 0x5144)) {
            do {
                s8 *costRow = M2C_FIELD((u8 *)map + y * 4, s8 **, 0x52e8);
                u16 flags;
                if (costRow[x] < 0) goto nextTile;
                flags = M2C_FIELD(gAiCommandState, u16 *, 8);
                if (flags & 1) {
                    if (M2C_FIELD((u8 *)map + x + M2C_FIELD((u8 *)map + y * 2, u16 *, 0x3758), s8 *, 0x2338) < 0) {
                        costRow[x] = -1;
                        goto nextTile;
                    }
                }
                if (!(flags & 0x101) && CanKindCarryKind(21, (u32)(M2C_FIELD(M2C_FIELD(map, void **, 0x52d0), u8 *, 0) << 26) >> 26)) {
                    map = *gCurrentMap;
                    unit = (u8 *)map + 0x59a4 + (s16)M2C_FIELD((u8 *)map + x + M2C_FIELD((u8 *)map + y * 2, u16 *, 0x3758), u8 *, 0) * 14;
                    if (unit && IsCurrentPlayerUnit((s16)(unit ? (unit - ((u8 *)map + 0x59a4)) / 14 : 0)) && ((u32)(unit[0] << 26) >> 26) == 21 && CanUnitAttackKind(unit, (u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0) << 26) >> 26)) {
                        if (useTransport && M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, 0x52e8)[x] > bestCost) goto nextTile;
                        bestX = x;
                        bestY = y;
                        bestCost = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, 0x52e8)[x];
                        bestScore = 0;
                        useTransport = 1;
                        goto nextTile;
                    }
                }
                if (!IsCaptureTargetAt(M2C_FIELD(*gCurrentMap, void **, 0x52d0), x, y) && !IsCaptureTargetAtAlt(M2C_FIELD(*gCurrentMap, void **, 0x52d0), x, y)) goto nextTile;
                if (IsAllyUnitAtCell((s16)x, (s16)y)) goto nextTile;
                if (func_ov000_02178778((s16)x, (s16)y) == 1) goto nextTile;
                if (!func_ov000_02178e84((s16)x, (s16)y)) goto nextTile;
                map = *gCurrentMap;
                if (M2C_FIELD((u8 *)map + x + M2C_FIELD((u8 *)map + y * 2, u16 *, 0x3758), u8 *, 0x2d48) >= gAiUnitTypeTuning[2]) goto nextTile;
                if (gUnitKindStats[((u32)(M2C_FIELD(M2C_FIELD(map, void **, 0x52d0), u8 *, 0) << 26) >> 26) * 112 + 19] & 7) {
                    u32 tileIndex = y * M2C_FIELD(map, u16 *, 0x5144) + x;
                    u32 bit = tileIndex & 7;
                    if (!(u8)((1 << bit) & gAiRangeBitmap[tileIndex >> 3])) goto nextTile;
                }
                score = CellMoveScore(x, y, 1, 2);
                moveCost = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, 0x52e8)[x];
                if (score > bestScore) goto nextTile;
                if (score == bestScore && moveCost > bestCost) goto nextTile;
                bestScore = score;
                bestCost = moveCost;
                bestX = x;
                bestY = y;
                useTransport = 0;
nextTile:
                x++;
                map = *gCurrentMap;
            } while (x < M2C_FIELD(map, u16 *, 0x5144));
        }
        y++;
    }
    if (bestX == -1) return;
    {
        u8 *state = gAiCommandState;
        u16 flags = M2C_FIELD(state, u16 *, 8);
        if (flags & 1) {
            unit = M2C_FIELD(map, u8 **, 0x52d0);
            if (bestX == unit[1] && bestY == unit[2]) {
                M2C_FIELD(state, u16 *, 8) = flags | 2;
                return;
            }
        }
    }
    ClearUnitMoveTarget();
    if (useTransport) SetMapCursor((s16)bestX, (s16)bestY, 7, 0, 0);
    else SetMapCursor((s16)bestX, (s16)bestY, 2, 0, 0);
}
#pragma opt_loop_invariants off
void func_ov000_0218dda4(void);
void func_ov000_0218df00(void);

#pragma push
#pragma opt_propagation off
/* Chooses which friendly unit a damaged acting unit should join with: scans the
 * current player's units for a same-kind, same-owner one it can merge with,
 * scores the merge by the two units' combined health, and points the map cursor
 * at the best candidate with the join action. */
void SelectJoinTarget(void);
#pragma pop
