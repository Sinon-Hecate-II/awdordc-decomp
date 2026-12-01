/* Split from ov000_021A4A98.c; original range 0x021A5564–0x021A58C8. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
extern u8 gUnitKindFlags[],gUnitKindStats[];
#define MAP (*gCurrentMap)
#define KIND(p) ((u32)((p)[0]<<26)>>26)
#define ROW(y) M2C_FIELD(MAP+(y)*2,u16*,0x3758)
#define CELL(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),u8*,off)
static inline s32 UnitIndexA4e08(u8 *p){return p?((s32)(p-(u8*)(MAP+0x59a4)))/14:0;}
static inline s32 UnitOwnerA4e08(u8 *p){return p?(UnitIndexA4e08(p)>>6)+1:0;}

#pragma push
#pragma opt_strength_reduction off
/* Evaluate whether the target group reached from candidate tile (candidateX,
 * candidateY) is worth capturing: flood its tank movement range and the ring
 * around it, reject impact terrain, bases of another team and enemy foot
 * defenders, then return the current player's foot units there plus one, with
 * bit 8 set when the group also holds a kind-24/25 production site. */
s32 EvaluateAiTargetGroupForCapture(u8 candidateX, u8 candidateY);
#pragma pop

/* Score the capture target the AI would pick: find a city target candidate (type 1)
 * and evaluate the target group that capturing its tile would take.  Returns 0 when
 * there is no such candidate. */
s32 EvaluateCaptureTargetCandidate(void);

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_021a4e08(s32 cx,s32 cy,s32 kind);
#pragma pop
#pragma push
#pragma opt_strength_reduction off
/* For one player, marks each of the player's type-22 units with a type-23 marker
 * and outlines its neighbours in the overlay grid, then adds one to the per-cell
 * influence layer across every valid cell unless the acting player already has a
 * type-23 marker on the map. */
void MarkPlayerInfluence(u8 player){
void FloodFillUnitRange(s32,s32,s32,s32,s32);void MarkAdjacentCells(s8);s32 GetUnitMoveRange(s32,u32);s32 IsUnitOnCurrentTeam(s32);
extern void **gCurrentMap;extern u16 gPlayerUnitIdBase[];
s32 unitId,unitOffset; s32 scanX,scanY;u8 *unit;u8 *otherUnit;s32 x,y;void *base;s32 unitIndex,owner;u32 kind;
M2C_FIELD(*gCurrentMap,u16*,0x52b6)=player;
unitId=gPlayerUnitIdBase[player]+1;if(unitId>=gPlayerUnitIdBase[player]+51)return;unitOffset=unitId*14;
do{
base=*gCurrentMap;unit=(u8*)(base+0x59a4)+unitOffset;
kind=(u32)(unit[0]<<26)>>26;if(!kind)goto next;if(kind!=22)goto next;
if(unit){unitIndex=unit?((s32)(unit-(u8*)(base+0x59a4)))/14:0;owner=(unitIndex>>6)+1;}else owner=0;
FloodFillUnitRange(unit[1],unit[2],23,GetUnitMoveRange(owner,kind),33);MarkAdjacentCells(111);
base=*gCurrentMap;
for(y=0;y<M2C_FIELD(base,u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(base,u16*,0x5144);x++,base=*gCurrentMap){
if(M2C_FIELD(base+y*4,s8**,0x52e8)[x]<0)continue;
otherUnit=(u8*)(base+0x59a4)+M2C_FIELD(base+x+M2C_FIELD(base+y*2,u16*,0x3758),u8*,0)*14;
unitIndex=otherUnit?((s32)(otherUnit-(u8*)(base+0x59a4)))/14:0;
if(!IsUnitOnCurrentTeam(unitIndex))continue;
if(((u32)(otherUnit[0]<<26)>>26)==23)goto next;
}}
for(scanY=0;scanY<M2C_FIELD(base,u16*,0x5146);scanY++){
for(scanX=0;scanX<M2C_FIELD(base,u16*,0x5144);scanX++,base=*gCurrentMap){
if(M2C_FIELD(base+scanY*4,s8**,0x52e8)[scanX]<0)continue;
M2C_FIELD(base+scanX+M2C_FIELD(base+scanY*2,u16*,0x3758)+0x2000,s8*,0x338)=M2C_FIELD(base+scanX+M2C_FIELD(base+scanY*2,u16*,0x3758),s8*,0x2338)+1;
}}
next:;unitId++;unitOffset+=14;
}while(unitId<gPlayerUnitIdBase[player]+51);
}
#pragma pop
/* Rebuilds the map's influence score layer: clear the score layer to zero,
 * select the layer the range fills work in, add one point to every cell each
 * other player's kind-22 unit can reach, then restore the player being
 * processed. */
void BuildInfluenceMap(void) {
    void FillMapLayer(s32);
    void SelectMapLayer(void *);
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    void MarkPlayerInfluence(u8);
    extern void **gCurrentMap;
    u16 savedPlayer;
    s32 player;
    void *map;
    map = *gCurrentMap;
    savedPlayer = M2C_FIELD(map, u16 *, MAP_ACTIVE_PLAYER);
    SelectMapLayer(map + MAP_CELL_SCORE);
    FillMapLayer(0);
    SelectMapLayer(*gCurrentMap + MAP_CELL_ORDER);
    for (player = 1; player < 5; player++) {
        if (IsPlayerActive(player) != 0 && IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player) == 0)
            MarkPlayerInfluence(player);
    }
    M2C_FIELD(*gCurrentMap, u16 *, MAP_ACTIVE_PLAYER) = savedPlayer;
}

