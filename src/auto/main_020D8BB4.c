/* 152 functions from 0x020D8BB4 to 0x020D9A98 (main), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"
#include "sound.h"
#include "battle_map.h"
typedef struct { u16 values[6]; } SetupParams12;

/* A UI screen sprite object: it plays its own sprite animation once the slide
 * tween it owns at +0x68 has run its course. */
typedef struct UiScreenSprite {
    u8 pad00[0x68];
    SpriteTween *tween; /* +0x68: slide tween, finished when current == duration */
} UiScreenSprite;

void func_020d8bb4(void) {
M2C_UNK SetTextMode(u32);
s32 func_020bee64();
s32 func_020bf054(s32,s32);
M2C_UNK func_020ceec8();
s32 CheckVersusSaveSlot(s32);
s32 CampaignSaveSlotInUse(s32);
extern M2C_UNK gOptionBits;
extern u16 data_02168f14;
extern s8 gSaveRecordExists;
s32 k,j,t,i; s8 *p;
u16 flags; u32 mode;
flags=data_02168f14;
mode=M2C_FIELD(&gOptionBits,u16 *,6)&15;
data_02168f14=(flags&~7)|3;
SetTextMode(mode);
func_020ceec8();
i=0;p=&gSaveRecordExists;
do {i++;*p=0;p+=1;}while(i<59);
k=0;
do {
switch(k){
case 0:
j=0;
do {t=func_020bf054(k,j);
if(func_020bee64()!=0 || CampaignSaveSlotInUse(j)!=0) (&gSaveRecordExists)[t]=1;else (&gSaveRecordExists)[t]=0;
j++;}while(j<3);
break;
case 1:
t=func_020bf054(k,0);
if(func_020bee64()!=0 && CheckVersusSaveSlot(k)!=0) (&gSaveRecordExists)[t]=1;else (&gSaveRecordExists)[t]=0;
break;
}
k++;
}while(k<=1);
}

/* Intentionally empty map-config scene hook run by OpenMode1MapList; does nothing in this build. */
void NoOpMapConfigCallback(void) {

}

/* Free-play (map-config mode 1) battle-end hook: intentionally empty in this build. */
void FreePlayBattleEndNoOp(void) {

}

/* Selects the map the battle map uses: stores `mapId` as the current map
 * data's map id (the key into the per-map records). */
void SetCurrentMapId(s16 mapId) {
    extern void **gCurrentMap;
    M2C_FIELD(*gCurrentMap, u16 *, MAP_ID) = mapId;
}

/* Records the parameter (the chosen list row) for the UI mode that was requested. */
void SetUiModeParameter(s32 param) {
    extern void *gUiMode;
    ((UiModeState *)gUiMode)->param = param;
}

/* Intentionally empty map-editor start hook run by MapEditor_StartMap right
 * after ResetBattleMap; does nothing in this build. */
void MapEditorStartNoOp(void) {

}

/* Whether the sub screen's UI object exists: the lookup runs on the sub engine,
 * with the current engine put back afterwards. */
u8 HasSubScreenUi(void) {
    s32 FindObjectByClass(void *);
    extern M2C_UNK gSubScreenUiClass;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    u8 found;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    if (FindObjectByClass(&gSubScreenUiClass) != 0) found = 1;
    else found = 0;
    gCur3DSpriteEngine = savedEngine;
    return found;
}

/* Starts the sub-screen UI (UI mode 3) for the requested mode: record the mode and
 * its parameter, clear the previous and current mode, create the sub-screen's
 * sprite on the sub engine and put the old engine back. */
void StartSubScreenUi(M2C_UNK mode, M2C_UNK param) {
    M2C_UNK CreateSpriteFromClass(void *, s32);
    extern void *gUiMode;
    extern M2C_UNK gSubScreenUiClass;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;

    ((UiModeState *)gUiMode)->param = param;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    ((UiModeState *)gUiMode)->previous = 0;
    ((UiModeState *)gUiMode)->current = 0;
    ((UiModeState *)gUiMode)->requested = mode;
    CreateSpriteFromClass(&gSubScreenUiClass, 8);
    gCur3DSpriteEngine = savedEngine;
}

/* Whether the UI mode switch is still in progress: busy while the screen change
 * that covers the swap is up, while the requested mode has not become current
 * yet, or until the new mode's sprite object has appeared in the sub engine. */
u8 IsUiModeSwitchBusy(void) {
    s32 FindObjectByClass(void *);
    extern void *gUiMode;
    extern M2C_UNK gUiModeSwitchClass;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    u8 busy;
    if (HasSubScreenUi() == 0) return 0;
    if (((UiModeState *)gUiMode)->requested != ((UiModeState *)gUiMode)->current) return 1;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    if (FindObjectByClass(&gUiModeSwitchClass) != 0) busy = 1;
    else busy = 0;
    gCur3DSpriteEngine = savedEngine;
    return busy;
}

/* Rebuild the sub-screen UI on the sub engine: create the sprite for the current
 * UI mode and drop the sub-screen UI objects that were up, then restore the
 * engine the caller was drawing on. */
void RebuildSubScreenUi(void) {
    void CreateUiModeSprite(void);
    void DeleteSpriteObjectsOfClass(void *);
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub;
    extern M2C_UNK gSubScreenUiClass;
    void *savedEngine;

    if (!HasSubScreenUi()) return;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    CreateUiModeSprite();
    DeleteSpriteObjectsOfClass(&gSubScreenUiClass);
    gCur3DSpriteEngine = savedEngine;
}

/* Enters the sub screen's UI (mode 3): when the sub-screen UI object exists, save
   the current UI mode and switch to mode 3 with the stored parameter, drawing on
   the sub engine. */
void EnterSubScreenUi(void) {
    s32 SetUiMode(s32, s32);
    extern void *gUiMode;
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub;
    void *savedEngine;
    if (!HasSubScreenUi()) return;
    ((UiModeState *)gUiMode)->saved = ((UiModeState *)gUiMode)->current;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    SetUiMode(3, ((UiModeState *)gUiMode)->param);
    gCur3DSpriteEngine = savedEngine;
}

/* Leaves the sub screen (mode 3): when its UI object exists, asks for the mode
 * that was saved while it was up, drawing on the sub engine. */
void LeaveSubScreenUi(void) {
    s32 SetUiMode(s32, s32);
    extern void *gUiMode;
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub;
    void *savedEngine;

    if (!HasSubScreenUi()) return;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    SetUiMode(((UiModeState *)gUiMode)->saved, ((UiModeState *)gUiMode)->param);
    gCur3DSpriteEngine = savedEngine;
}

