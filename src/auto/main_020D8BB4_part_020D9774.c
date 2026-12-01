/* Split from main_020D8BB4.c; original range 0x020D9774–0x020D99A8. */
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

void func_020d8bb4(void);

/* Intentionally empty map-config scene hook run by OpenMode1MapList; does nothing in this build. */
void NoOpMapConfigCallback(void);

/* Free-play (map-config mode 1) battle-end hook: intentionally empty in this build. */
void FreePlayBattleEndNoOp(void);

/* Selects the map the battle map uses: stores `mapId` as the current map
 * data's map id (the key into the per-map records). */
void SetCurrentMapId(s16 mapId);

/* Records the parameter (the chosen list row) for the UI mode that was requested. */
void SetUiModeParameter(s32 param);

/* Intentionally empty map-editor start hook run by MapEditor_StartMap right
 * after ResetBattleMap; does nothing in this build. */
void MapEditorStartNoOp(void);

/* Whether the sub screen's UI object exists: the lookup runs on the sub engine,
 * with the current engine put back afterwards. */
u8 HasSubScreenUi(void);

/* Starts the sub-screen UI (UI mode 3) for the requested mode: record the mode and
 * its parameter, clear the previous and current mode, create the sub-screen's
 * sprite on the sub engine and put the old engine back. */
void StartSubScreenUi(M2C_UNK mode, M2C_UNK param);

/* Whether the UI mode switch is still in progress: busy while the screen change
 * that covers the swap is up, while the requested mode has not become current
 * yet, or until the new mode's sprite object has appeared in the sub engine. */
u8 IsUiModeSwitchBusy(void);

/* Rebuild the sub-screen UI on the sub engine: create the sprite for the current
 * UI mode and drop the sub-screen UI objects that were up, then restore the
 * engine the caller was drawing on. */
void RebuildSubScreenUi(void);

/* Enters the sub screen's UI (mode 3): when the sub-screen UI object exists, save
   the current UI mode and switch to mode 3 with the stored parameter, drawing on
   the sub engine. */
void EnterSubScreenUi(void);

/* Leaves the sub screen (mode 3): when its UI object exists, asks for the mode
 * that was saved while it was up, drawing on the sub engine. */
void LeaveSubScreenUi(void);

/* Ask for UI mode `mode` with `param` as the new mode's parameter: returns 0
 * when that mode is already in effect, 1 once the switch is requested. */
s32 SetUiMode(s32 mode, s32 param);

/* The UI mode in effect (UiModeState.current). */
s32 GetUiMode(void);

/* Whether the X (cancel) key does anything in the current UI mode: mode 1 (the
 * battle map) can toggle the map info window's panel and mode 2 can cancel its
 * screen change. */
s32 IsUiCancelAvailable(void);

/* Handles the X (cancel) key for the current UI mode: when the mode can take a
 * cancel, runs its close handler - toggles the battle-info window's panel
 * (mode 1) or cancels the screen transition (mode 2) - plays the close sound
 * and reports the key as consumed. */
s32 HandleUiCancel(void);

/* Delete the UI mode screen's sprite objects (those at UI_MODE_SPRITE_Z). */
void DeleteUiModeSprites(void);

/* Intentionally empty UI-mode screen hook; nothing references it in this build. */
void UiModeScreenNoOp(void);

/* Sub-screen UI script step: while the requested UI mode has not become current
 * yet, restart the sprite's animation at label 2 (the waiting state); once it
 * has, the switch is done and the script carries on. */
void WaitForUiModeSwitch(void *sprite);

/* Sub-screen UI script step: create the sprite that restores the regular UI
 * mode's screen after the sub screen, as a child of `owner` - its class script
 * fades the sub screen out and creates the current mode's sprite while holding
 * the map view. */
void CreateUiModeRestoreSprite(s32 owner);

/* Apply the UI mode SetUiMode asked for, once the screen change covering it has
 * finished: move the current mode to the previous one, make the requested mode
 * current, and create the mode-switch transition sprite owned by `owner`. */
void ApplyUiModeSwitch(s32 owner);

/* Initialises the 3D sprite engine of the current screen: loads the shared setup
   block, runs the sub engine's teardown, clears the sprite bank's low control
   bits, sets up the sprite source banks and texture, then enables the five
   sprite layers (bits 4..8 of the bank's flags word). */
void func_020d908c(void);

/* Clears the UI screen's two base 3D sprite layers (0 and 1) on the current
 * engine and marks both for rebuild. */
