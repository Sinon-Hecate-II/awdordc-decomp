/* Split from ov000_0218D908.c; original range 0x0218DDA4–0x0218E340. */
#include "common.h"
#include "battle_map.h"
typedef struct {u8 pad[0x58];u16 row;} ScanRow;
static inline s32 ScanUnitIndex(u8 *unit,u8 *map){if(unit==0)return 0;return (s32)(unit-(map+0x59a4))/14;}
static inline s32 ScanAdjacentCount(u8 *unit){
extern void **gCurrentMap;s32 ex,ey,xmin,ymin,xmax,ymax,nx,ny,d,count=0;s32 zero=0;void **owner;u8 *map,*other;u32 index;
ex=unit[1];ey=unit[2];xmin=ex-1;if(xmin<0)xmin=0;ymin=ey-1;if(ymin<0)ymin=0;
owner=gCurrentMap;map=*owner;
xmax=M2C_FIELD(map,u16 *,0x5144)-1;if(ex+1<xmax)xmax=ex+1;
ymax=M2C_FIELD(map,u16 *,0x5146)-1;if(ey+1<ymax)ymax=ey+1;
for(ny=ymin;ny<=ymax;ny++)for(nx=xmin;nx<=xmax;nx++){
d=zero;if(ex-nx>0)d+=ex-nx;else d+=nx-ex;if(ey-ny>0)d+=ey-ny;else d+=ny-ey;
if(d<1||d>1)continue;
map=*owner;if(M2C_FIELD(M2C_FIELD(map+ny*4,s8 **,0x52e8),s8 *,nx)<0)continue;
index=M2C_FIELD(map+M2C_FIELD(map+ny*2,u16 *,0x3758)+nx,u8 *,0);
other=map+0x59a4+index*14;
if(((u32)(other[0]<<26)>>26)!=0&&(M2C_FIELD(other,u16 *,4)&1))continue;
count++;
}return count;
}
static inline u16 ScanHeight(void *p){return M2C_FIELD(p,u16 *,0x5146);}