/* Ask for UI mode `mode` with `param` as the new mode's parameter: returns 0
 * when that mode is already in effect, 1 once the switch is requested. */
s32 SetUiMode(s32 mode, s32 param) {
    extern void *gUiMode;
    if (mode == ((UiModeState *)gUiMode)->current) return 0;
    ((UiModeState *)gUiMode)->requested = mode;
    ((UiModeState *)gUiMode)->param = param;
    return 1;
}

/* The UI mode in effect (UiModeState.current). */
s32 GetUiMode(void) {
    extern void *gUiMode;
    return ((UiModeState *)gUiMode)->current;
}

/* Whether the X (cancel) key does anything in the current UI mode: mode 1 (the
 * battle map) can toggle the map info window's panel and mode 2 can cancel its
 * screen change. */
s32 IsUiCancelAvailable(void){
s32 Ov000_InfoWindow_CanCancel(void);
s32 IsScreenTransitionEnabled(void);
extern void *gUiMode;
switch(((UiModeState *)gUiMode)->current){
case 1:return Ov000_InfoWindow_CanCancel();
case 2:return IsScreenTransitionEnabled();
default:return 0;
}
}

/* Handles the X (cancel) key for the current UI mode: when the mode can take a
 * cancel, runs its close handler - toggles the battle-info window's panel
 * (mode 1) or cancels the screen transition (mode 2) - plays the close sound
 * and reports the key as consumed. */
s32 HandleUiCancel(void) {
    void Ov000_InfoWindow_Cancel(void);
    void CancelScreenTransition(void);
    void PlaySoundEffect(s32);
    extern void *gUiMode;

    if (!IsUiCancelAvailable()) return 0;
    switch (((UiModeState *)gUiMode)->current) {
    case 1: Ov000_InfoWindow_Cancel(); break;
    case 2: CancelScreenTransition(); break;
    }
    PlaySoundEffect(SOUND_MENU_CLOSE);
    return 1;
}

/* Delete the UI mode screen's sprite objects (those at UI_MODE_SPRITE_Z). */
void DeleteUiModeSprites(void) {
    M2C_UNK DeleteSpriteObjectsWithZ(s32);
    DeleteSpriteObjectsWithZ(UI_MODE_SPRITE_Z);
}

/* Intentionally empty UI-mode screen hook; nothing references it in this build. */
void UiModeScreenNoOp(void) {

}

/* Sub-screen UI script step: while the requested UI mode has not become current
 * yet, restart the sprite's animation at label 2 (the waiting state); once it
 * has, the switch is done and the script carries on. */
void WaitForUiModeSwitch(void *sprite){void GotoSpriteAnimationLabel(void *,s32);extern void *gUiMode;if(M2C_FIELD(gUiMode,s16 *,2)==M2C_FIELD(gUiMode,s16 *,4))return;GotoSpriteAnimationLabel(sprite,2);}

/* Sub-screen UI script step: create the sprite that restores the regular UI
 * mode's screen after the sub screen, as a child of `owner` - its class script
 * fades the sub screen out and creates the current mode's sprite while holding
 * the map view. */
void CreateUiModeRestoreSprite(s32 owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gUiModeRestoreClass;
    CreateSpriteObject(&gUiModeRestoreClass, owner);
}

/* Apply the UI mode SetUiMode asked for, once the screen change covering it has
 * finished: move the current mode to the previous one, make the requested mode
 * current, and create the mode-switch transition sprite owned by `owner`. */
void ApplyUiModeSwitch(s32 owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gUiModeSwitchClass;
    extern void *gUiMode;
    ((UiModeState *)gUiMode)->previous = ((UiModeState *)gUiMode)->current;
    ((UiModeState *)gUiMode)->current = ((UiModeState *)gUiMode)->requested;
    CreateSpriteObject(&gUiModeSwitchClass, owner);
}

/* Initialises the 3D sprite engine of the current screen: loads the shared setup
   block, runs the sub engine's teardown, clears the sprite bank's low control
   bits, sets up the sprite source banks and texture, then enables the five
   sprite layers (bits 4..8 of the bank's flags word). */
void func_020d908c(void) {
    M2C_UNK ScheduleBattleEndSpriteRemoval(void);
    void Apply3DSpriteLayout(void *);
    void Reset3DSpriteBankState(void);
    void Reset3DSpriteCorners(void);
    void LoadUiGraphics(void);
    void LoadGraphicsBlock(M2C_UNK *, M2C_UNK);
    void OffsetTileIndices(void *, s32, s32);
    void CopyToObjPaletteShadow(M2C_UNK *, s32, s32);
    void LoadScenePanelGraphicsOnBothEngines(void);
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern u16 data_020f4ea8[6];
    extern M2C_UNK data_020efad4;
    extern M2C_UNK data_020f28f0;
    extern M2C_UNK data_020f28d0;
    SetupParams12 setup;
    void *savedEngine;
    u16 *volatile bankFlags;
    u16 *volatile layer1;
    u16 *volatile layer2;
    u16 *volatile layer3;
    u16 *volatile layer4;
    u16 *volatile layer5;
    s32 i;
    setup = *(const SetupParams12 *)data_020f4ea8;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    ScheduleBattleEndSpriteRemoval();
    gCur3DSpriteEngine = savedEngine;
    bankFlags = (u16 *)*(void **)gCur3DSpriteEngine;
    *bankFlags = (u16)(*bankFlags & ~7);
    Apply3DSpriteLayout(&setup);
    Reset3DSpriteBankState();
    Reset3DSpriteCorners();
    LoadUiGraphics();
    LoadGraphicsBlock(&data_020efad4, (M2C_UNK)M2C_FIELD(gCur3DSpriteEngine, void **, 0x18));
    LoadGraphicsBlock(&data_020f28f0, (M2C_UNK)M2C_FIELD(gCur3DSpriteEngine, void **, 0x2C));
    OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, void **, 0x2C), 0x800, 0x1000);
    CopyToObjPaletteShadow(&data_020f28d0, 0x20, 0x20);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 0x8);
    LoadScenePanelGraphicsOnBothEngines();
    layer1 = (u16 *)*(void **)gCur3DSpriteEngine;
    *layer1 = (u16)(*layer1 | 0x10);
    layer2 = (u16 *)*(void **)gCur3DSpriteEngine;
    *layer2 = (u16)(*layer2 | 0x20);
    layer3 = (u16 *)*(void **)gCur3DSpriteEngine;
    *layer3 = (u16)(*layer3 | 0x40);
    layer4 = (u16 *)*(void **)gCur3DSpriteEngine;
    *layer4 = (u16)(*layer4 | 0x80);
    layer5 = (u16 *)*(void **)gCur3DSpriteEngine;
    *layer5 = (u16)(*layer5 | 0x100);
}