void ClearUiScreenLayers(void);

/* Thunk forwarding to Ov000_InfoWindow_Create: create the info window and its
 * sprite. */
void Ov000_InfoWindow_CreateThunk(void);

/* Thunk forwarding to Ov000_InfoWindow_Destroy: destroy the info window and
 * its sprite. */
void Ov000_InfoWindow_DestroyThunk(void);

/* Create the screen-change sprite for the current UI mode, handing it the mode's
 * parameter (the chosen list row for the modes that take one). */
void CreateUiModeScreenChange(void);

/* Thunk forwarding to DeleteScreenChangeSprite: delete the screen-change
 * sprite. */
void DeleteScreenChangeSpriteThunk(void);

/* Start a dark fade-out (8 frames) on the sub screen, the fade sprite owned by
 * `parent`, unless the sub-screen UI (UI mode 3) is currently up. */
void FadeOutSubScreen(s32 parent);

/* Create a dark screen transition (8 frames) on the sub screen, its transition
 * sprite owned by `parent`, unless the sub-screen UI (UI mode 3) is currently up. */
void CreateSubScreenTransition(s32 parent);

/* Create the sprite of the current UI mode from that mode's sprite class: the
 * +0x04 pointer of its record in the per-mode screen class table (read through
 * the data_0212c4fc label), owned by layer 8 of the sub screen's engine. */
void CreateUiModeSprite(void);

/* Create the current UI mode's sprite object owned by `owner` (the mode's class
 * comes from gUiModeSpriteClasses). */
void CreateUiModeChildSprite(s32 owner);

/* Starts the sub-screen UI in the battle map mode (mode 1) with no parameter. */
void CreateSubScreenUi(void);

/* Start the sub-screen UI for the UI mode currently in effect, with that mode's
 * parameter. */
void StartSubScreenUiForCurrentMode(void);

/* Thunk forwarding to CreateMatchingScreen: create the wireless matching
 * screen owned by `owner`. */
void CreateMatchingScreenThunk(void *owner);

/* Tail-call alias for InitResultEntity, forwarding the entity through. */
void InitResultEntityThunk(void *entity);

/* Processes two current-entity slots, creating/updating linked objects for an entity when conditions allow. */
void func_020d93e0(void *entity);

/* Resume a UI screen sprite's own animation once its slide tween has finished
 * (the tween's frame counter has reached its duration). */
void ResumeUiSpriteAnimationWhenTweenDone(void *object);

/* Thunk forwarding to UpdateMainEngineMapScroll through its veneer: run
 * `scrollEffect` on the main sprite engine. */
void UpdateMainEngineMapScrollVeneerThunk(void *scrollEffect);

/* Thunk forwarding to UpdateMainEngineMapScroll: run `scrollEffect` on the
 * main sprite engine. */
void UpdateMainEngineMapScrollThunk(void *scrollEffect);

/* Thunk forwarding to UpdateMainEngineMapScroll through its trampoline:
 * run `scrollEffect` on the main sprite engine. */
void UpdateMainEngineMapScrollThunk2(void *scrollEffect);

/* Thunk: second-level entry that runs the main sprite engine's map-scroll
 * update, forwarded through UpdateMainEngineMapScrollThunk4. */
void UpdateMainEngineMapScrollThunk3(void *scrollEffect);

/* Thunk forwarding to the link-mode unit slot list drawer: draw the connected
 * players' unit slots for `menu`. */
void DrawLinkUnitSlotListThunk(void *menu);

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded through DrawLinkUnitSlotListThunk2. */
void DrawLinkUnitSlotListThunk3(void *menu);

/* Thunk: second-level entry that advances the unit-list menu sprite's
 * animation, forwarded through UpdateUnitListAnimationThunk. */
void UpdateUnitListAnimationThunk2(void *menu);

/* Thunk: second-level entry that advances the unit-list menu sprite's
 * animation, forwarded through the UpdateUnitListAnimation trampoline. */
void UpdateUnitListAnimationThunk3(void *menu);

/* Thunk: second-level entry that draws the unit-slot list for `menu`,
 * forwarded through DrawUnitSlotListThunk. */
void DrawUnitSlotListThunk2(void *menu);

/* Thunk forwarding to DrawUnitSlotList through DrawUnitSlotListVeneer5: draw the
 * unit-slot list for `menu`. */
void DrawUnitSlotListThunk3(void *menu);

/* Thunk: entry that draws the unit-slot list for `menu`, forwarded through
 * DrawUnitSlotListVeneer2. */
