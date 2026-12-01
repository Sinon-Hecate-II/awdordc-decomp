/* Split from main_020793F0.c; original range 0x02079DB0–0x0207A3B0. */
#include "common.h"
#include "battle_map.h"
#include "sprite.h"
typedef struct { u16 mode:3; u16 rest:13; } Mode0207;
typedef struct { u8 kind:6; u8 group:2; u8 pad[10]; u8 variant:4; u8 rest:4; } UnitBits7971c;
typedef struct { s32 values[4]; } DrawLookup793f0;

/* Timed effect sprite: a 3D sprite object the map spawns as a short-lived
 * effect.  Its hold counter (+0x6C) runs up to the hold length (+0x6E) and the
 * sprite's animation is resumed once the hold is over. */
typedef struct {
    u8  pad00[0x6C];
    s16 elapsed; /* +0x6C frames the hold has run */
    s16 hold;    /* +0x6E frames to hold the animation */
} TimedEffectSprite;
extern const DrawLookup793f0 data_020eb1c0;
extern u8 data_020eb7b8[];

typedef struct {
    s32 x, y, z;
} Vec3;

/* Per-unit draw context (same layout as the one in main_020785B0.c). */
typedef struct { Vec3 pos; void *unit; s32 kind,frame,variant,side,hp,flags; u8 color; u8 pad[3]; s32 extra; u8 mode; u8 pad2[3]; } UnitRenderContext;

#pragma opt_propagation off
void func_020793f0(void *arg0);
#pragma opt_propagation reset
/* Draw the hit-point counter icon of the unit whose render context is given: the
 * icon number is the unit's hit points (1..9), moved to the zoomed icon row when
 * the view is zoomed in and mirrored when the sprite faces the other way. */
void DrawUnitHpIcon(Vec3 *pos, UnitRenderContext *ctx);

#pragma opt_propagation off
/* Pick the status icon that belongs to a unit (by side/variant in mode 2, else by
   its status flags, with a pseudo-random pick from the candidates) and draw it as
   a 3D quad at the unit's position. */
void DrawUnitStatusIcon(Vec3 *pos, UnitRenderContext *ctx);
void func_020799dc(void *arg0, void *arg1, void *arg2, u32 arg3);
#pragma scheduling reset
/* Give a timed effect sprite its position (the wrapper's child at 0x80, 0x180 in
 * 1/16-cell units) and start it holding its animation for 16 frames. */
void InitTimedEffectSprite(void *sprite);

/* Per-frame handler of the timed effect sprite class: count the hold frame and
 * resume the sprite's animation once the hold length is reached. */
void UpdateTimedEffectSprite(TimedEffectSprite *sprite);

/* Spawn the timed effect sprite for `owner` with the default 16-frame hold. */
void SpawnTimedEffectSprite(M2C_UNK owner);

/* Spawn a timed effect sprite under `owner`: play the effect sound (0x82), create
 * a child sprite of the effect class at data_02100ab0 and give it a hold length
 * of `holdFrames` (+0x6E, which its update counts at +0x6C before it resumes its
 * animation). */
M2C_UNK CreateTimedEffectSprite(M2C_UNK holdFrames, M2C_UNK owner);

/* Give a mirrored timed effect sprite its position (the wrapper child's x/y,
 * 0x180 and 0x80 in 1/16-cell units) and start it holding its animation for
 * its default 16 frames. */
void InitMirroredTimedEffectSprite(TimedEffectSprite *sprite);

/* Per-frame handler of the mirrored timed effect sprite class: count the hold
 * frame and resume the sprite's animation once the hold length is reached. */
void UpdateMirroredTimedEffectSprite(TimedEffectSprite *sprite);

/* Spawn the mirrored timed effect sprite for `owner` with the default 16-frame
 * hold (the non-mirrored twin is SpawnTimedEffectSprite). */
void SpawnMirroredTimedEffectSprite(M2C_UNK owner);

/* Spawn a mirrored timed effect sprite under `owner` and hold its animation for
 * `holdFrames` frames (the sprite's update counts them at +0x6C, then resumes
 * the animation).  Unlike CreateTimedEffectSprite it plays no sound. */
