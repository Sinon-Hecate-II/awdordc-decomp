/* 22 functions from 0x02171774 to 0x02172754 (ov000), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"
static inline void InitEntry724dc(void *q) {
s32 j;void *t;
M2C_FIELD(q,s32 *,0)=0; M2C_FIELD(q,s32 *,4)=0; M2C_FIELD(q,s32 *,8)=0; M2C_FIELD(q,s32 *,12)=0;
M2C_FIELD(q,s32 *,0x28)=1; M2C_FIELD(q,s32 *,0x2c)=0;
M2C_FIELD(q,u8 *,0x30)=0; M2C_FIELD(q,u8 *,0x31)=0; M2C_FIELD(q,u8 *,0x33)=0;
j=0; M2C_FIELD(q,u8 *,0x34)=0;
inner: t=(u8*)q+(j<<2); j++; M2C_FIELD(t,s32 *,0x10)=0; if(j<6) goto inner;

}

void func_ov000_02171774(void *p) {
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma scheduling off
 extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;extern void **gCurrentMap;
 extern u8 data_ov000_021b8d60[],data_ov000_021b8d68[],data_ov000_021b8d7c[],data_ov000_021b8d8c[],data_ov000_021b8d9c[],data_ov000_021b8dac[],data_ov000_021b8db4[],data_ov000_021b8dc4[],data_ov000_021b8dd4[],data_ov000_021b8de4[];
 void *GetLocalizedFileName(void*);void *GetArmyStateTiles(s32);void *GetArmyIconPalette(s32);
 void SetFileDirectory(void*);void OpenNarcArchive(void*);void LoadNarcFileDecompressed(void*,void*);void LoadNarcFileToSpriteBuffer(void*,s32,s32);void CloseNarcArchive(void);
 s32 Get3DSpriteLayerSize(u8,s32);void OffsetTileIndices(void*,u16,s32);
 s32 IsPlayerPresent(s32);s32 IsPlayerActive(s32);void CopyTileRect(void*,s32,s32,void*);
 void MI_CpuCopy32(void*,void*,s32);void CopyToObjPaletteShadow(void*,s32,s32);void DimPalette(void*);
 void LoadSpriteResource(s32,s32,s32,void*);void LoadDecompressedFileTo(void*,void*);void LoadFileToSpriteBuffer(void*,s32,s32);void CreateMenuUnitSprite(void*);
 void *old=gCur3DSpriteEngine;
 s32 k;void *object=p;s32 i,idx,a,b,pal,t;void *dst;
 gCur3DSpriteEngine=g3DSpriteEngineMain;
 SetFileDirectory(data_ov000_021b8d60);
 OpenNarcArchive(GetLocalizedFileName(data_ov000_021b8d68));
 LoadNarcFileDecompressed(GetLocalizedFileName(data_ov000_021b8d7c),M2C_FIELD(gCur3DSpriteEngine,void**,0x14));
 LoadNarcFileDecompressed(GetLocalizedFileName(data_ov000_021b8d8c),M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x28));
 LoadNarcFileToSpriteBuffer(GetLocalizedFileName(data_ov000_021b8d9c),96,32);
 CloseNarcArchive();
 {u16 v=Get3DSpriteLayerSize((u8)((u32)(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,0)<<29)>>29),2);
 OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x28),v,0x3000);}
 i=1;k=140;do{
  if(IsPlayerPresent(i)){
   a=M2C_FIELD((u8*)*gCurrentMap+k,u8*,0x67cb);
   b=M2C_FIELD((u8*)*gCurrentMap+k,u8*,0x67c1);
   idx=i-1;t=idx<<3;
   CopyTileRect((u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x28)+(t<<1)+0x80,8,6,(u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x28)+(t<<1)+0x680);
   dst=(u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+((idx*4+0x35c)<<5);
   MI_CpuCopy32(GetArmyStateTiles(a),dst,0x80);
   pal=(idx+0x1b)<<5;
   CopyToObjPaletteShadow(GetArmyIconPalette(b),pal,32);
   if(IsPlayerActive(i))M2C_FIELD((u8*)object+i,u8*,0x34)=1;
   else{M2C_FIELD((u8*)object+i,u8*,0x34)=0;DimPalette((u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x30)+(pal&~1));}
  }
 i++;k+=140;}while(i<5);
 M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=4;
 LoadSpriteResource(1,0,3,(u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x6d80);
 LoadSpriteResource(1,2,0,(u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x30)+0x3e0);
 SetFileDirectory(data_ov000_021b8dac);
 LoadDecompressedFileTo(GetLocalizedFileName(data_ov000_021b8db4),(u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x7400);
 LoadDecompressedFileTo(GetLocalizedFileName(data_ov000_021b8dc4),(u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x7e00);
 LoadDecompressedFileTo(GetLocalizedFileName(data_ov000_021b8dd4),(u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x8600);
 LoadFileToSpriteBuffer(data_ov000_021b8de4,0x340,32);
 dst=(u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x30)+0x240;
 MI_CpuCopy32((u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x30)+0x340,dst,32);
 DimPalette((u8*)M2C_FIELD(gCur3DSpriteEngine,void* volatile *,0x30)+0x240);
 CreateMenuUnitSprite(object);gCur3DSpriteEngine=old;
}

#pragma opt_strength_reduction off
void func_ov000_02171a68(void *arg0) {
s32 IsPlayerPresent(s32); s32 IsPlayerCpu(s32); s32 GetRuleStatusIconTile(s32);
void SetTextSpriteFont(void *,u32); void SetTextSpriteValue(void *,s32); void DrawTextSprite(void *);
void AddSprite(u16,u8,u16,void *,s32);
extern void *g3DSpriteEngineMain,*gCur3DSpriteEngine; extern void **gCurrentMap;
extern u8 gHeapObjectVTable[],gSpriteDesc16x16[],gSpriteDesc64x16[],gMapConfig[];
u8 sp[44]; void *saved; s32 i,idx,unit,pal,tile,k;
M2C_FIELD(sp,u8 *,32)=(u8)((u8)(sp[32]&~1)&~30);
sp[32]=(sp[32]&~224)|64;

saved=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
M2C_FIELD(sp,void **,0)=gHeapObjectVTable;sp[4]=0;
M2C_FIELD(sp,u16 *,18)=0;sp[20]=8;sp[21]=8;sp[22]=1;sp[23]=8;sp[24]=8;
sp[33]=0;M2C_FIELD(sp,s32 *,36)=0;sp[40]&=~224;sp[41]=0;
SetTextSpriteFont(sp,3);M2C_FIELD(sp,u16 *,18)=0x36c;sp[33]=15;sp[32]=(sp[32]&~224)|32;
i=sp[22]; k=0x8c;
do { if(IsPlayerPresent(i)){
idx=i-1;unit=M2C_FIELD((u8*)*gCurrentMap+k+0x6000,u8 *,0x7ca)-1;
AddSprite((u16)(idx*64+5),23,(u16)((0x3ff&((idx*4+0x35c)>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(u16)((idx+11)<<12)),gSpriteDesc16x16,11);
pal=M2C_FIELD((u8*)arg0+i,u8 *,0x34)?10:2;
if(!IsPlayerCpu(i)) tile=idx*16+0x3a0; else tile=0x3e0;
AddSprite((u16)(idx*64+4),23,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(u16)(pal<<12)),gSpriteDesc64x16,11);
AddSprite((u16)(idx*64),40,(u16)((0x3ff&((unit*16+0x3f0)>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(u16)(pal<<12)),gSpriteDesc64x16,11);
}
k+=0x8c;
} while(++i<5);
if(M2C_FIELD(*gCurrentMap,u8 *,0x5156)){tile=GetRuleStatusIconTile(0);AddSprite(0,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);}else{tile=GetRuleStatusIconTile(1);AddSprite(0,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);}if(M2C_FIELD(*gCurrentMap,u8 *,0x5159)==1){tile=GetRuleStatusIconTile(10);AddSprite(64,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);}else switch(M2C_FIELD(*gCurrentMap,u8 *,0x515b)){case 0: tile=GetRuleStatusIconTile(6);AddSprite(64,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 1: tile=GetRuleStatusIconTile(8);AddSprite(64,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 2: tile=GetRuleStatusIconTile(7);AddSprite(64,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 3: tile=GetRuleStatusIconTile(9);AddSprite(64,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;}switch(M2C_FIELD(*gCurrentMap,u8 *,0x5157)){case 1: tile=GetRuleStatusIconTile(4);AddSprite(128,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 2: tile=GetRuleStatusIconTile(5);AddSprite(128,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 3: tile=GetRuleStatusIconTile(3);AddSprite(128,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;default:tile=GetRuleStatusIconTile(2);AddSprite(128,104,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;}SetTextSpriteValue(sp,gMapConfig[3]);M2C_FIELD(sp,s16 *,6)=224;M2C_FIELD(sp,s16 *,8)=104;
if(!gMapConfig[3]){sp[32]=((u8)((sp[32]&~1)|1)&~30)|20;DrawTextSprite(sp);sp[32]&=~1;}else DrawTextSprite(sp);
SetTextSpriteValue(sp,M2C_FIELD(gMapConfig,s32 *,8));M2C_FIELD(sp,s16 *,6)=32;M2C_FIELD(sp,s16 *,8)=144;DrawTextSprite(sp);
SetTextSpriteValue(sp,M2C_FIELD(gMapConfig,u16 *,6));M2C_FIELD(sp,s16 *,6)=96;M2C_FIELD(sp,s16 *,8)=144;DrawTextSprite(sp);
switch((u32)(M2C_FIELD(gMapConfig,u16 *,0)<<26)>>29){case 0:tile=GetRuleStatusIconTile(11);AddSprite(128,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 1:tile=GetRuleStatusIconTile(12);AddSprite(128,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 2:tile=GetRuleStatusIconTile(13);AddSprite(128,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;case 3:tile=GetRuleStatusIconTile(14);AddSprite(128,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);break;}if((u32)(M2C_FIELD(gMapConfig,u16 *,0)<<23)>>31){tile=GetRuleStatusIconTile(0);AddSprite(192,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);}else{tile=GetRuleStatusIconTile(1);AddSprite(192,144,(u16)((0x3ff&(tile>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xa000),gSpriteDesc64x16,11);}gCur3DSpriteEngine=saved;}
#pragma opt_strength_reduction reset
/* Tear down the rule_confirm window: clear its two overlay layers on the current
 * engine, mark both dirty so the engine uploads them empty, and play the close
 * sound. */
