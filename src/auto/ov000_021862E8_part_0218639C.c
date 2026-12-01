/* Split from ov000_021862E8.c; original range 0x0218639C–0x02186940. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Build the AI's danger map against the target unit: clear the influence/score
 * layer, then fold in the attack ranges of every active player that is not on the
 * current player's team.  The player being processed is saved and restored. */
void MarkEnemyThreatsToUnit(s32 target);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_0218639c(void) {
extern s32 gMoveSearchCount;extern u8 *gMoveSearchCurrent,*gMoveSearchWrite;extern void **gCurrentMap;extern s8 gAiRangeLayer[];
s32 count,x0,y0,x1,y1,cx,cy,w; s32 x,y,dist,v,index; s16 nx,ny; u8 *node,*tail;void **map;void *base;
if(gMoveSearchCount>=349)return;
node=gMoveSearchCurrent;count=0;
cx=node[0];x0=cx-1;if(x0<0)x0=0;
cy=node[1];y0=cy-1;if(y0<0)y0=0;
map=gCurrentMap;base=*map;w=M2C_FIELD(base,u16*,0x5144);
x1=w-1;if(cx+1<x1)x1=cx+1;
y1=M2C_FIELD(base,u16*,0x5146)-1;if(cy+1<y1)y1=cy+1;
for(y=y0;y<=y1;y++){for(x=x0;x<=x1;x++){
dist=0;v=node[0]-x;if(v<=0)v=x-node[0];dist+=v;v=cy-y;if(v>0)dist+=v;else dist+=y-cy;
if(dist>=1 && dist<=1){
v=M2C_FIELD((u8*)*map+M2C_FIELD((u8*)*map+y*2,u16*,0x3758)+x,s8*,0x2338);
if(v>=0){if(!(v&64) || (v&63)>node[3]){
nx=x;ny=(s16)y;count++;}}
}
}}
if(count>1)return;
index=cy*w+cx;
gAiRangeLayer[index]&=~128;
if(count==0)return;
index=ny*M2C_FIELD(*map,u16*,0x5144)+nx;
if(gAiRangeLayer[index]!=0)gAiRangeLayer[index]&=~64;
else gAiRangeLayer[index]=(node[3]+1)|64;
gMoveSearchWrite[0]=nx;gMoveSearchWrite[1]=ny;gMoveSearchWrite[2]=1;gMoveSearchWrite[3]=gMoveSearchCurrent[3]+1;
tail=gMoveSearchWrite;
M2C_FIELD((u8*)*gCurrentMap+tail[0]+M2C_FIELD((u8*)*gCurrentMap+tail[1]*2,u16*,0x3758),u8*,0x2338)=tail[3]|64;
gMoveSearchWrite+=4;gMoveSearchCount++;
}
#pragma pop
void BuildAiRangeLayer(u8 arg0,u8 arg1) {
 extern s8 gAiRangeLayer[];
 extern u8 *gMoveSearchState;
 extern s32 gMoveSearchCount;
 extern s8 gMoveSearchBuffer;
 extern u8 *gMoveSearchWrite,*gMoveSearchCurrent;
 extern void **gCurrentMap;
 void MI_CpuFill8(void *,s32,u32);
 void func_ov000_0218639c(void);
 s32 left,top,right,bottom,x,y,d,v;
 u8 *base,*node;
 MI_CpuFill8(gAiRangeLayer,0,0x508);
 base=gMoveSearchState;
 gMoveSearchCount=0;gMoveSearchBuffer=0;
 gMoveSearchWrite=base+0x28;gMoveSearchCurrent=base+0x5a0;
 left=0;if(arg0-1>=0)left=arg0-1;
 top=arg1-1;if(top<0)top=0;
 right=M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1;if(arg0+1<right)right=arg0+1;
 bottom=M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1;if(arg1+1<bottom)bottom=arg1+1;
 for(y=top;y<=bottom;y++)for(x=left;x<=right;x++) {
 d=0;v=arg0-x;if(v<=0)v=x-arg0;d+=v;
 if(arg1-y>0)d+=arg1-y;else d+=y-arg1;
 if(d>=1 && d<=1) {
 if(M2C_FIELD(*gCurrentMap+x+M2C_FIELD(*gCurrentMap+y*2,u16 *,0x3758),s8 *,0x2338)>=0) {
 gMoveSearchWrite[0]=x;gMoveSearchWrite[1]=y;gMoveSearchWrite[2]=1;gMoveSearchWrite[3]=1;
 node=gMoveSearchWrite;
 M2C_FIELD(*gCurrentMap+node[0]+M2C_FIELD(*gCurrentMap+node[1]*2,u16 *,0x3758),u8 *,0x2338)=node[3]|0x40;
 gAiRangeLayer[y*M2C_FIELD(*gCurrentMap,u16 *,0x5144)+x]=gMoveSearchWrite[3]|0xc0;
 gMoveSearchWrite+=4;
 }
 }
 }
 gMoveSearchWrite[2]=0;
 while(1) {
 if(gMoveSearchBuffer==0) {
 gMoveSearchWrite=gMoveSearchState+0x5a0;gMoveSearchCurrent=gMoveSearchState+0x28;gMoveSearchBuffer=1;gMoveSearchCount=0;
 } else {
 gMoveSearchWrite=gMoveSearchState+0x28;gMoveSearchCurrent=gMoveSearchState+0x5a0;gMoveSearchBuffer=0;gMoveSearchCount=0;
 }
 if(gMoveSearchCurrent[2]==0)break;
 while(gMoveSearchCurrent[2]!=0) {
 func_ov000_0218639c();gMoveSearchWrite[2]=0;gMoveSearchCurrent+=4;
 }
 }
 gMoveSearchState[0x24]=M2C_FIELD(*gCurrentMap,u16 *,0x5144);
 gMoveSearchState[0x25]=M2C_FIELD(*gCurrentMap,u16 *,0x5146);
}

#pragma opt_strength_reduction on
/* Prepare the AI's threat map for the unit record `unitRecord`: mark the enemy
 * units that can reach it, then rebuild the AI range layer around its tile. */
void MarkUnitThreatMap(void *unitRecord);

/* Whether the enemy unit is a worthwhile attack target for the AI's selected
 * ground unit: skip loaded units and units that have neither acted nor had a
 * move planned (bit 7 of the fuel byte); a unit whose capture completes this
 * turn, or the player's currently selected unit, always counts; otherwise only
 * indirect attackers that are not air kinds are considered. */
u8 IsAiAttackTarget(void *unit);

void func_ov000_02186a18(void);

/* Whether a unit of kind `unitKind` may enter map cell (x, y): the cell must be
 * on the map, hold no ally, and its terrain must be enterable by the kind's
 * movement type (a negative move cost means the terrain is impassable). */
s32 IsCellEnterableByUnitKind(s32 x, s32 y, s32 unitKind);

s32 CountAdjacentAccessibleCells(s32 x, s32 y);

