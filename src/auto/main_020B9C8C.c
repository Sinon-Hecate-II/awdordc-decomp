/* 24 functions from 0x020B9C8C to 0x020BAC24 (main), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov000_ai.h"
static inline s32 DistanceBAAE0(s32 x,s32 y,s32 xx,s32 yy) { s32 d=0; if(x-xx>0)d+=x-xx;else d+=xx-x; if(y-yy>0)d+=y-yy;else d+=yy-y; return d; }
typedef struct { u8 pad0[0x508]; u8 cells[0x3250]; u16 rows[0x40]; u8 pad37d8[0x196c]; u16 width,height; u8 pad5148[0x85c]; u8 units[256][14]; } MapBAAE0;

/* Load the unit-production menu over the current battle map: run the map/screen
 * setup, reset the sprite bank's split corners, pull the menu's graphics
 * (menu_seisan) from its archive into the sprite engine's texture, tile-buffer
 * and palette areas, lay out the unit list and refresh the screen object. */
void LoadProductionMenuScreen(u8 *screen) {
 void ResetTextTiles(s32); void LoadScenePanelGraphicsOnBothEngines(void); void LoadUiGraphics(void);
 void RefreshMapView(void); void SetFileDirectory(void *);
 M2C_UNK GetLocalizedFileName(void *); void OpenNarcArchive(void);
 void LoadNarcFileDecompressed(M2C_UNK,M2C_UNK); void LoadNarcFileToSpriteBuffer(M2C_UNK,s32,s32); void CloseNarcArchive(void);
 void OffsetTileIndices(M2C_UNK,s32,s32); void CreateProductionMenuSprites(void); void DrawProductionMenuColumns(void);
 void PlaySoundEffect(s32); void DrawProductionUnitPreview(u8); void CreateMenuUnitSprite(void *);
 extern void **gCurrentMap; extern void *gCur3DSpriteEngine;
 extern M2C_UNK sProductionMenuDir; extern M2C_UNK sProductionMenuNarcName;
 extern M2C_UNK sProductionMenuCgName; extern M2C_UNK sProductionMenuScName; extern M2C_UNK sProductionMenuClName;
 extern u8 gProductionMenuState[];
 void (*mapCallback)(void);
 ResetTextTiles(0);
 LoadScenePanelGraphicsOnBothEngines();
 LoadUiGraphics();
 mapCallback=M2C_FIELD(M2C_FIELD(gCurrentMap,void **,4),void (**)(void),0x54);
 if(mapCallback)mapCallback();
 RefreshMapView();
 M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x3a)=0;
 M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x42)=0;
 M2C_FIELD(screen,u16 *,0x34)=0;
 M2C_FIELD(screen,u16 *,0x36)=0;
 SetFileDirectory(&sProductionMenuDir);
 GetLocalizedFileName(&sProductionMenuNarcName);
 OpenNarcArchive();
 LoadNarcFileDecompressed(GetLocalizedFileName(&sProductionMenuCgName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x14)+0x2480);
 LoadNarcFileDecompressed(GetLocalizedFileName(&sProductionMenuScName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28));
 LoadNarcFileToSpriteBuffer(GetLocalizedFileName(&sProductionMenuClName),0xc0,0x20);
 CloseNarcArchive();
 OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28),0x100,0x6124);
 M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
 CreateProductionMenuSprites(); DrawProductionMenuColumns();
 PlaySoundEffect(0x10017);
 DrawProductionUnitPreview(gProductionMenuState[8]);
 CreateMenuUnitSprite(screen);
}

/* Intentionally empty stub between the production menu screen's load and unload handlers; nothing in this build calls it. */
void ProductionMenuNoOp(void) {

}

/* Teardown handler of the production menu screen: clear the menu's sprite
 * layers, let the map view resume through its restore callback, then retire the
 * menu's remaining sprites. */
