/* 48 functions from 0x020E0194 to 0x020E0F14 (main), found by ds-decomp. */
#include "common.h"
#include "ov006_menu_sprite.h"
M2C_UNK CloseOnlineMenuImmediate();
M2C_UNK CloseLinkMenu();
M2C_UNK CloseOnlineMenu();

static inline s32 E0B04Process(void *entity) {
s32 IsLinkSessionActive(void);s32 IsSessionResultHandled(void);s32 GetOverlayEventFlags(void);
s32 FindTextLayer(void); M2C_UNK StartWindowClose(void);void *CreateTextLayer(void *);
M2C_UNK RenderTextLayerMessage(void *,s32,s32,s32);
extern s32 g3DSpriteEngineMain,g3DSpriteEngineSub,gCur3DSpriteEngine;
void *created; s32 bank; register s32 i; s32 saved; u8 mode;
if(!IsLinkSessionActive())return 0;
if(IsSessionResultHandled())return 0;
if(GetOverlayEventFlags()){
M2C_FIELD(entity,u16 *,0x48)|=0x1000;
if(FindTextLayer())StartWindowClose();
saved=gCur3DSpriteEngine;i=0;
do{
if(i==0)bank=g3DSpriteEngineMain;else bank=g3DSpriteEngineSub;
gCur3DSpriteEngine=bank;mode=M2C_FIELD(entity,u8 *,0x44);
if(mode==0&&bank!=g3DSpriteEngineMain)goto next;
if(mode==1&&bank!=g3DSpriteEngineSub)goto next;
if(mode==3&&bank!=saved)goto next;
created=CreateTextLayer(entity);
RenderTextLayerMessage(created,2,M2C_FIELD(entity,u16 *,0x46)<<5,0x44000001);
M2C_FIELD(created,u32 *,0x58)|=0x1000;
next: ++i;
}while(i<2);
gCur3DSpriteEngine=saved;return 1;
}
return 0;

}
static inline u32 func_020e_low(void *p) { return M2C_FIELD(p,MenuSprite_02213e98*,0).base; }
static inline u16 func_020e_get_value(void *p) { return M2C_FIELD(p,MenuSprite_02213e98*,0).frame; }
static inline u8 func_020e_check(void *p) { return func_020e_low(p)+2 != func_020e_get_value(p); }

M2C_UNK Ov010Online_LeaveMatch();
M2C_UNK CreateOnlineDepartureObject();
M2C_UNK CreateLinkDepartureObject();
M2C_UNK Hide3DSpriteSlide();
s32 Is3DSpriteVisible();
s16 GetSpriteAnimValue();
/* Close a link-lobby menu: create the link overlay's companion object, hide the
 * menu's button and child sprites and start the panel's slide-out tween (from the
 * current animation value down to -255 over 12 frames).  Returns the tween's
 * start value. */
M2C_UNK CloseLinkMenu(void *menu) {
    void *button;
    s16 value;
    SpriteTween *slide;
    u16 start;

    CreateLinkDepartureObject();
    button = M2C_FIELD(menu, void **, 0x54);
    if (func_020e_check(button)) Hide3DSpriteSlide(button);
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x58));
    if (Is3DSpriteVisible(M2C_FIELD(menu, void **, 0x60))) Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x60));
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x64));
    value = GetSpriteAnimValue(M2C_FIELD(menu, void **, 0x68));
    slide = M2C_FIELD(menu, void **, 0x68);
    slide->from = value;
    slide->to = -255;
    slide->duration = 12;
    start = slide->start;
    slide->current = start;
    return start;
}

/* Leave the online session, spawn its departure object and hide the menu's
 * button and child sprites.  This is CloseOnlineMenu without the panel's
 * slide-out tween, which the caller starts itself. */