void UnloadRuleConfirmWindow(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    extern void *gCur3DSpriteEngine;
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER1);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER2);
    PlaySoundEffect(0x10018);
}

/* Update callback that lets a sprite's animation continue as soon as the player
 * presses B (the "press B to skip" handler). */
void ResumeAnimationOnB(void *sprite) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    extern KeyState *gKeyState;

    if ((gKeyState->pressed & KEY_B) == 0) return;
    Sprite_ResumeAnimation(sprite);
}

/* Open the map info screen from the map menu: start the layer-7 script that
 * holds the map view still, loads the players' army graphics, draws the map's
 * rule/income information and waits for B before releasing the map. */
void OpenMapInfoScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapInfoScreenScript;
    CreateSpriteFromClass(&gMapInfoScreenScript, 7);
}

/* Intentionally empty; nothing references it (a stray no-op placed just after
 * OpenMapInfoScreen). */
void OpenMapInfoScreenNoOp(void) {

}

/* Intentionally empty; nothing references it (a stray map-info-screen no-op just
 * after OpenMapInfoScreenNoOp). */
void OpenMapInfoScreenNoOp2(void) {

}

/* Return the terrain info context singleton passed to the terrain-definition
 * accessors (which currently ignore it). */
M2C_UNK *GetTerrainInfoContext(void) {
    extern M2C_UNK gTerrainInfoContext;
    return &gTerrainInfoContext;
}

