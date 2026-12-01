/* Split from ov000_0219B3C8.c; original range 0x0219B3C8–0x0219B648. */
#include "common.h"
#include "battle_map.h"

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void func_ov000_0219b3c8(void) {
    void FloodFillUnitRange(s32, s32, s32, s32, s32);
    s32 GetUnitMoveRange(s32, s32);
    void FillMapCellLayer(void *, s32);
    s32 IsTerrainOnUnitTeam(s32, u8);
    s32 IsRepairPropertyKind(s32);
    s32 ManhattanDistance(s16, s16, s16, s16);
    extern void **gCurrentMap;

    void *map;
    void *data;
    u8 *rec;
    s32 sp4;
    register s32 r7, r9, maxDist, r10;
    s16 mapFieldSigned;
    u8 rec_x, rec_y;
    u16 rowVal;
    u8 cellByte;
    s8 *terrainRow;

    data = *gCurrentMap;

    rec = (u8 *)data + 0x6c60;

    sp4 = GetUnitMoveRange(*(u16 *)((u8 *)*gCurrentMap + 0x52a4), 1);

    maxDist = GetUnitMoveRange(*(u16 *)((u8 *)*gCurrentMap + 0x52a4), 2);

    FillMapCellLayer((u8 *)*gCurrentMap + 0x3250, 0);

    rec -= 6;
    for (;;) {
    rec += 6;
    if (*rec == 0xff) return;
    data = *gCurrentMap;

    mapFieldSigned = *(s16 *)((u8 *)data + 0x52a8);
    rec_x = rec[1];
    rec_y = rec[2];

    rowVal = *(u16 *)((u8 *)data + rec_y * 2 + 0x3758);
    cellByte = *(u8 *)((u8 *)data + rec_x + rowVal + 0x1420);

    if (IsTerrainOnUnitTeam(mapFieldSigned, cellByte) == 1) {
        continue;
    }

    FloodFillUnitRange(rec[1], rec[2], 1, sp4, 0);
    data=*gCurrentMap;

    rec_x = rec[1];
    rec_y = rec[2];

    rowVal = *(u16 *)((u8 *)data + rec_y * 2 + 0x3758);
    cellByte = *(u8 *)((u8 *)data + rec_x + rowVal + 0x1420);

    r7 = (IsRepairPropertyKind(cellByte) == 1) ? 8 : 1;

    for (r9 = 0; r9 < *(u16 *)((u8 *)*gCurrentMap + 0x5146); r9++) {
        for (r10 = 0; r10 < *(u16 *)((u8 *)*gCurrentMap + 0x5144); r10++) {
            if ((*(s8 **)((u8 *)*gCurrentMap + r9 * 4 + 0x52e8))[r10] < 0) {
                continue;
            }
            {
                u16 rv = *(u16 *)((u8 *)*gCurrentMap + r9 * 2 + 0x3758);
                s8 *cell = (s8 *)((u8 *)*gCurrentMap + r10 + rv + 0x3250);
                *cell = (s8)(*cell | 0x80);
            }
            if (ManhattanDistance((s16)rec[1], (s16)rec[2], (s16)r10, (s16)r9) <= maxDist) {
            {
                u16 rv = *(u16 *)((u8 *)*gCurrentMap + r9 * 2 + 0x3758);
                s8 *cell = (s8 *)((u8 *)*gCurrentMap + r10 + rv + 0x3250);
                *cell = (s8)(*cell | 0x40);
            }
            }
            {
                u16 rv = *(u16 *)((u8 *)*gCurrentMap + r9 * 2 + 0x3758);
                s32 low = M2C_FIELD((u8 *)*gCurrentMap+r10+rv,u8 *,0x3250)&0x3f;
                if (r7 + low >= 63) {
                    M2C_FIELD((u8 *)*gCurrentMap+r10+rv,s8 *,0x3250) |= 63;
                } else {
                    M2C_FIELD((u8 *)*gCurrentMap+r10+rv,s8 *,0x3250) += r7;
                }
            }
        }
    }
}
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
/* Chooses the unit a transport (unit kind 19) at (x, y) should pick up: the
 * farthest idle unit it can carry that stands in the area flooded on the AI
 * range layer (a mech, kind 2, is only taken within two tiles). Returns the
 * unit id, or 0 when there is no candidate. */
s32 SelectTransportTarget(s32 actX, s32 actY);