/* Clears the UI screen's two base 3D sprite layers (0 and 1) on the current
 * engine and marks both for rebuild. */
void ClearUiScreenLayers(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    extern void *gCur3DSpriteEngine;
    Clear3DSpriteLayer(0);
    Clear3DSpriteLayer(1);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER0);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER1);
}

/* Thunk forwarding to Ov000_InfoWindow_Create: create the info window and its
 * sprite. */
void Ov000_InfoWindow_CreateThunk(void) {
    M2C_UNK Ov000_InfoWindow_Create();
    Ov000_InfoWindow_Create();
}

/* Thunk forwarding to Ov000_InfoWindow_Destroy: destroy the info window and
 * its sprite. */
void Ov000_InfoWindow_DestroyThunk(void) {
    M2C_UNK Ov000_InfoWindow_Destroy();
    Ov000_InfoWindow_Destroy();
}

/* Create the screen-change sprite for the current UI mode, handing it the mode's
 * parameter (the chosen list row for the modes that take one). */
void CreateUiModeScreenChange(void) {
    void CreateScreenChangeSprite(s32);
    extern void *gUiMode;
    CreateScreenChangeSprite(((UiModeState *) gUiMode)->param);
}

/* Thunk forwarding to DeleteScreenChangeSprite: delete the screen-change
 * sprite. */
void DeleteScreenChangeSpriteThunk(void) {
    M2C_UNK DeleteScreenChangeSprite();
    DeleteScreenChangeSprite();
}

/* Start a dark fade-out (8 frames) on the sub screen, the fade sprite owned by
 * `parent`, unless the sub-screen UI (UI mode 3) is currently up. */
void FadeOutSubScreen(s32 parent) {
    M2C_UNK StartScreenFadeChildren(s32, s32, s32, s32);
    extern void *gUiMode;
    if (((UiModeState *)gUiMode)->current == UI_MODE_SUB_SCREEN) return;
    StartScreenFadeChildren(TRANSITION_MODE_DARK, 8, DS3D_TARGET_SUB, parent);
}

/* Create a dark screen transition (8 frames) on the sub screen, its transition
 * sprite owned by `parent`, unless the sub-screen UI (UI mode 3) is currently up. */
void CreateSubScreenTransition(s32 parent) {
    M2C_UNK CreateScreenTransitionChildren(s32, s32, s32, s32);
    extern void *gUiMode;
    if (((UiModeState *)gUiMode)->current == UI_MODE_SUB_SCREEN) return;
    CreateScreenTransitionChildren(TRANSITION_MODE_DARK, 8, DS3D_TARGET_SUB, parent);
}

/* Create the sprite of the current UI mode from that mode's sprite class: the
 * +0x04 pointer of its record in the per-mode screen class table (read through
 * the data_0212c4fc label), owned by layer 8 of the sub screen's engine. */
void CreateUiModeSprite(void) {
    M2C_UNK CreateSpriteFromClass(void *, s32);
    extern void *gUiMode;
    extern M2C_UNK data_0212c4fc;
    s16 mode;

    mode = ((UiModeState *) gUiMode)->current;
    CreateSpriteFromClass(*(void **) ((u8 *) &data_0212c4fc + mode * UI_MODE_ENTRY_SIZE), 8);
}

/* Create the current UI mode's sprite object owned by `owner` (the mode's class
 * comes from gUiModeSpriteClasses). */
void CreateUiModeChildSprite(s32 owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, s32);
    extern void *gUiMode;
    extern M2C_UNK gUiModeSpriteClasses;

    CreateSpriteObject(*(M2C_UNK **)((u8 *)&gUiModeSpriteClasses + M2C_FIELD(gUiMode, s16 *, 2) * 12), owner);
}

/* Starts the sub-screen UI in the battle map mode (mode 1) with no parameter. */
void CreateSubScreenUi(void) {
    void StartSubScreenUi(M2C_UNK, M2C_UNK);
    StartSubScreenUi(UI_MODE_BATTLE_MAP, 0);
}

/* Start the sub-screen UI for the UI mode currently in effect, with that mode's
 * parameter. */
void StartSubScreenUiForCurrentMode(void) {
    extern void *gUiMode;
    StartSubScreenUi(((UiModeState *)gUiMode)->current, ((UiModeState *)gUiMode)->param);
}

/* Thunk forwarding to CreateMatchingScreen: create the wireless matching
 * screen owned by `owner`. */
void CreateMatchingScreenThunk(void *owner) {
    M2C_UNK CreateMatchingScreen(void *);
    CreateMatchingScreen(owner);
}

/* Tail-call alias for InitResultEntity, forwarding the entity through. */
void InitResultEntityThunk(void *entity) {
    void InitResultEntity(void *);
    InitResultEntity(entity);
}

/* Processes two current-entity slots, creating/updating linked objects for an entity when conditions allow. */
void func_020d93e0(void *entity) {
    s32 IsLinkSessionActive(void);
    s32 IsSessionResultHandled(void);
    s32 GetOverlayEventFlags(void);
    s32 FindTextLayer(void);
    void StartWindowClose(void);
    void *CreateTextLayer(void *);
    void RenderTextLayerMessage(void *, s32, s32, u32);
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain;

    void *savedEntity;
    s32 i;
    void *created;

    if (!IsLinkSessionActive()) return;
    if (IsSessionResultHandled()) return;
    if (!GetOverlayEventFlags()) return;
    M2C_FIELD(entity, u16 *, 0x48) |= 0x1000;
    if (FindTextLayer()) StartWindowClose();
    savedEntity = gCur3DSpriteEngine;
    for (i = 0; i < 2; i++) {
        gCur3DSpriteEngine = (i == 0) ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        if (M2C_FIELD(entity, u8 *, 0x44) == 0 && gCur3DSpriteEngine != g3DSpriteEngineMain) continue;
        if (M2C_FIELD(entity, u8 *, 0x44) == 1 && gCur3DSpriteEngine != g3DSpriteEngineSub) continue;
        if (M2C_FIELD(entity, u8 *, 0x44) == 3 && gCur3DSpriteEngine != savedEntity) continue;
        created = CreateTextLayer(entity);
        RenderTextLayerMessage(created, 2, M2C_FIELD(entity, u16 *, 0x46) << 5, 0x44000001);
        M2C_FIELD(created, u32 *, 0x58) |= 0x1000;
    }
    gCur3DSpriteEngine = savedEntity;
}

/* Resume a UI screen sprite's own animation once its slide tween has finished
 * (the tween's frame counter has reached its duration). */
