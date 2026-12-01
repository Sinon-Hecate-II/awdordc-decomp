/* Split from ov000_021A7610.c; original range 0x021A7610–0x021A7E98. */
#include "common.h"
#include "ov000_ai.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"
#include "ov000_unit_entry.h"
#pragma optimization_level 0
static inline s32 AiWeightedCount(s32 value,s32 kind) { extern u16 gAiFriendlyKindHealth[]; return gAiFriendlyKindHealth[kind]*value; }
#pragma optimization_level reset
#pragma optimization_level 0
static inline s32 AiProduct(s32 factor, s32 value) { return factor * value; }
#pragma optimization_level reset
#pragma optimization_level 0
static inline s32 AiScale(s32 value,s32 kind) {
 extern u16 gAiFriendlyKindHealth[];
 s32 ScaleAiDamageByRange(s32,s32,s32);
 value=AiProduct(gAiFriendlyKindHealth[kind],value);
 return ScaleAiDamageByRange(value,kind,0);
}
#pragma optimization_level reset
#pragma push
#pragma optimization_level 0
static inline s32 AiBoundMin(s32 a,s32 b) { if(a<b)return a;return b; }
static inline s32 AiPointDistance(s32 x,s32 y,s32 x2,s32 y2) {
s32 d=0;
s32 dx=x2-x,dy=y2-y;
if(dx<=0)dx=x-x2;
if(dy<=0)dy=y-y2;
d+=dx;d+=dy;
return d;
}
#pragma pop
typedef struct { s32 money; s32 unk4; s32 income; u8 pad[128]; } AiPlayer;

void RecountAiUnitKindHealth(void) {
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    extern void **gCurrentMap;
    extern u16 gAiEnemyKindHealth[];
    extern u16 gAiFriendlyKindHealth[];
    extern u16 gPlayerUnitIdBase[];
    void func_ov000_021a7610(void);

    register s32 r5 asm("r5");

    for (r5 = 0; r5 < 0x1B; r5++) {
        gAiEnemyKindHealth[r5] = 0;
        gAiFriendlyKindHealth[r5] = gAiEnemyKindHealth[r5];
    }

    for (r5 = 1; r5 < 5; r5++) {
        u16 field;
        s32 start;
        register s32 limit;
        register s32 inner;
        u8 *p;
        void *map;

        if (!IsPlayerActive(r5)) {
            continue;
        }
        map = *gCurrentMap;
        field = *(u16 *)((u8 *)*gCurrentMap + 0x52A4);
        if (IsSameTeam(field, r5) == 1) {
            start = gPlayerUnitIdBase[r5] + 1;
            limit = gPlayerUnitIdBase[r5] + 0x33;
            for (inner = start; inner < limit; inner++) {
                u32 kind, value;
                p = (u8 *)*gCurrentMap + 0x59A4 + inner * 0xE;
                kind = (u32)p[0] << 26;
kind >>= 26;
                if (kind == 0) {
                    continue;
                }
                if ((((unsigned int)p[0x0B]) << 24) >> 31) {
                    continue;
                }
                value = (u32)*(u16 *)(p + 6) << 25;
gAiFriendlyKindHealth[kind] += value >> 25;
            }
        } else {
            start = gPlayerUnitIdBase[r5] + 1;
            limit = gPlayerUnitIdBase[r5] + 0x33;
            for (inner = start; inner < limit; inner++) {
                u32 kind, value;
                p = (u8 *)*gCurrentMap + 0x59A4 + inner * 0xE;
                kind = (u32)p[0] << 26;
kind >>= 26;
                if (kind == 0) {
                    continue;
                }
                value = (u32)*(u16 *)(p + 6) << 25;
gAiEnemyKindHealth[kind] += value >> 25;
            }
        }
    }
    func_ov000_021a7610();
}

/* Whether the AI should build a Carrier (unit kind 21): the player must be able
 * to afford one while a funds shortfall is being reserved, the kind must be
 * buildable this turn and the player must not already have one.  When it should,
 * the nearest target candidate is returned, otherwise -1. */
s32 FindCarrierTargetCandidate(s32 reserveFunds);

s32 SelectScoredUnitForTarget(s32 arg0);

/* Picks the best affordable unit kind to build against one AI target candidate:
 * scans the per-kind scores, rejects unaffordable kinds, then retries once with
 * the affordable half of the army's income; on success records the kind in
 * gAiCommand and returns the candidate index, otherwise -1. */