void DrawUnitSlotListVeneer3(void *menu);

/* Thunk: entry that draws the unit-slot list for `menu`, forwarded through
 * DrawUnitSlotListVeneer6 (the DrawUnitSlotList veneer). */
void DrawUnitSlotListVeneer4(void *menu);

/* Thunk: second-level entry that draws the link-mode player-list panel for
 * `menu`, forwarded through DrawLinkPlayerListPanelThunk. */
void DrawLinkPlayerListPanelThunk2(void *menu);

/* Thunk: entry that draws the link-mode player-list panel for `menu`,
 * forwarded through DrawLinkPlayerListPanelThunk4. */
void DrawLinkPlayerListPanelThunk3(void *menu);

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunk. */
void DrawOnlinePlayerListPanelThunk2(void);

/* Thunk: entry that draws the online player-list panel for `menu`, forwarded
 * through DrawOnlinePlayerListPanelEntry. */
void DrawOnlinePlayerListPanelThunk3(void *menu);

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunkAltEntry (a thunk to DrawOnlinePlayerListPanelThunkAlt). */
void DrawOnlinePlayerListPanelThunk4(void);

/* Thunk: entry that draws the online player-list panel, forwarded through
 * DrawOnlinePlayerListPanelThunkAlt2. */
void DrawOnlinePlayerListPanelThunkAlt3(void);

/* Thunk: entry that draws the communication player-list panel for `panel`,
 * forwarded through DrawPlayerListPanelThunk. */
void DrawPlayerListPanelThunk2(void *panel);

/* Thunk: entry that draws the communication player-list panel for `panel`,
 * forwarded through DrawPlayerListPanelThunkAlt. */
void DrawPlayerListPanelThunkAlt2(void *panel);

/* Thunk: entry that steps the player-list panel's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollThunk. */
void UpdatePlayerListPanelScrollThunk2(void *panel);

/* Thunk: entry that steps the player-list panel's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollThunkAlt. */
void UpdatePlayerListPanelScrollThunkAlt2(void *panel);

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry2. */
void UpdatePlayerListPanelScrollAltThunk(void *panel);

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry3. */
void UpdatePlayerListPanelScrollAltThunk2(void *panel);

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry4. */
void UpdatePlayerListPanelScrollAltThunk4(void *panel);

/* Thunk: entry that steps the second player-list view's scroll animation for
 * `panel`, forwarded through UpdatePlayerListPanelScrollAltEntry5. */
void UpdatePlayerListPanelScrollAltThunk3(void *panel);

void func_020d9640(void *arg0);

/* Resume the player-list panel's sprite animation, except while this is the
 * local player's panel (flags bit 0) and the single-card link is still
 * announcing the players. */
void ResumePlayerListPanelAnimation(void *panel);

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry. */
void SetupVersusRankMenuThunk(void *entity);

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry2. */
void SetupVersusRankMenuThunk2(void *entity);

/* Thunk: dispatch slot that sets up the versus-rank menu for `entity`,
 * forwarded through SetupVersusRankMenuEntry3. */
void SetupVersusRankMenuThunk3(void *entity);

/* Thunk: dispatch slot that sets up the versus-rank menu, forwarded through
 * SetupVersusRankMenuEntry4. */
void SetupVersusRankMenuThunk4(void *entity);

/* Thunk: dispatch slot that runs the menu's confirm input for `menu`, forwarded
 * through MenuConfirmInputEntry to MenuConfirmInput. */
void MenuConfirmInputThunk2(void *menu);

/* Thunk: forward the menu screen's input handling for `menu` through
 * MenuConfirmInputEntry2 to MenuConfirmInput. */
void MenuConfirmInputThunk(void *menu);

/* Thunk: dispatch slot that runs the matching menu's confirm input for `menu`,
 * forwarded through MatchingMenuConfirmInputEntry to MatchingMenuConfirmInput. */
void MatchingMenuConfirmInputThunk(void *menu);

/* Thunk forwarding to MatchingMenuConfirmInput through MatchingMenuConfirmInputEntry2: run the
 * matching/link menu's confirm input handler on `menu`. */
void MatchingMenuConfirmInputThunk2(void *menu);

/* UI-mode dispatch tail-call thunk: hide the matching menu and reset its
 * option tween (forwards to HideMatchingMenuAlt). */
M2C_UNK HideMatchingMenuAltThunk(void *menu);

