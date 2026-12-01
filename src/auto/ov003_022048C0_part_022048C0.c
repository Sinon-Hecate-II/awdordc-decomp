/* Split from ov003_022048C0.c; original range 0x022048C0–0x02204EC4. */
#include "common.h"
#include "ov003_scene.h"
typedef struct { u8 pad[28]; u32 a:12,b:1,c:3,d:1,e:4,f:7,g:4; u32 h:17,i:14,j:1; } Input048c0;
static inline void Invoke048c0(void *self,s32 offset){ M2C_FIELD(M2C_FIELD(self,void **,0),void (**)(void *),offset)(self); }

typedef struct {
    u8 pad[0x12c];
    u32 a:12, b:1, c:3, d:1, e:4, f:7, g:4;
    u32 h:17, i:14, j:1;
} UnkOv003Packed;

/* Packs state flags from an object's sub-fields into the packed state at obj+0x44 and initializes its trailing 0x24-byte block. */
M2C_UNK GetLocalNetworkPlayerRecord();
M2C_UNK PlaySoundEffect(s32);
#pragma opt_strength_reduction off
void Ov003_SyncSetupOptionsFromRecord(void *obj){void *input;void *p;s32 old[8];u8 i;input=(void *)GetLocalNetworkPlayerRecord();if(!input)return;p=M2C_FIELD((void *)obj,void **,68);for(i=0;i<8;i++)old[i]=M2C_FIELD((u8 *)p+i*24,s32*,12);p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,12)=((u32)M2C_FIELD(input,u32*,28)<<19)>>31;if(M2C_FIELD(p,u8*,28)){while(M2C_FIELD(p,s32*,12)>M2C_FIELD(p,s32*,16))M2C_FIELD(p,s32*,12)=M2C_FIELD(p,s32*,12)-(M2C_FIELD(p,s32*,16)-M2C_FIELD(p,s32*,20)+1);while(M2C_FIELD(p,s32*,12)<M2C_FIELD(p,s32*,20))M2C_FIELD(p,s32*,12)=M2C_FIELD(p,s32*,12)+(M2C_FIELD(p,s32*,16)-M2C_FIELD(p,s32*,20)+1);}else{M2C_FIELD(p,s32*,12)=M2C_FIELD(p,s32*,12)>M2C_FIELD(p,s32*,16)?M2C_FIELD(p,s32*,16):(M2C_FIELD(p,s32*,12)<M2C_FIELD(p,s32*,20)?M2C_FIELD(p,s32*,20):M2C_FIELD(p,s32*,12));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,36)=((u32)M2C_FIELD(input,u32*,28)<<16)>>29;if(M2C_FIELD(p,u8*,52)){while(M2C_FIELD(p,s32*,36)>M2C_FIELD(p,s32*,40))M2C_FIELD(p,s32*,36)=M2C_FIELD(p,s32*,36)-(M2C_FIELD(p,s32*,40)-M2C_FIELD(p,s32*,44)+1);while(M2C_FIELD(p,s32*,36)<M2C_FIELD(p,s32*,44))M2C_FIELD(p,s32*,36)=M2C_FIELD(p,s32*,36)+(M2C_FIELD(p,s32*,40)-M2C_FIELD(p,s32*,44)+1);}else{M2C_FIELD(p,s32*,36)=M2C_FIELD(p,s32*,36)>M2C_FIELD(p,s32*,40)?M2C_FIELD(p,s32*,40):(M2C_FIELD(p,s32*,36)<M2C_FIELD(p,s32*,44)?M2C_FIELD(p,s32*,44):M2C_FIELD(p,s32*,36));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,60)=((u32)M2C_FIELD(input,u32*,28)<<11)>>28;if(M2C_FIELD(p,u8*,76)){while(M2C_FIELD(p,s32*,60)>M2C_FIELD(p,s32*,64))M2C_FIELD(p,s32*,60)=M2C_FIELD(p,s32*,60)-(M2C_FIELD(p,s32*,64)-M2C_FIELD(p,s32*,68)+1);while(M2C_FIELD(p,s32*,60)<M2C_FIELD(p,s32*,68))M2C_FIELD(p,s32*,60)=M2C_FIELD(p,s32*,60)+(M2C_FIELD(p,s32*,64)-M2C_FIELD(p,s32*,68)+1);}else{M2C_FIELD(p,s32*,60)=M2C_FIELD(p,s32*,60)>M2C_FIELD(p,s32*,64)?M2C_FIELD(p,s32*,64):(M2C_FIELD(p,s32*,60)<M2C_FIELD(p,s32*,68)?M2C_FIELD(p,s32*,68):M2C_FIELD(p,s32*,60));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,84)=((u32)M2C_FIELD(input,u32*,28)<<4)>>25;if(M2C_FIELD(p,u8*,100)){while(M2C_FIELD(p,s32*,84)>M2C_FIELD(p,s32*,88))M2C_FIELD(p,s32*,84)=M2C_FIELD(p,s32*,84)-(M2C_FIELD(p,s32*,88)-M2C_FIELD(p,s32*,92)+1);while(M2C_FIELD(p,s32*,84)<M2C_FIELD(p,s32*,92))M2C_FIELD(p,s32*,84)=M2C_FIELD(p,s32*,84)+(M2C_FIELD(p,s32*,88)-M2C_FIELD(p,s32*,92)+1);}else{M2C_FIELD(p,s32*,84)=M2C_FIELD(p,s32*,84)>M2C_FIELD(p,s32*,88)?M2C_FIELD(p,s32*,88):(M2C_FIELD(p,s32*,84)<M2C_FIELD(p,s32*,92)?M2C_FIELD(p,s32*,92):M2C_FIELD(p,s32*,84));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,156)=((u32)M2C_FIELD(input,u32*,28))>>28;if(M2C_FIELD(p,u8*,172)){while(M2C_FIELD(p,s32*,156)>M2C_FIELD(p,s32*,160))M2C_FIELD(p,s32*,156)=M2C_FIELD(p,s32*,156)-(M2C_FIELD(p,s32*,160)-M2C_FIELD(p,s32*,164)+1);while(M2C_FIELD(p,s32*,156)<M2C_FIELD(p,s32*,164))M2C_FIELD(p,s32*,156)=M2C_FIELD(p,s32*,156)+(M2C_FIELD(p,s32*,160)-M2C_FIELD(p,s32*,164)+1);}else{M2C_FIELD(p,s32*,156)=M2C_FIELD(p,s32*,156)>M2C_FIELD(p,s32*,160)?M2C_FIELD(p,s32*,160):(M2C_FIELD(p,s32*,156)<M2C_FIELD(p,s32*,164)?M2C_FIELD(p,s32*,164):M2C_FIELD(p,s32*,156));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,108)=((Input048c0 *)input)->h;if(M2C_FIELD(p,u8*,124)){while(M2C_FIELD(p,s32*,108)>M2C_FIELD(p,s32*,112))M2C_FIELD(p,s32*,108)=M2C_FIELD(p,s32*,108)-(M2C_FIELD(p,s32*,112)-M2C_FIELD(p,s32*,116)+1);while(M2C_FIELD(p,s32*,108)<M2C_FIELD(p,s32*,116))M2C_FIELD(p,s32*,108)=M2C_FIELD(p,s32*,108)+(M2C_FIELD(p,s32*,112)-M2C_FIELD(p,s32*,116)+1);}else{M2C_FIELD(p,s32*,108)=M2C_FIELD(p,s32*,108)>M2C_FIELD(p,s32*,112)?M2C_FIELD(p,s32*,112):(M2C_FIELD(p,s32*,108)<M2C_FIELD(p,s32*,116)?M2C_FIELD(p,s32*,116):M2C_FIELD(p,s32*,108));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,132)=((u32)M2C_FIELD(input,u32*,32)<<1)>>18;if(M2C_FIELD(p,u8*,148)){while(M2C_FIELD(p,s32*,132)>M2C_FIELD(p,s32*,136))M2C_FIELD(p,s32*,132)=M2C_FIELD(p,s32*,132)-(M2C_FIELD(p,s32*,136)-M2C_FIELD(p,s32*,140)+1);while(M2C_FIELD(p,s32*,132)<M2C_FIELD(p,s32*,140))M2C_FIELD(p,s32*,132)=M2C_FIELD(p,s32*,132)+(M2C_FIELD(p,s32*,136)-M2C_FIELD(p,s32*,140)+1);}else{M2C_FIELD(p,s32*,132)=M2C_FIELD(p,s32*,132)>M2C_FIELD(p,s32*,136)?M2C_FIELD(p,s32*,136):(M2C_FIELD(p,s32*,132)<M2C_FIELD(p,s32*,140)?M2C_FIELD(p,s32*,140):M2C_FIELD(p,s32*,132));}p=M2C_FIELD((void *)obj,void **,68);M2C_FIELD(p,s32*,180)=((u32)M2C_FIELD(input,u32*,32))>>31;if(M2C_FIELD(p,u8*,196)){while(M2C_FIELD(p,s32*,180)>M2C_FIELD(p,s32*,184))M2C_FIELD(p,s32*,180)=M2C_FIELD(p,s32*,180)-(M2C_FIELD(p,s32*,184)-M2C_FIELD(p,s32*,188)+1);while(M2C_FIELD(p,s32*,180)<M2C_FIELD(p,s32*,188))M2C_FIELD(p,s32*,180)=M2C_FIELD(p,s32*,180)+(M2C_FIELD(p,s32*,184)-M2C_FIELD(p,s32*,188)+1);}else{M2C_FIELD(p,s32*,180)=M2C_FIELD(p,s32*,180)>M2C_FIELD(p,s32*,184)?M2C_FIELD(p,s32*,184):(M2C_FIELD(p,s32*,180)<M2C_FIELD(p,s32*,188)?M2C_FIELD(p,s32*,188):M2C_FIELD(p,s32*,180));}for(i=0;i<8;i++){if(old[i]!=M2C_FIELD((u8 *)M2C_FIELD((void *)obj,void **,68)+i*24,s32*,12))PlaySoundEffect(0x10011);}if(M2C_FIELD(input,s32*,0))M2C_FIELD(M2C_FIELD((void*)obj,void**,0),void (**)(void*),28)((void*)obj);if(M2C_FIELD(input,s32*,4))M2C_FIELD(M2C_FIELD((void*)obj,void**,0),void (**)(void*),32)((void*)obj);}
#pragma opt_strength_reduction reset
void func_ov003_02204ec4(void *obj);

