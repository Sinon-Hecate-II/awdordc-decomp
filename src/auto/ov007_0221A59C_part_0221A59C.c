/* Split from ov007_0221A59C.c; original range 0x0221A59C–0x0221AB20. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"
extern u8 gHeapObjectVTable[];
static inline void InitTextDescriptor(u8 *sp) {
sp[32]=(u8)((u8)(sp[32]&~1)&~30);sp[32]=(sp[32]&~224)|64;
sp[40]&=~224;
M2C_FIELD(sp,void **,0)=gHeapObjectVTable;sp[4]=0;
M2C_FIELD(sp,u16 *,18)=0x140;sp[20]=8;sp[21]=8;sp[22]=1;sp[23]=8;sp[24]=8;
sp[33]=0;M2C_FIELD(sp,s32 *,36)=0;sp[41]=0;

}
struct TileNeighbors_0221 { s16 values[24]; };
struct TileCardinalNeighbors_0221 { s16 values[12]; };

void func_ov007_0221a59c(void) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub;extern void **gCurrentMap;
extern u8 gHeapObjectVTable[],gSpriteDesc16x16[],gSpriteDesc16x32[],gSpriteDesc32x16[],gSpriteDesc64x32[];
extern s32 gMapEditorMapNameTileWidth;extern u32 gFrameCounter;
void AddSprite(u16,u8,u16,void*,s32);void DrawNumberSprite(void*,s32,s32,s32,s32);
s32 GetCachedPlayerUnitCount(s32);s32 GetMapEditorMode(void);s32 GetMapEditorUnitOwner(void);s32 MapEditor_GetPropertyCount(void);
void DrawFrameRectBorder(s32,s32,s32,s32);void SetTextSpriteValue(void*,s32);void DrawTextSprite(void*);
void DrawTileRow(u16,u8,u16,u16,s32);s32 MapEditor_PlayerHasTeam(s32);
u8 sp[44];void *saved;s32 i,x,tile,mode,width,height;
saved=gCur3DSpriteEngine;
M2C_FIELD(sp,void **,0)=gHeapObjectVTable;sp[4]=0;
M2C_FIELD(sp,u16 *,18)=0x140;sp[20]=8;sp[21]=8;sp[22]=1;sp[23]=8;sp[24]=8;
sp[33]=0;M2C_FIELD(sp,s32 *,36)=0;sp[41]=0;
sp[32]=(u8)((u8)(sp[32]&~1)&~30);sp[32]=(sp[32]&~224)|64;

sp[40]&=~224;
gCur3DSpriteEngine=g3DSpriteEngineSub;
for(i=0,x=0x85,tile=0x158;i<4;x+=0x1d,tile+=4,i++){
AddSprite((u16)(x&0x1ff),0x9e,(u16)(((u16)((i+5)<<12)|0x400)|(tile&0x3ff)),gSpriteDesc16x16,0);
DrawNumberSprite(sp,x+0x18,0xa6,3,GetCachedPlayerUnitCount(i+1));
}
width=M2C_FIELD(*gCurrentMap,u16 *,0x5144);height=M2C_FIELD(*gCurrentMap,u16 *,0x5146);
DrawFrameRectBorder(64-((width*4)>>1),80-((height*4)>>1),0x80,1);
AddSprite(8,157,(u16)((0x3ff&(360>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(9<<12)),gSpriteDesc16x16,15);
AddSprite(72,141,(u16)((0x3ff&(364>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(10<<12)),gSpriteDesc16x32,15);
mode=GetMapEditorMode();
switch(mode){
case 0:
AddSprite(24,160,(u16)((0x3ff&(372>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(12<<12)),gSpriteDesc32x16,15);
AddSprite(88,160,(u16)((0x3ff&(380>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(11<<12)),gSpriteDesc32x16,15);
DrawNumberSprite(sp,0x38,0x92,4,50-GetCachedPlayerUnitCount(GetMapEditorUnitOwner()));
DrawNumberSprite(sp,0x78,0x92,3,99-MapEditor_GetPropertyCount());
break;
case 1:
AddSprite(24,160,(u16)((0x3ff&(372>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(11<<12)),gSpriteDesc32x16,15);
AddSprite(88,160,(u16)((0x3ff&(380>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(12<<12)),gSpriteDesc32x16,15);
DrawNumberSprite(sp,0x38,0x92,3,50-GetCachedPlayerUnitCount(GetMapEditorUnitOwner()));
DrawNumberSprite(sp,0x78,0x92,4,99-MapEditor_GetPropertyCount());
break;
}
M2C_FIELD(sp,u16 *,18)=0x14c;sp[33]=3;
SetTextSpriteValue(sp,M2C_FIELD(*gCurrentMap,s16 *,0x52c2));
M2C_FIELD(sp,s16 *,6)=0x1e;M2C_FIELD(sp,s16 *,8)=0xb5;DrawTextSprite(sp);
SetTextSpriteValue(sp,M2C_FIELD(*gCurrentMap,s16 *,0x52c4));
M2C_FIELD(sp,s16 *,6)=0x47;M2C_FIELD(sp,s16 *,8)=0xb5;DrawTextSprite(sp);
DrawTileRow((u16)((((0x70-gMapEditorMapNameTileWidth)>>1)+6)&0x1ff),0xff,(u16)gMapEditorMapNameTileWidth,(u16)((0x3ff&(0x1cc>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|0xe000),15);
if(MapEditor_PlayerHasTeam(-1)!=0){
if((gFrameCounter&63)<48){AddSprite(192,180,(u16)((0x3ff&(396>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(13<<12)),gSpriteDesc64x32,15);}
}else{AddSprite(192,180,(u16)((0x3ff&(428>>((u32)(**(u16**)gCur3DSpriteEngine<<17)>>30)))|(13<<12)),gSpriteDesc64x32,15);}
gCur3DSpriteEngine=saved;
}

/* Spawn the map editor scene object: its class builds the editor's graphics and
 * status panel, and clears the scene sprites when the editor closes. */
