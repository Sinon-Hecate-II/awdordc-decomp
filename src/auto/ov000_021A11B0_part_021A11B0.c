/* Split from ov000_021A11B0.c; original range 0x021A11B0–0x021A16E8. */
#include "common.h"
typedef struct { u8 kind:6;u8 flags:2;u8 pad[7];u16 bits:14;u16 state:2;u8 tail[4]; } Unit16E8;
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 pad[3];u8 used:1;u8 rest:7; } Candidate1F14;

#pragma opt_strength_reduction off
void func_ov000_021a11b0(s32 arg0){
extern void **gCurrentMap;
extern void *gAiState,*gAiSettings;
extern u8 gAiTargetCandidates[],gUnitKindStats[];
s32 IsUnitOnCurrentTeam(s32);s32 AiCandidateIncludesUnit(s32,void *);
s32 ManhattanDistance(s32,s32,s16,s16);void SelectMapLayer(void *);
void FloodFillUnitRange(u8,u8,s32,s32,s32);
s32 IsUnitUnarmedAndEmpty(void *);s32 IsFootUnitKind(s32);
s32 IsPropertyTerrain(s32);s32 IsTerrainOnUnitTeam(s16,s32);
register u8 *p asm("r8");
s32 y,i,id,d,xmin,xmax,ymin,ymax,r,dx,dy,cx,cy,w,h;
s32 x;
u8 *map,*unit;
p=gAiTargetCandidates;
{s32 x;
for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,0x5144);x++){
map=*gCurrentMap;id=map[((Map16E8 *)map)->rows[y]+x];
if(id){
unit=map+0x59a4+id*14;
if(IsUnitOnCurrentTeam(id)!=1){
p=gAiTargetCandidates;
for(i=0;i<M2C_FIELD(gAiState,u8 *,0);i++,p+=12){
if(M2C_FIELD(p,s8 *,4)==arg0 && AiCandidateIncludesUnit(i,unit)){
d=ManhattanDistance(p[0],p[1],(s16)x,(s16)y);
if(p[7]>d)p[7]=d;
}
}
}
}
}
}}
p=gAiTargetCandidates;
for(i=0;i<M2C_FIELD(gAiState,u8 *,0);i++,p+=12){
if(M2C_FIELD(p,s8 *,4)!=arg0)continue;
SelectMapLayer((u8 *)*gCurrentMap+0x2338);
FloodFillUnitRange(p[0],p[1],7,M2C_FIELD(gAiSettings,u8 *,16),0);
SelectMapLayer((u8 *)*gCurrentMap+0x1e30);
map=*gCurrentMap;cx=p[0];r=M2C_FIELD(gAiSettings,u8 *,16);w=M2C_FIELD(map,u16 *,0x5144);
xmin=cx-r;
xmax=w-1;
if(xmin<0)xmin=0;
cy=p[1];h=M2C_FIELD(map,u16 *,0x5146);ymin=cy-r;
ymax=h-1;
if(ymin<0)ymin=0;
if(cx+r<xmax)xmax=cx+r;
if(cy+r<ymax)ymax=cy+r;
{s32 x,y;
for(y=ymin;y<=ymax;y++)for(x=xmin;x<=xmax;x++){
dx=p[0]-x;if(dx<=0)dx=x-p[0];
d=0;d+=dx;dy=p[1]-y;if(dy<=0)dy=y-p[1];d+=dy;
if(d<0 || d>M2C_FIELD(gAiSettings,u8 *,16))continue;
map=*gCurrentMap;id=map[((Map16E8 *)map)->rows[y]+x];
if(!id)continue;
unit=map+0x59a4+id*14;
if(!AiCandidateIncludesUnit(i,unit))continue;
if(IsUnitUnarmedAndEmpty(unit)==1)continue;
if(gUnitKindStats[((u32)(unit[0]<<26)>>26)*112+19]&7){
map=*gCurrentMap;if(M2C_FIELD(map+((Map16E8 *)map)->rows[y]+x,s8 *,0x2338)<0)continue;
}
if(IsUnitOnCurrentTeam(id)==1)M2C_FIELD(p,s8 *,5)--;
else{
if(p[2]==3 || IsFootUnitKind((u32)(unit[0]<<26)>>26))M2C_FIELD(p,s8 *,5)++;
else M2C_FIELD(p,s8 *,5)+=2;
p[6]++;
}
}}
if(p[8]==255){
FloodFillUnitRange(p[0],p[1],1,110,0);
for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,0x5146);y++)for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,0x5144);x++){
map=*gCurrentMap;
if(((Map16E8 *)map)->grid[y][x]<0)continue;
id=map[((Map16E8 *)map)->rows[y]+x+0x1420];
if(IsPropertyTerrain(id)!=1)continue;
map=*gCurrentMap;id=map[((Map16E8 *)map)->rows[y]+x+0x1420];
if(IsTerrainOnUnitTeam(M2C_FIELD(map,s16 *,0x52a8),id)!=0)continue;
d=((Map16E8 *)*gCurrentMap)->grid[y][x];if(p[8]>d)p[8]=d;
}
}
}
}
void UpdateAiCandidateCosts(void);

/* Fill gAiTargetCandidates from the map's property-cell list: one candidate
 * per capturable property cell, with its type taken from the terrain and its
 * status marked fresh and its group unset.  Returns how many were collected. */
s32 CollectAiTargetCandidates(void);

/* Opening build step of the AI turn: when the AI may act, its unit set wants
 * unit kind 6, the map lets the player produce that kind and it is affordable,
 * build one into a target group that has an enemy sea unit and no ready
 * kind-6/14 unit of its own.  Clears the group's sea-threat flag and commits
 * the build command. */
s32 BuildAiKind6Unit(void);

/* AI turn-plan build phase: take the target candidate with the best unit
 * balance, score the unit kinds for it and build the best affordable kind
 * against it.  When no kind can be chosen the candidate is skipped this turn. */
s32 BuildAiUnitForBestTarget(void);

/* Build the AI's counter unit (kind AI_COUNTER_UNIT_KIND): allowed by its command
 * mode, wanted by its unit set, affordable and not already present, and there is
 * an enemy sea unit to answer; aim it at the best property target candidate. */
s32 BuildAiCounterUnit(void);

/* Tries to activate candidate 0x17: checks flags, availability and resources, then records it. */
s32 func_ov000_021a1c24(void);

/* Tries to activate candidate 0x17, using a stricter resource threshold (func_ov000_021a6a00). */
s32 func_ov000_021a1d08(void);

/* Builds a unit kind 22 (submarine) when the AI's command mode allows it, its
 * unit set wants kind 22 and the player can afford one, aiming it at the best
 * remaining target candidate. */
s32 BuildAiSubmarine(void);

/* Chance, in percent, that the AI builds a tier-2 unit instead of a tier-1 one:
 * none through turn 3, then the unit set's per-turn percentage times the current
 * turn number, capped at AI_UPGRADE_CHANCE_MAX. */
s32 GetAiUpgradeChance(void);

/* Tries to build a basic (tier 1 or 2) unit for the AI: checks the player can
 * afford tier 1, picks a build-target candidate, reserves its target group (or
 * rejects the attempt when the player already has its budget of basic units),
 * then commits a build command for tier 2 when a random roll passes and the
 * player can afford it, otherwise tier 1. */
s32 BuildAiBasicUnit(void);

/* Final build step of the AI turn plan: recount the per-kind health of both
 * armies, then pick the best scored unit kind and target candidate and commit
 * the build.  Returns 0 when no candidate could be chosen. */
s32 BuildAiScoredUnit(void);
