/* Split from main_020793F0.c; original range 0x020796B0–0x020799DC. */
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
void DrawUnitHpIcon(Vec3 *pos, UnitRenderContext *ctx) {
    void func_020799dc(void *, void *, void *, u32);
    extern M2C_UNK gUnitStatusIconTable;
    s32 ptr;
    s32 icon;
    s32 flip;
    if (ctx->mode == 1) return;
    if (ctx->hp < 1) return;
    if (ctx->hp >= 10) return;
    icon = M2C_FIELD(ctx, u32 *, 0x20);
    if (ctx->frame == 0x18) icon += 0x1A;
    ptr = icon * 14 + (s32)&gUnitStatusIconTable;
    flip = (ctx->variant & 7) >= 4;
    func_020799dc((void *)pos, (void *)ptr, (void *)(ptr + 6), (flip << 5) + 0x1400);
}

#pragma opt_propagation off
/* Pick the status icon that belongs to a unit (by side/variant in mode 2, else by
   its status flags, with a pseudo-random pick from the candidates) and draw it as
   a 3D quad at the unit's position. */
void DrawUnitStatusIcon(Vec3 *pos, UnitRenderContext *ctx) {
    void func_020799dc(void *, void *, void *, u32);
    extern Mode0207 gMapConfig;
    extern M2C_UNK gFrameCounter;
    extern M2C_UNK data_020eb4ec;
    extern M2C_UNK gUnitStatusIconTable;
    s32 mode2Icons[16];
    s32 flagIcons[16];
    void *unit;
    s32 sideType;
    s32 count;
    s32 icon;
    s32 rotation;
    s32 count2;
    s32 flags;
    s32 index;
    s32 frame;
    s32 offset;
    s32 style;
    void *iconPtr;
    s32 side;
    s32 flip;

    if (ctx->mode == 1) return;
    icon = (u8)gMapConfig.mode;
    if (icon == 2) {
        icon = 0;
        unit = ctx->unit;
        sideType = ((UnitBits7971c *)unit)->group;
        count = icon;
        if (sideType == 3) {
            mode2Icons[0] = 0x14; count = icon + 1;
        }
        switch (((UnitBits7971c *)unit)->variant) {
        case 0: mode2Icons[count++] = 0x16; break;
        case 1: mode2Icons[count++] = 0x17; break;
        case 8: mode2Icons[count++] = 0x18; break;
        case 6: mode2Icons[count++] = 0x19; break;
        default: break;
        }
        if (count == 0) goto chosen;
        index = ((u32)gFrameCounter >> 6) % count;
        icon = mode2Icons[index];
    } else {
        icon = 0;
        side = ctx->side;
        count2 = icon;
        if (side > 0) { flagIcons[0] = 0x11; count2 = icon + 1; }
        flags = ctx->flags;
        if (flags != 0) {
            if (flags & 0x02) flagIcons[count2++] = 0x0A;
            if (flags & 0x04) flagIcons[count2++] = 0x0B;
            if (flags & 0x08) flagIcons[count2++] = 0x0C;
            if (flags & 0x800) flagIcons[count2++] = 0x15;
            if (flags & 0x80) flagIcons[count2++] = 0x0D;
            if (flags & 0x40) flagIcons[count2++] = 0x0E;
            if (flags & 0x20) flagIcons[count2++] = 0x0F;
            if (flags & 0x100) flagIcons[count2++] = 0x10;
        }
        if (count2 == 0) goto chosen;
        index = ((u32)gFrameCounter >> 6) % count2;
        icon = flagIcons[index];
        if (icon == 0x11) {
            if (side > 0) {
                count2 = side - 1;
                icon += count2;
            }
            if (flags & 0x400) icon += 1;
        }
    }
chosen:
    if (icon == 0) return;
    frame = ctx->frame;
    if (frame == 0x18) icon += 0x1A;
    offset = icon * 0x0E;
    iconPtr = (u8 *)&gUnitStatusIconTable + offset;
    style = ((u8 *)&data_020eb4ec)[offset];

    switch (style) {
    case 0:
        flip = ctx->variant & 7;
        flip = flip >= 4 ? 1 : 0;
        flip <<= 5;
        rotation = flip + 0x1400;
        break;
    case 1:
        rotation = (ctx->variant << 5) + 0x1200;
        break;
    }
    func_020799dc(pos, iconPtr, (void *)((u8 *)iconPtr + 6), (u32)rotation);
}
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
void Map_SubmitCellQuads(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, signed int a5);
#pragma opt_propagation reset