void MapEditor_SpawnScene(void);

/* Remove the map editor scene's sprite objects, the counterpart of
 * MapEditor_SpawnScene; called when the map editor closes. */
void MapEditor_DespawnScene(void);

/* Rebuild the map editor's graphics after the map or the editor selection
 * changed: reload the terrain and unit brush graphics and the player palettes,
 * redraw the catalogue grid, then the map name. */
void MapEditor_RefreshGraphics(void);

/* Size the map editor's preview to the map: clear the top screen's third 3D
 * sprite layer and reload its texture, centre the layer's quad over the map's
 * cells (four pixels each), mark the layer changed and rebuild the editor
 * graphics. */
void MapEditor_FitPreviewToMap(void);

/* Set one edited map cell: write its tile id and terrain byte (indexed through
 * the row offsets), then remove the unit standing there if it cannot stand on
 * the new terrain. */
void Map_SetTileAndRefresh(s32 x,s32 y,u16 terrain,u16 tileId);

/* Map editor: returns 2 when the cell already holds this terrain kind and
 * direction, 1 when the tile may be painted there, 0 when it may not. */
s32 Map_CanPlaceTile(s32 x, s32 y, s32 kind, s32 dir);

s32 Map_IsTerrainKindPlaceable(s32 x,s32 y,s32 kind);

/* Map editor placement limits: a terrain kind that is not one of the countable
 * property kinds is always placeable; an HQ (0xF) is refused when its owner
 * already has one; and once the map holds the property maximum (99) a new
 * property may only replace an existing property tile.  Returns 0 when refused. */
s32 MapEditor_CheckPlacementLimits(s32 x, s32 y, s32 kind, s32 owner);

/* Paint tile/direction (tile, dir) at cell (x,y) unless the editor forbids it,
 * then optionally re-evaluate the eight neighbouring cells and redraw the 4x4
 * cells around the edited one. */
s32 Map_PaintTile(s32 x, s32 y, s32 tile, s32 dir, u8 refresh);

/* Whether the map cell at (x,y) is in bounds and holds the given terrain kind
 * and owner/direction, as the map editor's flood fill compares them. */
s32 Map_IsCellTileAndOwner(s32 x,s32 y,s32 kind,s32 owner);

/* Flood-fills a connected 30x30 region of tiles currently matching oldTile/oldDir,
   converting each one to newTile/newDir (and extending to its neighbours). */
s32 Map_FloodFillRegion(s32 x, s32 y, M2C_UNK newTile, M2C_UNK newDir, s32 oldTile, s32 oldDir);

