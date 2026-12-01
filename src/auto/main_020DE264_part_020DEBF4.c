/* Split from main_020DE264.c; original range 0x020DEBF4–0x020DF1D0. */
#include "common.h"
typedef struct SetupSprite {
 u8 pad[0x40];
 unsigned field0:18;
 unsigned frame:8;
 unsigned field26:6;
 u8 pad44[0x15];
 u8 baseFrame:4;
 u8 alternate:1;
 u8 otherFlags:3;
} SetupSprite;
static inline u8 SetupIsActive(void *p) { return ((SetupSprite*)p)->baseFrame + 2 != (u16)((SetupSprite*)p)->frame; }
static inline void SetupSetFrame(void *p,u16 frame,s8 timer) { ((SetupSprite*)p)->frame=frame; M2C_FIELD(p,s8 *,0x5a)=timer; }
static inline s32 GetSetupCode(void *p) {
    s32 result=-1;
    switch(M2C_FIELD(p,s32 *,0x34)) {
    case 0:
        switch(M2C_FIELD(p,s32 *,0x38)) {case 1: result=2; break; default: result=4; break;}
        break;
    case 1: case 2: result=2; break;
    }
    return result;
}

#pragma opt_strength_reduction off
/* Sets up a scene/screen object: switches in the main sprite engine, loads the
 * palette and background chosen by GetSetupCode, sets the setup sprite's frame,
 * then registers the scene's per-variant update callback with overlay 10. */
M2C_UNK SetupScene(M2C_UNK setup, M2C_UNK mode);

/* Per-frame wait for a joining peer (playerId's server entry) whose GameSpy
 * skill rating is close enough to the local player's: -1 while it is not, with
 * the tolerance widened by RATING_TOLERANCE_STEP each update, then the match
 * quality, which falls by one point per rating point of difference. */
s32 GetPeerRatingMatchQuality(s32 playerId, void *scene);

/* Per-frame matchmaking wait: -1 until the local player is online and the
 * browsed server reports user_param 1; then read its rating (defaulting to
 * RATING_DEFAULT) and return the maximum match quality. */
s32 WaitForBrowsedSession(M2C_UNK playerId);

/* Empty ov010 match-event callback: SetupScene registers it through
 * Ov010_SetMatchEventCallback, and this matchmaking screen ignores the event. */
void MatchEventNoOpCallback(void);

/* Prepares the 3D matching scene: switches in the main sprite engine, loads the
 * matching archive and the 2P/4P background chosen by GetSetupCode, resets the
 * menu sprites, then registers the scene's ov010 update callbacks. */
M2C_UNK SetupMatchScene(M2C_UNK setup, M2C_UNK side);

/* Matchmaking scene's peer event callback: on a clean close (status 0, closed
 * nonzero) flag the scene (+0x48 bit 8) so its update closes the window and shows
 * the failure message. */
void MatchScenePeerClosedCallback(s32 status, s32 closed, void *scene);

/* Per-frame matchmaking wait for the 1v1 match scene: -1 until the local player
 * is online; then reads the opponent's skill rating (default RATING_DEFAULT) and
 * reports the maximum match quality. */
s32 WaitForMatchSession(M2C_UNK playerId);

#pragma opt_strength_reduction on
/* Set up the 3D matching/unit scene: switch in the main sprite engine, load
 * the matching archive and the background for the player count, reset the
 * menu sprites, then start the ov010 scene either by its screen code or by
 * the unit selected in the menu. */
void SetupMatchingUnitScene(M2C_UNK setup, M2C_UNK side);
#pragma opt_strength_reduction off
/* Match event callback of the matching/unit scene: when a peer has closed the
 * connection and the match target was not cleared, flag the scene (+0x48 bit 8)
 * so its update closes the window and shows the failure message. */
void MatchingUnitSceneCallback(s32 status, s32 closed, s32 targetCleared, s32 serving, s32 slot, void *scene);

/* Scene entry point: sets up the unit-preview scene for side 0 on the given
 * menu work object. */
void SetupUnitPreviewSceneSide0(M2C_UNK menu);

/* Thunk that prepares the ov009 3D unit preview menu for side 1, the
 * other-player/link view. */
void SetupUnitPreviewSceneSide1(M2C_UNK menu);

/* Set up the online scene for side 0 (see SetupScene). */
void SetupSceneSide0(M2C_UNK setup);

