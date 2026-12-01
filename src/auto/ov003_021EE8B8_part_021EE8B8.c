/* Split from ov003_021EE8B8.c; original range 0x021EE8B8–0x021EF1E8. */
#include "common.h"
static inline u32 Ov003PanelFlag(void *p) { return (u32)(M2C_FIELD(p,u8 *,0x39)<<31)>>31; }
static inline s8 Ov003PanelCount(void *p) { return M2C_FIELD(p,s8 *,4); }
static inline void Ov003PanelUpdate(void *p) { M2C_FIELD(M2C_FIELD(p,void **,0),void (**)(void *),0x1c)(p); }
static inline int Ov003PlayersReady(void) {
    int IsLinkSessionActive(void);
    u32 GetSessionPlayerMask(void);
    void *GetNetworkPlayerRecord(int);
    u32 mask;
    s8 i;
    void *p;
    if (!IsLinkSessionActive()) return 0;
    mask=GetSessionPlayerMask();
    for(i=0;i<4;i++) {
        if(mask & (1<<i)) {
            p=GetNetworkPlayerRecord(i);
            if(!p) return 0;
            if(!M2C_FIELD(p,s32 *,0x18)) return 0;
        }
    }
    return 1;
}
extern void ***gCur3DSpriteEngine;
extern u8 data_ov003_0220f89e[],gSpriteDesc64x32[];
void AddSprite(u16,u16,u16,void *,int);
void AddFaceSprite(s16,int,u16,int);
void Set3DSpriteSlideTargetAndStart(void *,s16,s32,s16,s32);
void SpriteCellListSetCellRect(void *,int,s16,s16,u16,u16);
u32 GetUnitSpriteWidth(void *);u32 GetUnitSpriteHeight(void *);
int IsLinkSessionActive(void);
s16 GetWaypointSlotX(u8);
int GetWaypointOptionCoId(u8);
int IsRectOnScreen(s16,int,int,int);
int IsCampaignMapListCategory(void);