void ResumeUiSpriteAnimationWhenTweenDone(void *object) {
    void Sprite_ResumeAnimation(void *);
    SpriteTween *tween;
    u8 finished;

    tween = ((UiScreenSprite *)object)->tween;
    finished = tween->current == tween->duration;
    if (!finished) return;
    Sprite_ResumeAnimation(object);
}

/* Thunk forwarding to UpdateMainEngineMapScroll through its veneer: run
 * `scrollEffect` on the main sprite engine. */
void UpdateMainEngineMapScrollVeneerThunk(void *scrollEffect) {
    void UpdateMainEngineMapScrollVeneer(void *);
    UpdateMainEngineMapScrollVeneer(scrollEffect);
}

/* Thunk forwarding to UpdateMainEngineMapScroll: run `scrollEffect` on the
 * main sprite engine. */
void UpdateMainEngineMapScrollThunk(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScroll(void *);
    UpdateMainEngineMapScroll(scrollEffect);
}

/* Thunk forwarding to UpdateMainEngineMapScroll through its trampoline:
 * run `scrollEffect` on the main sprite engine. */
void UpdateMainEngineMapScrollThunk2(void *scrollEffect) {
    void UpdateMainEngineMapScrollThunk5(void *);
    UpdateMainEngineMapScrollThunk5(scrollEffect);
}

/* Thunk: second-level entry that runs the main sprite engine's map-scroll
 * update, forwarded through UpdateMainEngineMapScrollThunk4. */
void UpdateMainEngineMapScrollThunk3(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScrollThunk4(void *);
    UpdateMainEngineMapScrollThunk4(scrollEffect);
}

/* Thunk forwarding to the link-mode unit slot list drawer: draw the connected
 * players' unit slots for `menu`. */
void DrawLinkUnitSlotListThunk(void *menu) {
    void DrawLinkUnitSlotListEntry(void *);
    DrawLinkUnitSlotListEntry(menu);
}

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded through DrawLinkUnitSlotListThunk2. */
void DrawLinkUnitSlotListThunk3(void *menu) {
    void DrawLinkUnitSlotListThunk2(void *);
    DrawLinkUnitSlotListThunk2(menu);
}

/* Thunk: second-level entry that advances the unit-list menu sprite's
 * animation, forwarded through UpdateUnitListAnimationThunk. */
void UpdateUnitListAnimationThunk2(void *menu) {
    M2C_UNK UpdateUnitListAnimationThunk(void *);
    UpdateUnitListAnimationThunk(menu);
}

/* Thunk: second-level entry that advances the unit-list menu sprite's
 * animation, forwarded through the UpdateUnitListAnimation trampoline. */
void UpdateUnitListAnimationThunk3(void *menu) {
    M2C_UNK UpdateUnitListAnimationEntry(void *);
    UpdateUnitListAnimationEntry(menu);
}

/* Thunk: second-level entry that draws the unit-slot list for `menu`,
 * forwarded through DrawUnitSlotListThunk. */
void DrawUnitSlotListThunk2(void *menu) {
    void DrawUnitSlotListThunk(void *);
    DrawUnitSlotListThunk(menu);
}

/* Thunk forwarding to DrawUnitSlotList through DrawUnitSlotListVeneer5: draw the
 * unit-slot list for `menu`. */
void DrawUnitSlotListThunk3(void *menu) {
    void DrawUnitSlotListVeneer5(void *);
    DrawUnitSlotListVeneer5(menu);
}

/* Thunk: entry that draws the unit-slot list for `menu`, forwarded through
 * DrawUnitSlotListVeneer2. */
void DrawUnitSlotListVeneer3(void *menu) {
    void DrawUnitSlotListVeneer2(void *);
    DrawUnitSlotListVeneer2(menu);
}

/* Thunk: entry that draws the unit-slot list for `menu`, forwarded through
 * DrawUnitSlotListVeneer6 (the DrawUnitSlotList veneer). */
void DrawUnitSlotListVeneer4(void *menu) {
    void DrawUnitSlotListVeneer6(void *);
    DrawUnitSlotListVeneer6(menu);
}

/* Thunk: second-level entry that draws the link-mode player-list panel for
 * `menu`, forwarded through DrawLinkPlayerListPanelThunk. */
void DrawLinkPlayerListPanelThunk2(void *menu) {
    void DrawLinkPlayerListPanelThunk(void *);
    DrawLinkPlayerListPanelThunk(menu);
}

/* Thunk: entry that draws the link-mode player-list panel for `menu`,
 * forwarded through DrawLinkPlayerListPanelThunk4. */
void DrawLinkPlayerListPanelThunk3(void *menu) {
    M2C_UNK DrawLinkPlayerListPanelThunk4(void *);
    DrawLinkPlayerListPanelThunk4(menu);
}

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunk. */
void DrawOnlinePlayerListPanelThunk2(void) {
    void DrawOnlinePlayerListPanelThunk(void);
    DrawOnlinePlayerListPanelThunk();
}

/* Thunk: entry that draws the online player-list panel for `menu`, forwarded
 * through DrawOnlinePlayerListPanelEntry. */
void DrawOnlinePlayerListPanelThunk3(void *menu) {
    M2C_UNK DrawOnlinePlayerListPanelEntry(void *);
    DrawOnlinePlayerListPanelEntry(menu);
}

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunkAltEntry (a thunk to DrawOnlinePlayerListPanelThunkAlt). */
void DrawOnlinePlayerListPanelThunk4(void) {
    M2C_UNK DrawOnlinePlayerListPanelThunkAltEntry();
    DrawOnlinePlayerListPanelThunkAltEntry();
}

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunkAlt2. */
void DrawOnlinePlayerListPanelThunkAlt3(void) {
    void DrawOnlinePlayerListPanelThunkAlt2(void);
    DrawOnlinePlayerListPanelThunkAlt2();
}

/* Thunk: entry that draws the communication player-list panel for `panel`,
 * forwarded through DrawPlayerListPanelThunk. */
void DrawPlayerListPanelThunk2(void *panel) {
    void DrawPlayerListPanelThunk(void *);
    DrawPlayerListPanelThunk(panel);
}

/* Thunk: entry that draws the communication player-list panel for `panel`,
 * forwarded through DrawPlayerListPanelThunkAlt. */
void DrawPlayerListPanelThunkAlt2(void *panel) {
    void DrawPlayerListPanelThunkAlt(void *);
    DrawPlayerListPanelThunkAlt(panel);
}

/* Thunk: entry that steps the player-list panel's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollThunk. */
void UpdatePlayerListPanelScrollThunk2(void *panel) {
    void UpdatePlayerListPanelScrollThunk(void *);
    UpdatePlayerListPanelScrollThunk(panel);
}

