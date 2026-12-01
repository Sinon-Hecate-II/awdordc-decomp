/* Split from ov000_0217BCD4.c; original range 0x0217BDB4–0x0217C2D4. */
#include "common.h"
#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline s32 DistanceUnitC4c8(u8 *p,s32 x,s32 y){s32 v=0;s32 a=p[1],b;s32 dx=a-x;if(dx<=0)dx=x-a;v+=dx;b=p[2];dx=b-y;if(dx<=0)dx=y-b;v+=dx;return v;}
static inline s32 DistanceC4c8(s32 a,s32 b,s32 c,s32 d){s32 v=0;s32 dx=a-c;s32 dy;if(dx<=0)dx=c-a;v+=dx;dy=b-d;if(dy<=0)dy=d-b;v+=dy;return v;}
extern void **gCurrentMap;
extern u8 gUnitKindStats[];
static inline s32 UnitIndexC4c8(u8 *p){if(p)return (p-((u8 *)*gCurrentMap+0x59a4))/14;return 0;}
static inline s32 UnitOwnerC4c8(u8 *p){if(p)return (UnitIndexC4c8(p)>>6)+1;return 0;}

#pragma scheduling off
/* Whether the unit at (x, y), moving as unit kind `kind` for up to `range`
 * terrain-cost steps, can reach a tile that holds an enemy it can attack: run the
 * kind's move-range search with the attackable-enemy goal. */
s32 CanReachAttackableEnemy(s8 x, s8 y, s8 kind, s16 range);
/* Whether a unit at (x, y) can reach a property tile within `range` movement
 * steps: check the starting tile and then run the move-range search with the
 * property goal. */
s32 CanReachProperty(s32 x, s32 y, s32 range);

/* Encodes the drop tile relative to the transport, with a special code for a tile occupied by another unit. */
s32 GetAiCargoDropDirection(s32 transportX, s32 transportY, s32 dropX, s32 dropY);