s32 SelectUnitForTargetCandidate(s32 candidateIndex);
void func_ov000_021a7610(void) {
u8 func_ov000_021a7348(void); s32 GetUnitThreatClass(u8); s32 func_ov000_021a72c0(s32);
s32 GetSubmergedAttackDamage(s32,s32,s32); s32 GetAttackDamage(s32,s32,s32);
s32 ScaleAiDamageByRange(s32,s32,s32); s32 Divide(s32,s32);
s32 func_ov000_021a7084(u8,u8); s32 CountPlayerUnitsOfKindNotInAiState(s32,s32); s32 GetUnitBuildCost(u16,s32);
extern u8 *gAiState; extern u32 gUnitKindScores[27];
extern u16 gAiEnemyKindHealth[27],gAiFriendlyKindHealth[27]; extern u8 *gAiCommandState;
extern u8 data_ov000_021df598[]; extern u8 gUnitKindStats[]; extern void **gCurrentMap;
s32 values[9]; s32 minimum;
s32 b,a,i,j,k,t,v;
s32 kind;
gAiState[6]=func_ov000_021a7348();
for(a=0;a<27;a++)gUnitKindScores[a]=0;
for(b=0;b<9;b++)values[b]=0;
for(i=1;i<27;i++){j=GetUnitThreatClass((u8)i);if(j!=10)values[j]+=gAiEnemyKindHealth[i];}
t=(u32)(M2C_FIELD(gAiCommandState,u16*,10)<<29)>>29;
if((t&4) && !(t&2))values[7]*=2;
for(kind=1;kind<27;kind++){
if(!func_ov000_021a72c0((u8)kind))continue;
for(j=0;j<9;j++){
if(values[j]==0)continue;
if(data_ov000_021df598[j]==22)v=GetSubmergedAttackDamage(kind,data_ov000_021df598[j],0);
else v=GetAttackDamage(kind,data_ov000_021df598[j],0);
v=ScaleAiDamageByRange(AiProduct(v,gAiFriendlyKindHealth[kind]),kind,0);
if(gUnitKindStats[data_ov000_021df598[j]*112+19]&16){
if(kind==6 && (gAiState[6]==2 || gAiState[6]==4))v>>=1;
if(kind==23 && (gAiState[6]==1 || gAiState[6]==3))v>>=1;
}
values[j]-=Divide(v,100);
}
}
for(j=0;j<9;j++)if(values[j]>0)goto positive;
goto nonpositive;
positive: {
for(i=1;i<27;i++){
if(!func_ov000_021a72c0((u8)i))continue;
if(i==6 && !(((u32)(M2C_FIELD(gAiCommandState,u16*,10)<<29)>>29)&10))continue;
for(j=0;j<9;j++)if(values[j]>0)gUnitKindScores[i]+=AiProduct(func_ov000_021a7084((u8)i,data_ov000_021df598[j]),values[j]);
for(k=0;k<CountPlayerUnitsOfKindNotInAiState(i,5);k++)gUnitKindScores[i]-=(u32)gUnitKindScores[i]>>3;
}
return;
}
nonpositive:
minimum=0;for(j=0;j<9;j++)if(minimum>values[j])minimum=values[j];
if(minimum!=0){
for(i=1;i<27;i++){
if(!func_ov000_021a72c0((u8)i))continue;
if(i==6 && !(((u32)(M2C_FIELD(gAiCommandState,u16*,10)<<29)>>29)&10))continue;
for(j=0;j<9;j++)if(values[j]!=0)gUnitKindScores[i]+=AiProduct(func_ov000_021a7084((u8)i,data_ov000_021df598[j]),(values[j]-(minimum-1)));
for(k=0;k<CountPlayerUnitsOfKindNotInAiState(i,5);k++)gUnitKindScores[i]-=(u32)gUnitKindScores[i]>>2;
}
return;
}
for(i=1;i<27;i++){
if(!func_ov000_021a72c0((u8)i))continue;
if(i==6 && !(((u32)(M2C_FIELD(gAiCommandState,u16*,10)<<29)>>29)&10))continue;
if(!GetAttackDamage(i,1,0))continue;
gUnitKindScores[i]=GetUnitBuildCost(M2C_FIELD(*gCurrentMap,u16*,0x52a4),i);
for(k=0;k<CountPlayerUnitsOfKindNotInAiState(i,5);k++)gUnitKindScores[i]-=(u32)gUnitKindScores[i]>>2;
}
}

#pragma push
#pragma opt_strength_reduction off
void ScoreUnitKindsForTargetCandidate(s32 index) {
extern u16 gAiEnemyKindHealth[],gAiFriendlyKindHealth[];
extern u8 *gAiSettings;
extern u8 gAiTargetCandidates[],gAiTargetCandidateYs[],gUnitKindStats[];
extern void **gCurrentMap;
void FloodFillUnitRange(s32,s32,s32,s32,s32); s32 IsUnitOnCurrentTeam(s32); void func_ov000_021a7610(void);
s32 minx,maxy,r,cx,cy; s32 maxx,y,x,i,off,miny; u8 *unit,*map,*entry;
for(i=0;i<27;i++) {gAiEnemyKindHealth[i]=0;gAiFriendlyKindHealth[i]=gAiEnemyKindHealth[i];}
off=index*12;
FloodFillUnitRange(gAiTargetCandidates[off],gAiTargetCandidateYs[off],7,gAiSettings[16],0);
cx=gAiTargetCandidates[off]; cy=gAiTargetCandidateYs[off]; r=gAiSettings[16];
minx=cx-r; if(minx<0)minx=0;
miny=cy-r; if(miny<0)miny=0;
map=*gCurrentMap;
maxx=AiBoundMin(r+cx,*(u16 *)(map+0x5144)-1);
maxy=AiBoundMin(r+cy,*(u16 *)(map+0x5146)-1);
entry=gAiTargetCandidates+off;
for(y=miny;y<=maxy;y++)for(x=minx;x<=maxx;x++){
s32 d=AiPointDistance(x,y,entry[0],entry[1]);
if(d<0||d>gAiSettings[16])continue;
map=*gCurrentMap;
i=map[*(u16 *)(map+0x3758+y*2)+x]; if(!i)continue;
unit=map+0x59a4+i*14;
if((gUnitKindStats[(((u32)(unit[0]<<26)>>26))*112+19]&7)&&((s8 **)(map+0x52e8))[y][x]<0)continue;
if(IsUnitOnCurrentTeam(i)==1)gAiFriendlyKindHealth[((u32)(unit[0]<<26)>>26)]+=((u32)(*(u16 *)(unit+6)<<25)>>25);
else gAiEnemyKindHealth[((u32)(unit[0]<<26)>>26)]+=((u32)(*(u16 *)(unit+6)<<25)>>25);
}
func_ov000_021a7610();
}
#pragma pop