void UnloadProductionMenuScreen(void) {
 void ClearTerrainLayerTiles(void); void Clear3DSpriteLayer(s32); void MapView_NoOp(void); void CloseAllActiveSpriteSlots(void);
 extern void **gCurrentMap;
 extern void *gCur3DSpriteEngine;
 void (*restoreMapView)(void);
 ClearTerrainLayerTiles();
 Clear3DSpriteLayer(2);
 M2C_FIELD(gCur3DSpriteEngine,u8 *,DS3D_ENGINE_DIRTY)|=DS3D_DIRTY_LAYER2;
 restoreMapView=M2C_FIELD(M2C_FIELD(gCurrentMap,void **,4),void (**)(void),4);
 if(restoreMapView) restoreMapView();
 MapView_NoOp(); CloseAllActiveSpriteSlots();
}

/* Report whether `player` may build a unit of `kind`: the map must not have
 * disabled the kind (MAPCONFIG_UNBUILDABLE_KINDS), and in team mode the kind
 * must also be one the current story map allows. */
s32 CanBuildUnitKind(s32 player, s32 kind) {
 s32 CanBuildUnitKindIgnoringMap(s32,s32); s32 CanBuildUnitKindOnMap(s32,s32);
 extern M2C_UNK gMapConfig;
 if(M2C_FIELD(&gMapConfig,u32 *,MAPCONFIG_UNBUILDABLE_KINDS)&(1<<(u8)kind)) return 0;
 switch((u8)((u32)(M2C_FIELD(&gMapConfig,u16 *,MAPCONFIG_FLAGS)<<29)>>29)) {
 case MAPCONFIG_MODE_TEAM: return CanBuildUnitKindOnMap(player,kind);
 case 1: default: return CanBuildUnitKindIgnoringMap(player,kind);
 }
}

/* Report whether unit kind `kind` may be built at all, apart from the current
 * map's own restrictions: the kind must not be marked unbuildable (-1) in
 * gUnitKindBuildable, must have a build cost, and kind 17 is never buildable. */
s32 CanBuildUnitKindIgnoringMap(s32 player,s32 kind) {
 s32 GetUnitKindBuildCost(s32);
 extern M2C_UNK gUnitKindBuildable;
 if(M2C_FIELD(&gUnitKindBuildable,s8 *,kind)==-1) return 0;
 if(GetUnitKindBuildCost(kind)==0) return 0;
 switch(kind) { case 17: return 0; default: return 1; }
}

/* Report whether facility type `facility` is available on the current map in
 * mode 0: reject it if the per-facility table (gUnitKindBuildable) marks it
 * invalid (-1) or its attribute word (gUnitKindBuildCosts[type*0x70]) is zero;
 * otherwise each facility type is blocked on the special maps whose id lies in
 * [0xa1, limit] (larger limits cover more facilities). */
s32 CanBuildUnitKindOnMap(s32 unit, s32 facility) {
    s32 GetUnitKindBuildCost(s32);
    s32 Ov004_IsEventFlag1Set(void);
    extern M2C_UNK gUnitKindBuildable;
    extern void **gCurrentMap;
    u16 mapId;
    (void)unit;
    if (M2C_FIELD(&gUnitKindBuildable, s8 *, facility) == -1) return 0;
    if (GetUnitKindBuildCost(facility) == 0) return 0;
    switch (facility) {
    case 17:
        return 0;
    default:
        switch (facility) {
        case 8:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xaa) return 0;
            break;
        case 9:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xae) return 0;
            break;
        case 26:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xa5) return 0;
            if (mapId == 0xa5 && Ov004_IsEventFlag1Set() == 0) return 0;
            break;
        case 6: case 11: case 12:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xa6) return 0;
            break;
        case 18: case 19:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xa7) return 0;
            break;
        case 13: case 14: case 15: case 16:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xa8) return 0;
            break;
        case 24: case 25:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xaa) return 0;
            break;
        case 20: case 22: case 23:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xab) return 0;
            break;
        case 21:
            mapId = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
            if (mapId >= 0xa1 && mapId <= 0xac) return 0;
            break;
        }
        return 1;
    }
}

#pragma opt_common_subs off
/* Report whether a unit of kind `kind` may enter tile (x, y): the tile must be
 * on the map and hold no unit (the one a fogged viewer can see, or the real one
 * when useVisibleUnits is 0), and the kind's movement-cost row must allow the
 * tile's terrain. */