/* Send the setup menu's start request: flag the first word of the menu's
 * 0x24-byte setup packet and send it to the other players. */
void SendSetupMenuStart(void *scene);

/* Tell the other players the host confirmed the setup menu: flag the packet's
 * second request word and send the 0x24-byte setup-state packet. */
void SendSetupMenuConfirm(void *scene);

/* Once the scene display has been up for 12 updates, let its sprite animation
 * play; every update (including that one) advances the delay counter. */
void SceneDisplay_TickSpriteResumeDelay(void *display);

#pragma push
#pragma opt_strength_reduction off
void func_ov003_0220501c(void *arg0, s32 arg1, s32 arg2);
#pragma pop
/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual init method at vtable offset 0xC. */
void Ov003_BattleSetupScene_CallInit(void **scene);

/* Class-script action thunk: run the battle-setup scene's map/player-marker
 * draw for the scene object already in r0 (Ov003_DrawSetupMapPlayers). */
void Ov003_DrawSetupMapPlayersEntry(void *scene);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual show/enter method at vtable offset 0x14. */
void Ov003_BattleSetupScene_CallShow(void **scene);

/* Prepare an ov003 scene object's display: reset its two status sprites to the scene's
 * slide offset, release the previous group and part-sprite handles, and remember that
 * the display is set up (bit 6 of the state byte) unless a link session owns it. */
