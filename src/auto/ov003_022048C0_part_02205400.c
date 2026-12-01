/* Split from ov003_022048C0.c; original range 0x02205400–0x022056BC. */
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
void Ov003_SyncSetupOptionsFromRecord(void *obj);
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
void Ov003_BattleSetupScene_CallInit(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_BUILD)(scene);
}

/* Class-script action thunk: run the battle-setup scene's map/player-marker
 * draw for the scene object already in r0 (Ov003_DrawSetupMapPlayers). */
void Ov003_DrawSetupMapPlayersEntry(void *scene) {
    M2C_UNK Ov003_DrawSetupMapPlayers(void *);
    Ov003_DrawSetupMapPlayers(scene);
}

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual show/enter method at vtable offset 0x14. */
void Ov003_BattleSetupScene_CallShow(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_SHOW)(scene);
}

/* Prepare an ov003 scene object's display: reset its two status sprites to the scene's
 * slide offset, release the previous group and part-sprite handles, and remember that
 * the display is set up (bit 6 of the state byte) unless a link session owns it. */
void SetupSceneObjectDisplay(void *entity) {
M2C_UNK Show3DSprite(s32);
M2C_UNK Show3DSpriteSlide(s32);
s16 GetSceneEntryOffset();
s32 Ov003_IsLinkSessionGuest();
s16 offset;
void *group;
s32 i;
void *parts;
u8 j;
void *first;
void *second;
offset=GetSceneEntryOffset();
if((u8)(((u32)(M2C_FIELD(entity,u8 *,0x3a)<<26)>>26)==1)) offset=0;
else {
group=M2C_FIELD(entity,void **,0x50);
for(i=0;i<4;i++){
Show3DSprite(((s32 *)group)[i+1]);
Show3DSprite(((s32 *)group)[i+5]);
Show3DSprite(((s32 *)group)[i+9]);
}
}
first=M2C_FIELD(entity,void **,0x3c);
M2C_FIELD(first,s16 *,0xe)=offset;
M2C_FIELD(first,s16 *,0x10)=0;
M2C_FIELD(first,s16 *,0xc)=12;
M2C_FIELD(first,u16 *,2)=M2C_FIELD(first,u16 *,4);
second=M2C_FIELD(entity,void **,0x48);
M2C_FIELD(second,s16 *,0xe)=-32;
M2C_FIELD(second,s16 *,0x10)=0;
M2C_FIELD(second,s16 *,0xc)=12;
M2C_FIELD(second,u16 *,2)=M2C_FIELD(second,u16 *,4);
M2C_FIELD(entity,u8 *,0x3a)|=0x40;
if(Ov003_IsLinkSessionGuest())return;
Show3DSprite(M2C_FIELD(entity,s32 *,0x4c));
parts=M2C_FIELD(entity,void **,0x40);
Show3DSpriteSlide(((s32 *)parts)[0]);
Show3DSpriteSlide(((s32 *)parts)[1]);
for(j=0;j<8U;j++){
Show3DSpriteSlide(((s32 *)parts)[j+2]);
Show3DSpriteSlide(((s32 *)parts)[j+10]);
}
if((u8)(((u32)(M2C_FIELD(entity,u8 *,0x3a)<<26)>>26)==0))
Show3DSpriteSlide(M2C_FIELD(entity,s32 *,0x58));
}

/* Class-script action thunk: run the battle-setup scene's per-frame
 * update/input handler for the scene object already in r0. */
void Ov003_BattleSetupScene_UpdateEntry(void *scene) {
    M2C_UNK Ov003_BattleSetupScene_Update(void *);
    Ov003_BattleSetupScene_Update(scene);
}

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual hide method at vtable offset 0x18, which slides the setup
 * panels out again. */
void Ov003_BattleSetupScene_CallHide(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_HIDE)(scene);
}

/* Closes an ov003 scene object's display: tweens the two status sprites out (the
 * upper one to the scene's slide offset, the lower one off the top) and hides the
 * shared sprite and, when the scene is sliding, every sprite of the parts array. */