/* Scene entry point: sets up the scene for side 1 on the given work object. */
void SetupSceneSide1(M2C_UNK setup);

/* Set up the 1v1 match scene for side 0 (see SetupMatchScene). */
void SetupMatchSceneSide0(M2C_UNK setup);

/* Set up the 1v1 match scene for side 1 (see SetupMatchScene). */
void SetupMatchSceneSide1(M2C_UNK setup);

/* Scene entry point: sets up the matching unit scene for side 0 on the given
 * menu work object. */
void SetupMatchingUnitSceneSide0(M2C_UNK menu);

/* Scene entry point: sets up the matching unit scene for side 1 on the given
 * menu work object. */
void SetupMatchingUnitSceneSide1(M2C_UNK menu);

#pragma opt_strength_reduction off
void LinkLobbyMenuUpdate(void *self){void MenuSpriteUpdate(void*);
 int FindTextLayer(void);
 void StartWindowClose(void);
void *CreateTextLayer(void*);
void RenderTextLayerMessage(void*,int,int,u32);
void DisableMapConfirm(void);
void Sprite_ResumeAnimation(void*);
void PlaySoundEffect(u32);
u32 GetActivePlayerMask(void);
u32 CountBits(void);
u32 GetLinkConnectedPlayerCount(void);
void Show3DSpriteSlide(void*);
void Hide3DSpriteSlide(void*);
void SetTextById(void*,u32);
u32 GetSessionPlayerMask(void);
void GetLinkLocalPlayerInfo(void);
void RequestLinkDownloadMode(int);
void AnnounceLinkPlayer(void);
void EnableMapConfirm(void);
void ClearOverlayEventFlags(void);
int Is3DSpriteSliding(void*);
int Is3DSpriteVisible(void*);
void *GetActiveLinkPlayerSlot(int);
void SpawnLinkConnectRequest(void*);
extern void *gKeyState;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineSub;
extern void *g3DSpriteEngineMain;

s32 i, i2;
void *old,*p;
u16 keys;u32 v;
u8 can;
u32 frame;

if(M2C_FIELD(self,void * *,0x50))MenuSpriteUpdate(M2C_FIELD(self,void * *,0x50));

if(M2C_FIELD(self,void * *,0x54))MenuSpriteUpdate(M2C_FIELD(self,void * *,0x54));

if(M2C_FIELD(self,void * *,0x58))MenuSpriteUpdate(M2C_FIELD(self,void * *,0x58));

keys=M2C_FIELD(gKeyState,u16 *,0);
M2C_FIELD(self,u16 *,0x48)=M2C_FIELD(self,u16 *,0x48)&~0x20U;

if(!(M2C_FIELD(self,u16 *,0x48)&1)){
if(M2C_FIELD(self,u16 *,0x48)&0x100){if(FindTextLayer())StartWindowClose();
old=gCur3DSpriteEngine;
for(i=0;
i<2;
i++){gCur3DSpriteEngine=i==0?g3DSpriteEngineMain:g3DSpriteEngineSub;

if(M2C_FIELD(self,u8 *,0x44)==0 && gCur3DSpriteEngine!=g3DSpriteEngineMain)continue;

if(M2C_FIELD(self,u8 *,0x44)==1 && gCur3DSpriteEngine!=g3DSpriteEngineSub)continue;

if(M2C_FIELD(self,u8 *,0x44)==3 && gCur3DSpriteEngine!=old)continue;

p=CreateTextLayer(self);
RenderTextLayerMessage(p,2,M2C_FIELD(self,u16 *,0x46)<<5,0x44000001);
M2C_FIELD(p,u32 *,0x58)|=0x1000;

}gCur3DSpriteEngine=old;
DisableMapConfirm();
Sprite_ResumeAnimation(self);
return;
}
else if(M2C_FIELD(self,u16 *,0x48)&0x200){if(FindTextLayer())StartWindowClose();
old=gCur3DSpriteEngine;
for(i2=0;
i2<2;
i2++){gCur3DSpriteEngine=i2==0?g3DSpriteEngineMain:g3DSpriteEngineSub;

if(M2C_FIELD(self,u8 *,0x44)==0 && gCur3DSpriteEngine!=g3DSpriteEngineMain)continue;

if(M2C_FIELD(self,u8 *,0x44)==1 && gCur3DSpriteEngine!=g3DSpriteEngineSub)continue;

if(M2C_FIELD(self,u8 *,0x44)==3 && gCur3DSpriteEngine!=old)continue;

p=CreateTextLayer(self);
RenderTextLayerMessage(p,2,M2C_FIELD(self,u16 *,0x46)<<5,0x44000002);
M2C_FIELD(p,u32 *,0x58)|=0x1000;

}gCur3DSpriteEngine=old;
DisableMapConfirm();
Sprite_ResumeAnimation(self);
return;
}}
p=M2C_FIELD(self,void * *,0x58);
frame=((SetupSprite*)p)->baseFrame;

if(SetupIsActive(p)){can=(u8)(M2C_FIELD(M2C_FIELD(p,void * *,0x64),s8 *,0xb)==1 || ((((SetupSprite*)p)->alternate) && M2C_FIELD(M2C_FIELD(p,void * *,0x64),s8 *,0xc)==1));
if(can||(keys&2)){
if(M2C_FIELD(p,s8 *,0x5a)>=0){SetupSetFrame(p,frame+1,12);
}
DisableMapConfirm();
Sprite_ResumeAnimation(self);
PlaySoundEffect(0x1000f);
return;
}}
GetActivePlayerMask();
v=CountBits();

if((M2C_FIELD(self,s8 *,0x41)>1||v>1)&&M2C_FIELD(self,s8 *,0x41)!=v)PlaySoundEffect(M2C_FIELD(self,s8 *,0x41)<(s32)v?0x122:0x123);

M2C_FIELD(self,u8 *,0x41)=v;

if(M2C_FIELD(self,u16 *,0x48)&1){
v=GetLinkConnectedPlayerCount();
p=M2C_FIELD(self,void * *,0x54);

if(v>=2){if(!SetupIsActive(p)){SetupSetFrame(p,((SetupSprite*)p)->baseFrame,0);
Show3DSpriteSlide(M2C_FIELD(self,void * *,0x54));
SetTextById(M2C_FIELD(self,void * *,0x64),0x44000012);
}}
else if(SetupIsActive(p)){SetupSetFrame(p,(((SetupSprite*)p)->baseFrame)+2,0);
Hide3DSpriteSlide(M2C_FIELD(self,void * *,0x54));
SetTextById(M2C_FIELD(self,void * *,0x64),0x44000011);
}
p=M2C_FIELD(self,void * *,0x54);
if(!SetupIsActive(p))return;

can=(u8)(M2C_FIELD(M2C_FIELD(p,void * *,0x64),s8 *,0xb)==1 || ((((SetupSprite*)p)->alternate) && M2C_FIELD(M2C_FIELD(p,void * *,0x64),s8 *,0xc)==1));
if(!can && !(keys&1))return;

v=GetSessionPlayerMask();
if(v!=GetActivePlayerMask())return;

GetLinkLocalPlayerInfo();
p=M2C_FIELD(self,void * *,0x54);

if(M2C_FIELD(p,s8 *,0x5a)>=0){SetupSetFrame(p,(((SetupSprite*)p)->baseFrame)+1,12);
}
RequestLinkDownloadMode(0);
AnnounceLinkPlayer();
EnableMapConfirm();
ClearOverlayEventFlags();
Sprite_ResumeAnimation(self);
PlaySoundEffect(0x1000e);return;

}else{
v=GetLinkConnectedPlayerCount();
p=M2C_FIELD(self,void * *,0x60);

if(v>=2){if(!Is3DSpriteSliding(p)&&!Is3DSpriteVisible(M2C_FIELD(self,void * *,0x60))){Show3DSpriteSlide(M2C_FIELD(self,void * *,0x60));
SetTextById(M2C_FIELD(self,void * *,0x64),0x44000012);
}}
else if(!Is3DSpriteSliding(p)&&Is3DSpriteVisible(M2C_FIELD(self,void * *,0x60))){Hide3DSpriteSlide(M2C_FIELD(self,void * *,0x60));
SetTextById(M2C_FIELD(self,void * *,0x64),0x44000011);
}
p=GetActiveLinkPlayerSlot(0);
if(!p||(M2C_FIELD(p,u8 *,0x16)&2))return;

v=GetSessionPlayerMask();
if(v!=GetActivePlayerMask())return;

SpawnLinkConnectRequest(self);

}
AnnounceLinkPlayer();
EnableMapConfirm();
ClearOverlayEventFlags();
Sprite_ResumeAnimation(self);
PlaySoundEffect(0x1000e);

}
#pragma opt_strength_reduction reset
