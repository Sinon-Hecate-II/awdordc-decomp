/* Split from ov011_022231F8.c; original range 0x02223B70–0x02223CB8. */
#include "common.h"
#include "ds3dsprite.h"
extern u16 gIntroRevealedTiles[];
extern u16 gIntroStateDurations[];
extern u8 data_02101f5c[],gSpriteDesc64x8[];
extern DS3DSpriteTransform data_ov011_02227f28;
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;

/* Reveals the intro tile strip one tile at a time, fading the current tile in and
 * sliding it vertically toward y=48, then submits both halves of every revealed
 * tile to the sprite engine. `tileCount` bit 0x80 means "highlight all revealed
 * tiles" with the total in the low bits; `position` bit 0x8000 means a fixed y. */
s32 G3_UpdateIntroTiles(u8 *entry,u8 tileCount,s32 duration,u16 position,u8 *tileOffsets);

void func_ov011_02223764(u8 *entry, s32 duration, s32 tileCount, u8 *tileOffsets);

/* Build the layer transform for bank matrix `matrix` (DS3D_MATRIX_A or
 * DS3D_MATRIX_B) on both 3D sprite engines from the shared default transform; a
 * nonzero `scale` (8.8 fixed point) replaces both axis scales. */
void G3_SetSpriteTransformScale(s32 unused,s32 scale,u32 matrix) {
void Build3DSpriteTransform(void*,void*);
DS3DSpriteTransform transform=data_ov011_02227f28;
void *saved,*engine; s32 i;
if(matrix<DS3D_MATRIX_A)return;
i=0;
if(scale==0){saved=gCur3DSpriteEngine;
do {
if(i==0)engine=g3DSpriteEngineMain;else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
switch(matrix){case DS3D_MATRIX_A:Build3DSpriteTransform(&transform,(u8*)*(void**)engine+0x14);break;case DS3D_MATRIX_B:Build3DSpriteTransform(&transform,(u8*)*(void**)engine+0x24);break;}
i++;
}while(i<2);
gCur3DSpriteEngine=saved;return;}
transform.scaleY=scale;
transform.scaleX=transform.scaleY;
saved=gCur3DSpriteEngine;
do {
if(i==0)engine=g3DSpriteEngineMain;else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
switch(matrix){case DS3D_MATRIX_A:Build3DSpriteTransform(&transform,(u8*)*(void**)engine+0x14);break;case DS3D_MATRIX_B:Build3DSpriteTransform(&transform,(u8*)*(void**)engine+0x24);break;}
i++;
}while(i<2);
gCur3DSpriteEngine=saved;
}
