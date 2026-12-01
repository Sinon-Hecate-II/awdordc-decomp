/* Split from ov000_02188D64.c; original range 0x02189248–0x02189A08. */
#include "common.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"


/* Picks the carried unit the cursor's unit will command (a foot unit, else the
 * non-transport one), opens the action handler for that unit's action state,
 * then restores the carry order. */
void SelectCarriedUnitAction(void);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Finds the cheapest tile orthogonally adjacent to (x,y) that the current
 * player may enter: passable, usable terrain, and either empty or held by one
 * of the player's direct-combat units. Writes its x,y to out and returns 1, or
 * returns 0 when no such tile exists. */
s32 FindAdjacentPassableTile(s32 x,s32 y,s16 *out);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_ov000_02189248(u8 *arg0,s16 *out) {
extern void **gCurrentMap;
extern u8 *gAiCommandState;
extern u8 gUnitKindStats[];
s32 GetPlayerArmyVariant(s32); s32 ComputeUnitMoveRange(s32,s32,s32,s32);
void SelectMapLayer(void *); void BuildUnitMoveRange(void *);
s32 IsUnitProductionTerrain(s32); s32 IsAllyUnitAtCell(s16,s16);
s32 IsCurrentPlayerUnit(s16); s32 GetUnitAttackClass(s32);
register s32 sy,bestScore,score,y,x,bestCost;
s32 bestX,bestY,kind,terrain,attr;
volatile s32 id;
s8 *costRow;
u8 *selp;
void *map;
bestScore=0x7fff;
bestCost=bestScore;
score=ComputeUnitMoveRange((u32)(arg0[0]<<26)>>26,M2C_FIELD(gAiCommandState,u8*,0xc),M2C_FIELD(*gCurrentMap,u16*,0x52a4),GetPlayerArmyVariant(M2C_FIELD(*gCurrentMap,u16*,0x52a4)));
SelectMapLayer((u8*)*gCurrentMap+0x2338);
BuildUnitMoveRange(arg0);
SelectMapLayer((u8*)*gCurrentMap+0x1e30);
bestX=0x270f;
out[0]=0x270f;
y=0;
map=*gCurrentMap;
while(y<M2C_FIELD(map,u16*,0x5146)){
 x=0;
 if(x<M2C_FIELD(map,u16*,0x5144)){
  sy=(s16)y;
  do{
   costRow=M2C_FIELD((u8*)map+y*4,s8**,0x52e8);
   if(costRow[x]<0)goto nextTile;
   if(M2C_FIELD((u8*)map+x+M2C_FIELD((u8*)map+y*2,u16*,0x3758),s8*,0x2338)<0)goto nextTile;
   if(!IsUnitProductionTerrain(M2C_FIELD((u8*)map+x+M2C_FIELD((u8*)map+y*2,u16*,0x3758),u8*,0x1420)))goto nextTile;
   if(IsAllyUnitAtCell((s16)x,sy)){
    map=*gCurrentMap;
    id=M2C_FIELD((u8*)map+x,u8*,M2C_FIELD((u8*)map+y*2,u16*,0x3758));
    if(IsCurrentPlayerUnit(id)){
     map=*gCurrentMap;
     kind=(u32)(M2C_FIELD((u8*)map+id*14,u8*,0x59a4)<<26)>>26;
     if((gUnitKindStats[kind*112+19]&7)==0&&GetUnitAttackClass(kind)!=1){
      if(M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x]<=bestCost){
       bestY=sy;bestX=x;
       bestCost=M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x];
      }
     }
    }
   }else{
    map=*gCurrentMap;
    terrain=M2C_FIELD((u8*)map+x+M2C_FIELD((u8*)map+y*2,u16*,0x3758),u8*,0x1420)&0x1f;
    if(terrain==0x13||terrain==0x15){
     selp=M2C_FIELD(map,u8**,0x52d0);
     kind=(u32)(selp[0]<<26)>>26;
     if((s32)M2C_FIELD(gUnitKindStats+kind*112,u8*,0xe)>(s32)(((u32)(M2C_FIELD(selp,u8*,0xa)<<25)>>25))+0x14){
      if(M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x]<=bestScore){
       out[0]=(s16)x;out[1]=sy;
       bestScore=M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x];
      }
      goto nextTile;
     }
    }
    if(score+M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x]<=bestScore){
     out[0]=(s16)x;out[1]=sy;
     bestScore=score+M2C_FIELD((u8*)*gCurrentMap+y*4,s8**,0x52e8)[x];
    }
   }
  nextTile:
   x++;
   map=*gCurrentMap;
  }while(x<M2C_FIELD(map,u16*,0x5144));
 }
 y++;
}
if(out[0]==0x270f){
 if(bestY==0x270f)return 0;
}
out[0]=(s16)bestX;out[1]=(s16)bestY;
return 1;
}
#pragma opt_common_subs off
#pragma opt_strength_reduction on
void func_ov000_021895bc(void){
 extern void **gCurrentMap;extern u16 gPlayerUnitIdBase[];extern u8 gAiUnitLoadCounts[];extern u8 *gAiCommandState;
 void FloodFillUnitRange();void MarkAdjacentCells();s32 CanKindCarryKind();s32 Divide();s32 IsCurrentPlayerUnit(s16);s32 func_ov000_02189248(u8 *,s16 *);void SetMapCursor();void PlanMoveDestination();void ChooseCaptureDestination();
 s32 bestx,besty,best,index,offset,minx,maxy; s16 out[2];
 register s32 zero;register u8 *other;register s32 score,x;register u8 *unit;register s32 y,maxx;void *map,*tile;s32 n,dx,dy,dist,ux,uy;
 bestx=-1;besty=bestx;best=bestx+0x8000;
 unit=M2C_FIELD(*gCurrentMap,u8 **,0x52d0);
 FloodFillUnitRange(unit[1],unit[2],(u32)(unit[0]<<26)>>26,110,1);
 MarkAdjacentCells(111);
 map=*gCurrentMap;
 index=gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+1;
 if(index<gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+51){offset=index*14;do{
 unit=(u8 *)map+0x59a4+offset;
 n=(u32)(unit[0]<<26)>>26;if(!n)goto next;
 if(M2C_FIELD(unit,u16 *,4)&8)goto next;
 if(M2C_FIELD(M2C_FIELD(map+unit[2]*4,s8 **,0x52e8),s8 *,unit[1])<0)goto next;
 if(!CanKindCarryKind((u32)(M2C_FIELD(map,u8 **,0x52d0)[0]<<26)>>26,n))goto next;
 if((u32)(M2C_FIELD(unit,u16 *,8)<<16)>>30!=2)goto next;
 if(gAiUnitLoadCounts[index&63])goto next;
 if(!FindAdjacentPassableTile(unit[1],unit[2],out))goto next;
 score=(Divide(M2C_FIELD(M2C_FIELD(*gCurrentMap+out[1]*4,s8 **,0x52e8),s8 *,out[0]),gAiCommandState[5])+1)<<7;
 ux=unit[1];uy=unit[2];minx=ux-4;if(minx<0)minx=0;
 y=uy-4;if(y<0)y=0;
 map=*gCurrentMap;
 maxx=M2C_FIELD(map,u16 *,0x5144)-1;if(ux+4<maxx)maxx=ux+4;
 maxy=M2C_FIELD(map,u16 *,0x5146)-1;if(uy+4<maxy)maxy=uy+4;
 for(;y<=maxy;y++){
 x=minx;if(x<=maxx){do{
 dist=0;dist+=(unit[1]-x>0)?unit[1]-x:x-unit[1];dist+=(unit[2]-y>0)?unit[2]-y:y-unit[2];
 if(dist>=0&&dist<=4){
 map=*gCurrentMap;n=M2C_FIELD(map+y*2,u16 *,0x3758);tile=map+x+n;n=M2C_FIELD(map+x,u8 *,n);
 other=(u8 *)map+0x59a4+(s16)n*14;
 if(((u32)(other[0]<<26)>>26)&&IsCurrentPlayerUnit(M2C_FIELD(tile,u8 *,0x508))){
 if((u32)(M2C_FIELD(other,u16 *,8)<<16)>>30==2)score--;
 }
 }
 x++;}while(x<=maxx);}
 }
 if(best>=score){best=score;bestx=unit[1];besty=unit[2];}
 next:index++;offset+=14;map=*gCurrentMap;
 }while(index<gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+51); }
 if(bestx!=-1){
 unit=(u8 *)map+0x59a4+M2C_FIELD(map,u8 *,bestx+M2C_FIELD(map+besty*2,u16 *,0x3758))*14;
 if(func_ov000_02189248(unit,out)==1){
 map=*gCurrentMap;
 n=M2C_FIELD(map,u8 *,bestx+M2C_FIELD(map+besty*2,u16 *,0x3758));
 gAiUnitLoadCounts[n&63]++;
 ux=out[0];uy=out[1];map=*gCurrentMap;
 if(M2C_FIELD(map,u8 *,ux+M2C_FIELD(map+uy*2,u16 *,0x3758))==0&&M2C_FIELD(M2C_FIELD(map+uy*4,s8 **,0x52e8),s8 *,ux)<=gAiCommandState[5]){
 SetMapCursor(ux,uy,2,0,0);return;
 }
 PlanMoveDestination(ux,uy);return;
 }
 }
 ChooseCaptureDestination();
}
