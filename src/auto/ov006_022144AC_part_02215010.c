/* Split from ov006_022144AC.c; original range 0x02215010–0x022153FC. */
#include "common.h"
#include "ov006_menu_sprite.h"
#include "ov006_map_transfer.h"

#pragma optimization_level 3
void Ov006_BattleSaveScreen_Show(void *arg0);
#pragma optimization_level reset
/* Draw callback of the ov006 battle-save screen: render the screen's save-slot
 * list (the screen object is already in r0). */
void Ov006_BattleSaveScreen_Draw(void) {
    void func_ov006_02212184(void);
    ((void (*)())func_ov006_02212184)();
}

/* Entry thunk: build the battle-save screen's wallpaper and background sprites. */
void CreateScreenSpritesEntry(void *screen) {
    CreateScreenSprites(screen);
}

/* Action of the ov006 battle-save screen: build and show the battle-record
 * panel (six unit sprites plus the player's name, rank and favourite group);
 * the screen object is already in r0. */
void Ov006_BattleSaveScreen_ShowBattleRecord(void) {
    void func_ov006_02211388(void);
    ((void (*)())func_ov006_02211388)();
}

/* Empty step of the battle-save screen's animation script (gFriendCodeEntryDef):
 * a "call the entry's callback" state with this function as its data, so the
 * script advances without doing anything. */
void Ov006_BattleSaveScreen_ScriptNoOp(void) {

}

/* Entry thunk: draw the friend-code prompt on the battle-save screen. */
void ShowFriendCodePromptEntry(void *owner) {
    ShowFriendCodePrompt(owner);
}

/* Action of the ov006 battle-save screen: create the sprite for the local
 * save slot (the screen object is already in r0). */
void Ov006_BattleSaveScreen_CreateLocalSaveEntry(void) {
    void CreateLocalBattleSaveSprite(void);
    ((void (*)())CreateLocalBattleSaveSprite)();
}

/* Action of the ov006 battle-save screen: create the sprite for the local
 * load slot (the screen object is already in r0). */
void Ov006_BattleSaveScreen_CreateLocalLoadEntry(void) {
    void CreateLocalBattleLoadSprite(void);
    ((void (*)())CreateLocalBattleLoadSprite)();
}

/* Erase the battle save the screen's selected slot summary (+0x4C, slot id at
 * +8) names, then advance the screen to its next step. */
void EraseSelectedBattleSave(void *screen) {
    s32 DeleteBattleSaveSlot(s32 slot);

    DeleteBattleSaveSlot(M2C_FIELD(M2C_FIELD(screen, void **, 0x4C), s16 *, 8));
    M2C_FIELD(screen, s8 *, 0x34) = 1;
}

/* Class-script action of the ov006 battle-save screen: forward to the screen
 * object's virtual per-frame update at the base class's vtable slot 8, which
 * the screen subclass overrides with its input/update handler. */
void Ov006_BattleSaveScreen_CallUpdate(void **screen) {
    M2C_FIELD(*screen, void (**)(void *), 8)(screen);
}

/* Tear down a screen's sprites: delete the shared wallpaper sprites on both
 * display engines, then the screen's own sprite object at +0x38. */
void DestroyScreenSprites(void *screen) {
    M2C_UNK DeleteSpriteObject(s32);
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    DeleteWallpaperSpritesOnAllEngines();
    DeleteSpriteObject(M2C_FIELD(screen, s32 *, 0x38));
}

/* Frame step of an ov006 panel: advance the panel's reveal tween and, once the
 * tween has reached its end, resume the panel sprite's animation. */
void UpdatePanelRevealTween(void *panel) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK UpdateSpriteAnimation(void *);
    SpriteTween *tween = M2C_FIELD(panel, SpriteTween **, MAP_CODE_PANEL_SPRITE);
    u8 finished = M2C_FIELD(tween, u16 *, 2) == M2C_FIELD(tween, s16 *, 0xC);
    if (finished) {
        Sprite_ResumeAnimation(panel);
        return;
    }
    UpdateSpriteAnimation(tween);
}