/* Thunk: entry that steps the player-list panel's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollThunkAlt. */
void UpdatePlayerListPanelScrollThunkAlt2(void *panel) {
    void UpdatePlayerListPanelScrollThunkAlt(void *);
    UpdatePlayerListPanelScrollThunkAlt(panel);
}

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry2. */
void UpdatePlayerListPanelScrollAltThunk(void *panel) {
    void UpdatePlayerListPanelScrollAltEntry2(void *);
    UpdatePlayerListPanelScrollAltEntry2(panel);
}

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry3. */
void UpdatePlayerListPanelScrollAltThunk2(void *panel) {
    void UpdatePlayerListPanelScrollAltEntry3(void *);
    UpdatePlayerListPanelScrollAltEntry3(panel);
}

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry4. */
void UpdatePlayerListPanelScrollAltThunk4(void *panel) {
    void UpdatePlayerListPanelScrollAltEntry4(void *);
    UpdatePlayerListPanelScrollAltEntry4(panel);
}

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry5. */
void UpdatePlayerListPanelScrollAltThunk3(void *panel) {
    void UpdatePlayerListPanelScrollAltEntry5(void *);
    UpdatePlayerListPanelScrollAltEntry5(panel);
}

void func_020d9640(void *arg0) {
    M2C_UNK func_ov009_022241dc();
    if (!(M2C_FIELD(arg0, u16 *, 0x48) & 1)) {
        return;
    }
    func_ov009_022241dc();
}

/* Resume the player-list panel's sprite animation, except while this is the
 * local player's panel (flags bit 0) and the single-card link is still
 * announcing the players. */
void ResumePlayerListPanelAnimation(void *panel) {
    s32 IsLinkAnnouncePending();
    if ((M2C_FIELD(panel, u16 *, 0x48) & 1) && (IsLinkAnnouncePending() != 0)) {
        return;
    }
    Sprite_ResumeAnimation(panel);
}

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry. */
void SetupVersusRankMenuThunk(void *entity) {
    void SetupVersusRankMenuEntry(void *);
    SetupVersusRankMenuEntry(entity);
}

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry2. */
void SetupVersusRankMenuThunk2(void *entity) {
    void SetupVersusRankMenuEntry2(void *);
    SetupVersusRankMenuEntry2(entity);
}

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry3. */
void SetupVersusRankMenuThunk3(void *entity) {
    void SetupVersusRankMenuEntry3(void *);
    SetupVersusRankMenuEntry3(entity);
}

/* Thunk: dispatch slot that sets up the versus-rank menu, forwarded through
 * SetupVersusRankMenuEntry4. */
void SetupVersusRankMenuThunk4(void *entity) {
    void SetupVersusRankMenuEntry4(void *);
    SetupVersusRankMenuEntry4(entity);
}

/* Thunk: dispatch slot that runs the menu's confirm input for `menu`, forwarded
 * through MenuConfirmInputEntry to MenuConfirmInput. */
void MenuConfirmInputThunk2(void *menu) {
    void MenuConfirmInputEntry(void *);
    MenuConfirmInputEntry(menu);
}

/* Thunk: forward the menu screen's input handling for `menu` through
 * MenuConfirmInputEntry2 to MenuConfirmInput. */
void MenuConfirmInputThunk(void *menu) {
    void MenuConfirmInputEntry2(void *);
    MenuConfirmInputEntry2(menu);
}

/* Thunk: dispatch slot that runs the matching menu's confirm input for `menu`,
 * forwarded through MatchingMenuConfirmInputEntry to MatchingMenuConfirmInput. */
void MatchingMenuConfirmInputThunk(void *menu) {
    void MatchingMenuConfirmInputEntry(void *);
    MatchingMenuConfirmInputEntry(menu);
}

/* Thunk forwarding to MatchingMenuConfirmInput through MatchingMenuConfirmInputEntry2: run the
 * matching/link menu's confirm input handler on `menu`. */
void MatchingMenuConfirmInputThunk2(void *menu) {
    void MatchingMenuConfirmInputEntry2(void *);
    MatchingMenuConfirmInputEntry2(menu);
}

/* UI-mode dispatch tail-call thunk: hide the matching menu and reset its
 * option tween (forwards to HideMatchingMenuAlt). */
M2C_UNK HideMatchingMenuAltThunk(void *menu) {
    M2C_UNK HideMatchingMenuAltEntry2();
    return HideMatchingMenuAltEntry2(menu);
}

/* UI-mode dispatch tail-call thunk: hide the matching menu and reset its
 * option tween (forwards to HideMatchingMenuAlt). */
M2C_UNK HideMatchingMenuAltThunk2(void *menu) {
    M2C_UNK HideMatchingMenuAltEntry();
    return HideMatchingMenuAltEntry(menu);
}

/* UI-mode dispatch tail-call thunk: hide the matching menu for `menu`,
 * forwarded through HideMatchingMenuEntry to HideMatchingMenu. */
M2C_UNK HideMatchingMenuThunk(void *menu) {
    M2C_UNK HideMatchingMenuEntry();
    return HideMatchingMenuEntry(menu);
}

/* UI-mode dispatch tail-call thunk: hide the matching menu for `menu`,
 * forwarded through HideMatchingMenuEntry2 to HideMatchingMenu. */
M2C_UNK HideMatchingMenuThunk2(void *menu) {
    M2C_UNK HideMatchingMenuEntry2();
    return HideMatchingMenuEntry2(menu);
}

/* UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`,
 * forwarded through SetupMatchingMenuEntry to SetupMatchingMenu. */
void SetupMatchingMenuThunk(void *entity) {
    void SetupMatchingMenu(void *);
    SetupMatchingMenu(entity);
}

/* UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`,
 * forwarded through SetupMatchingMenuEntry2 to SetupMatchingMenu. */
void SetupMatchingMenuThunk2(void *entity) {
    void SetupMatchingMenu(void *);
    SetupMatchingMenu(entity);
}

/* UI-mode dispatch thunk for a matching-menu mode with no action: the call
 * chain ends at the empty handler MatchingMenuNoOpHandler. */
void MatchingMenuNoOpThunk(void) {
    void MatchingMenuNoOpEntry();
    MatchingMenuNoOpEntry();
}

/* UI-mode dispatch thunk for a matching-menu mode with no action: forwarded
 * through MatchingMenuNoOpEntry2, the chain ends at the empty handler MatchingMenuNoOpHandler. */
