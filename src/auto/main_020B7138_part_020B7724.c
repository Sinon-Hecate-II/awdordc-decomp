/* Split from main_020B7138.c; original range 0x020B7724–0x020B7BBC. */
#include "common.h"
#include "ds3dsprite.h"
void *GetLocalizedFileName(void *);
void LoadCompressedSpriteGraphics(void *,s32,s32);
void LoadCompressedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
M2C_UNK PlaySoundEffect(s32);
static inline void LoadPalette7464(u32 value) { extern void *gCur3DSpriteEngine; void OffsetTileIndices(s32,u16,s32); OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28),(u16)value,0x6124); }
typedef struct { u8 pad[0x48]; u32 mode:10; u32 duration:11; u32 frame:11; } FadeTask;
typedef struct { u8 pad[0x44]; u32 tile:16; u32 flags:16; } SpriteTile;

/* Spawn the gas-storm order effect task under `parent`: remember the order's own
 * cell (orderX, orderY), its target cell (targetX, targetY) and the order's slot,
 * which the task's script uses to play the gas ball and storm and to apply the
 * order's damage. */
void CreateGasStormEffect(s32 orderX, s32 orderY, s32 targetX, s32 targetY, s32 orderSlot, M2C_UNK parent);

/* Rasterize a mode-selected line into the path grid, install its endpoint as
 * the next path cell, and spawn the entities along it. */
void UpdateBeamEffect(void *task);

/* Spawns the beam attack effect on a tile: a beam sprite whose task extends it
 * in the facing direction, plus a charge sprite and the cursor move. */
void SpawnBeamEffect(s32 tileX, s32 tileY, u32 facing, s32 order, void *parent);

#pragma push
#pragma opt_common_subs off
void func_020b7464(void *a);
#pragma pop
/* Draw a centered gauge and two flanking icon sprites for the object. */
void func_020b7724(void *obj) {
void DrawTileRow(u16,s32,u16,u16,s32);
void AddSprite(s32,s32,u16,void *,s32);
extern void *gCur3DSpriteEngine; extern u8 gSpriteDesc16x16[];
s32 size=M2C_FIELD(obj,s32 *,0x34);
DrawTileRow((u16)((256-size)/2),0x58,(u16)size,(u16)(0xd000|((0x39c >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<17)>>30))&0x3ff)),11);
AddSprite(0x38,0x58,(u16)(0xb000|((0x35c >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<17)>>30))&0x3ff)),gSpriteDesc16x16,11);
AddSprite(0x10b8,0x58,(u16)(0xb000|((0x35c >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<17)>>30))&0x3ff)),gSpriteDesc16x16,11);
}

/* Tear down the army-state panel: delete its unit sprite and its animated gauge
 * sprite, then wipe sprite layer 2 and mark it for redraw. */
void DestroyArmyStatePanel(void *panel) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK DeleteSpriteObject(s32);
    extern void *gCur3DSpriteEngine;

    DeleteSpriteObject(M2C_FIELD(panel, s32 *, 0x38));
    DeleteSpriteObject(M2C_FIELD(panel, s32 *, 0x3c));
    Clear3DSpriteLayer(2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) =
        (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER2);
}

/* Resume the task's sprite animation as soon as the player presses one of the
 * action keys (A, B, Start, X or Y) or starts a touch. */
void ResumeAnimationOnInput(void *task) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    extern KeyState *gKeyState;
    extern void *gTouchState;

    if ((gKeyState->pressed & KEY_INPUT_RESPONSE) != 0) {
        Sprite_ResumeAnimation(task);
        return;
    }
    if (M2C_FIELD(gTouchState, u8 *, TOUCH_STARTED) == 0) return;
    Sprite_ResumeAnimation(task);
}

/* Spawn the turn-start panel that renders the starting army's state and waits for
 * the player to press a key before the turn continues. */
void CreateTurnStartPanel(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gTurnStartPanelClass;
    CreateSpriteFromClass(&gTurnStartPanelClass, DS3D_SPRITE_DEFAULT_LAYER);
}

