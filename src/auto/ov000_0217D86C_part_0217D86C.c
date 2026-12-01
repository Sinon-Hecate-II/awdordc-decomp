/* Split from ov000_0217D86C.c; original range 0x0217D86C–0x0217DCD0. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6, flags:2; u8 x,y,pad; u16 status; u16 hp:7, other:4, cargo:5; u16 tx:6, ty:6, top:4; u8 a; u8 ammo:4, b:4; u8 c,d; } Unit7DE;
typedef struct { u8 x,y,type,z,cost,other; u8 rest[6]; } Candidate7DE;
typedef struct { u8 kind:6; u8 flags:2; u8 x,y; u8 rest[11]; } Unit7DC;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 func_ov000_0217d86c(void) {
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    extern u8 gUnitKindFlags[];
    s32 GetUnitAttackClass(void);
    s32 IsCapturablePropertyTerrain(s32);
    s32 IsCurrentPlayerUnit(s16);
    s32 IsFootUnitKind(s32);
    void FloodFillUnitRange(s32,s32,s32,s32,s32);

    s32 varc;
    s32 var8 = 0;
    s32 var4 = 0;
    u8 *urec;
    s32 occ;
    u16 stflags;
    void *unit;
    s32 count;
    s32 count2;
    s32 count3;
    u16 height;
    u16 width;
    s32 y;
    s32 x;
    signed char *rowp;
    u16 rowoff;
    u8 tile;
    u16 team;
    u16 f8;
    u32 ukind;
    u32 skind;
    s32 funcRes;

    if (!(( (u32)(M2C_FIELD(gAiCommandState, u16 *, 0xa) << 20) >> 29) & 1)) return var8;
    if (!(( (u32)(M2C_FIELD(gAiCommandState, u16 *, 0xa) << 26) >> 29) & 4)) return var8;

    unit = M2C_FIELD(*gCurrentMap, void **, 0x52d0);
    if (!(gUnitKindFlags[((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0) << 26) >> 26) * 0x70] & 7)) return var8;
    if (GetUnitAttackClass() != 0) return 0;
    if (((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) << 24) >> 31)) return 0;

    FloodFillUnitRange(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 1), M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 2), 7, 0x6e, 0);

    count = 0;
    count2 = 0;
    count3 = 0;
    varc = 0;

    for (y = 0; y < M2C_FIELD(*gCurrentMap, u16 *, 0x5146); y++) {
        for (x = 0; x < M2C_FIELD(*gCurrentMap, u16 *, 0x5144); x++) {
            rowp = M2C_FIELD((u8 *)*gCurrentMap + y * 4, signed char **, 0x52e8);
            if (rowp[x] < 0) continue;
            rowoff = M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758);
            tile = M2C_FIELD((u8 *)*gCurrentMap + x + rowoff, u8 *, 0x1420);
            if (IsCapturablePropertyTerrain(tile)) {
                tile = M2C_FIELD((u8 *)*gCurrentMap + x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758), u8 *, 0x1420);
            team = M2C_FIELD(*gCurrentMap, u16 *, 0x52a6);
            if (team != (tile & 0xe0)) continue;
            if ((tile & 0x1f) == 0x11) var4 = 1;
            }
            count++;
            occ = M2C_FIELD((u8 *)*gCurrentMap + x, u8 *, M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758));
            if (occ != 0) {
                if (IsCurrentPlayerUnit((s16)occ) != 0) {
                    urec = (u8 *)*gCurrentMap + 0x59a4 + (s32)occ * 14;
                    f8 = M2C_FIELD(urec, u16 *, 8);
                    if (((u32)(f8 << 16) >> 30) == 2) varc++;
                    if ((u32)(M2C_FIELD(urec, u8 *, 0xb) << 24) >> 31) {
                        count3++;
                        ukind = (((u32)(M2C_FIELD(urec, u8 *, 0) << 26)) >> 26);
                        if (IsFootUnitKind(ukind) != 0) count2++;
                        if (((u32)(M2C_FIELD(urec, u8 *, 0) << 26) >> 26) == 6) var8 = 1;
                    }
                }
            }
        }
    }

    if (count == 0) return 0;
    if (var8 == 0) {
        skind = (((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0) << 26)) >> 26);
        if (skind == 6) {
            M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80;
            return 1;
        }
    }
    if (var4 != 0 && varc < 3) return 0;
    skind = (((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0) << 26)) >> 26);
    funcRes = IsFootUnitKind(skind);
    if (funcRes != 0) {
        if (count <= 3) { if (count2 == 0) M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80; }
        else if (count2 <= 1) M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80;
    } else {
        if (count <= 3) { if (count3 == 0) M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80; }
        else if (count <= 6) { if ((count3-count2) == 0) M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80; }
        else if ((count3-count2) <= 1) M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) |= 0x80;
    }
    return (u8)(((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xb) << 24) >> 31) != 0);
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
/* Returns 1 when an enemy unit of kind 22 stands inside the reachable area of
 * the cursor unit (kind 23), which the AI uses to bias its attack scoring.
 * The map grid is left pointing at the order layer on the way out. */
s32 CursorUnitReachesEnemyKind22(void);

#pragma opt_strength_reduction on
#pragma opt_lifetimes off
s32 func_ov000_0217de64(s32 x,s32 y,s32 kind,s32 extra,s16 *result);
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
u8 IsMoveDestinationAllowed(s32 arg0,s32 arg1);
