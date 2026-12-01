/* Split from ov004_022148A4.c; original range 0x022148A4–0x02214918. */
#include "common.h"
#include "gx.h"
extern u8 data_ov004_0223c5a8[],data_ov004_0223c5f4[],data_ov004_0223c5b8[],data_ov004_0223c5d0[],data_ov004_0223c5c0[],data_ov004_0223c660[],data_ov004_0223c630[],data_ov004_0223c624[],data_ov004_0223c5e8[],data_ov004_0223c5dc[],data_ov004_0223c5c8[],data_ov004_0223c5b0[],data_ov004_0223c60c[],data_ov004_0223c600[],data_ov004_0223c66c[],data_ov004_0223c654[],data_ov004_0223c648[],data_ov004_0223c618[];extern const u16 data_ov004_02218bc4[];extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain,g3DSpriteEngineSub;
typedef struct Config149 {u16 values[6];} Config149;
void Reset3DSpriteBankState();void *CreateUnitSprite(void *);void *GetLocalizedFileName(void *);
static inline u8 Visible149(void *p){return M2C_FIELD(M2C_FIELD(p,void **,100),u8 *,18)!=0;}

extern s32 gSaveSlotSummary;extern u32 gMapProgressRecords[];
void LoadUnitGraphics(void);void *MemAlloc(s32);s32 MapData_GetCategory(s32);u32 MapData_GetGridPosition(s32);s32 MapData_GetDisplayNumber(s32);s32 GetMapFollowupMapId(s32,s32);
static inline void *Entry149(void *base,s32 i){if(i<0)return 0;if(i>=64)return 0;return (u8 *)base+i*32;}
static inline void *Cell149(void *base,s32 x,s32 y){if(x<0)return 0;if(y<0)return 0;if(x>=8)return 0;if(y>=8)return 0;return Entry149(base,x+y*8);}
static inline u8 Flag149(void *p,u32 bit){return (M2C_FIELD(p,u8 *,4)&bit)?1:0;}
static inline void *Find149(void *base,s32 id){s32 i;void *p;for(i=0;i<64;i++){p=(u8 *)base+i*32;if(M2C_FIELD(p,u8 *,7)==id)return p;}return 0;}
static inline void *Selected149(void *base){s32 i;u8 *cursor=base;void *p;for(i=0;i<64;i++,cursor+=32){if(i<0)p=0;else if(i>=64)p=0;else p=cursor;if(Flag149(p,2))return p;}return 0;}


/* Prepare the 3D engine for the map view: reset the geometry engine, clear the
 * 3D display control's error bits and enable it, then load the default
 * light/material registers. */
void InitMapView3DRendering(void) {
    M2C_UNK G3X_Reset();
    G3X_Reset();
    REG_DISP3DCNT = (REG_DISP3DCNT & ~DISP3DCNT_ERROR_MASK) | 8;
    M2C_FIELD((void *)0x040004C8, s32 *, 0) = 0x1FF00000;
    M2C_FIELD((void *)0x040004C8, s32 *, 4) = 0x7FFF;
    M2C_FIELD((void *)0x040004C8, s32 *, -8) = 0x7FFFFFFF;
    M2C_FIELD((void *)0x040004C8, s32 *, -4) = 0x7FFF7FFF;
    M2C_FIELD((void *)0x040004C8, s32 *, 0xB8) = 0xBFFF0000;
}

/* Frame-callback task (priority 10): ask the 3D engine to swap its front and
 * back buffers. */
void Ov004_Swap3DBuffers(void) {
    REG_GX_SWAP_BUFFERS = 1;
}

#pragma opt_strength_reduction off
void func_ov004_02214918(void *arg0);
#pragma opt_strength_reduction reset
/* Tear down a map view: reset the 3D sprite engine state, run the map's teardown
 * steps, unregister the two 3D display callbacks, remember the view's zoom in the
 * saved map-view state and free its work buffer. */
void MapView_Destroy(void *view);