#pragma opt_common_subs off
void WaypointPanel_LinkUpdate(void *arg0) {
#pragma opt_common_subs off

    s32 IsLinkSessionActive();
    s32 Link_ReceivePacket(M2C_UNK *, M2C_UNK);
    M2C_UNK Link_SendPacket(M2C_UNK *, M2C_UNK);
    M2C_UNK Show3DSprite(void *);
    M2C_UNK Hide3DSprite(void *);
    M2C_UNK Show3DSpriteSlide(s32);
    M2C_UNK Hide3DSpriteSlide(s32);
    M2C_UNK SetTextById(s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    s16 GetSpriteAnimValue(void *);
    
    s32 InRange(u8, M2C_UNK, M2C_UNK);
    s32 IsSessionHost();
    s32 IsSessionGuest();
    M2C_UNK SetWaypointListLayout(void *, M2C_UNK);

    s32 sp0[9];
    s32 temp_r3_2;
    s16 temp_r5_3;
    s32 spriteFlags;
    u32 rawFlags;
    void *temp_r4_7;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 flag;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r1;
    s32 var_r1_2;
    u8 temp_r0_3;
    u32 temp_r0;
    u32 temp_r0_4;
    void *temp_r4;
    u32 var_r6;
    u8 temp_r1;
    u8 temp_r7;
    u8 var_r4;
    void *temp_r0_2;
    void *temp_r1_2;
    register void *temp_r3;
    void *temp_r3_3;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    s32 temp_r4_8;
    void *temp_r6;
    void *temp_r6_2;

    void *GetLocalNetworkPlayerRecord(void);
    void *GetNetworkPlayerRecord(int);
    int GetLocalPlayerIdForOverlay(void);
    u32 GetSessionPlayerMask(void);
    void *packet;
    int local, enabled, ready, offset;
    void *range;
    u8 i, j, n, id;
    u8 playerCount;
    int player;
    s8 k, oldValue, newValue;
    int GetPlayerCoId(int);
    int GetPlayerCoIconIndex(u8);
    u32 mask;
    void *p, *q;
    int count;
    if (!IsLinkSessionActive()) return;
    if (!Link_ReceivePacket(sp0, 0x24)) return;
    packet=GetLocalNetworkPlayerRecord();
    if (!packet) return;
    local=GetLocalPlayerIdForOverlay();
    p=M2C_FIELD(arg0,void **,0x6c);
    count=M2C_FIELD(p,s8 *,4);
    enabled=(u32)(M2C_FIELD(arg0,u8 *,0x3a)<<31)>>31;
    i=0;
    if(count>0) do {
        id=M2C_FIELD(p+i,u8 *,0x74);
        if ((u8)(id==255)) id=M2C_FIELD(p,u8 *,0x74);
        q=GetNetworkPlayerRecord(id);
        if (!q) break;
        p=M2C_FIELD(arg0,void **,0x68)+i;
        n=M2C_FIELD(q,u32 *,0x18);
        if(M2C_FIELD(p,u8 *,0x7c)){
            if(!n){if(enabled)PlaySoundEffect(0x1000f);M2C_FIELD(p,u8 *,0x7c)=0;}
        } else if(n){if(enabled)PlaySoundEffect(0x1000d);M2C_FIELD(p,u8 *,0x7c)=1;}
        p=M2C_FIELD(arg0,void **,0x6c);i=(u8)(i+1);
    }while(i<M2C_FIELD(p,s8 *,4));
    if((u8)((((u32)M2C_FIELD(arg0,u8 *,0x39)<<28)>>30)==0)){
        p=M2C_FIELD(arg0,void **,0x6c);
        player=GetLocalPlayerIdForOverlay();
        playerCount=M2C_FIELD(p,u8 *,4);
        for(j=0;j<playerCount;j++)if(player==M2C_FIELD(p+j,u8 *,0x74)){player=(s8)j;goto foundPlayer;}
        player=-1;
foundPlayer:
        M2C_FIELD(sp0,u8 *,0xd)=M2C_FIELD(M2C_FIELD(arg0,void **,0x6c)+(u8)player,u8 *,0xa);
        if(IsSessionHost()){
            for(i=0;i<count;i=(u8)(i+1)){p=M2C_FIELD(arg0,void **,0x6c)+i;if((u8)(M2C_FIELD(p,u8 *,0x74)==255))M2C_FIELD((u8 *)sp0+i,u8 *,0x12)=M2C_FIELD(p,u8 *,0xa);}
            ready=Ov003PlayersReady();
            if(ready){
                flag=Ov003PanelFlag(arg0)==1?1:0;
                if(flag&255){Ov003PanelUpdate(arg0);return;}
                M2C_FIELD(sp0,u8 *,8)=1;
            }
        }
    }
    if((u8)((((u32)M2C_FIELD(arg0,u8 *,0x39)<<28)>>30)==1)){
        if(IsSessionHost()){
            p=M2C_FIELD(arg0,void **,0x58);if(!M2C_FIELD(p,u8 *,0x59))M2C_FIELD(p,u8 *,0x59)=1;
            for(i=0;i<count;i++)M2C_FIELD((u8 *)(u8 *)sp0+i,u8 *,0xe)=M2C_FIELD(M2C_FIELD(arg0,void **,0x6c)+i*0x18,s32 *,0x18);
        }
        if(!M2C_FIELD(packet,u8 *,8)){
            PlaySoundEffect(0x1000f);
            rawFlags=M2C_FIELD(arg0,u8 *,0x39)&~12;
            if((((u32)(u8)rawFlags<<28)>>30)==0)var_r0_4=1;else var_r0_4=0;
            M2C_FIELD(arg0,u8 *,0x39)=rawFlags;
            if((var_r0_4&255)&&IsSessionGuest()){Show3DSprite(M2C_FIELD(arg0,void **,0x58));Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(arg0,void **,0x64),s32 *,0));}
            temp_r4 = M2C_FIELD(arg0, void **, 0x64);
            temp_r7 = (u8) Ov003PanelCount(M2C_FIELD(arg0,void **,0x6c));
            if (IsLinkSessionActive() == 0) {
                var_r6 = 0;
                do {
                    if (var_r6 < (u32) temp_r7) {
                        Show3DSprite(M2C_FIELD((temp_r4 + (var_r6 * 4)), void **, 8));
                        Show3DSprite(M2C_FIELD((temp_r4 + (var_r6 * 4)), void **, 0x18));
                    }
                    var_r6 = (u32) (u8) (var_r6 + 1);
                } while (var_r6 < 4U);
            }
            temp_r4_2 = M2C_FIELD(arg0, void **, 0x48);
            M2C_FIELD(temp_r4_2, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_2);
            M2C_FIELD(temp_r4_2, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r4_2, s16 *, 0xC) = 0xC;
            M2C_FIELD(temp_r4_2, u16 *, 2) = (u16) M2C_FIELD(temp_r4_2, u16 *, 4);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0x50);
            M2C_FIELD(temp_r4_3, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_3);
            M2C_FIELD(temp_r4_3, s16 *, 0x10) = 0x100;
            M2C_FIELD(temp_r4_3, s16 *, 0xC) = 0xC;
            M2C_FIELD(temp_r4_3, u16 *, 2) = (u16) M2C_FIELD(temp_r4_3, u16 *, 4);
            temp_r4_4 = M2C_FIELD(arg0, void **, 0x4C);
            M2C_FIELD(temp_r4_4, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_4);
            M2C_FIELD(temp_r4_4, s16 *, 0x10) = 0xC0;
            M2C_FIELD(temp_r4_4, s16 *, 0xC) = 0xC;
            M2C_FIELD(temp_r4_4, u16 *, 2) = (u16) M2C_FIELD(temp_r4_4, u16 *, 4);
            if (((u32) (M2C_FIELD(arg0, u8 *, 0x39) << 0x1C) >> 0x1E) == 1) {
                var_r0_5 = 1;
            } else {
                var_r0_5 = 0;
            }
            if (var_r0_5 & 0xFF) {
                if (IsSessionGuest() != 0) {
                    Hide3DSprite(M2C_FIELD(arg0, void **, 0x58));
                    Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), s32 *, 0));
                }
                temp_r6 = M2C_FIELD(arg0, void **, 0x64);
                var_r4 = 0;
                do {
                    Hide3DSprite(M2C_FIELD((temp_r6 + (var_r4 * 4)), void **, 8));
                    Hide3DSprite(M2C_FIELD((temp_r6 + (var_r4 * 4)), void **, 0x18));
                    var_r4 += 1;
                } while ((u32) var_r4 < 4U);
                temp_r4_5 = M2C_FIELD(arg0, void **, 0x48);
                M2C_FIELD(temp_r4_5, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_5);
                M2C_FIELD(temp_r4_5, s16 *, 0x10) = -0x100;
                M2C_FIELD(temp_r4_5, s16 *, 0xC) = 0xC;
                M2C_FIELD(temp_r4_5, u16 *, 2) = (u16) M2C_FIELD(temp_r4_5, u16 *, 4);
                temp_r4_6 = M2C_FIELD(arg0, void **, 0x50);
                M2C_FIELD(temp_r4_6, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_6);
                M2C_FIELD(temp_r4_6, s16 *, 0x10) = 0;
                M2C_FIELD(temp_r4_6, s16 *, 0xC) = 0xC;
                M2C_FIELD(temp_r4_6, u16 *, 2) = (u16) M2C_FIELD(temp_r4_6, u16 *, 4);
                temp_r4_7 = M2C_FIELD(arg0, void **, 0x4C);
                M2C_FIELD(temp_r4_7, s16 *, 0xE) = GetSpriteAnimValue(temp_r4_7);
                M2C_FIELD(temp_r4_7, s16 *, 0x10) = 0x5E;
                M2C_FIELD(temp_r4_7, s16 *, 0xC) = 0xC;
                M2C_FIELD(temp_r4_7, u16 *, 2) = (u16) M2C_FIELD(temp_r4_7, u16 *, 4);
            }
            SetWaypointListLayout(M2C_FIELD(arg0, void **, 0x6C), 0);
            temp_r6_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), void **, 0xE0);
            temp_r4_8 = GetUnitSpriteHeight(temp_r6_2);
            temp_r3_2 = GetUnitSpriteWidth(temp_r6_2);
            temp_r5_3 = M2C_FIELD(temp_r6_2,s16 *,0x36);
            temp_r4_7 = (void *)(s32)M2C_FIELD(temp_r6_2,s16 *,0x34);
            temp_r3_2 = temp_r3_2 & 0x1ff;
            temp_r1_2 = M2C_FIELD(arg0, void **, 0x58);
            M2C_FIELD(temp_r1_2, s16 *, 0x34) = (s16)(s32)temp_r4_7;
            M2C_FIELD(temp_r1_2, s16 *, 0x36) = temp_r5_3;
            spriteFlags = M2C_FIELD(temp_r1_2,u32 *,0x40) & ~0x1ff;
            spriteFlags |= temp_r3_2;
            spriteFlags &= 0xfffc01ff;
            M2C_FIELD(temp_r1_2,u32 *,0x40) = spriteFlags | ((u32)(temp_r4_8 << 23)>>14);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s16 *, 0x34) = GetWaypointSlotX(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7));
            if (((u32) (M2C_FIELD(arg0, u8 *, 0x3A) << 0x1F) >> 0x1F) != 0) {
                temp_r0_3 = (u8) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), void **, 0xE0), u16 *, 0x2E);
                if (InRange((u8) temp_r0_3, 0, 3) != 0) {
                    SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000011);
                } else if (InRange((u8) temp_r0_3, 4, 7) != 0) {
                    SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000012);
                } else if (InRange((u8) temp_r0_3, 8, 0x14) != 0) {
                    SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000011);
                } else if (InRange((u8) temp_r0_3, 0x15, 0x18) != 0) {
                    SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000010);
                } else if ((u8) temp_r0_3 == 0x19) {
                    temp_r0_4 = (u32) (M2C_FIELD(arg0, u8 *, 0x39) << 0x1C) >> 0x1E;
                    if (temp_r0_4 == 0) {
                        var_r1_2 = 1;
                    } else {
                        var_r1_2 = 0;
                    }
                    if (var_r1_2 & 0xFF) {
                        SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000016);
                    } else {
                        if (temp_r0_4 == 1) {
                            var_r0_6 = 1;
                        } else {
                            var_r0_6 = 0;
                        }
                        if (var_r0_6 & 0xFF) {
                            SetTextById(M2C_FIELD(arg0, s32 *, 0x54), 0x47000017);
                        }
                    }
                }
            }
            Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(arg0,void **,0x64),s32 *,4));
            M2C_FIELD(M2C_FIELD(arg0,void **,0x58),u8 *,0x59)=1;
            if(IsSessionGuest())Show3DSprite(M2C_FIELD(M2C_FIELD(arg0,void **,0x64),void **,0));
            Link_SendPacket(sp0,0x24);return;
        }
    }
    Link_SendPacket(sp0,0x24);
    for(i=0;i<count;i++){
        if(IsSessionGuest()){
            offset=i*0x18;p=M2C_FIELD(arg0,void **,0x6c)+offset;n=M2C_FIELD((u8 *)packet+i,u8 *,0xe);
            if((u8)M2C_FIELD(p,s32 *,0x18)!=n){
                PlaySoundEffect(0x10011);
                q=M2C_FIELD(arg0,void **,0x6c);p=q+i*0x18;M2C_FIELD(p,s32 *,0x18)=n;
                if(M2C_FIELD(p,u8 *,0x28)){
                    if(M2C_FIELD(p,s32 *,0x18)>M2C_FIELD(p,s32 *,0x1c))do {range=q+offset;ready=M2C_FIELD(range,s32 *,0x18)-(M2C_FIELD(range,s32 *,0x1c)-M2C_FIELD(range,s32 *,0x20)+1);M2C_FIELD(range,s32 *,0x18)=ready;}while(ready>M2C_FIELD(range,s32 *,0x1c));
                    if(M2C_FIELD(p,s32 *,0x18)<M2C_FIELD(p,s32 *,0x20))do {range=q+offset;ready=M2C_FIELD(range,s32 *,0x18)+(M2C_FIELD(range,s32 *,0x1c)-M2C_FIELD(range,s32 *,0x20)+1);M2C_FIELD(range,s32 *,0x18)=ready;}while(ready<M2C_FIELD(range,s32 *,0x20));
                }else{
                    if(M2C_FIELD(p,s32 *,0x18)>M2C_FIELD(p,s32 *,0x1c))ready=M2C_FIELD(p,s32 *,0x1c);
                    else if(M2C_FIELD(p,s32 *,0x18)<M2C_FIELD(p,s32 *,0x20))ready=M2C_FIELD(p,s32 *,0x20);
                    else ready=M2C_FIELD(p,s32 *,0x18);
                    M2C_FIELD(p,s32 *,0x18)=ready;
                }
            }
        }
        p=M2C_FIELD(arg0,void **,0x6c);
        if(local==M2C_FIELD(p+i,u8 *,0x74))continue;
        if(IsSessionHost()){
            p=M2C_FIELD(arg0,void **,0x6c);
            if((u8)(M2C_FIELD(p+i,u8 *,0x74)==255))continue;
        }
        p=M2C_FIELD(arg0,void **,0x6c)+i;
        id=M2C_FIELD(p,u8 *,0x74);
        oldValue=M2C_FIELD(p,s8 *,0xa);
        if(!(u8)(id==255)){
            q=GetNetworkPlayerRecord(id);
            if(q)newValue=M2C_FIELD(q,s8 *,0xd);
            else newValue=GetPlayerCoIconIndex((u8)GetPlayerCoId(i+1));
        }else{
            q=GetLocalNetworkPlayerRecord();
            if(q)newValue=M2C_FIELD(q+i,s8 *,0x12);
            else newValue=GetPlayerCoIconIndex((u8)GetPlayerCoId(i+1));
        }
        if(oldValue!=newValue){
            PlaySoundEffect(0x10011);
            p=M2C_FIELD(arg0,void **,0x6c)+i;
            M2C_FIELD(p,u8 *,0xa)=(u8)newValue;
            M2C_FIELD(arg0,u8 *,0x3a)|=8;
            if(i==M2C_FIELD(M2C_FIELD(arg0,void **,0x6c),u8 *,7)){
                p=M2C_FIELD(arg0,void **,0x40);
                M2C_FIELD(p,u8 *,0x10)=i;
                M2C_FIELD(p,u8 *,0x11)=(u8)newValue;
            }
        }
    }
#pragma opt_common_subs reset
}
#pragma opt_common_subs reset
/* Tick of the scene object's sprite-resume delay: once the object has held for
 * 12 frames, resume its sprite animation, then keep counting the frames. */
void Ov003_TickSpriteResumeDelay(void *object);

#pragma opt_strength_reduction off
void func_ov003_021ef210(void *arg0, u32 arg1, s32 arg2, s32 arg3);