#pragma opt_strength_reduction off
/* Chooses a reachable recovery destination, preferring a suitable transport or a low-score tile. */
void func_ov000_0218d908(void);
#pragma opt_loop_invariants off
void func_ov000_0218dda4(void) {
    M2C_UNK BuildUnitMoveRange(s32);
    M2C_UNK SetMapCursor(s16, s16, M2C_UNK, u8, s32);
    s32 SelectAreaEffectTargetForMode(s16 *, u16, M2C_UNK, M2C_UNK);
    extern void **gCurrentMap;
    void **owner;
    s16 pos[2];
    s32 var_r3;
    s32 var_r2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s8 *temp_r8;
    s8 *var_lr;
    s8 temp_r0_2;
    u16 temp_ip;
    void *temp_r7;
    void *temp_r0;

    var_r5 = -1;
    var_r4 = -1;
    var_r6 = -1;
    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, s32 *, 0x52D0));
    var_r3 = 0;
    owner=gCurrentMap;
    temp_r7 = *owner;
    if (((volatile u16 *)((u8 *)temp_r7 + 0x5100))[0x23] != 0) {
        temp_ip = M2C_FIELD(temp_r7, u16 *, 0x5144);
        do {
            var_r2 = 0;
            if (temp_ip != 0) {
                temp_r8 = M2C_FIELD((temp_r7 + ((u32)var_r3 << 2)), s8 **, 0x52E8);
                var_lr = temp_r8;
                do {
                    if ((s32) *var_lr >= 0) {
                        temp_r0 = temp_r7 + ((ScanRow *)(temp_r7 + ((u32)var_r3 << 1) + 0x3700))->row + var_r2;
                        if (((M2C_FIELD(temp_r0, u8 *, 0x1420) & 0x1F) == 0x18) && (M2C_FIELD(temp_r0, u8 *, 0) == 0)) {
                            temp_r0_2 = *(temp_r8 + var_r2);
                            if ((s32) temp_r0_2 > var_r6) {
                                var_r4 = var_r2;
                                var_r5 = var_r3;
                                var_r6 = (s32) temp_r0_2;
                            }
                        }
                    }
                    var_r2 += 1;
                    var_lr += 1;
                } while (var_r2 < (s32) temp_ip);
            }
            } while (++var_r3 < (s32) ((volatile u16 *)((u8 *)temp_r7 + 0x5100))[0x23]);
    }
    if (var_r6 == -1) {
        return;
    }
    pos[0] = (s16) var_r4;
    pos[1] = (s16) var_r5;
    if (SelectAreaEffectTargetForMode(pos, M2C_FIELD(*owner, u16 *, 0x52A4), 1, 0) != 1) {
        return;
    }
    SetMapCursor((s16) var_r4, (s16) var_r5, 0x13, (u8) pos[0], (s32) (u8) pos[1]);
}
void func_ov000_0218df00(void){
#pragma opt_strength_reduction off

M2C_UNK BuildUnitMoveRange(s32);void MarkAdjacentCells(s8);s32 GetUnitAttackClass(s32);s32 AreUnitIdsOnSameTeam(s32,s32);s32 IsCellVisibleToCurrentTeam(s16,s16);s32 FindBestAdjacentTile(s32,s32,s16 *);s32 GetAiTargetScore(s32,void *);s32 HasBetterAttackerNearby(void *);s32 SetMapCursor(s16,s16,s32,u8,s32);
extern void **gCurrentMap;extern void *gAiCommandState;
s32 bestY,bestX,bestScore,score,temp,y,x; s32 count,index;u8 *map,*unit,*selected;s16 position[2];
bestY=-1;bestScore=0;bestX=-1;temp=0;
map=*gCurrentMap;selected=M2C_FIELD(map,u8 **,0x52d0);
if(GetUnitAttackClass((u32)(selected[0]<<26)>>26))return;
BuildUnitMoveRange(M2C_FIELD(*gCurrentMap,s32 *,0x52d0));MarkAdjacentCells(111);
map=*gCurrentMap;
for(y=0;y<M2C_FIELD(map,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD(map,u16 *,0x5144);){
if(M2C_FIELD(M2C_FIELD(map+y*4,s8 **,0x52e8),s8 *,x)<0)goto next_cell;
index=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0);
unit=map+0x59a4+(s16)index*(s16)14;
if(((u32)(unit[0]<<26)>>26)==0)goto next_cell;
if(AreUnitIdsOnSameTeam(M2C_FIELD(map,u8 *,0x52d4),unit?(s32)(unit-(map+0x59a4))/14:0)==1)goto next_cell;
if(!IsCellVisibleToCurrentTeam(x,y))goto next_cell;
if(!FindBestAdjacentTile(x,y,position))goto next_cell;
map=*gCurrentMap;index=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0);
score=GetAiTargetScore(index|0x10000,position);
if(!score||score<bestScore)goto next_cell;
if(HasBetterAttackerNearby(unit)==1){count=ScanAdjacentCount(unit);if(count<=1)goto next_cell;}
bestScore=score;bestY=position[0];bestX=position[1];map=*gCurrentMap;
temp=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0);
next_cell:x++;map=*gCurrentMap;
}
}
if(!bestScore)return;
M2C_FIELD(gAiCommandState,u8 *,7)&=~2;
map=*gCurrentMap;selected=M2C_FIELD(map,u8 **,0x52d0);M2C_FIELD(selected,u16 *,8)&=~0x3000;
SetMapCursor((s16)bestY,(s16)bestX,4,(u8)temp,0);

#pragma opt_strength_reduction reset
}

#pragma push
#pragma opt_propagation off
/* Chooses which friendly unit a damaged acting unit should join with: scans the
 * current player's units for a same-kind, same-owner one it can merge with,
 * scores the merge by the two units' combined health, and points the map cursor
 * at the best candidate with the join action. */
void SelectJoinTarget(void);
#pragma pop
