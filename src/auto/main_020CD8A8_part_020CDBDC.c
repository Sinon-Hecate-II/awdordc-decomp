/* Split from main_020CD8A8.c; original range 0x020CDBDC–0x020CE150. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma push
#pragma opt_propagation off
/* At the start of a turn, decide which side (team) each player fights for
 * (PLAYER_SIDE_OFF). All sides are cleared first; the active player's side comes
 * from gSideByControlKind looked up by its control kind (a CPU is team A, a human
 * team A with the human flag), and its same-army allies inherit it. Once the
 * remaining humans all share one team the other armies get the opposite side.
 * Finally the two team slots (MAP_TEAM_A_PLAYER / MAP_TEAM_B_PLAYER) are reset to
 * players 0 and 1, the players whose army lists the two teams share. */
void SetupPlayerTeams(void);
#pragma pop
void SetAllyTeamColor(s32 a, s32 b);
#pragma scheduling reset
/* For a CPU player, checks that every active human player shares one army: the
 * first human not on the CPU player's army fixes the team, and every other human
 * must be on that team or on the CPU player's army.  A human player always fails. */
s32 HumansShareOneTeam(s32 activePlayer){
s32 IsPlayerActive(s32);s32 IsPlayerHuman(s32);extern void **gCurrentMap;
s32 teamCount;u8 firstTeam;s32 player,recordOffset,activeRecord;u8 army;s32 mapA,mapB;
if(IsPlayerHuman(activePlayer))return 0;
recordOffset=MAP_PLAYER_STRIDE;activeRecord=activePlayer*MAP_PLAYER_STRIDE;firstTeam=0;teamCount=0;player=1;
do{
if(IsPlayerActive(player)&&player!=activePlayer){
if(teamCount==0){
if(IsPlayerHuman(player)){mapA=(s32)*gCurrentMap;army=M2C_FIELD(mapA+recordOffset,u8 *,PLAYER_ARMY_OFF);
if(army!=M2C_FIELD(activeRecord+mapA,u8 *,PLAYER_ARMY_OFF)){firstTeam=army;teamCount++;}}
}else if(IsPlayerHuman(player)){mapB=(s32)*gCurrentMap;army=M2C_FIELD(mapB+recordOffset,u8 *,PLAYER_ARMY_OFF);
if(firstTeam!=army&&army!=M2C_FIELD(activeRecord+mapB,u8 *,PLAYER_ARMY_OFF))return 0;}
}
player++;recordOffset+=MAP_PLAYER_STRIDE;
}while(player<5);return 1;}

#pragma opt_strength_reduction off
/* Walk every map cell within Manhattan distance `radius` of (originX,originY)
 * and, for each unit found, preview the battle against the selected unit.  When
 * the preview produced a result the cell is painted with `gridValue` in the
 * map's overlay grid (0 marks a reachable attack tile, -1 the dead zone closer
 * than an indirect unit's minimum range). */
void MarkAttackRangeCells(s32 originX,s32 originY,s16 radius,s32 gridValue){
extern void **gCurrentMap;s32 GetTileTargetKind(s32,s32);void func_020d1690(s32,s32,void *);s32 AreUnitIdsOnSameTeam(s32,s32);void RunBattleIfTarget(s32,s32,void *);
s32 negDy,y,dy,x;s32 targetId;void *map;
for(dy=(s16)-radius,y=(s16)(originY-radius);y<=originY+radius;y=(s16)(y+1),dy=(s16)(dy+1)){
if(y<0||y>=M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT))continue;
for(x=(s16)(originX-radius+(dy<0?-dy:dy)),negDy=-dy;x<=originX+radius-(dy<0?negDy:dy);x=(s16)(x+1)){
if(x<0||x>=M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH))continue;
targetId=GetTileTargetKind(x,y);
if(targetId){map=*gCurrentMap;func_020d1690(M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID),targetId,map+MAP_CURSOR_X);
if(M2C_FIELD(*gCurrentMap,s16 *,MAP_BATTLE_WINNER))M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x]=(s8)gridValue;
}else{
map=*gCurrentMap;
targetId=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS),u8 *,0);
if(targetId&&AreUnitIdsOnSameTeam(M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID),targetId)!=1){
map=*gCurrentMap;RunBattleIfTarget(M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID),targetId,map+MAP_CURSOR_X);
if(M2C_FIELD(*gCurrentMap,s16 *,MAP_BATTLE_WINNER))M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x]=(s8)gridValue;
}
}
}}
}
#pragma opt_strength_reduction reset
/* Mark attackable cells through the maximum range, then clear cells inside the minimum range for indirect fire. */
void MarkUnitAttackRange(s32 x, s32 y, u8 *unit) {
    s32 GetUnitAttackRangeMax(u8 *);
    extern u8 gUnitMinAttackRange, gUnitMaxAttackRange;
    s32 statsOffset;

    MarkAttackRangeCells(x, y, (s16)GetUnitAttackRangeMax(unit), 0);
    statsOffset = ((BattleMapUnitHead *)unit)->kind * UNIT_KIND_STATS_SIZE;
    if (*(&gUnitMaxAttackRange + statsOffset) == 1) {
        return;
    }
    MarkAttackRangeCells(x, y, (s16)(*(&gUnitMinAttackRange + statsOffset) - 1), -1);
}