M2C_UNK HideOnlineMenuSprites(void *menu) {
    void *button;

    Ov010Online_LeaveMatch(); CreateOnlineDepartureObject(menu);
    button = M2C_FIELD(menu, void **, 0x54);
    if (func_020e_check(button)) Hide3DSpriteSlide(button);
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x58));
    if (Is3DSpriteVisible(M2C_FIELD(menu, void **, 0x60))) Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x60));
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x64));
}

/* Closes the online session, hides the menu's button sprites and starts the menu
 * panel's slide-out tween.  Returns the tween's start value. */
M2C_UNK CloseOnlineMenu(void *menu) {
    void *button;
    s16 value;
    SpriteTween *slide;
    u16 start;

    Ov010Online_LeaveMatch(); CreateOnlineDepartureObject(menu);
    button = M2C_FIELD(menu, void **, 0x54);
    if (func_020e_check(button)) Hide3DSpriteSlide(button);
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x58));
    if (Is3DSpriteVisible(M2C_FIELD(menu, void **, 0x60))) Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x60));
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x64));
    value = GetSpriteAnimValue(M2C_FIELD(menu, void **, 0x68));
    slide = M2C_FIELD(menu, void **, 0x68);
    slide->from = value;
    slide->to = -255;
    slide->duration = 12;
    start = slide->start;
    slide->current = start;
    return start;
}

/* Entry thunk: close the online menu (tail-call thunk; the menu pointer is already
 * in r0). */
void CloseOnlineMenuEntry2(void) {
    M2C_UNK CloseOnlineMenu();
    ((M2C_UNK (*)())CloseOnlineMenu)();
}

/* Entry thunk: close the link-lobby menu; the menu pointer is already in r0. */
void CloseLinkMenuEntry(void) {
    ((void (*)())CloseLinkMenu)();
}

/* Entry thunk: close the link-lobby menu; the menu pointer is already in r0. */
void CloseLinkMenuEntry2(void) {
    ((M2C_UNK (*)())CloseLinkMenu)();
}

s32 IsMapConfirmEnabled();
/* Close the online session: hide the menu's sprites and spawn its departure
 * object (HideOnlineMenuSprites), then start the menu panel's slide-out tween
 * from the current animation value down to -255 over 12 frames.  Returns the
 * tween's start value. */
M2C_UNK SlideOutOnlineMenu(void *menu) {
    s16 value;
    SpriteTween *slide;
    u16 start;

    HideOnlineMenuSprites(menu);
    value = GetSpriteAnimValue(M2C_FIELD(menu, void **, 0x68));
    slide = M2C_FIELD(menu, void **, 0x68);
    slide->from = value;
    slide->to = -255;
    slide->duration = 12;
    start = slide->start;
    slide->current = start;
    return start;
}

/* Entry thunk: hide the online menu's button and child sprites; the menu
 * pointer is already in r0. */
void HideOnlineMenuSpritesEntry(void) {
    ((void (*)())HideOnlineMenuSprites)();
}

/* Hide an online menu's buttons and label and start its slide-out animation;
   unless a map confirm is already enabled, also close the online session and
   create its departure object.  Returns the animation's start value. */
M2C_UNK DismissOnlineMenu(void *menu) {
    void *button;
    s16 value;
    SpriteTween *slide;
    u16 start;

    if (!IsMapConfirmEnabled()) { Ov010Online_LeaveMatch(); CreateOnlineDepartureObject(menu); }
    button = M2C_FIELD(menu, void **, 0x54);
    if (func_020e_check(button)) Hide3DSpriteSlide(button);
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x58));
    if (Is3DSpriteVisible(M2C_FIELD(menu, void **, 0x60))) Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x60));
    Hide3DSpriteSlide(M2C_FIELD(menu, void **, 0x64));
    value = GetSpriteAnimValue(M2C_FIELD(menu, void **, 0x68));
    slide = M2C_FIELD(menu, void **, 0x68);
    slide->from = value;
    slide->to = -255;
    slide->duration = 12;
    start = slide->start;
    slide->current = start;
    return start;
}

