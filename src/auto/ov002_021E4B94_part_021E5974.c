/* Split from ov002_021E4B94.c; original range 0x021E5974–0x021E59E4. */
#include "common.h"
extern u16 **gCur3DSpriteEngine;
extern u8 gSpriteDesc32x32[],gSpriteDesc32x8[],gSpriteDesc16x8[],gSpriteDesc16x16[],data_ov002_021f30ff[],data_ov002_021f3101[],gPlayerSettings[];
void SetGxTextureParams(s32,s32,s32,s32,s32);
void DrawTexturedQuadUV(s32,s32,s32,s32,s32,s32,s32,s32,s32);
void DrawGaugeFillAnchoredRight(s32,s32,s32,s32);
void DrawGaugeFillAnchoredLeft(s32,s32,s32,s32);
void AddSprite(u16,u16,u16,void *,s32);
s32 GetLanguage(void);
s32 RandomIntRange(s32,s32);
void func_ov002_021e497c(s32,s32,s32,s32);

extern u8 data_ov002_021f30fd[],gVersusGaugeHp[],data_ov002_021f3107[],gVersusPlayerCoIndex[],data_ov002_021f3106[];
extern u8 data_ov002_021f303e[],data_ov002_021f3040[],data_ov002_021f3042[],data_ov002_021f3044[],gOv002EffectResources[];
s32 EaseInterpolate(s32,s32,s32,s32,s32);
void ResetGxTextureParams(void);
void DrawSolidQuad(s32,s32,s32,s32,s32,u16);
void Ov002_SwapInts(s32 *,s32 *);
void DrawFlatQuad(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
void DrawGradientQuad(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
s32 AreUnitViewGaugesDone(void);
void DrawVersusPanelArtSmallFlipped(s32,s32,s32,s32,s32);
void DrawVersusPanelArtSmall(s32,s32,s32,s32,s32);
void DrawVersusPanelArtFlipped(s32,s32,s32,s32,s32);
void DrawVersusPanelArt(s32,s32,s32,s32,s32);


void func_ov002_021e4b94(void *arg0);

/* Swap two integers through their pointers: mirrors a panel's left/right gauge edges for player 1. */
void Ov002_SwapInts(s32 *a, s32 *b) {
    s32 temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/* Flips a tilemap of `rows` 32-tile rows left to right in place: each row's tiles are
   reversed and their horizontal-flip bit toggled, so the whole map reads mirrored. */
void MirrorTilemapHorizontally(u16 *tiles, s32 rows) {
    s32 j;
    s32 i;
    u16 a;
    u16 b;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 16; j++) {
            a = tiles[31 - j];
            b = tiles[j];
            tiles[j] = a ^ FRAME_TILE_FLIP_H;
            tiles[31 - j] = b ^ FRAME_TILE_FLIP_H;
        }
        tiles += 32;
    }
}