void MatchingMenuNoOpThunk2(void) {
    void MatchingMenuNoOpEntry2();
    MatchingMenuNoOpEntry2();
}

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntry2 to SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk(void *entity) {
    void SetupMatchingMenuAlt(void *);
    SetupMatchingMenuAlt(entity);
}

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntry3 to SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk2(void *entity) {
    void SetupMatchingMenuAlt(void *);
    SetupMatchingMenuAlt(entity);
}

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntryThunk (a thunk to SetupMatchingMenuAltEntry) to
 * SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk3(void *entity) {
    void SetupMatchingMenuAlt(void *);
    SetupMatchingMenuAlt(entity);
}

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntryThunk2 (a thunk to SetupMatchingMenuAltEntry) to
 * SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk4(void *entity) {
    void SetupMatchingMenuAlt(void *);
    SetupMatchingMenuAlt(entity);
}

/* UI-mode dispatch thunk: handle input for the unit-preview menu, forwarded
 * through UnitPreviewMenuInputEntry to UnitPreviewMenuInput. */
void UnitPreviewMenuInputThunk(void) {
    void UnitPreviewMenuInputEntry();
    UnitPreviewMenuInputEntry();
}

/* UI-mode dispatch thunk: handle input for the unit-preview menu, forwarded
 * through UnitPreviewMenuInputEntry2 to UnitPreviewMenuInput. */
void UnitPreviewMenuInputThunk2(void) {
    void UnitPreviewMenuInputEntry2();
    UnitPreviewMenuInputEntry2();
}

/* UI-mode dispatch thunk for a unit-preview mode with no input action:
 * forwarded through UnitPreviewNoOpEntry, the chain ends at the empty handler
 * UnitPreviewNoOpHandler. */
void UnitPreviewNoOpThunk(void) {
    void UnitPreviewNoOpEntry();
    UnitPreviewNoOpEntry();
}

/* UI-mode dispatch thunk for a unit-preview mode with no input action:
 * forwarded through UnitPreviewNoOpEntry2, the chain ends at the empty handler
 * UnitPreviewNoOpHandler. */
void UnitPreviewNoOpThunk2(void) {
    void UnitPreviewNoOpEntry2();
    UnitPreviewNoOpEntry2();
}

/* UI-mode dispatch thunk: handle input for the unit-deploy menu, forwarded
 * through UnitDeployMenuInputEntry2 to UnitDeployMenuInput. */
void UnitDeployMenuInputThunk(void) {
    void UnitDeployMenuInputEntry2();
    UnitDeployMenuInputEntry2();
}

/* UI-mode dispatch thunk: handle input for the unit-deploy menu, forwarded
 * through UnitDeployMenuInputEntry3 to UnitDeployMenuInput. */
void UnitDeployMenuInputThunk2(void) {
    void UnitDeployMenuInputEntry3();
    UnitDeployMenuInputEntry3();
}

/* UI-mode dispatch thunk: handle input for the unit-deploy menu, forwarded
 * through UnitDeployMenuInputEntryThunk to UnitDeployMenuInput. */
void UnitDeployMenuInputThunk3(void *arg0) {
    void UnitDeployMenuInputEntryThunk(void *);
    UnitDeployMenuInputEntryThunk(arg0);
}

/* UI-mode dispatch thunk: handle input for the unit-deploy menu, forwarded
 * through UnitDeployMenuInputEntryThunk2 and UnitDeployMenuInputEntry to UnitDeployMenuInput. */
void UnitDeployMenuInputThunk4(void) {
    void UnitDeployMenuInputEntryThunk2();
    UnitDeployMenuInputEntryThunk2();
}

/* UI-mode dispatch thunk: hide the unit-preview scene, forwarded through
 * HideUnitPreviewSceneEntry to HideUnitPreviewScene. */
void HideUnitPreviewSceneThunk(void) {
    void HideUnitPreviewSceneEntry();
    HideUnitPreviewSceneEntry();
}

/* UI-mode dispatch thunk: hide the unit-preview scene, forwarded through
 * HideUnitPreviewSceneEntry2 to HideUnitPreviewScene. */
void HideUnitPreviewSceneThunk2(void) {
    void HideUnitPreviewSceneEntry2();
    HideUnitPreviewSceneEntry2();
}

/* UI-mode dispatch thunk for a unit-preview mode with no input action:
 * forwarded through UnitPreviewNoOpEntry3, the chain ends at the empty handler
 * UnitPreviewNoOpHandler2. */
void UnitPreviewNoOpThunk3(void) {
    void UnitPreviewNoOpEntry3();
    UnitPreviewNoOpEntry3();
}

/* UI-mode dispatch thunk for a unit-preview mode with no input action:
 * forwarded through UnitPreviewNoOpEntry4, the chain ends at the empty handler
 * UnitPreviewNoOpHandler2. */
void UnitPreviewNoOpThunk4(void) {
    void UnitPreviewNoOpEntry4();
    UnitPreviewNoOpEntry4();
}

/* UI-mode dispatch thunk: hide the unit-deploy scene, forwarded through
 * HideUnitDeploySceneEntry2 to HideUnitDeployScene. */
void HideUnitDeploySceneThunk(void) {
    void HideUnitDeploySceneEntry2();
    HideUnitDeploySceneEntry2();
}

/* UI-mode dispatch thunk: hide the unit-deploy scene, forwarded through
 * HideUnitDeploySceneEntry3 to HideUnitDeployScene. */
void HideUnitDeploySceneThunk3(void *menu) {
    void HideUnitDeploySceneEntry3(void *);
    HideUnitDeploySceneEntry3(menu);
}

/* UI-mode dispatch thunk: hide the unit-deploy scene, forwarded through
 * HideUnitDeploySceneEntryThunk2 to HideUnitDeployScene. */
void HideUnitDeploySceneThunk2(void) {
    void HideUnitDeploySceneEntryThunk2();
    HideUnitDeploySceneEntryThunk2();
}

/* UI-mode dispatch thunk: hide the unit-deploy scene, forwarded through
 * HideUnitDeploySceneEntryThunk and HideUnitDeploySceneEntry to HideUnitDeployScene. */
void HideUnitDeploySceneThunk4(void) {
    void HideUnitDeploySceneEntryThunk();
    HideUnitDeploySceneEntryThunk();
}

/* UI-mode dispatch thunk: set up the unit-preview scene on screen 0, forwarded
 * to SetupUnitPreviewSceneSide0. */
void SetupUnitPreviewSceneSide0Thunk(void *menu) {
    void SetupUnitPreviewSceneSide0(void *);
    SetupUnitPreviewSceneSide0(menu);
}

/* UI-mode dispatch thunk: set up the unit-preview scene on side 1, forwarded
 * to SetupUnitPreviewSceneSide1. */