/* Tile graphic id of terrain kind `terrainId`, the "graphic" field (+0x00) of its
 * 0x20-byte entry in the terrain-definition table. `context` (the terrain info
 * context) is not used here. */
s32 GetTerrainGraphic(void *context, s32 terrainId) {
    extern u8 gTerrainGraphicIds[];
    return M2C_FIELD(gTerrainGraphicIds, s32 *, terrainId << 5);
}

/* The icon id of terrain kind `terrainId`: the icon field of its 0x20-byte
 * terrain-definition record.  Zero when the terrain has no icon.  The context
 * argument is unused. */
s32 GetTerrainIcon(void *context, s32 terrainId) {
    extern u8 gTerrainIcons[];
    return M2C_FIELD(gTerrainIcons, s32 *, terrainId << 5);
}

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for the default map tilesets (0,5,7,8,9).
 * `context` (the terrain info context) is unused. */
s32 GetTerrainNamePalette(void *context, s32 terrainId) {
    extern u8 gTerrainNamePalettes[];
    return M2C_FIELD(gTerrainNamePalettes, s32 *, terrainId << 5);
}

/* The terrain palette used by tileset kinds 3, 4 and 6: the alternate palette
 * field of terrain kind `terrainId`'s 0x20-byte terrain-definition record.  The
 * context argument is unused. */
