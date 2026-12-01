/* Split from ov007_0221A59C.c; original range 0x0221AB20–0x0221AD24. */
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
void MapEditor_SpawnScene(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapEditorSceneClass;
    CreateSpriteFromClass(&gMapEditorSceneClass, DS3D_SPRITE_DEFAULT_LAYER);
}

/* Remove the map editor scene's sprite objects, the counterpart of
 * MapEditor_SpawnScene; called when the map editor closes. */
void MapEditor_DespawnScene(void) {
    void DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gMapEditorSceneClass;
    DeleteSpriteObjectsOfClass(&gMapEditorSceneClass);
}

/* Rebuild the map editor's graphics after the map or the editor selection
 * changed: reload the terrain and unit brush graphics and the player palettes,
 * redraw the catalogue grid, then the map name. */
void MapEditor_RefreshGraphics(void) {
    M2C_UNK MapEditor_LoadPlayerPalettes();
    M2C_UNK MapEditor_DrawCatalogueGrid();
    M2C_UNK MapEditor_LoadTerrainBrushGraphics();
    M2C_UNK MapEditor_LoadUnitBrushGraphics();
    M2C_UNK MapEditor_RenderMapName();
    MapEditor_LoadTerrainBrushGraphics();
    MapEditor_LoadUnitBrushGraphics();
    MapEditor_LoadPlayerPalettes();
    MapEditor_DrawCatalogueGrid();
    MapEditor_RenderMapName();
}

/* Size the map editor's preview to the map: clear the top screen's third 3D
 * sprite layer and reload its texture, centre the layer's quad over the map's
 * cells (four pixels each), mark the layer changed and rebuild the editor
 * graphics. */
void MapEditor_FitPreviewToMap(void) {
    extern void **gCurrentMap;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *saved = gCur3DSpriteEngine;
    void *map;
    u32 width, height;

    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Clear3DSpriteLayer(2);
    DrawMapPreviewLayer(DS3D_ENGINE(gCur3DSpriteEngine)->layerVram[2], DS3D_ENGINE(gCur3DSpriteEngine)->layerTiles[2], 1, 14);
    map = *gCurrentMap;
    width = M2C_FIELD(map, u16 *, MAP_WIDTH);
    height = M2C_FIELD(map, u16 *, MAP_HEIGHT);
    DS3D_BANK(gCur3DSpriteEngine)->corner[2] = -(64 - ((s32) (width * 4) >> 1));
    DS3D_BANK(gCur3DSpriteEngine)->corner[6] = -(80 - ((s32) (height * 4) >> 1));
    DS3D_ENGINE(gCur3DSpriteEngine)->layerDirty |= 4;
    gCur3DSpriteEngine = saved;
    MapEditor_RefreshGraphics();
}

/* Set one edited map cell: write its tile id and terrain byte (indexed through
 * the row offsets), then remove the unit standing there if it cannot stand on
 * the new terrain. */
void Map_SetTileAndRefresh(s32 x,s32 y,u16 terrain,u16 tileId) {
extern void **gCurrentMap;
s32 MapEditor_GetUnitKindAt(s32,s32);
s32 Map_CanUnitKindStandOnCell(s32,s32,s32);
void *p=*gCurrentMap;
s32 t;
M2C_FIELD((u8 *)p+2*(x+M2C_FIELD((u8 *)p+2*y,u16 *,MAP_ROW_OFFSETS)),s16 *,MAP_CELL_TILE_ID)=tileId;
p=*gCurrentMap;
M2C_FIELD((u8 *)p+(x+M2C_FIELD((u8 *)p+2*y,u16 *,MAP_ROW_OFFSETS)),s8 *,MAP_CELL_TERRAIN)=terrain;
t=MapEditor_GetUnitKindAt(x,y);
if(t<0)return;
if(Map_CanUnitKindStandOnCell(x,y,t)!=0)return;
MapEditor_DestroyUnitAt(x,y);
}

/* Map editor: returns 2 when the cell already holds this terrain kind and
 * direction, 1 when the tile may be painted there, 0 when it may not. */
s32 Map_CanPlaceTile(s32 x, s32 y, s32 kind, s32 dir) {
    s32 Map_IsTerrainKindPlaceable(s32, s32, s32);
    s32 MapEditor_CheckPlacementLimits(s32, s32, s32, s32);
    s32 Map_GetCellTerrainKind();
    s32 Map_GetCellTerrainOwner(s32, s32);
    if ((kind == Map_GetCellTerrainKind()) && (dir == Map_GetCellTerrainOwner(x, y))) {
        return 2;
    }
    if (Map_IsTerrainKindPlaceable(x, y, kind) == 0) {
        return 0;
    }
    if (MapEditor_CheckPlacementLimits(x, y, kind, dir) != 0) {
        return 1;
    }
    return 0;
}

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