s32 CanUnitKindEnterTile(s32 x,s32 y,s32 kind,s32 useVisibleUnits) {
extern void **gCurrentMap;
extern u8 gMovementTypeTable[];
extern M2C_UNK gMovementCostTable;
u8 *p; s32 cell;
if(x<0 || y<0)goto fail;
p=*gCurrentMap;
if(x>=M2C_FIELD(p,u16 *,MAP_WIDTH)||y>=M2C_FIELD(p,u16 *,MAP_HEIGHT))goto fail;
goto valid;
fail:return 0;
valid:
if(useVisibleUnits){
cell=x+M2C_FIELD(p+y*2,u16 *,MAP_ROW_OFFSETS);
if(M2C_FIELD(p+cell,u8 *,MAP_CELL_VISIBLE_UNIT))return 0;
}else{
cell=x+M2C_FIELD(p+y*2,u16 *,MAP_ROW_OFFSETS);
if(M2C_FIELD(p+cell,u8 *,MAP_CELL_UNIT_ID))return 0;
}
if(M2C_FIELD((s8 *)M2C_FIELD(&gMovementCostTable,void **,0x64)+gMovementTypeTable[kind*UNIT_KIND_STATS_SIZE]*32,s8 *,M2C_FIELD(p+cell,u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK)<0)return 0;
return 1;
}

/* Neighbour-tile mask for the unit in record `unitId` at (x, y): set each of the
 * four directions' bit when the cell is free for the unit's kind and the player
 * is not already holding that direction. */
s32 GetUnitMoveDirections(s32 x, s32 y, s32 unitId) {
    extern void **gCurrentMap;
    s32 GetHeldMapDirections(void);
    s32 off;
    u8 *base;
    s8 mask = 0;
    if (!unitId) return mask;
    base = (u8 *)*gCurrentMap + MAP_UNIT_RECORDS;
    off = unitId * MAP_UNIT_STRIDE;
    if (!(GetHeldMapDirections() & MAP_DIR_LEFT) && CanUnitKindEnterTile(x - 1, y, (u32)(base[off] << 26) >> 26, 1) == 1) mask |= MAP_DIR_LEFT;
    if (!(GetHeldMapDirections() & MAP_DIR_RIGHT) && CanUnitKindEnterTile(x + 1, y, (u32)(base[off] << 26) >> 26, 1) == 1) mask |= MAP_DIR_RIGHT;
    if (!(GetHeldMapDirections() & MAP_DIR_UP) && CanUnitKindEnterTile(x, y - 1, (u32)(base[off] << 26) >> 26, 1) == 1) mask |= MAP_DIR_UP;
    if (!(GetHeldMapDirections() & MAP_DIR_DOWN) && CanUnitKindEnterTile(x, y + 1, (u32)(base[off] << 26) >> 26, 1) == 1) mask |= MAP_DIR_DOWN;
    return mask;
}

#pragma opt_common_subs reset
/* Direction mask (MAP_DIR_*) of the neighbours of (x, y) that hold a unit on the
 * same team as `unit`: a friendly unit sets its side's bit, anything else leaves
 * it clear. */
s8 GetAdjacentAllyDirections(s32 unit, s32 x, s32 y) {
    s32 IsFriendlyUnitAt(s32, s32, s32);
    s8 mask = 0;

    if (IsFriendlyUnitAt(unit, x - 1, y) == 1) mask |= MAP_DIR_LEFT;
    if (IsFriendlyUnitAt(unit, x + 1, y) == 1) mask |= MAP_DIR_RIGHT;
    if (IsFriendlyUnitAt(unit, x, y - 1) == 1) mask |= MAP_DIR_UP;
    if (IsFriendlyUnitAt(unit, x, y + 1) == 1) mask |= MAP_DIR_DOWN;
    return mask;
}

/* Whether `unit` can attack a direct (range 1) target right now: its kind has a
 * weapon that needs no ammo, or it still has ammo and its maximum range is 1. */
u8 CanUnitAttackDirectly(void *unit) {
 extern u8 gUnitKindInfiniteAmmo[];
 s32 GetUnitAttackRangeMax();
 u8 var_r0;
 if (gUnitKindInfiniteAmmo[((u32)(M2C_FIELD(unit,u8 *,MAP_UNIT_KIND)<<26)>>26)*UNIT_KIND_STATS_SIZE] == 1) return 1;
 if(GetUnitAttackRangeMax(unit)!=1)return 0;
 if(((u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_AMMO)<<21)>>28)!=0)var_r0=1;else var_r0=0;
 return var_r0;
}

