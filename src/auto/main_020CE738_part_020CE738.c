/* Split from main_020CE738.c; original range 0x020CE738–0x020CED08. */
#include "common.h"
#include "battle_map.h"
extern u8 gTilesetDir[],sTilesetDoomPnl[],sTilesetCliffPnl[],sTilesetRuinPnl[],sTilesetFlowerPnl[],sTilesetUraPnl[],sTilesetOwlPnl[],sTilesetNormalPnl[];

#pragma opt_strength_reduction off
/* Rebuild the danger-zone bitmaps: mark every unit's threat range and, for
 * each owned property tile, its (team-coloured) influence range. */
void MarkThreatRanges(void) {
s32 IsMapEditorMode(void);void MarkUnitThreatRange(void *);s32 IsPlayerPresent(s32);
s32 GetTerrainThreatRadius(s32,s32);void MarkThreatBitmap(s16,s16,s16,u32,u8,u8);
extern void **gCurrentMap;extern u16 gPlayerUnitIdBase[];extern s8 gTerrainPropertyFlags[];
s32 tile;s32 owner,x,y,terrainKind; s32 unitId,player,playerUnitId,unitOffset,playerOffset;u8 *unit;void *map;s16 radius;
if(IsMapEditorMode()){
for(unitId=1,unitOffset=14;unitId<256;unitId++,unitOffset+=14){
unit=(u8 *)*gCurrentMap+0x59A4+unitOffset;
if(((u32)(unit[0]<<26)>>26)!=0)MarkUnitThreatRange(unit);
}
}else{
for(player=1,playerOffset=140;player<5;player++,playerOffset+=140){
if(IsPlayerPresent(player) && M2C_FIELD((u8 *)*gCurrentMap+playerOffset,u8 *,0x67C3)!=0){
playerUnitId=gPlayerUnitIdBase[player]+1;
if(playerUnitId<gPlayerUnitIdBase[player]+51){
unitOffset=playerUnitId*14;
do {
unit=(u8 *)*gCurrentMap+0x59A4+unitOffset;
if(((u32)(unit[0]<<26)>>26)!=0)MarkUnitThreatRange(unit);
playerUnitId++;unitOffset+=14;
}while(playerUnitId<gPlayerUnitIdBase[player]+51);
}
}
}
}
map=*gCurrentMap;
for(y=0;y<M2C_FIELD(map,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD(map,u16 *,0x5144);x++,map=*gCurrentMap){
tile=M2C_FIELD(M2C_FIELD(map+y*2,u16 *,0x3758)+(map+x),u8 *,0x1420);
terrainKind=tile&31;
if(gTerrainPropertyFlags[terrainKind] && (owner=(tile&0xE0)>>5)!=0){
radius=GetTerrainThreatRadius(tile,M2C_FIELD(map,u8 *,0x5158));
MarkThreatBitmap((s16)x,(s16)y,radius,M2C_FIELD((u8 *)*gCurrentMap+owner*140,u8 *,0x67C3),(u8)owner,1);
}
if(terrainKind==26){
radius=GetTerrainThreatRadius(tile,M2C_FIELD(*gCurrentMap,u8 *,0x5158));
MarkThreatBitmap((s16)x,(s16)y,radius,3,0,1);
}
}
}
}
#pragma opt_strength_reduction reset
/* When the current player is on the human team, copy that team's sight bitmap
 * into the other team slot so both share one view; otherwise refill the other
 * slot's bitmap. Rebuild the danger-zone bitmaps afterwards when fog of war or
 * snow limits how far the teams can see. */
void RefreshTeamVisibility(void) {
extern void **gCurrentMap;
void CopyTeamSightBitmap(u8,u8); void FillTeamSightBitmap(u8);void MarkThreatRanges(void);
void *p=*gCurrentMap;
if(M2C_FIELD((u8 *)p+M2C_FIELD(p,u16 *,MAP_CURRENT_PLAYER)*MAP_PLAYER_STRIDE,u8 *,PLAYER_SIDE_OFF)==SIDE_HUMAN)
CopyTeamSightBitmap(M2C_FIELD(p,u16 *,MAP_TEAM_A_PLAYER),M2C_FIELD(p,u16 *,MAP_TEAM_B_PLAYER));
else FillTeamSightBitmap(M2C_FIELD(p,u16 *,MAP_TEAM_B_PLAYER));
p=*gCurrentMap;
if(M2C_FIELD(p,u8 *,MAP_FOG)!=0 || M2C_FIELD(p,u8 *,MAP_WEATHER)==WEATHER_SNOW)MarkThreatRanges();
}

/* Recompute the fog-of-war visibility of the units of the teams in play: reset
 * the visibility bits of every active player's units, then mark the fogged enemy
 * units that are in sight of the viewing team as visible. */
void RefreshUnitVisibility(void){
s32 IsPlayerActive(s32);
s32 IsSameTeam(u16,s32);
s32 IsUnitInSight(u16);
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 player,i,id;u8 *unit;
for(player=1;player<5;player++){
if(IsPlayerActive(player)){
for(i=gPlayerUnitIdBase[player]+1;i<gPlayerUnitIdBase[player]+MAP_UNIT_GROUP_SCAN;i++){
unit=(u8*)*gCurrentMap+MAP_UNIT_RECORDS+i*MAP_UNIT_STRIDE;
if(((u32)(unit[0]<<26)>>26)!=0){
M2C_FIELD(unit,u16*,MAP_UNIT_FLAGS)&=~UNIT_FLAG_FOG_MASK;
if(!IsSameTeam(M2C_FIELD(*gCurrentMap,u16*,MAP_CURRENT_PLAYER),player)&&(M2C_FIELD(unit,u16*,MAP_UNIT_FLAGS)&UNIT_FLAG_FOG)){
if(!unit)id=0;else id=((s32)unit-(s32)((u8*)*gCurrentMap+MAP_UNIT_RECORDS))/MAP_UNIT_STRIDE;
if(IsUnitInSight((u16)id))M2C_FIELD(unit,u16*,MAP_UNIT_FLAGS)|=UNIT_FLAG_VISIBLE;
}
}
}
}
}
}