s32 GetTerrainPaletteAlt(void *context, s32 terrainId) {
    extern u8 gTerrainPaletteAlt[];
    return M2C_FIELD(gTerrainPaletteAlt, s32 *, terrainId << 5);
}

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for map tileset 1. `context` is unused. */
s32 GetTerrainNamePaletteTileset1(void *context, s32 terrainId) {
    extern u8 gTerrainNamePaletteTileset1[];
    return M2C_FIELD(gTerrainNamePaletteTileset1, s32 *, terrainId << 5);
}

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for map tileset 2. `context` is unused. */
s32 GetTerrainNamePaletteTileset2(void *context, s32 terrainId) {
    extern u8 gTerrainNamePaletteTileset2[];
    return M2C_FIELD(gTerrainNamePaletteTileset2, s32 *, terrainId << 5);
}

/* Index of a terrain kind's name graphic in the terrain-definition table, or -1
 * when the terrain has no name graphic. The definitions are 0x20 bytes apart, so
 * this s16 field runs through the table with a stride of 16 elements. */
s16 GetTerrainNameGraphicIndex(void *context, s32 terrainId) {
    extern s16 gTerrainNameGraphicIndices[];
    return gTerrainNameGraphicIndices[terrainId << 4];
}

/* The localized-name text id of terrain kind `terrainId`: the name id field of
 * its 0x20-byte terrain-definition record, drawn by DrawTerrainInfoBanner.  The
 * context argument is unused. */
s32 GetTerrainNameId(void *context, s32 terrainId) {
    extern u8 gTerrainNameIds[];
    return M2C_FIELD(gTerrainNameIds, s32 *, terrainId << 5);
}

#pragma opt_strength_reduction off
void *Ov000_InfoPanel_Create(void *arg0) {
void *MemAlloc(s32);
s32 i,j,k; void *p,*q,*t;
M2C_FIELD(arg0,s32 *,0)=0; M2C_FIELD(arg0,s32 *,4)=0;
M2C_FIELD(arg0,s32 *,12)=0; M2C_FIELD(arg0,s32 *,16)=0; M2C_FIELD(arg0,u8 *,20)=0;
p=MemAlloc(0x11c);
if(p){
M2C_FIELD(p,s32 *,0)=1; M2C_FIELD(p,s32 *,4)=0; M2C_FIELD(p,s32 *,8)=0; i=0;
q=(u8*)p+0x3c;
do {
InitEntry724dc(q);
q=(u8*)q+0x38;
}while((u32)q<(u32)((u8*)p+0x11c));
loop1:t=(u8*)p+(i<<2);i++;M2C_FIELD(t,s32 *,12)=9;if(i<4)goto loop1;
k=0;loop2:t=(u8*)p+(k<<2);k++;M2C_FIELD(t,s32 *,0x1c)=0;if(k<8)goto loop2;
}
M2C_FIELD(arg0,void **,0x18)=p;Ov000_InfoPanel_UpdateData(arg0);return arg0;
}
#pragma opt_strength_reduction reset