/* Entry thunk: hide the battle-save screen's menu (tail-call thunk; the screen
 * object is already in r0). */
void Ov006_BattleSaveScreen_HideMenuEntry(void) {
    M2C_UNK Ov006_BattleSaveScreen_HideMenu();
    Ov006_BattleSaveScreen_HideMenu();
}

/* Entry thunk: open the battle-save screen's map-code entry panel (the screen
 * object is already in r0). */
void OpenMapCodeEntryScreenEntry(void) {
    M2C_UNK OpenMapCodeEntryScreen();
    OpenMapCodeEntryScreen();
}

/* Entry thunk: build and show the battle-save screen (the screen object is
 * already in r0). */
void Ov006_BattleSaveScreen_ShowEntry(void) {
    ((M2C_UNK (*)())Ov006_BattleSaveScreen_Show)();
}

void func_ov006_02215104(s32 spriteId) {
void Clear3DSpriteLayer(s32);
void Clear3DSpriteLayerVram(s32);
void *CreateTextLayer(s32);
void RenderTextLayerMessage(void *,s32,s32,s32);
void LoadScenePanelPalette(s32);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain,*g3DSpriteEngineSub;
u16 *volatile p0,*volatile p1,*volatile p2,*volatile p3,*volatile p4,*volatile p5,*volatile p6,*volatile p7,*volatile p8,*volatile p9,*volatile p10,*volatile p11;
void *savedEngine=gCur3DSpriteEngine;
void *sprite;
gCur3DSpriteEngine=g3DSpriteEngineMain;
p0=*(u16 **)gCur3DSpriteEngine; *p0=*p0|0x10;
p1=*(u16 **)gCur3DSpriteEngine; *p1=*p1|0x20;
p2=*(u16 **)gCur3DSpriteEngine; *p2=*p2|0x40;
p3=*(u16 **)gCur3DSpriteEngine; *p3=*p3&~0x80;
p4=*(u16 **)gCur3DSpriteEngine; *p4=*p4|0x100;
p5=(u16 *)((u8 *)*(void **)gCur3DSpriteEngine+0x12); *p5=*p5&~0xc0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x51)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x52)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x53)=0;
Clear3DSpriteLayer(0);Clear3DSpriteLayer(1);Clear3DSpriteLayerVram(0);Clear3DSpriteLayerVram(1);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)=M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|1;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)=M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|2;
sprite=CreateTextLayer(spriteId);RenderTextLayerMessage(sprite,2,0x4640,0x42000001);M2C_FIELD(sprite,u32 *,0x58)|=0x1000;
gCur3DSpriteEngine=g3DSpriteEngineSub;
p6=*(u16 **)gCur3DSpriteEngine; *p6=*p6|0x10;
p7=*(u16 **)gCur3DSpriteEngine; *p7=*p7|0x20;
p8=*(u16 **)gCur3DSpriteEngine; *p8=*p8|0x40;
p9=*(u16 **)gCur3DSpriteEngine; *p9=*p9&~0x80;
p10=*(u16 **)gCur3DSpriteEngine; *p10=*p10|0x100;
p11=(u16 *)((u8 *)*(void **)gCur3DSpriteEngine+0x12); *p11=*p11&~0xc0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x51)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x52)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x53)=0;
Clear3DSpriteLayer(0);Clear3DSpriteLayer(1);Clear3DSpriteLayerVram(0);Clear3DSpriteLayerVram(1);
Clear3DSpriteLayer(0);Clear3DSpriteLayerVram(0);LoadScenePanelPalette(7);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)=M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|1;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)=M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|1;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)=M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|2;
gCur3DSpriteEngine=savedEngine;
}

/* Whether the battle-save screen has finished its save operation: set after the
 * local battle save is created (Ov006_BattleSaveScreen_Show) or erased. */
u8 Ov006_BattleSaveScreen_IsSaveFinished(void *screen) {
    return M2C_FIELD(screen, u8 *, 0x34);
}