void CloseSceneObjectDisplay(void *entity) {
    M2C_UNK Hide3DSpriteSlide(s32);
    s16 GetSpriteAnimValue(void *);
    s32 GetSceneSlideDirection();
    s16 GetSceneSlideOffset();
    s16 offset;
    u8 i;
    void *bottom;
    void *top;

    offset = GetSceneSlideOffset();
    top = M2C_FIELD(entity, void **, SCENE_DISPLAY_TWEEN_TOP);
    M2C_FIELD(top, s16 *, 0xE) = GetSpriteAnimValue(top);
    M2C_FIELD(top, s16 *, 0x10) = offset;
    M2C_FIELD(top, s16 *, 0xC) = 12;
    M2C_FIELD(top, u16 *, 2) = M2C_FIELD(top, u16 *, 4);
    bottom = M2C_FIELD(entity, void **, SCENE_DISPLAY_TWEEN_BOTTOM);
    M2C_FIELD(bottom, s16 *, 0xE) = GetSpriteAnimValue(bottom);
    M2C_FIELD(bottom, s16 *, 0x10) = -32;
    M2C_FIELD(bottom, s16 *, 0xC) = 12;
    M2C_FIELD(bottom, u16 *, 2) = M2C_FIELD(bottom, u16 *, 4);
    Hide3DSpriteSlide(M2C_FIELD(entity, s32 *, SCENE_DISPLAY_SPRITE));
    if (!GetSceneSlideDirection()) return;
    entity = M2C_FIELD(entity, void **, SCENE_DISPLAY_PARTS);
    Hide3DSpriteSlide(M2C_FIELD(entity, s32 *, 0));
    Hide3DSpriteSlide(M2C_FIELD(entity, s32 *, 4));
    i = 0;
    do {
        Hide3DSpriteSlide(((s32 *)entity)[i + 2]);
        Hide3DSpriteSlide(((s32 *)entity)[i + 10]);
        i++;
    } while (i < 8U);
}

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual resume method at vtable offset 0x10, which restarts the
 * scene's sprite animation. */
void Ov003_BattleSetupScene_CallResume(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_RESUME)(scene);
}

/* True while the ov003 scene display's upper tween sprite is still sliding:
 * its elapsed-frame counter has not reached the tween's duration. */
u8 IsSceneDisplayTopTweenRunning(void *arg0) {
    SpriteTween *tween;
    s32 settled;
    u8 running;

    tween = M2C_FIELD(arg0, SpriteTween **, SCENE_DISPLAY_TWEEN_TOP);
    if (tween->current == tween->duration) {
        settled = 1;
    } else {
        settled = 0;
    }
    if (!(settled & 0xFF)) {
        running = 1;
    } else {
        running = 0;
    }
    return running;
}

/* Whether this ov003 setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout (OV003_SETUP_LAYOUT_*). */
u8 Ov003_SceneUsesWallpaperLayout(void *scene) {
    u8 usesWallpaper;

    if (((u32) (M2C_FIELD(scene, u8 *, 0x3A) << 0x1A) >> 0x1A) == OV003_SETUP_LAYOUT_WALLPAPER) {
        usesWallpaper = 1;
    } else {
        usesWallpaper = 0;
    }
    return usesWallpaper;
}

/* Class-script action thunk: broadcast the setup player state for the setup
 * panel object already in r0 (Ov003_SendSetupPlayerState). */
void Ov003_SendSetupPlayerStateEntry(void *panel) {
    M2C_UNK Ov003_SendSetupPlayerState(void *);
    Ov003_SendSetupPlayerState(panel);
}

/* Class-script action thunk: hide the battle-setup panel's sprites for the
 * panel object already in r0 (Ov003_HideSetupPanelSprites). */
void Ov003_HideSetupPanelSpritesEntry(void *panel) {
    M2C_UNK Ov003_HideSetupPanelSprites(void *);
    Ov003_HideSetupPanelSprites(panel);
}

/* Class-script action thunk: apply the local network player's shared setup
 * option values to the scene object already in r0. */
void Ov003_SyncSetupOptionsFromRecordEntry(void *scene) {
    Ov003_SyncSetupOptionsFromRecord(scene);
}

