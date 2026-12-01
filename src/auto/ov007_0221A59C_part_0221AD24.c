/* Split from ov007_0221A59C.c; original range 0x0221AD24–0x0221B030. */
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

void func_ov007_0221a59c(void);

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

s32 Map_IsTerrainKindPlaceable(s32 x,s32 y,s32 kind) {
 s32 Map_IsWastelandTile(s32,s32);
 s32 Map_IsBridgeableTile(s32,s32);
 extern u8 data_ov007_0221f544[],data_ov007_0221f52c[],data_ov007_0221f514[];
 s32 i;
 u8 count,diagonal,mask;
 struct TileNeighbors_0221 all;
 struct TileCardinalNeighbors_0221 cardinal, corners;
 u8 *p;
 i=0;count=0;diagonal=0;mask=0;
 switch(kind) {
 case 13:case 14:
 if(Map_IsWastelandTile(x,y))return 1;
 return (u8)(Map_IsBridgeableTile(x,y)!=0);
 case 10:case 12:
 all=*(const struct TileNeighbors_0221 *)data_ov007_0221f544;
 p=(u8 *)&all;
 for(i=0;i<8;i++,p+=6)
 if(!Map_IsWastelandTile(x+*(s16 *)p,y+*(s16 *)(p+2)))return 0;
 break;
 case 9:
 cardinal=*(const struct TileCardinalNeighbors_0221 *)data_ov007_0221f52c;
 p=(u8 *)&cardinal;
 for(i=0;i<4;i++,p+=6) {
 if(!Map_IsWastelandTile(x+*(s16 *)p,y+*(s16 *)(p+2))) {mask|=1<<i;count++;}
 }
 if(count==0)return 0;
 if(count==4)return 0;
 if(mask==9)return 0;
 if(mask==6)return 0;
 if(count==3)return 1;
 corners=*(const struct TileCardinalNeighbors_0221 *)data_ov007_0221f514;
 p=(u8 *)&corners;
 for(i=0;i<4;i++,p+=6)
 if(!Map_IsWastelandTile(x+*(s16 *)p,y+*(s16 *)(p+2)))diagonal|=1<<i;
 if(mask&1) {
 if(!(mask&2) && (diagonal&4))return 0;
 if(!(mask&4) && (diagonal&8))return 0;
 }
 if(mask&8) {
 if(!(mask&2) && (diagonal&1))return 0;
 if(!(mask&4) && (diagonal&2))return 0;
 }
 if(mask&2) {
 if(!(mask&1) && (diagonal&2))return 0;
 if(!(mask&8) && (diagonal&8))return 0;
 }
 if(mask&4) {
 if(!(mask&1) && (diagonal&1))return 0;
 if(!(mask&8) && (diagonal&4))return 0;
 }
 break;
 }
 return 1;
}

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