/* Resets the battle map to its initial state: clears the cursor-target and view
 * fields, the view-zoom record, the per-player flags and the map header, resets
 * the map units and the current player/mode/turn, then clears the display
 * buffers. */
void ResetBattleMap(void) {
    extern void **gCurrentMap;
    void RefreshMapCursorCellCache(void);
    void ResetMapViewCamera(void *);
    void ResetMapViewHold(void);
    void ClearUnitMoveActiveFlag(void);
    void ResetMapUnits(void);
    void ResetMapOrders(void);
    void MI_CpuFill32(s32, void *, s32);
    void ClearMapRenderBuffers(void);
    extern u16 gLinkAiCommandStage;
    s32 i;

    *(u16 *)((u8 *)*gCurrentMap + MAP_CURSOR_TARGET_X) = 0;
    *(u16 *)((u8 *)*gCurrentMap + MAP_CURSOR_TARGET_Y) = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x52c6) = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x52c8) = 0;
    RefreshMapCursorCellCache();

    *(u16 *)((u8 *)*gCurrentMap + MAP_VIEW_X) = 0;
    *(u16 *)((u8 *)*gCurrentMap + MAP_VIEW_Y) = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x514c) = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x514e) = 0;
    *(u16 *)((u8 *)*gCurrentMap + MAP_VIEW_CELL_X) = 0;
    *(u16 *)((u8 *)*gCurrentMap + MAP_VIEW_CELL_Y) = 0;
    *(u8 *)((u8 *)*gCurrentMap + 0x5154) = 0;
    for (i = 0; i < 4; i++) {
        *(u8 *)((u8 *)*gCurrentMap + 0x515c + i) = 0;
    }

    ResetMapViewCamera((u8 *)*gCurrentMap + MAP_VIEW_ZOOM);

    *(u8 *)((u8 *)*gCurrentMap + 0x52ae) = 0;
    *(u8 *)((u8 *)*gCurrentMap + 0x52af) = 0;

    ResetMapViewHold();
    ClearUnitMoveActiveFlag();

    gLinkAiCommandStage = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x52b0) = 4;
    *(u16 *)((u8 *)*gCurrentMap + MAP_MODE) = 0;
    *(u16 *)((u8 *)*gCurrentMap + MAP_CURRENT_PLAYER) = 0;
    *(u16 *)((u8 *)*gCurrentMap + 0x52a2) = 1;

    ResetMapUnits();
    ResetMapOrders();

    MI_CpuFill32(0, *gCurrentMap, 0x5120);

    ClearMapRenderBuffers();
}

void InitDestructibleTerrain(void);

/* Battle start: initialise the players and their units, begin the first player's
 * turn, re-apply the map's destructible terrain, clear the order queue and reset
 * the terrain hit points. */
void InitBattleState(void);

/* Load the current map's terrain tileset: when its tileset kind differs from the one
 * loaded, decompress that kind's ds2map_<kind>.pnl palette onto the map's tile table
 * and switch the terrain tile lookup over to it. */
void LoadMapTileset(void);

#pragma opt_strength_reduction off
/* Fill the map's row offsets: each row starts its index times the map width
 * into the per-cell arrays. */
void BuildMapRowOffsets(void);
#pragma opt_strength_reduction reset
/* Set every player slot's player id from map `mapId`'s per-player assignment:
 * slot 0 is always id 0, slots 1..4 take the id the map data gives them. */
void LoadPlayerArmies(M2C_UNK mapId);

#pragma opt_strength_reduction off
/* Load a map by id into gCurrentMap: copy its name, size and player count,
 * translate the decoded tile ids into cell tiles and terrain kinds, and set
 * each player's army.  Campaign maps (0xE1..0x1A8) come from a full record. */
void LoadBattleMap(s32 id);
#pragma opt_strength_reduction reset
/* Preload the terrain tileset graphics of the map with id `mapId`: point the
 * current map's tileset at that map's, reload the tileset, then put the current
 * map's own tileset back. */
void PreloadMapTileset(s32 mapId);

void RebuildMapPropertyCells(void);

/* Aim the map cursor at a tile: record the target tile and snap the smoothed
 * cursor position to it. */
void SetMapCursorTargetTile(s16 tileX, s16 tileY);

/* Advance the smoothed cursor position stored in the game state toward (targetX, targetY):
   snap to the target if farther than 16 pixels, otherwise step 4 pixels closer. */
void StepMapCursorPosition(s16 targetX, s16 targetY, s32 unusedArg2, s16 *outX, s16 *outY);

void MapCursor_StepTowardTarget(s32 cursorType);

/* Place the map cursor at the 1/16-cell position (`x`, `y`) through the map-view
 * controller's cursor callback, when it has one; `kind` selects which cursor
 * (MAP_CURSOR_KIND_*). */
void MapView_SetCursorPosition(s16 x, s16 y, s32 kind);