/* Clear the cursor-direction marker (MAP_GRID cell value) on each neighbour of
 * (x, y) whose direction bit is set in the mask (MAP_DIR_UP/DOWN/LEFT/RIGHT),
 * removing that tile from the directional-cursor options. */
void ClearMapCursorOptionCells(s32 x, s32 y, s32 dirMask) {
    extern void **gCurrentMap;
    if (dirMask & MAP_DIR_LEFT) M2C_FIELD(*gCurrentMap + y * 4, u8 **, MAP_GRID)[x - 1] = 0;
    if (dirMask & MAP_DIR_RIGHT) M2C_FIELD(*gCurrentMap + y * 4, u8 **, MAP_GRID)[x + 1] = 0;
    if (dirMask & MAP_DIR_UP) M2C_FIELD(*gCurrentMap + (y - 1) * 4, u8 **, MAP_GRID)[x] = 0;
    if (dirMask & MAP_DIR_DOWN) M2C_FIELD(*gCurrentMap + (y + 1) * 4, u8 **, MAP_GRID)[x] = 0;
}

// Clears the walkable-flag (sets to 0) of each in-bounds neighbor of (x,y) that the given unit can enter.
void func_020cdfec(s32 unit, s32 x, s32 y) {
    s32 IsFriendlyUnitAt(s32, s32, s32);
    extern void **gCurrentMap;
    if (IsFriendlyUnitAt(unit, x, y - 1)) {
        M2C_FIELD(*gCurrentMap + (y - 1) * 4, u8 **, 0x52e8)[x] = 0;
    }
    if (IsFriendlyUnitAt(unit, x - 1, y)) {
        M2C_FIELD(*gCurrentMap + y * 4, u8 **, 0x52e8)[x - 1] = 0;
    }
    if (IsFriendlyUnitAt(unit, x, y + 1)) {
        M2C_FIELD(*gCurrentMap + (y + 1) * 4, u8 **, 0x52e8)[x] = 0;
    }
    if (IsFriendlyUnitAt(unit, x + 1, y)) {
        M2C_FIELD(*gCurrentMap + y * 4, u8 **, 0x52e8)[x + 1] = 0;
    }
}

/* Whether player `player`'s terrain marks leave out the cell whose terrain byte
 * is `terrain`: true for the special terrain kinds in data_ov000_021b5540, and
 * for an ownable property that is unowned or held by another team.  Plain ground
 * and the player's own properties are not excluded. */
s32 IsTerrainExcludedForPlayer(s32 player, s32 terrain) {
    s32 IsSameTeam(s32, s32);
    extern s8 data_ov000_021b5540[], gTerrainPropertyFlags[];
    s32 kind = terrain & MAP_TERRAIN_KIND_MASK, owner;
    if (data_ov000_021b5540[kind]) return 1;
    if (gTerrainPropertyFlags[kind]) {
        owner = (terrain & MAP_TERRAIN_OWNER_MASK) >> 5;
        if (!owner) return 1;
        if (!IsSameTeam(owner, player)) return 1;
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off
void MarkThreatCells(s32 a,s32 b,s32 c,u8 d,s32 e,s32 f);
#pragma pop
/* Mark the threat range of a unit of the given radius at tile (x,y) into the
 * threat bitmap of the side's team: team A marks its own bitmap, team B the
 * other, and SIDE_HUMAN marks both.  owner and mark are handed to the cell
 * marker; an unaligned side marks nothing. */
void MarkThreatBitmap(M2C_UNK x,M2C_UNK y,M2C_UNK radius,u32 side,u8 owner,u8 mark);

/* Mark the threat range of map unit `unit` as if it stood on tile (x,y): the radius
 * is the unit's threat range for the current weather, and the owner's side picks which
 * threat bitmap it is marked into.  Units that are mid-action are skipped, and a unit
 * whose commander may use its kind gets the stricter marker. */
void MarkUnitThreatAt(void *unit,s32 x,s32 y);

/* Mark a map unit's threat range at the tile it currently stands on. */
void MarkUnitThreatRange(void *unit);

/* Marks the cursor unit's threat range on every tile of a movement path: walks
 * the path's direction codes from (startX, startY) and marks each tile the path
 * enters, so a map highlight shows where an enemy along the way could strike. */
void MarkPathThreatRange(s16 startX, s16 startY, s8 *path);

/* Danger-zone radius around a terrain cell: 5 for a radar or the special threat
 * tile (kind 26), 2 for an owned property, none otherwise.  The second argument is
 * the weather, reused here as the terrain kind after the snow test: snow (2) turns
 * every terrain radius off. */
s32 GetTerrainThreatRadius(s32 cell, s32 kind);