#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_ov000_0217bdb4(s32 arg0, s32 arg1) {
    void SelectMapLayer(void *);
    s32 FloodFillUnitRange(s32, s32, s32, s32, s32);
    s32 IsCurrentPlayerUnit(s16);
    s32 IsFootUnitKind(void);
    s32 ManhattanDistance(s32, s32, s32, s32);
    extern void **gCurrentMap;

    s32 x = arg0;
    s32 y = arg1;
    void *base;

    base = *gCurrentMap;
    SelectMapLayer((u8 *)base + 0x338 + 0x2000);
    FloodFillUnitRange(x, y, 3, 6, 1);
    base = *gCurrentMap;
    {
        u16 rowOff = M2C_FIELD((u8 *)base + (y << 1), u16 *, 0x3758);
        s32 id = ((u8 *)base)[x + rowOff];
        if (id != 0) {
            if (IsCurrentPlayerUnit((s16)id) == 1) {
                u8 *entry;
                u16 raw;
                base = *gCurrentMap;
                entry = (u8 *)base + ((u32)id * 14) + 0x59A4;
                raw = M2C_FIELD((u8 *)base + id * 14, u16 *, 0x59AA);
                if (((u32)(raw << 16) >> 27) != 0U) {
                    SelectMapLayer((u8 *)base + 0xE30 + 0x1000);
                    return 1;
                }
            }
        }
    }

    {
        s32 bottom;
        s32 right;
        s32 xmin;
        s32 ymin;
        s32 xmax;
        s32 ymax;
        s16 ys;
        s16 xs;
        UnkStruct_ov000_021A860C *entry;
        s32 xx;
        s32 dy;
        s32 yy;

        xmin = x - 6;
        if (xmin < 0) {
            xmin = 0;
        }
        ymin = y - 6;
        if (ymin < 0) {
            ymin = 0;
        }
        base = *gCurrentMap;
        xmax = x + 6;
        right = M2C_FIELD(base, u16 *, 0x5144) - 1;
        if (xmax < right) {
            right = xmax;
        }
        ymax = y + 6;
        bottom = M2C_FIELD(base, u16 *, 0x5146) - 1;
        if (ymax < bottom) {
            bottom = ymax;
        }

        for (yy = ymin; yy <= bottom; yy++) {
            for (xx = xmin; xx <= right; xx++) {
                s32 dist;
                s32 dxd;
                s32 id2;
                u16 rowOff2;
                u16 raw2;
                s32 kind;

                xs = (s16)x;
                ys = (s16)y;

                dxd = x - xx;
                if (dxd <= 0) {
                    dxd = xx - x;
                }
                dist = 0;
                dxd += dist;
                dy = y - yy;
                if (dy > 0) {
                    dxd += dy;
                } else {
                    dxd += yy-y;
                }

                if (dxd < 0) {
                    continue;
                }
                if (dxd > 6) {
                    continue;
                }

                base = *gCurrentMap;
                if (((s8 **)((u8 *)base + 0x52E8))[yy][xx] < 0) {
                    continue;
                }

                rowOff2 = M2C_FIELD((u8 *)base + (yy << 1), u16 *, 0x3758);
                id2 = ((u8 *)base + xx)[rowOff2];

                entry = (UnkStruct_ov000_021A860C *)((u8 *)base + 0x59A4) + (s16)id2;
                kind = (s16)(entry->unk0);

                if (kind == 0) {
                    continue;
                }

                if (IsFootUnitKind() == 0) {
                    continue;
                }

                raw2 = *(u16 *)((u8 *)entry + 8);
                if (x != (s32)(((u32)(raw2 << 26)) >> 26) || y != (s32)(((u32)(raw2 << 20)) >> 26)) {
                    continue;
                }

                if (entry->unk0 == 1) {
                    if (ManhattanDistance(((u8 *)entry)[1], ((u8 *)entry)[2], xs, ys) > 3) {
                        continue;
                    }
                }
                if (entry->unk0 == 2) {
                    if (ManhattanDistance(((u8 *)entry)[1], ((u8 *)entry)[2], xs, ys) > 2) {
                        continue;
                    }
                }

                base = *gCurrentMap;
                SelectMapLayer((u8 *)base + 0xE30 + 0x1000);
                return 1;
            }
        }
    }

    base = *gCurrentMap;
    SelectMapLayer((u8 *)base + 0xE30 + 0x1000);
    return 0;
}
#pragma opt_propagation off
s32 func_ov000_0217c08c(s32 a0, s32 a1, s32 a2, s16 *a3, s32 a4) {
    s32 IsPropertyCell(s32, s32);
    s32 func_ov000_0217bdb4(s32, s32);
    extern void **gCurrentMap;

    s32 bestScore = -1;
    s32 bestX;
    s32 bestY = -1;
    s32 lowX;
    register s32 lowY;
    void *map;
    register s32 highX;
    s32 highY;
    s32 x;
    s32 y;

    (void)a4;

    bestX=-1;
    lowX = a0 - a2;
    if (lowX < 0) lowX = 0;
    lowY = a1 - a2;
    if (lowY < 0) lowY = 0;

    map = *gCurrentMap;

    highX = *((u16 *)((u8 *)map + 0x5144)) - 1;
    if (a0+a2 < highX) highX=a0+a2;
    highY = *((u16 *)((u8 *)map + 0x5146)) - 1;
    if (a1+a2 < highY) highY=a1+a2;

    for (y = lowY; y <= highY; y++) {
        x=lowX;
        if(x<=highX) do {
            s32 dx = a0 - x;
            s32 dy;
            s32 dist;

            if (dx <= 0) dx = x - a0;
            dy = a1 - y;
            dist = 0;
            dist = dx + dist;
            if (dy > 0) dist += dy; else dist += y - a1;
            if (dist < 0) goto next;
            if (dist > a2) goto next;

            if (!IsPropertyCell(x, y)) goto next;

            map = *gCurrentMap;
            {
                u16 rowOff = *((u16 *)((u8 *)map + (y << 1) + 0x3758));
                s8 terrain = *((s8 *)((u8 *)map + x + rowOff + 0x1928));
                u8 attr = *((u8 *)((u8 *)map + terrain * 6 + 0x6c63));
                if (attr != 0) {
                    if (func_ov000_0217bdb4(x, y) != 0) goto next;
                }
            }

            map = *gCurrentMap;
            {
                u16 rowOff = *((u16 *)((u8 *)map + (y << 1) + 0x3758));
                u8 tileByte = *((u8 *)((u8 *)map + x + rowOff + 0x1420));
                s32 idx = (tileByte & 0x1f) - 15;
                s32 score = 0;

                switch (idx) {
                    case 0: score = 5; break;
                    case 2: score = 4; break;
                    case 9: score = 3; break;
                    case 3: score = 2; break;
                    case 4: score = 1; break;
                    case 7: score = 1; break;
                    default: score = 0; break;
                }

                if (score >= bestScore) {
                    bestScore = score;
                    bestX = x;
                    bestY = y;
                }
            }
        next:
        x++;
        }while(x<=highX);
    }

 done:
    if (bestX == -1) return 0;
    a3[0] = (s16)bestX;
    a3[1] = (s16)bestY;
    return 1;
}
#pragma opt_propagation on
/* Whether the unit can reach a property cell: flood its move range, then report
 * the first passable cell inside it that is a property. */
s32 UnitCanReachPropertyCell(u8 *unit);

/* Clear the AI move target of the unit under the cursor when that unit is an
 * infantry-like unit: the target x and the target y are both set to their
 * "no target" value (MAP_UNIT_TARGET_NONE / MAP_UNIT_TARGET_Y_NONE). */
void ClearUnitMoveTarget(void);

/* Whether two unit kinds pass the AI's kind-pair mask test: the mask byte at
 * +0x12 of `unit`'s kind record must share a bit with the mask byte at +0x11 of
 * `other`'s kind record (records are 112 = UNIT_KIND_STATS_SIZE bytes apart; the
 * two externs name those two columns).  Kinds 1, 2, 3, 13, 19, 24 and 25 never
 * pass. */
u8 UnitKindMasksOverlap(u8 *unit, u8 *other);

#pragma opt_propagation off
s32 func_ov000_0217c4c8(u8 *p);
#pragma opt_propagation on