void func_020b78c4(void *arg0) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    extern void *gCur3DSpriteEngine;

    void *r8 = arg0;
    register unsigned long field = *(u32 *)((u8 *)r8 + 0x48);
    s32 a = (u16)((field << 11) >> 21);
    s32 b = (u16)((field >> 21) & 0xFFFF);
    s32 r6 = 0x80;
    s32 c = a / 4;
    s32 r0 = 0x10;
    s32 q2;
    void *base;
    s32 r4u;
    void *spEngine;
    u16 *bp;

    u16 *volatile sp2C;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1C;
    u16 *volatile sp18;
    u16 *volatile sp14;
    u16 *volatile sp10;
    u16 *volatile sp0C;
    u16 *volatile sp08;
    u16 *volatile sp04;

    if (b <= c) {
        r6 = EaseInterpolate(4, -0x40, 0x80, (s32)b, c);
        r0 = EaseInterpolate(4, 0, 0x10, b, (s32)c);
    }

    q2 = (a * 3) / 4;
    if (b >= q2) {
        r4u = b - q2;
        r6 = EaseInterpolate(4, 0x80, 0x140, (s32)r4u, (s32)c);
        r0 = EaseInterpolate(4, 0x10, 0, r4u, (s32)c);
    }

    *(s32 *)((u8 *)r8 + 0x34) = r6;
    *(s32 *)((u8 *)r8 + 0x38) = 0x60;


    sp2C = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp2C = (u16)(*sp2C & ~0x1);

    sp28 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp28 = (u16)(*sp28 & ~0x2);

    sp24 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp24 = (u16)(*sp24 & ~0x4);

    sp20 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp20 = (u16)(*sp20 & ~0x8);

    sp1C = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp1C = (u16)(*sp1C & ~0x10);

    sp18 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp18 = (u16)(*sp18 | 0x100);

    sp14 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp14 = (u16)(*sp14 | 0x200);

    sp10 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp10 = (u16)(*sp10 | 0x400);

    sp0C = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp0C = (u16)(*sp0C | 0x800);

    sp08 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp08 = (u16)(*sp08 | 0x1000);

    sp04 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *sp04 = (*sp04 & ~0xc0) | 0x40;

    *(u8 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x51) = (u8)r0;
    *(u8 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x52) = (u8)(0x10 - r0);
}

#pragma opt_scalarize off
#pragma opt_decomposeaggregates off
#pragma cplusplus on
inline void func_020b7b54_clear(u16 &r) {
    r &= ~0xC0;
}
#pragma cplusplus on
/* Reset the display state of the current 3D sprite engine's bank: clear the OBJ
 * priority bits so the sprite draws on top, un-split the cell grid and clear the
 * display blend. */
extern "C" void Reset3DSpriteBankDisplayMain(void) {
    extern void *gCur3DSpriteEngine;
    u16 *volatile oamAttr;
    oamAttr = (u16 *)((s8 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) + DS3D_BANK_OAMATTR);
    *oamAttr = (u16)(*oamAttr & ~DS3D_BANK_OAMATTR_PRIORITY);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_ABOVE) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_BELOW) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_BLEND) = 0;
}
#pragma cplusplus off
void func_020b7bbc(void);

/* Play the sound effect at the start of the map-clear transition. */
void PlayMapClearTransitionSound(void);

/* Per-frame fade-out for a 3D sprite: wipes the sprite's rows away over the last
   eleventh of the task and restores them in the first twelfth, playing the fade
   sound effects, then updates the bank's OAM attribute and row split. */
void func_020b7c5c(void *arg0);

#pragma cplusplus on
/* Map-clear effect finish callback: drop the 3D sprite bank's OBJ priority and
 * clear the split row display and blend level left behind by the fade. */
extern "C" void Reset3DSpriteBankSplit(void);
#pragma cplusplus off

/* Creates the map-clear WIN result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearWinObject(void);

/* Creates the map-clear LOSE result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearLoseObject(void);

/* Creates the map-clear DRAW result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearDrawObject(void);