/* Entry thunk: close the online menu (tail-call thunk; the menu pointer is
 * already in r0). */
void CloseOnlineMenuEntry(void) {
    ((void (*)())CloseOnlineMenu)();
}

/* Entry thunk: hide the online menu's sprites and start its slide-out animation
 * (the menu pointer is already in r0). */
void DismissOnlineMenuEntry(void) {
    ((void (*)())DismissOnlineMenu)();
}

/* Entry thunk: close the online menu via CloseOnlineMenuEntry2 (the menu pointer
 * is already in r0). */
void CloseOnlineMenuEntry3(void) {
    CloseOnlineMenuEntry2();
}

/* Processes two current-entity slots, creating objects for an entity when slot conditions allow. */
void ShowLinkSessionCloseMessage(void *entity) {
    M2C_UNK FillU16(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK RenderTextLayerMessage(void *, s32, s32, s32);
    M2C_UNK StartWindowClose();
    void *CreateTextLayerChild(void *);
    s32 FindTextLayer();
    extern M2C_UNK data_02168f74;
    extern s32 g3DSpriteEngineMain, g3DSpriteEngineSub, gCur3DSpriteEngine;
    void *created;
    s32 bank;
    register s32 i;
    u8 mode;
    int savedEntity;
    if (FindTextLayer()) StartWindowClose();
    i = 0;
    savedEntity = gCur3DSpriteEngine;
    do {
        if (i == 0) bank = g3DSpriteEngineMain; else bank = g3DSpriteEngineSub;
        gCur3DSpriteEngine = bank;
        mode = M2C_FIELD(entity, u8 *, 0x44);
        if (mode == 0 && bank != g3DSpriteEngineMain) goto next;
        if (mode == 1 && bank != g3DSpriteEngineSub) goto next;
        if (mode == 3 && bank != savedEntity) goto next;
        created = CreateTextLayerChild(entity);
        RenderTextLayerMessage(created, 0, M2C_FIELD(entity, u16 *, 0x46) << 5, 0x44000009);
        M2C_FIELD(created, s32 *, 0x58) |= 0x1800;
    next:
        ++i;
    } while (2 > i);
    gCur3DSpriteEngine = savedEntity;
    FillU16(0, &data_02168f74, 8);
    Link_CreateStartRequest(0x434c4353, entity);
}

/* Record the local player's ready mask in the per-player mask table, then start
 * syncing that table (2 bytes of mask per player) with the other link players. */
M2C_UNK CreateLinkPlayerMaskListener(s32 owner) {
 s32 GetLocalPlayerIdForOverlay(); s16 GetSessionPlayerMask(); M2C_UNK CreateLinkPlayerDataListener();
 extern u16 *gLinkPlayerMasks[];
 s32 localPlayerId=GetLocalPlayerIdForOverlay();
 *gLinkPlayerMasks[localPlayerId]=GetSessionPlayerMask();
 return CreateLinkPlayerDataListener(gLinkPlayerMasks,gLinkPlayerMasks[GetLocalPlayerIdForOverlay()],2,owner);
}

/* For each linked player whose session mask differs from the local player's, set
   the map's link flag and (re)create that player's marker object on the matching
   3D engine; if none differs, drop any leftover marker object. */
void RefreshLinkPlayerSprites(void *entity) {
s32 GetLocalPlayerIdForOverlay(); void EnableMapConfirm(); void DisableMapConfirm();
s32 FindTextLayer(); M2C_UNK StartWindowClose(); void *CreateTextLayer(void *);
M2C_UNK RenderTextLayerMessage(void *,s32,s32,s32);
extern u16 *gLinkPlayerMasks[];
extern s32 g3DSpriteEngineMain,g3DSpriteEngineSub,gCur3DSpriteEngine;
void *sprite; s32 engine; register s32 slot; u8 screenMode; s32 savedEngine; u16 playerMask; s32 player;
playerMask=*gLinkPlayerMasks[GetLocalPlayerIdForOverlay()];
EnableMapConfirm();
for(player=0;player<4;player++){
if((playerMask & (1<<player)) && playerMask != *gLinkPlayerMasks[player]){
if(FindTextLayer())StartWindowClose();
savedEngine=gCur3DSpriteEngine;slot=0;
do {
if(slot==0)engine=g3DSpriteEngineMain;else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
screenMode=M2C_FIELD(entity,u8*,0x44);
if(screenMode==0 && engine!=g3DSpriteEngineMain)goto next;
if(screenMode==1 && engine!=g3DSpriteEngineSub)goto next;
if(screenMode==3 && engine!=savedEngine)goto next;
sprite=CreateTextLayer(entity);
RenderTextLayerMessage(sprite,2,M2C_FIELD(entity,u16*,0x46)<<5,0x4400000a);
M2C_FIELD(sprite,s32*,0x58)|=0x1000;
next: ++slot;
}while(slot<2);
gCur3DSpriteEngine=savedEngine;DisableMapConfirm();break;
}}
if(IsMapConfirmEnabled() && FindTextLayer())StartWindowClose();
}

/* Build the voice-chat ("VCHT") option menu entity: load the menu's screen
 * file into the main sprite engine's layer, create the option row sprites, draw
 * the toggle bar in its palette, apply the option to the local player's link
 * status, then refresh the entity's child widgets. */
void SetupVoiceChatMenu(void *entity) {
extern s32 gCur3DSpriteEngine, g3DSpriteEngineMain;
extern M2C_UNK gVoiceChatPath, gVoiceChatNarcName, gVoiceChatScreenName, gVoiceChatRowTemplate;
M2C_UNK Clear3DSpriteLayer(s32), SetFileDirectory(void *);
s32 GetLocalizedFileName(void *);
M2C_UNK OpenNarcArchive(void), CloseNarcArchive(void), LoadNarcFileDecompressed(s32, s32), AddTileRectPalette(s32, s32, s32, s32);
s32 FindSpriteSlotById(s32); void *AddSpriteSlot(s32, s32, void *, s32), *SelectSpriteSlot(s32);
M2C_UNK SetTileRectPalette(s32, s32, u16, u16);
s32 GetActiveOverlay(void); void *GetLocalPlayerStatus(void);
void PlaySoundEffect(s32); M2C_UNK SetSpriteSlotScroll(s32, s32), Show3DSpriteSlide(void *), SetTextById(void *, s32);
s32 row, rowX, bar;
void *selectedRow;
s32 barX, barEnd, barColor, hasRows, savedEngine, savedBarEngine, status;
void *sprite;
u8 selectedId;

savedEngine = gCur3DSpriteEngine;
gCur3DSpriteEngine = g3DSpriteEngineMain;
Clear3DSpriteLayer(1);
M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
SetFileDirectory(&gVoiceChatPath);
GetLocalizedFileName(&gVoiceChatNarcName);
OpenNarcArchive();
LoadNarcFileDecompressed(GetLocalizedFileName(&gVoiceChatScreenName), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20));
CloseNarcArchive();
AddTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20), 32, 24, 5);
M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 1;
gCur3DSpriteEngine = savedEngine;
M2C_FIELD(entity, u16 *, VCHT_MENU_FLAGS) |= VCHT_FLAG_BUILDING;
if (FindSpriteSlotById(0) == 0) hasRows = 1; else hasRows = 0;
if (hasRows) {
    row = 0; rowX = 0;
    do {
        sprite = AddSpriteSlot(0, rowX, &gVoiceChatRowTemplate, row);
        row++;
        M2C_FIELD(sprite, void **, 0x10) = entity;
        rowX += 40;
    } while (row < 2);
}
selectedRow = SelectSpriteSlot(M2C_FIELD(entity, s32 *, VCHT_MENU_SELECTED_ROW));
if (selectedRow) {
    savedBarEngine = gCur3DSpriteEngine;
    barX = 10;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    barEnd = 14;
    bar = 0;
    do {
        if (M2C_FIELD(selectedRow, u8 *, 0) != bar) barColor = 7; else barColor = 8;
        SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20) + 8 + (barX << 6), 24, (u16)(barEnd - barX), (u16)barColor);
        bar++;
        barX = (s16)(barX + 5);
        barEnd = (s16)(barEnd + 5);
    } while (bar < 2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 1;
    gCur3DSpriteEngine = savedBarEngine;
    if (GetActiveOverlay() == 2) status = (M2C_FIELD(GetLocalPlayerStatus(), u8 *, LOCAL_STATUS_OPTIONS) & LOCAL_OPTION_VOICE_CHAT) != 0; else status = 0;
    selectedId = M2C_FIELD(selectedRow, u8 *, 0);
    if (selectedId != status) {
        if (GetActiveOverlay() == 2) {
            sprite = GetLocalPlayerStatus();
            if (selectedId == 1) M2C_FIELD(sprite, u8 *, LOCAL_STATUS_OPTIONS) |= LOCAL_OPTION_VOICE_CHAT;
            else M2C_FIELD(sprite, u8 *, LOCAL_STATUS_OPTIONS) &= ~LOCAL_OPTION_VOICE_CHAT;
        }
        PlaySoundEffect(0x10019);
    }
}
SetSpriteSlotScroll(0, 0);
Show3DSpriteSlide(M2C_FIELD(entity, void **, VCHT_MENU_TOGGLE0));
sprite = M2C_FIELD(entity, void **, VCHT_MENU_TOGGLE0);
    if (func_020e_check(sprite)) M2C_FIELD(sprite, MenuSprite_02213e98 *, 0).frame = (u16)func_020e_low(sprite);
    else M2C_FIELD(sprite, MenuSprite_02213e98 *, 0).frame = (u16)(func_020e_low(sprite) + 2);
    M2C_FIELD(sprite, u8 *, MENU_SPRITE_TIMER) = 0;
    Show3DSpriteSlide(M2C_FIELD(entity, void **, VCHT_MENU_TOGGLE1));
    sprite = M2C_FIELD(entity, void **, VCHT_MENU_TOGGLE1);
    M2C_FIELD(sprite, MenuSprite_02213e98 *, 0).frame = (u16)(func_020e_low(sprite) + 2);
    M2C_FIELD(sprite, u8 *, MENU_SPRITE_TIMER) = 0;
    sprite = M2C_FIELD(entity, void **, VCHT_MENU_TOGGLE0);
    if (!func_020e_check(sprite)) { M2C_FIELD(sprite, MenuSprite_02213e98 *, 0).frame = (u16)func_020e_low(sprite); M2C_FIELD(sprite, u8 *, MENU_SPRITE_TIMER) = 0; }
    SetTextById(M2C_FIELD(entity, void **, VCHT_MENU_LABEL), 0x44000013);
