/* Split from main_020DF1D0.c; original range 0x020DF718–0x020DFB58. */
#include "common.h"

static inline u8 SpriteChangedDF(void *q) {
 u32 base; s32 next,test;
 base=(u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28;
 next=base+2;
 if(next!=(u16)((u32)(M2C_FIELD(q,u32 *,0x40)<<6)>>24))test=1;else test=0;
 return test&255;
}
static inline void SpriteStateDF(void *q,u32 value,s32 timer) {
 M2C_FIELD(q,u32 *,0x40)=(M2C_FIELD(q,u32 *,0x40)&~0x3fc0000)|((u32)((u16)value<<24)>>6);
 M2C_FIELD(q,u8 *,0x5a)=timer;
}
static inline u8 SpritePressedDF(void *q) {
 void *p=M2C_FIELD(q,void **,0x64);s32 yes=1;
 if(M2C_FIELD(p,s8 *,11)!=1) {
 if(!((u32)(M2C_FIELD(q,u8 *,0x59)<<27)>>31)||M2C_FIELD(p,s8 *,12)!=1)yes=0;
 }
 return yes&255;
}




static inline void SpriteResetDF(void *q) {
 u32 base; s32 next,test;
 base=(u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28;
 next=base+2;
 if(next!=(u16)((u32)(M2C_FIELD(q,u32 *,0x40)<<6)>>24))test=1;else test=0;
 if(!(test&255))SpriteStateDF(q,base,0);
}

static inline s32 SpriteCancelDF(void *q,u16 keys) {
 u32 base=(u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28;
 s32 next=base+2,test;
 if(next!=(u16)((u32)(M2C_FIELD(q,u32 *,0x40)<<6)>>24))test=1;else test=0;
 if(test&255) { if(SpritePressedDF(q)||(keys&2)) {
 if(M2C_FIELD(q,s8 *,0x5a)>=0)SpriteStateDF(q,base+1,12);
 return 1;
 }}
 return 0;
}

#pragma opt_common_subs off
/* Per-frame update for the link/multiplayer player-list menu: animates its
 * three row sprites, handles back (B) and ready (A) input, plays page/count
 * sounds, and mirrors the menu onto the requested DS screen side. */
void LinkMenuUpdate(void *menu);

#pragma opt_common_subs off
void LinkMenuReadyUpdate(void *arg0) {
 void MenuSpriteUpdate(void *);void Show3DSpriteSlide(void *);void Hide3DSpriteSlide(void *);
 void DisableMapConfirm(void);void Sprite_ResumeAnimation(void *);void Ov010Online_LeaveMatch(void);void PlaySoundEffect(s32);
 u32 GetActivePlayerMask(void);u32 CountBits(void);u32 GetConnectedPlayerCount(void);
 s32 IsOnlineSessionFlagSet(s32);s32 IsOnlineSessionHost(void);
 void SetTextById(void *,s32);u32 GetSessionPlayerMask(void);
 void Ov010Online_RequestMatchStart(void);void PublishLocalPlayerStatus(void);void EnableMapConfirm(void);void ClearOverlayEventFlags(void);
 s32 Is3DSpriteSliding(void *);s32 Is3DSpriteVisible(void *);void *GetOnlinePlayerRecord(s32);
 extern u16 *gKeyState;
 void *q,*p;u16 keys;u32 state,now;s32 old;
 q=M2C_FIELD(arg0,void **,0x50);if(q)MenuSpriteUpdate(q);
 q=M2C_FIELD(arg0,void **,0x54);if(q)MenuSpriteUpdate(q);
 q=M2C_FIELD(arg0,void **,0x58);if(q)MenuSpriteUpdate(q);
 keys=*gKeyState;M2C_FIELD(arg0,u16 *,0x48)&=~32;
 {void *q=M2C_FIELD(arg0,void **,0x58);
 u32 base=(u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28;
 s32 next=base+2,test;
 if(next!=(u16)((u32)(M2C_FIELD(q,u32 *,0x40)<<6)>>24))test=1;else test=0;
 if(test&255) {
 if(SpritePressedDF(q)||(keys&2)) {
 if(M2C_FIELD(q,s8 *,0x5a)>=0)SpriteStateDF(q,base+1,12);
 DisableMapConfirm();Sprite_ResumeAnimation(arg0);Ov010Online_LeaveMatch();PlaySoundEffect(0x1000f);return;
 }
 }

 }
 GetActivePlayerMask();now=CountBits();old=M2C_FIELD(arg0,s8 *,0x41);
 if(old>1||now>1) {
 if(old!=now) {
 PlaySoundEffect(old<(s32)now?0x122:0x123);
 M2C_FIELD(arg0,s8 *,0x41)=now;
 }
 }
 if(GetConnectedPlayerCount()>=2&&IsOnlineSessionFlagSet(3)) {
 if(IsOnlineSessionHost()) {
 q=M2C_FIELD(arg0,void **,0x54);
 SpriteResetDF(q);
 Show3DSpriteSlide(M2C_FIELD(arg0,void **,0x54));SetTextById(M2C_FIELD(arg0,void **,0x64),0x44000012);
 {void *button=M2C_FIELD(arg0,void **,0x54);
 {u32 base=(u32)(M2C_FIELD(button,u8 *,0x59)<<28)>>28;
 s32 next=base+2,test;
 if(next!=(u16)((u32)(M2C_FIELD(button,u32 *,0x40)<<6)>>24))test=1;else test=0;
 if(!(test&255))return;}
 if(!SpritePressedDF(button)&&!(keys&1))return;
 }
 state=GetSessionPlayerMask();if(state!=GetActivePlayerMask())return;
 q=M2C_FIELD(arg0,void **,0x54);
 if(M2C_FIELD(q,s8 *,0x5a)>=0)SpriteStateDF(q,((u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28)+1,12);
 Ov010Online_RequestMatchStart();PublishLocalPlayerStatus();EnableMapConfirm();ClearOverlayEventFlags();Sprite_ResumeAnimation(arg0);PlaySoundEffect(0x1000e);return;
 } else {
 q=M2C_FIELD(arg0,void **,0x60);
 if(!Is3DSpriteSliding(q)&&!Is3DSpriteVisible(M2C_FIELD(arg0,void **,0x60)))Show3DSpriteSlide(M2C_FIELD(arg0,void **,0x60));
 SetTextById(M2C_FIELD(arg0,void **,0x64),0x44000012);
 {void *entry=GetOnlinePlayerRecord(0);if(!entry)return;if(M2C_FIELD(entry,u8 *,0x1a)&2)return;}
 state=GetSessionPlayerMask();if(state!=GetActivePlayerMask())return;
 Ov010Online_RequestMatchStart();PublishLocalPlayerStatus();EnableMapConfirm();ClearOverlayEventFlags();Sprite_ResumeAnimation(arg0);PlaySoundEffect(0x1000e);return;
 }
 } else {
 if(IsOnlineSessionHost()) {
 {void *q=M2C_FIELD(arg0,void **,0x54);
 u32 base=(u32)(M2C_FIELD(q,u8 *,0x59)<<28)>>28;
 s32 next=base+2,test;
 if(next!=(u16)((u32)(M2C_FIELD(q,u32 *,0x40)<<6)>>24))test=1;else test=0;
 if(!(test&255))return;
 SpriteStateDF(q,next,0);
 }
 Hide3DSpriteSlide(M2C_FIELD(arg0,void **,0x54));SetTextById(M2C_FIELD(arg0,void **,0x64),0x44000011);
 } else {
 if(Is3DSpriteSliding(M2C_FIELD(arg0,void **,0x60)))return;
 if(!Is3DSpriteVisible(M2C_FIELD(arg0,void **,0x60)))return;
 Hide3DSpriteSlide(M2C_FIELD(arg0,void **,0x60));SetTextById(M2C_FIELD(arg0,void **,0x64),0x44000011);
 }
 }
}
#pragma opt_common_subs off
/* Per-frame update of the link-menu variant that also handles the left/right
 * page-flip flags (0x100/0x200).  It animates the three row sprites, drives the
 * back and ready buttons through their confirm/back animations, mirrors the menu
 * onto the requested DS screen, keeps the player-count sound in sync and commits
 * the ready state when every player is ready. */
void LinkMenuPageFlipUpdate(void *menu);
#pragma opt_common_subs reset
/* Entry thunk for the link lobby menu's per-frame update (tail-call thunk). */
void LinkLobbyMenuUpdateEntry(void);

/* Entry thunk for the link lobby menu's per-frame update (tail-call thunk). */
void LinkLobbyMenuUpdateEntry2(void);

/* Entry thunk: run the link menu's per-frame update on `menu` (tail-call thunk). */
void LinkMenuUpdateEntry(void *menu);

/* Entry thunk: run the link menu's per-frame update on `menu` (tail-call thunk). */
void LinkMenuUpdateEntry2(void *menu);

/* Entry thunk: run the online (link-ready) menu's per-frame update on `menu`. */
void OnlineMenuUpdateEntry(void *menu);

/* Entry thunk: run the link/online menu's ready-state update on `menu` (tail-call thunk). */
void OnlineMenuUpdateEntry2(void *menu);

/* Entry thunk: run the link menu's page-flip per-frame update on `menu` (tail-call thunk). */
void LinkMenuPageFlipUpdateEntry(void *menu);

/* Entry thunk: run the link menu's page-flip per-frame update on `menu`. */
void LinkMenuPageFlipUpdateEntry2(void *menu);