void *Ov000_InfoPanel_FreeEntries(void *arg0) {
    M2C_UNK MemFree(s32);
    MemFree(M2C_FIELD(arg0, s32 *, 0x18));
    return arg0;
}

/* Start a redraw of the info panel: clear the sub screen's three 3D sprite
   layers so the panel is rebuilt from scratch, mark layer 1 dirty and put the
   panel into its redraw state (2) with its counter cleared. */
void Ov000_InfoPanel_Refresh(void *panel) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Clear3DSpriteLayer(2);
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(0);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER1);
    M2C_FIELD(panel, s32 *, 4) = 2;
    M2C_FIELD(panel, s32 *, 8) = 0;
    gCur3DSpriteEngine = savedEngine;
}

/* Entry thunk: remove the live map-view sprites (forwards to the main module). */
void RemoveMapViewSpritesEntry(void) {
    M2C_UNK RemoveMapViewSprites();
    RemoveMapViewSprites();
}

/* Update an entry's state machine: handle pending states, refresh data, re-evaluate readiness. */
void Ov000_InfoPanel_Update(void *entry) {
    extern void *g3DSpriteEngineSub;
    switch (M2C_FIELD(entry, s32 *, 4)) {
    case 0:
        break;
    case 1:
        RemoveMapViewSprites(entry);
        ClearTileRect(M2C_FIELD(g3DSpriteEngineSub, void **, 0x24), 32, 32);
        RedrawTerrainInfoPanel(entry);
        DrawMapInfoWindow(entry);
        M2C_FIELD(entry, s32 *, 8) = 0;
        M2C_FIELD(entry, s32 *, 12) = 0;
        M2C_FIELD(entry, s32 *, 4) = 0;
        break;
    case 2:
        RedrawTerrainInfoPanel(entry);
        DrawMapInfoWindow(entry);
        M2C_FIELD(entry, s32 *, 8) = 0;
        M2C_FIELD(entry, s32 *, 12) = 0;
        M2C_FIELD(entry, s32 *, 4) = 0;
        break;
    }
    func_ov000_02173468(entry);
    if (!GetTerrainIcon(GetTerrainInfoContext(), *M2C_FIELD(entry, s32 **, 0x18))
        && !M2C_FIELD(entry, u8 *, 0x15)) {
        func_ov000_02172dc0(entry);
    }
    func_ov000_02172e90(entry);
    if (Ov000_InfoPanel_UpdateData(entry)) {
        M2C_FIELD(entry, s32 *, 4) = 1;
    }
}

/* Show `terrainId` in the info panel: store it as the terrain of the panel's
 * record block, refresh the panel's data and, when the panel is idle, queue its
 * redraw (draw mode 1). */
void Ov000_InfoPanel_SetTerrain(void *panel, s32 terrainId) {
    M2C_UNK Ov000_InfoPanel_UpdateData(void *);
    *M2C_FIELD(panel, s32 **, OV000_INFO_PANEL_RECORDS) = terrainId;
    Ov000_InfoPanel_UpdateData(panel);
    if (M2C_FIELD(panel, s32 *, OV000_INFO_PANEL_DRAW_MODE) == 0) {
        M2C_FIELD(panel, s32 *, OV000_INFO_PANEL_DRAW_MODE) = 1;
    }
}