Show3DSpriteSlide(M2C_FIELD(entity, void **, VCHT_MENU_LABEL));
if (GetSpriteAnimValue(M2C_FIELD(entity, void **, VCHT_MENU_ANIM))) {
    s16 result = GetSpriteAnimValue(M2C_FIELD(entity, void **, VCHT_MENU_ANIM));
    sprite = M2C_FIELD(entity, void **, VCHT_MENU_ANIM);
    M2C_FIELD(sprite, u16 *, 0xe) = result;
    M2C_FIELD(sprite, u16 *, 0x10) = 0;
    M2C_FIELD(sprite, u16 *, 0xc) = 12;
    M2C_FIELD(sprite, u16 *, 2) = M2C_FIELD(sprite, u16 *, 4);
}
M2C_FIELD(entity, u16 *, VCHT_MENU_FLAGS) &= ~VCHT_FLAG_CONFIRMED;
M2C_FIELD(entity, u16 *, VCHT_MENU_FLAGS) &= ~VCHT_FLAG_OVERLAY;
}

/* Entry thunk: build the voice-chat option menu (tail-call thunk; the menu
 * entity is already in r0). */
void SetupVoiceChatMenuEntry3(void) {
    ((M2C_UNK (*)())SetupVoiceChatMenu)();
}