void SetupSceneObjectDisplay(void *entity);

/* Class-script action thunk: run the battle-setup scene's per-frame
 * update/input handler for the scene object already in r0. */
void Ov003_BattleSetupScene_UpdateEntry(void *scene);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual hide method at vtable offset 0x18, which slides the setup
 * panels out again. */
void Ov003_BattleSetupScene_CallHide(void **scene);

/* Closes an ov003 scene object's display: tweens the two status sprites out (the
 * upper one to the scene's slide offset, the lower one off the top) and hides the
 * shared sprite and, when the scene is sliding, every sprite of the parts array. */
void CloseSceneObjectDisplay(void *entity);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual resume method at vtable offset 0x10, which restarts the
 * scene's sprite animation. */
void Ov003_BattleSetupScene_CallResume(void **scene);

/* True while the ov003 scene display's upper tween sprite is still sliding:
 * its elapsed-frame counter has not reached the tween's duration. */
u8 IsSceneDisplayTopTweenRunning(void *arg0);

/* Whether this ov003 setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout (OV003_SETUP_LAYOUT_*). */
u8 Ov003_SceneUsesWallpaperLayout(void *scene);

/* Class-script action thunk: broadcast the setup player state for the setup
 * panel object already in r0 (Ov003_SendSetupPlayerState). */
void Ov003_SendSetupPlayerStateEntry(void *panel);

/* Class-script action thunk: hide the battle-setup panel's sprites for the
 * panel object already in r0 (Ov003_HideSetupPanelSprites). */
void Ov003_HideSetupPanelSpritesEntry(void *panel);

/* Class-script action thunk: apply the local network player's shared setup
 * option values to the scene object already in r0. */
void Ov003_SyncSetupOptionsFromRecordEntry(void *scene);