/* UI-mode dispatch tail-call thunk: hide the matching menu and reset its
 * option tween (forwards to HideMatchingMenuAlt). */
M2C_UNK HideMatchingMenuAltThunk2(void *menu);

/* UI-mode dispatch tail-call thunk: hide the matching menu for `menu`,
 * forwarded through HideMatchingMenuEntry to HideMatchingMenu. */
M2C_UNK HideMatchingMenuThunk(void *menu);

/* UI-mode dispatch tail-call thunk: hide the matching menu for `menu`,
 * forwarded through HideMatchingMenuEntry2 to HideMatchingMenu. */
M2C_UNK HideMatchingMenuThunk2(void *menu);

/* UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`,
 * forwarded through SetupMatchingMenuEntry to SetupMatchingMenu. */
void SetupMatchingMenuThunk(void *entity);

/* UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`,
 * forwarded through SetupMatchingMenuEntry2 to SetupMatchingMenu. */
void SetupMatchingMenuThunk2(void *entity);

/* UI-mode dispatch thunk for a matching-menu mode with no action: the call
 * chain ends at the empty handler MatchingMenuNoOpHandler. */
void MatchingMenuNoOpThunk(void);

/* UI-mode dispatch thunk for a matching-menu mode with no action: forwarded
 * through MatchingMenuNoOpEntry2, the chain ends at the empty handler MatchingMenuNoOpHandler. */
void MatchingMenuNoOpThunk2(void);

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntry2 to SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk(void *entity);

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntry3 to SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk2(void *entity);

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntryThunk (a thunk to SetupMatchingMenuAltEntry) to
 * SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk3(void *entity);

/* UI-mode dispatch tail-call thunk: create the alternate matching/link menu for
 * `entity`, forwarded through SetupMatchingMenuAltEntryThunk2 (a thunk to SetupMatchingMenuAltEntry) to
 * SetupMatchingMenuAlt. */
void SetupMatchingMenuAltThunk4(void *entity);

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
void SetupVoiceChatMenuThunk5(void *entity);

/* UI-mode dispatch thunk: open the voice-chat menu, forwarding through
 * SetupVoiceChatMenuEntry6 to SetupVoiceChatMenu. */
void SetupVoiceChatMenuThunk6(void);

/* UI-mode dispatch thunk: advance the menu entity's child objects and input,
 * forwarded through VoiceChatMenuUpdateEntry4 to VoiceChatMenuUpdate. */
void UpdateMenuEntityThunk(void *entity);

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry5 to the shared confirm handler
 * (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk2(void *entity);

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry6/VoiceChatMenuUpdateEntry to the shared
 * confirm handler (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk3(void *entity);

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry2/VoiceChatMenuUpdateEntry
 * to the shared per-frame update VoiceChatMenuUpdate. */
void VoiceChatMenuConfirmInputThunk4(void);

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry7 to the shared confirm handler
 * (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk5(void *entity);

/* UI-mode dispatch thunk: run the voice-chat menu's confirm input, forwarding the
 * menu object unchanged through VoiceChatMenuUpdateEntry8/VoiceChatMenuUpdateEntry3 to the shared
 * confirm handler (VoiceChatMenuUpdate). */
void VoiceChatMenuConfirmInputThunk6(void *entity);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch. */
void PublishStatusAndStartMatchThunk(void *owner);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to RequestLinkMatchStart. */
void RequestLinkMatchStartThunk(void *owner);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch2. */
void PublishStatusAndStartMatchThunk2(void *owner);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to ConfirmLinkMenuStart. */
void ConfirmLinkMenuStartThunk(void *owner);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch3. */
void PublishStatusAndStartMatchThunk3(void *owner);

/* UI-mode dispatch thunk: publish this player's link status and post the match
 * start request, forwarding the owner object unchanged to
 * PublishStatusAndStartMatch4. */
void PublishStatusAndStartMatchThunk4(void *owner);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded to
 * CloseOnlineMenuImmediateThunk. */
void CloseOnlineMenuImmediateThunk2(void);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateThunk3 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk7(void);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateEntryAlt to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk8(void);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded to
 * CloseOnlineMenuImmediateThunk4. */
void CloseOnlineMenuImmediateThunk5(void);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateThunk10 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk11(void *owner);

/* UI-mode dispatch thunk: close the online menu on the spot, forwarded through
 * CloseOnlineMenuImmediateEntryAlt3 to CloseOnlineMenuImmediate. */
void CloseOnlineMenuImmediateThunk12(void);

