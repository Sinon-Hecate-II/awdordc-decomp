/* Split from ov000_021A2100.c; original range 0x021A2DB8–0x021A2FE8. */
#include "common.h"
extern void **gCurrentMap;
extern u8 *gAiState;
extern u8 gAiTargetCandidates;
extern s8 gProductionSiteTerrain[], gTerrainPropertyType[], gAiRangeLayer[];
extern u16 gPlayerUnitIdBase[];
extern u8 data_ov000_021df590[], data_ov000_021df594[];
extern u8 gAiCommand[];

/* Among candidate entries, return index of the one with highest score that is visible/passable. */
s16 func_ov000_021a2100(s32 areaX, s32 areaY);

s32 func_ov000_021a21f8(s32 arg0);

#pragma opt_propagation off
/* Plan a special-unit action if no conflicting units exist, a target is available, and the player can afford it. */
s32 func_ov000_021a2db8(void) {
 void FloodFillUnitRange(s32,s32,s32,s32,s32);
 s32 PlayerHasHq(u16); s32 GetUnitBuildCost(u16,u8);
 s32 CanReachOwnedBase(s32,s32,s32);
 void CommitAiAction(s32); s32 FindBaseTargetCandidate(void);
 extern void **gCurrentMap; extern u16 gPlayerUnitIdBase[];
 extern void *gAiCommandState; extern u8 gAiCommand[];
 s32 unitIndex,choice; u32 unitKind; u8 *unit; void *map; void *lastMap; u16 player;
 if(!PlayerHasHq(M2C_FIELD(*gCurrentMap,u16 *,0x52a4)))return 0;
 map=*gCurrentMap;
 unitIndex=gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+1;
 if(unitIndex<gPlayerUnitIdBase[M2C_FIELD(map,u16 *,0x52a4)]+51){
 unit=map+0x59a4+unitIndex*14;
 do{
 unitKind=(u32)(unit[0]<<26)>>26;
 if(unitKind==0)goto nextUnit;
 if(unitKind!=9 && unitKind!=7 && unitKind!=6)goto nextUnit;
 {
 if(((u32)(unit[11]<<28)>>28)==5)return 0;
 }
 nextUnit:unitIndex++;unit+=14;
 }while(unitIndex<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,0x52a4)]+51);
 }
 unit=map+0x67a4+M2C_FIELD(*gCurrentMap,u16 *,0x52a4)*140;
 if(CanReachOwnedBase(unit[43]&127,unit[44]&127,4)!=0 && (s32)M2C_FIELD(*gCurrentMap,u16 *,0x52a2)<10)return 0;
 map=*gCurrentMap;unit=map+0x67a4+M2C_FIELD(map,u16 *,0x52a4)*140;
 FloodFillUnitRange(unit[43]&127,unit[44]&127,7,110,0);
 choice=FindBaseTargetCandidate();if(choice==-1)return 0;
 if(((u32)(M2C_FIELD(gAiCommandState,u16 *,10)<<23)>>29)&2)gAiCommand[6]=6;
 else gAiCommand[6]=7;
 lastMap=*gCurrentMap;player=M2C_FIELD(lastMap,u16 *,0x52a4);
 if(GetUnitBuildCost(player,gAiCommand[6])*10>M2C_FIELD(lastMap+player*140,s32 *,0x67a4))return 0;
 CommitAiAction(choice);return 1;
}