/* Whether `unit` can attack a target at range: its maximum attack range is 2 or
 * more and it still has ammo. */
u8 CanUnitAttackIndirectly(void *unit) {
    s32 GetUnitAttackRangeMax(void *);
    u8 canAttack;

    if (GetUnitAttackRangeMax(unit) < 2) {
        return 0U;
    }
    if (((u32) (M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) << 0x15) >> 0x1C) != 0) {
        canAttack = 1;
    } else {
        canAttack = 0;
    }
    return canAttack;
}

/* Report whether the tile (x, y) holds a unit the viewing side can see that is
 * on the same team as `unit`: the tile must be on the map and occupied, and its
 * unit record must belong to the same owner. */
s32 IsFriendlyUnitAt(s32 unit, s32 x, s32 y) {
    extern void **gCurrentMap;
    s32 IsCellUnitEmpty(s32, s32);
    s32 IsUnitPresent(void *);
    s32 AreUnitsOnSameTeam(s32, void *);
    u8 *map, *base;
    s32 offset;
    u8 result;
    if (x < 0 || y < 0) goto fail;
    map = *gCurrentMap;
    if (x >= M2C_FIELD(map, u16 *, MAP_WIDTH) || y >= M2C_FIELD(map, u16 *, MAP_HEIGHT)) goto fail;
    goto valid;
fail:
    return 0;
valid:
    if (IsCellUnitEmpty(x, y)) return 0;
    map = *gCurrentMap;
    base = map + MAP_UNIT_RECORDS;
    offset = (s16)map[x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)] * (s16)MAP_UNIT_STRIDE;
    if (!IsUnitPresent(base + offset)) return 0;
    if (AreUnitsOnSameTeam(unit, base + offset)) result = 1; else result = 0;
    return result;
}

/* True when the cell (x, y) holds a unit of the cursor's owner, other than the
 * selected unit, that still needs resupply: its kind may be resupplied and it is
 * low on ammo (transports only count fuel) or on fuel. */