/* Entry thunk: build the voice-chat option menu via SetupVoiceChatMenuEntry3
 * (the menu entity is already in r0). */
void SetupVoiceChatMenuEntry5(void) {
    SetupVoiceChatMenuEntry3();
}

/* Entry thunk: build the voice-chat option menu (tail-call thunk; the menu
 * entity is already in r0). */
void SetupVoiceChatMenuEntry(void) {
    ((M2C_UNK (*)())SetupVoiceChatMenu)();
}

/* Entry thunk: build the voice-chat option menu (tail-call thunk; the menu
 * entity is already in r0). */
void SetupVoiceChatMenuEntry2(void) {
    ((M2C_UNK (*)())SetupVoiceChatMenu)();
}

/* Entry thunk: build the voice-chat option menu via SetupVoiceChatMenuEntry3
 * (the menu entity is already in r0). */
void SetupVoiceChatMenuEntryAlt(void) {
    SetupVoiceChatMenuEntry3();
}

/* Entry thunk: build the voice-chat option menu via SetupVoiceChatMenuEntry3
 * (the menu entity is already in r0). */
void SetupVoiceChatMenuEntry4(void) {
    SetupVoiceChatMenuEntry3();
}

/* Entry thunk: build the voice-chat option menu via SetupVoiceChatMenuEntry5
 * (the menu entity is already in r0). */
