/* Split from main_020CD8A8.c; original range 0x020CE434–0x020CE738. */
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
s32 HumansShareOneTeam(s32 activePlayer);

#pragma opt_strength_reduction off
/* Walk every map cell within Manhattan distance `radius` of (originX,originY)
 * and, for each unit found, preview the battle against the selected unit.  When
 * the preview produced a result the cell is painted with `gridValue` in the
 * map's overlay grid (0 marks a reachable attack tile, -1 the dead zone closer
 * than an indirect unit's minimum range). */
void MarkAttackRangeCells(s32 originX,s32 originY,s16 radius,s32 gridValue);
#pragma opt_strength_reduction reset
/* Mark attackable cells through the maximum range, then clear cells inside the minimum range for indirect fire. */
void MarkUnitAttackRange(s32 x, s32 y, u8 *unit);

/* Clear the cursor-direction marker (MAP_GRID cell value) on each neighbour of
 * (x, y) whose direction bit is set in the mask (MAP_DIR_UP/DOWN/LEFT/RIGHT),
 * removing that tile from the directional-cursor options. */
void ClearMapCursorOptionCells(s32 x, s32 y, s32 dirMask);

// Clears the walkable-flag (sets to 0) of each in-bounds neighbor of (x,y) that the given unit can enter.
void func_020cdfec(s32 unit, s32 x, s32 y);

/* Whether player `player`'s terrain marks leave out the cell whose terrain byte
 * is `terrain`: true for the special terrain kinds in data_ov000_021b5540, and
 * for an ownable property that is unowned or held by another team.  Plain ground
 * and the player's own properties are not excluded. */
s32 IsTerrainExcludedForPlayer(s32 player, s32 terrain);

#pragma push
#pragma opt_common_subs off
void MarkThreatCells(s32 a,s32 b,s32 c,u8 d,s32 e,s32 f);
#pragma pop
/* Mark the threat range of a unit of the given radius at tile (x,y) into the
 * threat bitmap of the side's team: team A marks its own bitmap, team B the
 * other, and SIDE_HUMAN marks both.  owner and mark are handed to the cell
 * marker; an unaligned side marks nothing. */
void MarkThreatBitmap(M2C_UNK x,M2C_UNK y,M2C_UNK radius,u32 side,u8 owner,u8 mark){
void MarkThreatCells(M2C_UNK,M2C_UNK,M2C_UNK,u8,s32,s32);extern void **gCurrentMap;
switch(side){
case SIDE_TEAM_A:MarkThreatCells(x,y,radius,(u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_TEAM_A_PLAYER),owner,mark);return;
case SIDE_HUMAN:MarkThreatCells(x,y,radius,(u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_TEAM_A_PLAYER),owner,mark);
case SIDE_TEAM_B:MarkThreatCells(x,y,radius,(u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_TEAM_B_PLAYER),owner,mark);
case SIDE_NONE:default:break;
}}

/* Mark the threat range of map unit `unit` as if it stood on tile (x,y): the radius
 * is the unit's threat range for the current weather, and the owner's side picks which
 * threat bitmap it is marked into.  Units that are mid-action are skipped, and a unit
 * whose commander may use its kind gets the stricter marker. */
void MarkUnitThreatAt(void *unit,s32 x,s32 y) {
s32 GetUnitOwner(void *),GetPlayerArmyVariant(s32),IsUnitKindInCoZone(s32,s32),GetUnitMoveScoreWeather(void *,s32,s32);
extern void **gCurrentMap;
s32 owner=GetUnitOwner(unit);
s32 mark;
s32 commanderReady;
s32 radius;
if(((u32)(M2C_FIELD(unit,u8 *,0)<<26)>>26)==0)return;
if((M2C_FIELD(unit,u16 *,MAP_UNIT_FLAGS)&2)&&!(M2C_FIELD(unit,u16 *,MAP_UNIT_FLAGS)&4))return;
mark=0;commanderReady=0;
if(((u32)(M2C_FIELD(*gCurrentMap+owner*MAP_PLAYER_STRIDE,s32 *,MAP_PLAYER_STATES+PLAYER_REC_SPRITE)<<24)>>24)==3) {if(GetPlayerArmyVariant(owner))commanderReady=1;}
if(commanderReady) {if(IsUnitKindInCoZone((u32)(M2C_FIELD(unit,u8 *,0)<<26)>>26,owner))mark=2;}
radius=GetUnitMoveScoreWeather(unit,x,y);
MarkThreatBitmap((s16)x,(s16)y,(s16)radius,M2C_FIELD(*gCurrentMap+owner*MAP_PLAYER_STRIDE,u8 *,PLAYER_SIDE_OFF),(u8)owner,(u8)mark);
}

/* Mark a map unit's threat range at the tile it currently stands on. */
void MarkUnitThreatRange(void *unit) {
    void MarkUnitThreatAt(void *, s32, s32);
    MarkUnitThreatAt(unit, M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y));
}

/* Marks the cursor unit's threat range on every tile of a movement path: walks
 * the path's direction codes from (startX, startY) and marks each tile the path
 * enters, so a map highlight shows where an enemy along the way could strike. */
void MarkPathThreatRange(s16 startX, s16 startY, s8 *path) {
    void MarkUnitThreatAt(void *, s32, s32);
    extern void **gCurrentMap;
    s16 x = startX, y = startY;
    s8 *p = path;

    for (;;) {
        switch (*p++ + 1) {
        case MOVE_DIR_LEFT + 1: x--; break;
        case MOVE_DIR_RIGHT + 1: x++; break;
        case MOVE_DIR_UP + 1: y--; break;
        case MOVE_DIR_DOWN + 1: y++; break;
        case MOVE_DIR_NONE + 1:
        case MOVE_DIR_STOP + 1:
        case MOVE_DIR_ATTACK + 1:
            return;
        default:
            break;
        }
        MarkUnitThreatAt(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), x, y);
    }
}

/* Danger-zone radius around a terrain cell: 5 for a radar or the special threat
 * tile (kind 26), 2 for an owned property, none otherwise.  The second argument is
 * the weather, reused here as the terrain kind after the snow test: snow (2) turns
 * every terrain radius off. */
s32 GetTerrainThreatRadius(s32 cell, s32 kind) {
extern s8 gTerrainPropertyFlags[];
if(kind==MAP_WEATHER_SNOW)return 0;
kind=cell&MAP_TERRAIN_KIND_MASK;
if(kind==26)return 5;
if(kind==MAP_TERRAIN_RADAR)return 5;
return gTerrainPropertyFlags[kind]?2:0;
}

