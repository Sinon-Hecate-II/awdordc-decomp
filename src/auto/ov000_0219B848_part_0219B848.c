/* Split from ov000_0219B848.c; original range 0x0219B848–0x0219C444. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
extern u8 gAiTargetCandidates;
extern s8 gProductionSiteTerrain[],gTerrainPropertyType[],data_ov000_021b5500[],gAiRangeLayer[];
extern u16 gPlayerUnitIdBase[];
extern u8 data_ov000_021df41c[],data_ov000_021df424[];
s32 func_ov000_0219b848(void) {
s32 GetMapPlayerFlags(u16,u16); s32 IsTerrainOnUnitTeam(s16,u8);
s32 func_ov000_021a8d7c(s32,s32,s32);
s32 IsSameTeam(u16,s32); s32 IsPlayerActive(s32);
s32 IsFootUnitKind(s32); s32 IsMidActionStep(s32);
void SelectMapLayer(void *); void FloodFillUnitRange(s32,s32,s32,s32,s32);
u8 *out;
u8 *entry; s32 enemyIndex,enemyPlayer,index; u8 *enemyUnit; u8 *unit; u8 *candidate,*scan,*best; void *map; s32 player,count,pass,i,cost,oldpass,bestcost,price,allow,relation,delta,bestdelta; s32 row,propertyChosen; u8 funds,penalty; u32 kind;
s32 func_ov000_0217a59c(s32,s32,s32,s32); s32 CanUnitKindStandAt(s32,s32,s32); s32 SelectTransportTarget(s32,s32); s32 GetUnitBuildCost(u16,u8); s32 IsCellOwnedByUnitPlayer(s16,s32,s32); void CommitAiAction(s32);
count=0;out=&gAiTargetCandidates;
if(GetMapPlayerFlags(M2C_FIELD(*gCurrentMap,u16 *,0x5142),M2C_FIELD(*gCurrentMap,u16 *,0x52a4))&4)return 0;

entry=(u8 *)*gCurrentMap+0x6c60;
while(entry[0]!=255){
if(entry[0]==15){
if(GetMapPlayerFlags(M2C_FIELD(*gCurrentMap,u16 *,0x5142),M2C_FIELD(*gCurrentMap,u16 *,0x52a4))&2)goto nextEntry;
map=*gCurrentMap;
if(IsTerrainOnUnitTeam(M2C_FIELD(map,s16 *,0x52a8),M2C_FIELD(map+entry[1]+M2C_FIELD(map+entry[2]*2,u16 *,0x3758),u8 *,0x1420)))goto nextEntry;
}else{
if(!gProductionSiteTerrain[entry[0]&31])goto nextEntry;
map=*gCurrentMap;
if(M2C_FIELD(map+entry[1]+M2C_FIELD(map+entry[2]*2,u16 *,0x3758),u8 *,0x1420)&224)goto nextEntry;
}
if(func_ov000_021a8d7c(entry[1],entry[2],5))goto nextEntry;
for(player=1;player<5;player++){
if(IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),player)&&IsPlayerActive(player)&&M2C_FIELD(*gCurrentMap+player*140,u8 *,0x67c2)==2){
for(index=gPlayerUnitIdBase[player]+1;index<gPlayerUnitIdBase[player]+51;index++){
unit=(u8 *)*gCurrentMap+0x59a4+index*14;
kind=(u32)(unit[0]<<26)>>26;
if(!kind||!IsFootUnitKind(kind)||IsMidActionStep((u32)(unit[11]<<28)>>28))continue;
if(unit[1]==entry[1]&&unit[2]==entry[2]&&((u32)(M2C_FIELD(unit,u16 *,6)<<16)>>27))goto nextEntry;
if(((u32)(M2C_FIELD(unit,u16 *,6)<<25)>>25)>60&&((u32)(M2C_FIELD(unit,u16 *,8)<<26)>>26)==entry[1]&&((u32)(M2C_FIELD(unit,u16 *,8)<<20)>>26)==entry[2])goto nextEntry;
if(((u32)(unit[11]<<28)>>28)&&((u32)(M2C_FIELD(unit,u16 *,8)<<26)>>26)!=63){
SelectMapLayer(gAiRangeLayer);
FloodFillUnitRange(((u32)(M2C_FIELD(unit,u16 *,8)<<26)>>26),((u32)(M2C_FIELD(unit,u16 *,8)<<20)>>26),1,3,0);
SelectMapLayer((u8 *)*gCurrentMap+0x1e30);
if(gAiRangeLayer[entry[1]+entry[2]*M2C_FIELD(*gCurrentMap,u16 *,0x5144)]>=0)goto nextEntry;
}
}
}
}
out[0]=entry[1];out[1]=entry[2];out[2]=gTerrainPropertyType[entry[0]];out[5]=255;out[4]=255;
for(pass=0;pass<5;pass++){
func_ov000_0217a59c(entry[1],entry[2],data_ov000_021df41c[pass],110);
if(data_ov000_021df41c[pass]!=13){
allow=1;
if(data_ov000_021df41c[pass]==19){
price=GetUnitBuildCost(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),data_ov000_021df41c[pass]);
price=(price+GetUnitBuildCost(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),1))*10;
}else price=GetUnitBuildCost(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),data_ov000_021df41c[pass])*10;
map=*gCurrentMap;candidate=map+0x67a4+M2C_FIELD(map,u16 *,0x52a4)*140;
funds=M2C_FIELD(candidate,s32 *,0)>=price;
if(!funds&&M2C_FIELD(candidate,s32 *,8)<price)allow=0;
candidate=map+0x6c60;
while(candidate[0]!=255){
if(gTerrainPropertyType[candidate[0]]==data_ov000_021df424[pass]){
map=*gCurrentMap;
row=M2C_FIELD(map+candidate[2]*2,u16 *,0x3758);
scan=map+candidate[1]+row;
kind=M2C_FIELD(scan,u8 *,0x1420)&224;
if(!kind)goto nextProperty;
cost=M2C_FIELD(scan,s8 *,0x2338);if(cost<0)goto nextProperty;
if(kind==M2C_FIELD(map,u16 *,0x52a6)){
if(!allow||!funds)goto nextProperty;
cost++;if(out[4]<cost)goto nextProperty;
out[4]=cost;propertyChosen=1;
}else{
cost++;if(out[5]<cost)goto nextProperty;
out[5]=cost;relation=IsCellOwnedByUnitPlayer(M2C_FIELD(*gCurrentMap,s16 *,0x52a8),candidate[1],candidate[2]);
}
}
nextProperty:candidate+=6;
}
}
map=*gCurrentMap;
for(index=gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+1;index<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,0x52a4)]+51;index++){
unit=map+0x59a4+index*14;
kind=(u32)(unit[0]<<26)>>26;
if(!kind||kind!=data_ov000_021df41c[pass]||((u32)(unit[11]<<28)>>28))goto nextOwn;
cost=M2C_FIELD(map+unit[1]+M2C_FIELD(map+unit[2]*2,u16 *,0x3758),s8 *,0x2338);
if(cost<0||(M2C_FIELD(unit,u16 *,4)&8))goto nextOwn;
if(((u32)(M2C_FIELD(unit,u16 *,6)<<16)>>27)&&IsFootUnitKind(kind)){
map=*gCurrentMap;
kind=M2C_FIELD(map+unit[1]+M2C_FIELD(map+unit[2]*2,u16 *,0x3758),u8 *,0x1420)&31;
if(data_ov000_021b5500[kind])goto nextOwn;
}
if(data_ov000_021df41c[pass]==13||((u32)(unit[0]<<26)>>26)==19){
if(!unit[12]&&CanUnitKindStandAt(19,unit[1],unit[2]))goto nextOwn;
out[7]=SelectTransportTarget(unit[1],unit[2]);
if((s8)out[7]==0)goto nextOwn;
map=*gCurrentMap;cost=1+M2C_FIELD(map+unit[1]+M2C_FIELD(map+unit[2]*2,u16 *,0x3758),s8 *,0x2338);
if(out[4]<cost)goto nextOwn;
out[4]=cost;
out[6]=unit?(unit-((u8 *)*gCurrentMap+0x59a4))/14:0;
propertyChosen=0;out[3]=(u32)(unit[0]<<26)>>26;
}else{
map=*gCurrentMap;cost=M2C_FIELD(map+unit[1]+M2C_FIELD(map+unit[2]*2,u16 *,0x3758),s8 *,0x2338);
if(out[4]<cost)goto nextOwn;
out[4]=cost;
out[6]=unit?(unit-((u8 *)*gCurrentMap+0x59a4))/14:0;
propertyChosen=0;out[3]=(u32)(unit[0]<<26)>>26;
}
nextOwn:map=*gCurrentMap;
}
for(enemyPlayer=1;enemyPlayer<5;enemyPlayer++){
if(!IsPlayerActive(enemyPlayer)||enemyPlayer==M2C_FIELD(*gCurrentMap,u16 *,0x52a4))continue;
for(enemyIndex=gPlayerUnitIdBase[enemyPlayer]+1;enemyIndex<gPlayerUnitIdBase[enemyPlayer]+51;enemyIndex++){
map=*gCurrentMap;enemyUnit=map+0x59a4+enemyIndex*14;
kind=(u32)(enemyUnit[0]<<26)>>26;
if(!kind||kind!=data_ov000_021df41c[pass])continue;
row=M2C_FIELD(map+enemyUnit[2]*2,u16 *,0x3758);cost=M2C_FIELD(map+enemyUnit[1]+row,s8 *,0x2338);
if(cost<0||(M2C_FIELD(enemyUnit,u16 *,4)&8))continue;
if(kind==19){
if(!enemyUnit[12]&&CanUnitKindStandAt(19,enemyUnit[1],enemyUnit[2]))continue;
map=*gCurrentMap;cost=1+M2C_FIELD(map+enemyUnit[1]+M2C_FIELD(map+enemyUnit[2]*2,u16 *,0x3758),s8 *,0x2338);
if(out[5]<cost)continue;out[5]=cost;
}else {if(out[5]<cost)continue;out[5]=cost;}
relation=IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),enemyPlayer);
}
}
}
if(out[4]==255)goto nextEntry;
if(relation){if((u32)out[4]>out[5])goto nextEntry;}else if(out[4]>out[5]+1)goto nextEntry;
if(propertyChosen)goto nextEntry;
count++;out+=12;
nextEntry:entry+=6;
}
if(!count)return 0;
best=0;bestdelta=255;out=&gAiTargetCandidates;
for(i=0;i<count;i++,out+=12){
if(out[5]==255)delta=255;else {delta=(s32)out[4]-out[5];if(delta<0)delta=-delta;}
if(best){
if(bestdelta<delta)continue;
if(bestdelta==delta){
if(best[2]<out[2])continue;
if(best[2]==out[2]&&best[4]<=out[4])continue;
}
}
best=out;bestdelta=delta;
}
if(!best)return 0;
if(best[3]==13||best[3]==19){
unit=(u8 *)*gCurrentMap+0x59a4+best[6]*14;
unit[11]=(unit[11]&~15)|1;
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~63)|(best[0]&63);
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~0xfc0)|((u32)(best[1]<<26)>>20);
unit=(u8 *)*gCurrentMap+0x59a4+best[7]*14;
unit[11]=(unit[11]&~15)|2;
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~63)|(best[0]&63);
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~0xfc0)|((u32)(best[1]<<26)>>20);
}else{
unit=(u8 *)*gCurrentMap+0x59a4+best[6]*14;
unit[11]=(unit[11]&~15)|1;
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~63)|(best[0]&63);
M2C_FIELD(unit,u16 *,8)=(M2C_FIELD(unit,u16 *,8)&~0xfc0)|((u32)(best[1]<<26)>>20);
}
return 1;
}
extern u8 *gAiCommandState;
extern u16 gMapConfig;
extern void **gCurrentMap;

extern u8 *gAiCommandState;
extern u8 gBattleEndState[8];

/* Gives out the AI orders of the side whose turn it is.  If any unit of the
 * current player's group is a foot unit (kinds 1..3) that has no order yet
 * (MAP_UNIT_AI_STATE nibble 0) the AI action chooser is run until it finds
 * nothing left to order. */