void SetupVoiceChatMenuEntry7(void) {
    SetupVoiceChatMenuEntry5();
}

/* Entry thunk: build the voice-chat option menu via SetupVoiceChatMenuEntry5
 * (the menu entity is already in r0). */
void SetupVoiceChatMenuEntry6(void) {
    SetupVoiceChatMenuEntry5();
}

/* Updates child objects and resumes the entity script when its primary child is ready or A is pressed. */
void VoiceChatMenuUpdate(void *entity) {
    s32 IsLinkSessionActive(void); s32 IsSessionResultHandled(void); s32 GetOverlayEventFlags(void);
    s32 FindTextLayer(void); M2C_UNK StartWindowClose(void); void *CreateTextLayer(void *);
    M2C_UNK RenderTextLayerMessage(void *, s32, s32, s32);
    void DisableMapConfirm(void); void GotoSpriteAnimationLabel(void *, s32);
    void PlaySoundEffect(s32); void Sprite_ResumeAnimation(void *);
    void MenuSpriteUpdate(void *);
    extern u16 *gKeyState;
    extern s32 g3DSpriteEngineMain, g3DSpriteEngineSub, gCur3DSpriteEngine;
    void *created; s32 bank; register s32 i; u8 mode; s32 saved;
    u32 keys; s32 changed; void *primaryChild; u8 canAdvance; u32 frame;

    if (M2C_FIELD(entity, void **, 0x50)) MenuSpriteUpdate(M2C_FIELD(entity, void **, 0x50));
    if (M2C_FIELD(entity, void **, 0x54)) MenuSpriteUpdate(M2C_FIELD(entity, void **, 0x54));
    if (M2C_FIELD(entity, void **, 0x58)) MenuSpriteUpdate(M2C_FIELD(entity, void **, 0x58));
    keys = *gKeyState;
    M2C_FIELD(entity, u16 *, 0x48) &= ~0x20;
    if (E0B04Process(entity)) {
        DisableMapConfirm();
        GotoSpriteAnimationLabel(entity, 0x40);
        return;
    }
    primaryChild = M2C_FIELD(entity, void **, 0x50);
    if (!func_020e_check(primaryChild)) return;
    frame = func_020e_low(primaryChild);
    canAdvance = 1;
    if (M2C_FIELD(M2C_FIELD(primaryChild, void **, 0x64), s8 *, 11) != 1) {
        if (!((u32)(M2C_FIELD(primaryChild, u8 *, 0x59) << 27) >> 31) ||
            M2C_FIELD(M2C_FIELD(primaryChild, void **, 0x64), s8 *, 12) != 1) canAdvance = 0;
    }
    if ((u8)(canAdvance & 0xff) == 0 && !(keys & 1)) return;
    if (M2C_FIELD(entity, u16 *, 0x48) & 8) return;
    if (M2C_FIELD(primaryChild, s8 *, MENU_SPRITE_TIMER) >= 0) {
        M2C_FIELD(primaryChild, MenuSprite_02213e98 *, 0).frame = (u16)(frame + 1);
        M2C_FIELD(primaryChild, u8 *, MENU_SPRITE_TIMER) = 12;
    }
    if (M2C_FIELD(entity, u16 *, 0x48) & 8) return;
    PlaySoundEffect(0x1000e);
    M2C_FIELD(entity, u16 *, 0x48) |= 8;
    Sprite_ResumeAnimation(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update on the entity
 * already in r0. */
void VoiceChatMenuUpdateEntry(void *entity) {
    void VoiceChatMenuUpdate(void *);
    VoiceChatMenuUpdate(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update, forwarding the
 * menu entity already in r0 through VoiceChatMenuUpdateEntry. */
void VoiceChatMenuUpdateEntry3(void *entity) {
    VoiceChatMenuUpdateEntry(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update on the entity
 * already in r0. */
void VoiceChatMenuUpdateEntry4(void *entity) {
    void VoiceChatMenuUpdate(void *);
    VoiceChatMenuUpdate(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update on the entity
 * already in r0 (duplicate of VoiceChatMenuUpdateEntry). */
void VoiceChatMenuUpdateEntry5(void *entity) {
    void VoiceChatMenuUpdate(void *);
    VoiceChatMenuUpdate(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update, forwarding the
 * entity already in r0 through VoiceChatMenuUpdateEntry. */
void VoiceChatMenuUpdateEntry6(void *entity) {
    VoiceChatMenuUpdateEntry(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update, forwarding the
 * menu entity already in r0 through VoiceChatMenuUpdateEntry. */
void VoiceChatMenuUpdateEntry2(void *entity) {
    VoiceChatMenuUpdateEntry(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update, forwarding the
 * menu entity already in r0 through VoiceChatMenuUpdateEntry3. */
void VoiceChatMenuUpdateEntry7(void *entity) {
    VoiceChatMenuUpdateEntry3(entity);
}

/* Entry thunk: run the voice-chat option menu's per-frame update, forwarding the
 * menu entity already in r0 through VoiceChatMenuUpdateEntry3. */
void VoiceChatMenuUpdateEntry8(void *entity) {
    VoiceChatMenuUpdateEntry3(entity);
}

/* Publish the local player's status, then create the match-start request tagged
 * with the VCHT id, owned by `owner`. */
void PublishStatusAndStartMatch(M2C_UNK owner) {
    M2C_UNK Link_CreateStartRequest(s32, M2C_UNK);
    M2C_UNK PublishLocalPlayerStatus(void);
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(0x56434854, owner);
}

/* Link-menu start callback: publish this console's player status, then post the
 * match-start request (match id 0x56434854) that the peers wait on. */
void RequestLinkMatchStart(M2C_UNK owner) {
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(0x56434854, owner);
}

/* Publish this console's player status, then create the match-start request
 * (match id MATCH_ID_VCHT) owned by `owner`.  One of the several identical
 * command handlers the link/online menus' command tables share. */
void PublishStatusAndStartMatch2(M2C_UNK owner) {
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(MATCH_ID_VCHT, owner);
}

/* Link-menu confirm handler: publish this console's player status, then post the
 * match-start request (match id 0x56434854). One of several identical menu-start
 * handlers in the link/online screens. */
void ConfirmLinkMenuStart(M2C_UNK owner) {
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(0x56434854, owner);
}

/* Publish this console's player status, then create the match-start request
 * (match id MATCH_ID_VCHT) owned by `owner`.  One of the several identical
 * command handlers the link/online menus' command tables share. */
void PublishStatusAndStartMatch3(M2C_UNK owner) {
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(MATCH_ID_VCHT, owner);
}

/* Publish this console's player status, then create the match-start request
 * (match id MATCH_ID_VCHT) owned by `owner`.  Twin of PublishStatusAndStartMatch3;
 * one of the identical command handlers the link/online menus share. */
void PublishStatusAndStartMatch4(M2C_UNK owner) {
    PublishLocalPlayerStatus();
    Link_CreateStartRequest(MATCH_ID_VCHT, owner);
}

/* Close an online menu on the spot, without the panel tween: leave the session,
 * spawn its departure object, hide every sprite slot and reset the sprite slots'
 * scroll offset. */
M2C_UNK CloseOnlineMenuImmediate(void *menu) {
    M2C_UNK HideAllSpriteSlots();
    M2C_UNK SetSpriteSlotScroll();
    Ov010Online_LeaveMatch();
    CreateOnlineDepartureObject(menu);
    HideAllSpriteSlots();
    return SetSpriteSlotScroll(0, 0);
}

/* Tail-call thunk: immediately close the online menu (no panel tween), leaving the
 * menu object already in r0. */
void CloseOnlineMenuImmediateThunk6(void) {
    M2C_UNK CloseOnlineMenuImmediate();
    ((M2C_UNK (*)())CloseOnlineMenuImmediate)();
}

/* Tail-call thunk to CloseOnlineMenuImmediateThunk6: immediately close the online
 * menu, forwarding the menu object already in r0. */
void CloseOnlineMenuImmediateThunk9(void) {
    CloseOnlineMenuImmediateThunk6();
}

/* Tail-call thunk: immediately close the online menu (no panel tween), leaving the
 * menu object already in r0. */
void CloseOnlineMenuImmediateThunk(void) {
    ((M2C_UNK (*)())CloseOnlineMenuImmediate)();
}

/* Tail-call thunk: immediately close the online menu (no panel tween); the menu
 * object is already in r0. */
M2C_UNK CloseOnlineMenuImmediateThunk3(void *menu) {
    M2C_UNK CloseOnlineMenuImmediate(void *);
    return CloseOnlineMenuImmediate(menu);
}

/* Tail-call thunk to CloseOnlineMenuImmediateThunk6: immediately close the online
 * menu, forwarding the menu object already in r0. */
void CloseOnlineMenuImmediateEntryAlt(void) {
    CloseOnlineMenuImmediateThunk6();
}

/* Tail-call thunk to CloseOnlineMenuImmediateThunk6: immediately close the online
 * menu (no panel tween), forwarding the menu object already in r0. */
void CloseOnlineMenuImmediateThunk4(void) {
    CloseOnlineMenuImmediateThunk6();
}

/* Tail-call thunk to CloseOnlineMenuImmediateThunk9: immediately close the online
 * menu (no panel tween), forwarding the menu object already in r0. */
void CloseOnlineMenuImmediateThunk10(void) {
    CloseOnlineMenuImmediateThunk9();
}

/* Tail-call thunk to CloseOnlineMenuImmediateThunk9: immediately close the online
 * menu (no panel tween), forwarding the menu object already in r0. */
void CloseOnlineMenuImmediateEntryAlt3(void) {
    CloseOnlineMenuImmediateThunk9();
}