void SetupUnitPreviewSceneSide1Thunk(void *menu) {
    void SetupUnitPreviewSceneSide1(void *);
    SetupUnitPreviewSceneSide1(menu);
}

/* UI-mode dispatch thunk: set up the online scene for side 0, forwarding the
 * work object to SetupSceneSide0. */
void SetupSceneSide0Thunk(void *setup) {
    M2C_UNK SetupSceneSide0(void *);
    SetupSceneSide0(setup);
}

/* UI-mode dispatch thunk: set up the online scene for side 1, forwarding the
 * work object to SetupSceneSide1. */
void SetupSceneSide1Thunk(void *setup) {
    M2C_UNK SetupSceneSide1(void *);
    SetupSceneSide1(setup);
}

/* UI-mode dispatch thunk: set up the online match scene for side 0, forwarding
 * the work object to SetupMatchSceneSide0. */
void SetupMatchSceneSide0Thunk(void *setup) {
    M2C_UNK SetupMatchSceneSide0(void *);
    SetupMatchSceneSide0(setup);
}

/* UI-mode dispatch thunk: set up the online match scene for side 1, forwarding
 * the work object to SetupMatchSceneSide1. */
void SetupMatchSceneSide1Thunk(void *setup) {
    M2C_UNK SetupMatchSceneSide1(void *);
    SetupMatchSceneSide1(setup);
}

/* UI-mode dispatch thunk: set up the online matching-unit scene for side 0,
 * forwarding the work object to SetupMatchingUnitSceneSide0. */
void SetupMatchingUnitSceneSide0Thunk(void *menu) {
    M2C_UNK SetupMatchingUnitSceneSide0(void *);
    SetupMatchingUnitSceneSide0(menu);
}

/* UI-mode dispatch thunk: set up the matching-unit scene on side 1, forwarded
 * to SetupMatchingUnitSceneSide1. */
void SetupMatchingUnitSceneSide1Thunk(void *menu) {
    void SetupMatchingUnitSceneSide1(void *);
    SetupMatchingUnitSceneSide1(menu);
}

/* UI-mode dispatch thunk: advance the link-lobby (single-card Download Play)
 * menu for one frame, forwarded through LinkLobbyMenuUpdateEntry to the
 * lobby's per-frame update (LinkLobbyMenuUpdate). */
void LinkLobbyMenuUpdateThunk(void) {
    M2C_UNK LinkLobbyMenuUpdateEntry();
    LinkLobbyMenuUpdateEntry();
}

/* UI-mode dispatch thunk: run the link menu's page-flip update, forwarded
 * through LinkLobbyMenuUpdateEntry2 to LinkLobbyMenuUpdate. */
void LinkLobbyMenuUpdateThunk2(void) {
    void LinkLobbyMenuUpdateEntry2();
    LinkLobbyMenuUpdateEntry2();
}

/* UI-mode dispatch thunk: run the link menu's per-frame update, forwarded through
 * LinkMenuUpdateEntry to LinkMenuUpdate. */
void LinkMenuUpdateThunk(void) {
    void LinkMenuUpdateEntry();
    LinkMenuUpdateEntry();
}

/* UI-mode dispatch thunk: run the link menu's per-frame update, forwarded through
 * LinkMenuUpdateEntry2 to LinkMenuUpdate. */
void LinkMenuUpdateThunk2(void) {
    void LinkMenuUpdateEntry2();
    LinkMenuUpdateEntry2();
}

/* UI-mode dispatch thunk: advance an online (Nintendo WFC) player-list menu
 * for one frame, forwarded through OnlineMenuUpdateEntry to the menu's
 * per-frame update (func_020df718). */
void OnlineMenuUpdateThunk(void) {
    M2C_UNK OnlineMenuUpdateEntry();
    OnlineMenuUpdateEntry();
}

/* UI-mode dispatch thunk: run the link menu's ready/match-start update, forwarded
 * through OnlineMenuUpdateEntry2 to LinkMenuReadyUpdate. */
void LinkMenuReadyUpdateThunk2(void) {
    M2C_UNK OnlineMenuUpdateEntry2();
    OnlineMenuUpdateEntry2();
}

/* UI-mode dispatch thunk: advance the link menu's page-flip view for one frame,
 * forwarded through LinkMenuPageFlipUpdateEntry to LinkMenuPageFlipUpdate. */
void LinkMenuPageFlipUpdateThunk(void) {
    M2C_UNK LinkMenuPageFlipUpdateEntry();
    LinkMenuPageFlipUpdateEntry();
}

/* UI-mode dispatch thunk: advance the link menu's page-flip view for one frame,
 * forwarded through LinkMenuPageFlipUpdateEntry2 to LinkMenuPageFlipUpdate. */
void LinkMenuPageFlipUpdateThunk2(void) {
    M2C_UNK LinkMenuPageFlipUpdateEntry2();
    LinkMenuPageFlipUpdateEntry2();
}

/* UI-mode dispatch thunk: close the local-wireless (single-card) link menu,
 * forwarded through CloseLinkMenuEntry to CloseLinkMenu. */
void CloseLinkMenuThunk(void) {
    M2C_UNK CloseLinkMenuEntry();
    CloseLinkMenuEntry();
}

/* UI-mode dispatch thunk: close the link menu, forwarding the menu object
 * unchanged through CloseLinkMenuEntry2 to CloseLinkMenu. */
M2C_UNK CloseLinkMenuThunk2(void *menu) {
    M2C_UNK CloseLinkMenuEntry2(void *);
    return CloseLinkMenuEntry2(menu);
}

/* UI-mode dispatch thunk: start the online menu panel's slide-out animation,
 * forwarded to SlideOutOnlineMenu. */
void SlideOutOnlineMenuThunk(void *menu) {
    M2C_UNK SlideOutOnlineMenu();
    SlideOutOnlineMenu(menu);
}

/* UI-mode dispatch thunk: hide the online menu's button and child sprites,
 * forwarded through HideOnlineMenuSpritesEntry to HideOnlineMenuSprites. */
void HideOnlineMenuSpritesThunk(void) {
    M2C_UNK HideOnlineMenuSpritesEntry();
    HideOnlineMenuSpritesEntry();
}

/* UI-mode dispatch thunk: dismiss the online menu, forwarding the menu object
 * unchanged to DismissOnlineMenu. */
M2C_UNK DismissOnlineMenuThunk(void *menu) {
    M2C_UNK DismissOnlineMenu(void *);
    return DismissOnlineMenu(menu);
}

/* UI-mode dispatch thunk: close the online menu, forwarded through
 * CloseOnlineMenuEntry to CloseOnlineMenu. */
void CloseOnlineMenuThunk(void) {
    M2C_UNK CloseOnlineMenuEntry();
    CloseOnlineMenuEntry();
}