s32 IsSupplyTargetAt(s32 x, s32 y) {
    extern void **gCurrentMap;
    extern u8 gUnitKindSupplyFlag[], gUnitKindMaxAmmo[], gUnitKindMaxFuel[];
    s32 UnitKindCanSupply(s32);
    u8 *map, *unit;
    s32 unitId;

    if (x < 0 || y < 0) goto fail;
    map = *gCurrentMap;
    if (x >= M2C_FIELD(map, u16 *, MAP_WIDTH) || y >= M2C_FIELD(map, u16 *, MAP_HEIGHT)) goto fail;
    goto valid;
fail:
    return 0;
valid:
    unitId = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_UNIT_ID);
    if (!unitId) return 0;
    if ((unitId & 0xC0) != M2C_FIELD(map, u16 *, MAP_CURSOR_OWNER)) return 0;
    unit = map + MAP_UNIT_RECORDS + unitId * MAP_UNIT_STRIDE;
    if (unit == M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT)) return 0;
    if (!gUnitKindSupplyFlag[((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) * UNIT_KIND_STATS_SIZE]) return 0;
    if (UnitKindCanSupply((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) || gUnitKindMaxAmmo[((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) * UNIT_KIND_STATS_SIZE] == ((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) << 21) >> 28)) {
        if (gUnitKindMaxFuel[((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) * UNIT_KIND_STATS_SIZE] == ((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_FUEL) << 25) >> 25)) return 0;
    }
    return 1;
}

/* Check whether the unit carried in slot `slot` may be dropped at tile (x, y): the
 * carried kind must have a legal direction there, and the tile must be allowed for a
 * carrier of movement type 7 and enterable by the carried unit's own movement type. */
s32 CanDropCarriedUnit(s32 arg0,s32 x,s32 y,s32 slot){
extern void **gCurrentMap;extern u8 gMovementTypeTable[];extern s8 gUnitProductionTerrain[];extern M2C_UNK gMovementCostTable;
s32 GetUnitMoveDirections(s32,s32,s32);
u8 *carrier=(u8 *)arg0,*map,*cargoUnit,*cargoIds=carrier+12;s32 kind,tile;s16 n;
if(!GetUnitMoveDirections(x,y,cargoIds[slot]))return 0;
map=*gCurrentMap;
cargoUnit=map+MAP_UNIT_RECORDS+(s16)cargoIds[slot]*(s16)MAP_UNIT_STRIDE;
if(gMovementTypeTable[((u32)(carrier[0]<<26)>>26)*UNIT_KIND_STATS_SIZE]==7){
if(!gUnitProductionTerrain[M2C_FIELD(map+(x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK])return 0;
}
if(M2C_FIELD((s8 *)M2C_FIELD(&gMovementCostTable,void **,0x64)+gMovementTypeTable[((u32)(cargoUnit[0]<<26)>>26)*UNIT_KIND_STATS_SIZE]*32,s8 *,M2C_FIELD(map+(x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK)==-1)return 0;
return 1;
}

/* Whether the unit carried in a transport's first slot may be dropped at tile
 * (x, y). */
s32 CanDropFirstCarriedUnit(s32 carrier, s32 x, s32 y) {
    s32 CanDropCarriedUnit(s32, s32, s32, s32);
    return CanDropCarriedUnit(carrier, x, y, 0);
}

/* Whether the unit carried in a transport's second slot may be dropped at tile
 * (x, y): CanDropCarriedUnit's check with carried-slot index 1. */
s32 CanDropSecondCarriedUnit(s32 carrier, s32 x, s32 y) {
    return CanDropCarriedUnit(carrier, x, y, 1);
}

u8 CanLoadUnitAt(s32 x,s32 y){
extern void **gCurrentMap;extern u8 gMovementTypeTable[];extern s8 gUnitProductionTerrain[];extern M2C_UNK gMovementCostTable;
s32 CanUnitLoadKind(void *,s32);
u8 *base=*gCurrentMap,*units=base+0x59a4;s32 offset,kind,tile;u8 *selected;u8 id;
id=base[x+M2C_FIELD(base+y*2,u16 *,0x3758)];offset=(s16)id*(s16)14;
if(!id)return 0;
if((id&0xc0)!=(M2C_FIELD(base,u8 *,0x52d4)&0xc0))return 0;
if(!CanUnitLoadKind(units+offset,(u32)(M2C_FIELD(M2C_FIELD(base,u8 **,0x52d0),u8 *,0)<<26)>>26))return 0;
base=*gCurrentMap;selected=M2C_FIELD(base,u8 **,0x52d0);
if(selected[1]==x&&selected[2]==y)return 0;
kind=gMovementTypeTable[((u32)(units[offset]<<26)>>26)*112];
if(kind==7){if(!gUnitProductionTerrain[M2C_FIELD(base+(x+M2C_FIELD(base+y*2,u16 *,0x3758)),u8 *,0x1420)&31])return 0;}
tile=M2C_FIELD(base+(x+M2C_FIELD(base+y*2,u16 *,0x3758)),u8 *,0x1420)&31;
if(M2C_FIELD((s8 *)M2C_FIELD(&gMovementCostTable,void **,0x64)+kind*32,s8 *,tile)==-1)return 0;
return M2C_FIELD((s8 *)M2C_FIELD(&gMovementCostTable,void **,0x64)+gMovementTypeTable[((u32)(selected[0]<<26)>>26)*112]*32,s8 *,tile)!=-1;
}

/* Property flags of the terrain kind at cell (x, y): 0 when the cell's owner
 * bits put it on the cursor unit's team (an own property is not a capture
 * target), otherwise its entry in gTerrainPropertyFlags (1 for the capturable
 * property kinds). */
s32 GetTerrainPropertyFlagsAt(s32 x, s32 y) {
    extern void **gCurrentMap;
    extern u8 gTerrainPropertyFlags[];
    s32 IsTerrainOnUnitTeam(s32, s32);
    s32 map = (s32)*gCurrentMap;
    u8 terrain = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN);
    if (IsTerrainOnUnitTeam(M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID), terrain)) return 0;
    return gTerrainPropertyFlags[terrain & MAP_TERRAIN_KIND_MASK];
}

/* Report whether the unit standing at (x, y) can be selected: the cell must be
 * on the map, hold a unit, and that unit must belong to the player the view
 * belongs to (MAP_CURRENT_PLAYER) and not have acted yet (UNIT_FLAG_ACTED clear). */
u8 IsSelectableUnitAt(s32 x,s32 y) {
 extern void **gCurrentMap;
 u8 *map; s32 unitId; u8 result;
 if(x<0||y<0)goto fail;
 map=*gCurrentMap;
 if(x>=M2C_FIELD(map,u16 *,MAP_WIDTH)||y>=M2C_FIELD(map,u16 *,MAP_HEIGHT))goto fail;
 goto valid;
 fail:return 0;
 valid:unitId=map[x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)];
 if(!unitId)return 0;
 if((unitId>>MAP_UNIT_OWNER_SHIFT)+1!=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER))return 0;
 if(M2C_FIELD(map+unitId*MAP_UNIT_STRIDE,u16 *,MAP_UNIT_RECORDS+MAP_UNIT_FLAGS)&UNIT_FLAG_ACTED)result=0;else result=1;
 return result;
}

#pragma opt_if-conversion off
/* Whether map cell (x, y) holds a missile silo (terrain kind MAP_TERRAIN_SILO). */
s32 IsMissileSiloCell(s32 x,s32 y) {
 extern void **gCurrentMap;
 s32 map=(s32)*gCurrentMap;
 switch(M2C_FIELD(map+(x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK){case MAP_TERRAIN_SILO:return 1;default:return 0;}
}
#pragma opt_if-conversion on
/* Clear the capture points of the unit the cursor now sits on, but only when the
 * cursor has moved since its tile was last synced (MAP_CURSOR_OLD_X/Y differ from
 * the current tile); while the cursor has not moved there is nothing to reset. */
void ClearCursorUnitCapture(void) {
    extern void **gCurrentMap;
    void *map = *gCurrentMap;
    void *unit;

    if (M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_X) == M2C_FIELD(map, s16 *, MAP_CURSOR_X) &&
        M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_Y) == M2C_FIELD(map, s16 *, MAP_CURSOR_Y)) return;
    unit = M2C_FIELD(map, void **, MAP_CURSOR_UNIT);
    M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) &= ~MAP_UNIT_CAPTURE_MASK;
}