M2C_UNK CreateMirroredTimedEffectSprite(M2C_UNK holdFrames, M2C_UNK owner);

/* Project the centre of map tile (tileX, tileY) into screen coordinates (`screen`):
 * the tile centre in the map's fixed-point cell units (0x300 per cell, half a cell
 * in) is handed to func_02079c90, which unprojects it through the map view. */
void MapTileToScreen(s32 tileX, s32 tileY, s32 *screen);

#pragma opt_common_subs off
void func_02079c90(s32 arg0,s32 arg1,s32 *arg2);
#pragma opt_common_subs reset
/* Convert a point on the main screen (up to 256x192) to the map's fixed-point
 * position (0x300 units per cell), unprojected through the map view's matrix
 * and offset by the view's world origin. */
void ScreenToMapFixedPoint(s32 screenX, s32 screenY, Vec3 *out);

#pragma opt_propagation off
void Map_SubmitCellQuads(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, signed int a5) {
    extern u8 gTerrainClassFlags[];
    extern M2C_UNK gMapHighlightState;
    extern u8 gMapCellCornerColors[];
    extern u16 data_020eb1a8[];
    extern u16 data_020eb1d0[];
    extern u16 data_020eb1e0[];
    s32 GetTerrainAnimOffset(s32);
    volatile s16 offsets[2];
    volatile u16 raw[2];
    s32 mode = 0;
    u16 c0 = 0x7fff, c1 = c0, c2 = c0, c3 = c0;
    s32 u0 = (a0 << 4) * 0x30;
    s32 v0 = (a1 << 4) * 0x30;
    s32 z = mode;
    u32 low;
    s32 vx, vy, ex, ey;
    s32 tx, ty, rx, by;
    u32 flags = M2C_FIELD(gTerrainClassFlags + a2 * 8, u32 *, 0);
    struct { u32 flags; u8 x, y, palette, offset; } *entry = (void *)(gTerrainClassFlags + a2 * 8);
    s32 x = entry->x;
    s32 y = entry->y;
    u32 sign = flags & 0x80000000;
    u32 h = entry->palette + a3;
    s32 k = entry->offset;

    low = flags & 0xffff;
    if (k != 0) {
        u32 v = GetTerrainAnimOffset(k);
        u16 offsetX, offsetY;
        raw[0] = v;
        raw[1] = v >> 16;
        offsetX = raw[0];
        offsetY = raw[1];
        offsets[0] = offsetX;
        offsets[1] = offsetY;
        x += offsets[0];
        y += offsets[1];
    }
    switch (a4) {
    case 0:
    case 1:
        if (low & 0x40) {
            *(volatile u32 *)0x40004ac = (((u32)(M2C_FIELD(&gMapHighlightState, u8 *, 0) + a3) << 5) + 0xc00) >> 4;
        } else if ((low & 0x80) && M2C_FIELD(&gMapHighlightState, u8 *, 1) && a3 && a3 < 0x10) {
            *(volatile u32 *)0x40004ac = (((u32)(a3 - 1) << 5) + 0x1000) >> 4;
        } else {
            *(volatile u32 *)0x40004ac = (h << 5) >> 4;
        }
        break;
    case 2:
        *(volatile u32 *)0x40004ac = ((h << 5) + 0x800) >> 4;
        break;
    case 3:
        *(volatile u32 *)0x40004ac = ((h << 5) + 0x400) >> 4;
        break;
    }
    if (a4 != 0) {
        mode = 2;
        c0 = M2C_FIELD(&gMapHighlightState, u16 *, 0x10);
        c1 = M2C_FIELD(&gMapHighlightState, u16 *, 0x12);
        c2 = M2C_FIELD(&gMapHighlightState, u16 *, 0x14);
        c3 = M2C_FIELD(&gMapHighlightState, u16 *, 0x16);
    } else {
        if (entry->flags & 0x20) {
            u16 d = (a5 | (a5 << 5)) | (a5 << 10);
            if (sign != 0) {
                if (sign == 0x80000000) {
                    const u8 (*cells)[42] = (const u8 (*)[42])gMapCellCornerColors;
                    c0 = (u16)(data_020eb1a8[0x14] - d);
                    c1 = (u16)(data_020eb1d0[cells[a0][a1+1]] - d);
                    c3 = c0;
                    c2 = (u16)(data_020eb1d0[cells[a0+1][a1+1]] - d);
                }
            } else {
                const u8 *row0 = gMapCellCornerColors + a0 * 42;
                s32 i1 = (a0 + 1) * 0x2a;
                c0 = (u16)(data_020eb1e0[row0[a1]] - d);
                c1 = (u16)(data_020eb1e0[row0[a1 + 1]] - d);
                c3 = (u16)(data_020eb1e0[gMapCellCornerColors[i1 + a1]] - d);
                c2 = (u16)(data_020eb1e0[gMapCellCornerColors[i1 + a1 + 1]] - d);
            }
        } else {
            u16 d = (a5 | (a5 << 5)) | (a5 << 10);
            c0 = (u16)(0x7fff - d);
            c1 = c0;
            c2 = c0;
            c3 = c0;
        }
    }
    if (sign != 0) {
        if (sign == 0x80000000) {
            z = ((a1 << 12) >> 8) + 0x430;
            tx = x * 0x18000 + 0x800;
            ty = y * 0x18000 + 0x800;
            vx = u0;
            ex = u0 + 0x300;
            rx = (x + 1) * 0x18000 + 0x800;
            by = (y + 2) * 0x18000 + 0x800;
            vy = v0 - 0x300;
            ey = v0 + 0x300;
        }
    } else {
        z = ((a1 << 12) >> 8) + 0x20;
        tx = x * 0x18000 + 0x800;
        ty = y * 0x18000 + 0x800;
        vx = u0;
        ex = u0 + 0x300;
        rx = (x + 1) * 0x18000 + 0x800;
        by = (y + 1) * 0x18000 + 0x800;
        vy = v0;
        ey = v0 + 0x300;
    }
    if (entry->flags & 0x100) {
        *(volatile u32 *)0x40004a4 = M2C_FIELD(&gMapHighlightState, u32 *, 8) |
            (M2C_FIELD(&gMapHighlightState, u32 *, 4) | (mode << 4) | 0x80) | 0x1140000;
    } else {
        *(volatile u32 *)0x40004a4 = M2C_FIELD(&gMapHighlightState, u32 *, 8) |
            (M2C_FIELD(&gMapHighlightState, u32 *, 4) | (mode << 4) | 0x80) | 0x1f0000;
    }
    *(volatile u32 *)0x4000500 = 1;
    *(volatile u32 *)0x4000488 = ((u32)(u16)(s16)(ty >> 8) << 16) | (u32)(u16)(s16)(tx >> 8);
    *(volatile u32 *)0x4000480 = c0;
    *(volatile u32 *)0x400048c = ((u32)(u16)(s16)vy << 16) | (u32)(u16)(s16)vx;
    *(volatile u32 *)0x400048c = (u16)(s16)z;
    *(volatile u32 *)0x4000488 = ((u32)(u16)(s16)(by >> 8) << 16) | (u32)(u16)(s16)(tx >> 8);
    *(volatile u32 *)0x4000480 = c1;
    *(volatile u32 *)0x400048c = ((u32)(u16)(s16)ey << 16) | (u32)(u16)(s16)vx;
    *(volatile u32 *)0x400048c = (u16)(s16)z;
    *(volatile u32 *)0x4000488 = ((u32)(u16)(s16)(by >> 8) << 16) | (u32)(u16)(s16)(rx >> 8);
    *(volatile u32 *)0x4000480 = c2;
    *(volatile u32 *)0x400048c = ((u32)(u16)(s16)ey << 16) | (u32)(u16)(s16)ex;
    *(volatile u32 *)0x400048c = (u16)(s16)z;
    *(volatile u32 *)0x4000488 = ((u32)(u16)(s16)(ty >> 8) << 16) | (u32)(u16)(s16)(rx >> 8);
    *(volatile u32 *)0x4000480 = c3;
    *(volatile u32 *)0x400048c = ((u32)(u16)(s16)vy << 16) | (u32)(u16)(s16)ex;
    *(volatile u32 *)0x400048c = (u16)(s16)z;
    *(volatile u32 *)0x4000504 = 0;
}
#pragma opt_propagation reset
