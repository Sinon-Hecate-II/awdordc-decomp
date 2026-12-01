/* Split from ov003_021EE8B8.c; original range 0x021EF1E8–0x021EF210. */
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
void WaypointPanel_LinkUpdate(void *arg0);
#pragma opt_common_subs reset
/* Tick of the scene object's sprite-resume delay: once the object has held for
 * 12 frames, resume its sprite animation, then keep counting the frames. */
void Ov003_TickSpriteResumeDelay(void *object) {
    void Sprite_ResumeAnimation(void *);
    if (M2C_FIELD(object, u8 *, 0x38) == 12) {
        Sprite_ResumeAnimation(object);
    }
    M2C_FIELD(object, u8 *, 0x38)++;
}

#pragma opt_strength_reduction off
void func_ov003_021ef210(void *arg0, u32 arg1, s32 arg2, s32 arg3);