/* Record where the cursor is now as its old position, so the cursor-moved test
 * (MAP_CURSOR_OLD_X/Y against MAP_CURSOR_X/Y) comes out false. */
void SyncCursorOldPosition(void) {
    extern void **gCurrentMap;
    void *map;

    map = *gCurrentMap;
    M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_X) = M2C_FIELD(map, s16 *, MAP_CURSOR_X);
    map = *gCurrentMap;
    M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_Y) = M2C_FIELD(map, s16 *, MAP_CURSOR_Y);
}

void RevealUnitsNextToTile(s16 x,s16 y) {
extern void **gCurrentMap;
MapBAAE0 *p; s32 d; s32 xx; s32 right; s32 yy; s32 bottom; s32 left=x-1; s32 top; u8 *unit;
if(left<0)left=0;
top=y-1;p=*gCurrentMap;if(top<0)top=0;
right=p->width-1 < x+1 ? p->width-1 : x+1;
bottom=p->height-1 < y+1 ? p->height-1 : y+1;
for(yy=top;yy<=bottom;yy++)for(xx=left;xx<=right;xx++){
d=DistanceBAAE0(x,y,xx,yy);
if(d<1 || d>1)continue;
p=*gCurrentMap;
unit=p->units[p->cells[xx+p->rows[yy]]];
if(((u32)(unit[0]<<26)>>26) && (M2C_FIELD(unit,u16 *,4)&32))M2C_FIELD(unit,u16 *,4)|=64;
}
}

/* Reveal the units on the four tiles next to the map cursor, so a unit the
 * cursor reaches becomes known. */
void RevealUnitsAroundCursor(void) {
    void RevealUnitsNextToTile(s16, s16);
    extern void **gCurrentMap;
    void *map;

    map = *gCurrentMap;
    RevealUnitsNextToTile(M2C_FIELD(map, s16 *, MAP_CURSOR_X), M2C_FIELD(map, s16 *, MAP_CURSOR_Y));
}