/* UI-mode dispatch thunk: dismiss the online menu, forwarded through
 * DismissOnlineMenuEntry to DismissOnlineMenu. */
void DismissOnlineMenuThunk2(void) {
    M2C_UNK DismissOnlineMenuEntry();
    DismissOnlineMenuEntry();
}

/* UI-mode dispatch thunk: close the online menu, forwarded through
 * CloseOnlineMenuEntry3 to CloseOnlineMenu. */
void CloseOnlineMenuThunk2(void) {
    M2C_UNK CloseOnlineMenuEntry3();
    CloseOnlineMenuEntry3();
}

/* UI-mode dispatch thunk: show the link-session close message and post its
 * "SCLC" start request, forwarding the owner object unchanged. */
void ShowLinkSessionCloseMessageThunk(void *owner) {
    void ShowLinkSessionCloseMessage(void *);
    ShowLinkSessionCloseMessage(owner);
}

/* UI-mode dispatch thunk: create the listener that publishes this player's link
 * status mask, forwarding the owner object unchanged. */
M2C_UNK CreateLinkPlayerMaskListenerThunk(s32 owner) {
    M2C_UNK CreateLinkPlayerMaskListener(s32);
    return CreateLinkPlayerMaskListener(owner);
}

/* UI-mode dispatch thunk: refresh the link player status sprites, forwarding the
 * owner object unchanged to RefreshLinkPlayerSprites. */
void RefreshLinkPlayerSpritesThunk(void *owner) {
    void RefreshLinkPlayerSprites(void *);
    RefreshLinkPlayerSprites(owner);
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding the menu object
 * unchanged through SetupVoiceChatMenuEntry to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk(void *entity) {
    void SetupVoiceChatMenuEntry(void *);
    SetupVoiceChatMenuEntry(entity);
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding the menu object
 * unchanged through SetupVoiceChatMenuEntry2 to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk2(void *entity) {
    void SetupVoiceChatMenuEntry2(void *);
    SetupVoiceChatMenuEntry2(entity);
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding the menu object
 * unchanged through SetupVoiceChatMenuEntryAlt to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk3(void *entity) {
    void SetupVoiceChatMenuEntryAlt(void *);
    SetupVoiceChatMenuEntryAlt(entity);
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding through
 * SetupVoiceChatMenuEntry4 to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk4(void) {
    M2C_UNK SetupVoiceChatMenuEntry4();
    SetupVoiceChatMenuEntry4();
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding the menu object
 * unchanged through SetupVoiceChatMenuEntry7 to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk5(void *entity) {
    void SetupVoiceChatMenu(void *);
    SetupVoiceChatMenu(entity);
}

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding through
 * SetupVoiceChatMenuEntry6 to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk6(void) {
    M2C_UNK SetupVoiceChatMenuEntry6();
    SetupVoiceChatMenuEntry6();
}

/* UI-mode dispatch thunk: advance the menu entity's child objects and input,
 * forwarded through VoiceChatMenuUpdateEntry4 to VoiceChatMenuUpdate. */
void UpdateMenuEntityThunk(void *entity) {
    void VoiceChatMenuUpdate(void *);
    VoiceChatMenuUpdate(entity);
}

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry5 to the shared confirm handler
 * (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk2(void *entity) {
    void VoiceChatMenuUpdateEntry5(void *);
    VoiceChatMenuUpdateEntry5(entity);
}

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry6/VoiceChatMenuUpdateEntry to the shared
 * confirm handler (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk3(void *entity) {
    void VoiceChatMenuUpdateEntry6(void *);
    VoiceChatMenuUpdateEntry6(entity);
}

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry2/VoiceChatMenuUpdateEntry
 * to the shared per-frame update VoiceChatMenuUpdate. */
void VoiceChatMenuConfirmInputThunk4(void) {
    M2C_UNK VoiceChatMenuUpdateEntry2();
    VoiceChatMenuUpdateEntry2();
}

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry7 to the shared confirm handler
 * (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk5(void *entity) {
    void VoiceChatMenuUpdateEntry7(void *);
    VoiceChatMenuUpdateEntry7(entity);
}

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry8/VoiceChatMenuUpdateEntry3 to the shared
 * confirm handler (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk6(void *entity) {
    void VoiceChatMenuUpdateEntry8(void *);
    VoiceChatMenuUpdateEntry8(entity);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch. */
void PublishStatusAndStartMatchThunk(void *owner) {
    void PublishStatusAndStartMatch(void *);
    PublishStatusAndStartMatch(owner);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to RequestLinkMatchStart. */
void RequestLinkMatchStartThunk(void *owner) {
    void RequestLinkMatchStart(void *);
    RequestLinkMatchStart(owner);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch2. */
void PublishStatusAndStartMatchThunk2(void *owner) {
    void PublishStatusAndStartMatch2(void *);
    PublishStatusAndStartMatch2(owner);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to ConfirmLinkMenuStart. */
void ConfirmLinkMenuStartThunk(void *owner) {
    void ConfirmLinkMenuStart(void *);
    ConfirmLinkMenuStart(owner);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch3. */
void PublishStatusAndStartMatchThunk3(void *owner) {
    void PublishStatusAndStartMatch3(void *);
    PublishStatusAndStartMatch3(owner);
}

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch4. */
void PublishStatusAndStartMatchThunk4(void *owner) {
    void PublishStatusAndStartMatch4(void *);
    PublishStatusAndStartMatch4(owner);
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded to
 * CloseOnlineMenuImmediateThunk. */
void CloseOnlineMenuImmediateThunk2(void) {
    void CloseOnlineMenuImmediateThunk(void);
    CloseOnlineMenuImmediateThunk();
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateThunk3 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk7(void) {
    M2C_UNK CloseOnlineMenuImmediateThunk3();
    CloseOnlineMenuImmediateThunk3();
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateEntryAlt to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk8(void) {
    M2C_UNK CloseOnlineMenuImmediateEntryAlt();
    CloseOnlineMenuImmediateEntryAlt();
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded to
 * CloseOnlineMenuImmediateThunk4. */
void CloseOnlineMenuImmediateThunk5(void) {
    void CloseOnlineMenuImmediateThunk4(void);
    CloseOnlineMenuImmediateThunk4();
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateThunk10 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk11(void *owner) {
    void CloseOnlineMenuImmediateThunk10(void *);
    CloseOnlineMenuImmediateThunk10(owner);
}

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateEntryAlt3 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk12(void) {
    M2C_UNK CloseOnlineMenuImmediateEntryAlt3();
    CloseOnlineMenuImmediateEntryAlt3();
}

