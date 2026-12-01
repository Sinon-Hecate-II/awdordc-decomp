/* Split from ov004_022120C0.c; original range 0x022124E0–0x02212918. */
#include "common.h"

typedef struct Overlay004TileTable {
    u16 entries[6];
} Overlay004TileTable;

typedef struct Overlay004ScreenFlags {
    u16 low : 4;
    u16 layer0 : 1;
    u16 layer1 : 1;
    u16 layer2 : 1;
    u16 layer3 : 1;
    u16 layer4 : 1;
    u16 high : 7;
} Overlay004ScreenFlags;

static inline void SetOverlay004Layer0(Overlay004ScreenFlags *flags) { flags->layer0 = 0; }
static inline void SetOverlay004Layer1(Overlay004ScreenFlags *flags) { flags->layer1 = 0; }
static inline void SetOverlay004Layer2(Overlay004ScreenFlags *flags) { flags->layer2 = 0; }
static inline void SetOverlay004Layer3(Overlay004ScreenFlags *flags) { flags->layer3 = 1; }
static inline void SetOverlay004Layer4(Overlay004ScreenFlags *flags) { flags->layer4 = 0; }
static inline s32 SpriteTile124(s32 tile) { extern s32 gCur3DSpriteEngine; return (tile >> ((u32)(*(u16 *)*(void **)gCur3DSpriteEngine <<17)>>30))&1023; }

#pragma opt_propagation off
void Ov004_InitBattleStartWindow(void *arg0);
#pragma opt_propagation reset
/* Draws the two-digit day counter at (x, y): two 32x16 icon tiles from
 * gSpriteDesc32x16, then the tens and ones digits (tiles 22..31) from
 * gSpriteDesc8x16, all shifted up by tileBase. */
void DrawDayCounter(s32 x,s32 y,s32 tileBase,s32 value) {
void AddSprite(u16,u16,u16,void *,s32);extern s32 gCur3DSpriteEngine;extern M2C_UNK gSpriteDesc32x16,gSpriteDesc8x16;
AddSprite((u16)x,(u16)y,(u16)(tileBase+SpriteTile124(14)),&gSpriteDesc32x16,11);
AddSprite((u16)(x+32),(u16)y,(u16)(tileBase+SpriteTile124(18)),&gSpriteDesc32x16,11);
AddSprite((u16)(x+64),(u16)y,(u16)(tileBase+SpriteTile124(value/10+22)),&gSpriteDesc8x16,11);
AddSprite((u16)(x+72),(u16)y,(u16)(tileBase+SpriteTile124(value%10+22)),&gSpriteDesc8x16,11);
}

/* Draws a horizontal bar of six 32x16 tiles at (x, y): tiles [0,4,8] then the
 * mirrored [8,4,0] (the right half flagged with 0x1000 and shifted back), so a
 * bar is the top or bottom edge of the opening window frame. */
void DrawWindowFrameBar(s32 x, s32 y, s32 tileBase)
{
  void AddSprite(u16, u16, u16, void *, s32);
  extern M2C_UNK gSpriteDesc32x16;
  AddSprite((u16) x, (u16) y, (u16) tileBase, &gSpriteDesc32x16, 11);
  AddSprite((u16) (x + 32), (u16) y, (u16) (tileBase + SpriteTile124(4)), &gSpriteDesc32x16, 11);
  AddSprite((u16) (x + 64), (u16) y, (u16) (tileBase + SpriteTile124(8)), &gSpriteDesc32x16, 11);
  AddSprite((u16)((x + 96) | 4096), (u16) y, (u16) (tileBase + SpriteTile124(8)), &gSpriteDesc32x16, 11);
  AddSprite((u16) ((x + 128) | 4096), (u16) y, (u16) (tileBase + SpriteTile124(4)), &gSpriteDesc32x16, 11);
  x = (x+160)|4096;
  AddSprite((u16)x,(u16)y,(u16)tileBase,&gSpriteDesc32x16,11);
}

/* Reset the sprite bank state of the sub 3D engine (Reset3DSpriteBankState acts
 * on whatever gCur3DSpriteEngine points at), then restore the engine that was
 * current.  The loop visits both engines but only the sub engine is reset. */
void ResetSub3DSpriteBankState(void) {
    M2C_UNK Reset3DSpriteBankState();
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    s32 savedEngine;
    s32 engine;
    s32 i;

    savedEngine = gCur3DSpriteEngine;
    i = 0;
    do {
        if (i == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        if (engine == g3DSpriteEngineSub) {
            Reset3DSpriteBankState();
        }
        i += 1;
    } while (i < 2);
    gCur3DSpriteEngine = savedEngine;
}

/* Per-frame wait: once a button or the touch screen is pressed, or after 900
 * frames, resume the object's sprite animation. */
void WaitForInputOrTimeout(void *state) {
    M2C_UNK Sprite_ResumeAnimation();
    extern u16 *gKeyState;
    extern void *gTouchState;
    u16 frames;

    if ((*gKeyState & 0xC0B) || (M2C_FIELD(gTouchState, u8 *, 0x14) != 0)) {
        Sprite_ResumeAnimation();
        return;
    }
    frames = M2C_FIELD(state, u16 *, 0x38);
    if ((u32) frames < 0x384U) {
        M2C_FIELD(state, u16 *, 0x38) = (u16) (frames + 1);
        return;
    }
    Sprite_ResumeAnimation();
}