void Ov000_AssignAiOrders(void);

/* Fills every cell of a byte-per-cell map layer (`layerBase`) with `value`, using
 * the map's row-offset table to find the start of each row, then selects the
 * order layer so the next redraw picks the change up. */
void FillMapCellLayer(s8 *layerBase, s8 value);

/* Per-frame AI turn driver: runs the AI command phase handler over and over
 * (begin the turn, assign the orders, run the phase state machine), stopping as
 * soon as a phase has to wait for the screen; at the end of a campaign turn it
 * hands the map back instead. */
void ProcessAiCommandPhase(void);

/* True while the AI's turn is in one of the phases its planning task sprite
 * steps: begin the turn, run the turn plan, pick an action, or plan the orders. */
s32 IsAiCommandPlanningPhase(void);

/* True while the AI's command task sprite (the one that steps the planning
 * phases) is running. */
u8 IsAiCommandTaskRunning(void);

void EndAiTurn(void);
/* Per-frame handler of the AI's turn: hold still while a dialog is up or while
 * the AI command task sprite is already running, start that task while the
 * command phase is one of the planning phases, and otherwise step the phase that
 * works frame by frame: the unit's action, placing a built unit, or the end of
 * the turn. */
void UpdateAiTurn(void);

/* Ends the AI's turn: reveals the enemies it has spotted, hands the turn over
 * to the next player and resets the AI command phase, and in a link battle
 * broadcasts the turn handoff packet (weather and all) to the other consoles. */
void EndAiTurn(void);

/* The AI command phase of the current AI turn (AI_COMMAND_STATE_PHASE). */
u8 GetAiCommandPhase(void);

/* Move the AI's command state machine to the given AI_COMMAND_PHASE_* phase. */
void SetAiCommandPhase(u8 phase);

/* Set the step within the current AI command phase (AI_COMMAND_STATE_STEP). */
void SetAiCommandStep(u8 step);

