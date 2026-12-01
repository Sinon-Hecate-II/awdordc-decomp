/* Split from main_020B160C.c; original range 0x020B204C–0x020B25B8. */
#include "common.h"
#include "gx.h"
#include "ds3dsprite.h"
#include "sprite_slot.h"
#include "battle_map.h"

/* Upload the battle map's graphics to the sprite engine: copy the map tile block
 * and the terrain block, then load the four players' army palettes into OBJ
 * palettes 4..7 and the current player's palette into OBJ palette 3. */
void UploadBattleMapGraphics(void);

/* Re-apply the battle map to the map view for its current weather and tileset:
 * clear the unit-move controller slots, upload the scene panel's icon tiles and
 * the under-info panel graphics, then run the view controller's set-terrain
 * callback (MAPVIEW_SET_TERRAIN) with the map's weather and tileset. */
void ApplyMapViewTilesetWeather(void);

/* Upload the map view's fixed five-tile block into layer 0's VRAM at +0x2480,
 * the tile slot the screen-brighten effect animates. */
void UploadMapViewOverlayTiles(void);

/* Copy the two 0x800-byte tile blocks of the lower 3D sprite layers from their
 * RAM staging buffers to the layers' VRAM destinations, then load the UI
 * graphics for the top layer. */
void Upload3DSpriteLayerTiles(void);

/* Refresh the map view and drop the map cursor sprites, run after the map
 * graphics are uploaded. */
void RefreshMapViewAndDeleteCursorSprites(void);

/* Drop the extended-palette bank grants, then give the battle map's OBJ extended
 * palette bank G. */
void SetBattleMapObjExtPaletteBankG(void);

/* Release the main engine's BG and OBJ extended-palette VRAM grants. */
void ReleaseExtPaletteBankGrants(void);

/* Assign the VRAM banks the battle map view lays out: texture in A/B, the main
 * engine's BG in D, OBJ in E, OBJ extended palette in F and OBJ palette in G,
 * and the sub engine's BG in C, OBJ in I and BG extended palette in H. */
void SetMapViewVramBanks(void);

/* The map view's +0x50 setup method: rebuild the battle map's graphics on the
 * main 3D sprite engine (screen mode 3, 1D OBJ mapping), run the view's scroll
 * callback and its graphics upload, copy the map layers and refresh the view,
 * then clear the engine's sprite layers and hand the engine back. */
void InitBattleMapView(void);

/* Sets up the battle-map view on the current 3D sprite engine: configures the
 * screen engine and the sprite bank's OBJ mapping, resets the sprite corners,
 * runs the map-view controller's two callbacks, and uploads the map's tiles,
 * palettes and layer data. */
void InitMapViewScreen(void);

/* Copy colour `colorIndex` of the shared 16-entry grey ramp (data_020f3c20)
 * into colour 15 of OBJ palette slot `paletteSlot + 11`, then mark the palette
 * dirty; callers step `colorIndex` to pulse that palette's highlight colour. */
void SetObjPaletteRampColor(s32 paletteSlot, s32 colorIndex);

/* Upload the caller's entry of the army colour table - and the table's first
 * entry - to the two palette rows of a player's army, swapping which row gets
 * which while the player's army icon is animating. */
void func_020b19d0(s32 player, s32 colour);

/* Intentionally empty palette-upload stub; nothing in this build calls it. */
void PaletteUploadNoOp1(void);

/* Intentionally empty palette-upload stub; nothing in this build calls it. */
void PaletteUploadNoOp2(void);

/* Upload one colour of the OBJ palette's 16-entry brightness ramp (white, down to
 * grey and back - gObjPaletteFadeRamp) to the fixed extended-palette colour at
 * 0x1448: bits 2..5 of `phase` pick the entry, so a caller stepping `phase` makes
 * the colour pulse. */
void UploadPaletteFadeColor(s32 phase);

/* The battle map view's per-frame callback (MAPVIEW_FRAME_CB): advance the view's
 * own frame tick and the players' army animations with the frame counter. */
void StepMapViewFrame(void);

/* Point the current map at the default battle-map view controller, the one the
 * game uses for a freshly loaded map, the map editor and a resumed save. */
void SetDefaultMapView(void);

/* Whether touchable sprite slot `slot` has all the SPRITE_SLOT_FLAG_* bits in
 * `flags`: the low byte of the AND of its flags word with them. */
u8 SpriteSlotHasFlags(void *slot, s32 flags);

/* Set the press state (SPRITE_SLOT_STATE_*) of a touchable sprite slot. */
void SetSpriteSlotState(void *slot, s8 state);

/* Touch/press state (SPRITE_SLOT_STATE_*) of a sprite slot. */
u8 GetSpriteSlotState(void *slot);

/* Deactivates the sprite slots and resets the manager's focus, screen and pause state. */
void ResetSpriteSlots(void);

/* The focused slot is interactive while visible and not in its closing/outro animation. */
s32 IsFocusedSpriteSlotInteractive(void);

/* Set the focus frame drawn around a sprite slot from its two corners: the
 * rectangle spans (left, top) to (right, bottom). */
void SetSpriteSlotFrameRect(s16 left,s16 top,s16 right,s16 bottom);

/* Set the offsets the sprite-slot focus frame is drawn at, from the top-left
 * corner of its slot (used to scroll a slot's contents in and out). */
void SetSpriteSlotScroll(s16 offsetX, s16 offsetY);

/* Move the sprite-slot focus to the active slot with id `id`; returns the slot
 * that took focus (SetSpriteSlotFocus's result). */
s32 FocusSpriteSlotById(s32 id);

/* Move the sprite-slot focus to the slot whose id is `id` and snap the manager's
 * focus frame onto it without the per-frame easing.  Returns the slot that took
 * focus (its pointer), as FocusSpriteSlotById does. */
s32 SelectSpriteSlot(s32 id);

/* Give keyboard focus to `slot`, using the slot's own id as the focus id. */
void FocusSpriteSlot(u8 *slot);

/* Stores the new focused slot and invokes its callback when focus moves from an interactive slot. */
M2C_UNK SetSpriteSlotFocus(u8 *slot, s32 slotId);

/* Runs the focused sprite slot's key handler: when the slot has finished its
 * intro, a key is auto-repeating and no touch is down, call the slot's key
 * callback with the slot. */
void HandleFocusedSpriteSlotKey(void);

#pragma push
#pragma opt_common_subs on
void func_020b1d84(void *arg0, s32 arg1, void *arg2);
#pragma pop
/* Snap the manager's focus frame to the focused sprite slot: copy the slot's
 * rectangle into the frame's four corners (top-left, top-right, bottom-left,
 * bottom-right) without the easing the per-frame update applies. */
void SetSpriteSlotFrameToFocus(void) {
    extern void *gSpriteSlotManager;
    void *slot;
    s32 h, w, y, x, bottom;

    slot = M2C_FIELD(gSpriteSlotManager, void **, SPRITE_SLOT_MGR_FOCUS);
    if (!slot) return;
    x = M2C_FIELD(slot, s16 *, SPRITE_SLOT_X);
    y = M2C_FIELD(slot, s16 *, SPRITE_SLOT_Y);
    w = M2C_FIELD(slot, s16 *, SPRITE_SLOT_W);
    h = M2C_FIELD(slot, s16 *, SPRITE_SLOT_H);
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_TL_X) = (s16)x;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_TL_Y) = (s16)y;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_TR_X) = (s16)(x + w);
    bottom = y + h;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_TR_Y) = (s16)y;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_BL_X) = (s16)x;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_BL_Y) = (s16)bottom;
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_BR_X) = (s16)(x + w);
    M2C_FIELD(gSpriteSlotManager, s16 *, SPRITE_SLOT_MGR_FRAME_BR_Y) = (s16)bottom;
}

/* Return the first active sprite slot whose id is `id`, or NULL when no slot
 * has that id. */
s32 FindSpriteSlotById(id)
s32 id;
{
    extern u8 gSpriteSlots[];
    s32 i = 0;
    u8 *slot = gSpriteSlots;

    do {
        if (slot[SPRITE_SLOT_VISIBLE] && id == slot[SPRITE_SLOT_ID])
            return (s32)gSpriteSlots + i * SPRITE_SLOT_STRIDE;
        i++;
        slot += SPRITE_SLOT_STRIDE;
    } while (i < SPRITE_SLOT_COUNT);
    return 0;
}

/* Id of the sprite slot that currently has keyboard focus. */
u8 GetFocusedSpriteSlotId(void) {
    extern void *gSpriteSlotManager;
    return M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_FOCUS_ID);
}

/* Clear the sprite-slot manager's "a slot took focus" flag. */
void ClearSpriteSlotFocusFlag(void) {
extern void *gSpriteSlotManager;
M2C_FIELD(gSpriteSlotManager,u8 *,SPRITE_SLOT_MGR_HAS_FOCUS)=0;
}

/* Set the sprite-slot manager's "a slot took focus" flag (0 clears it, as
 * ClearSpriteSlotFocusFlag does). */
void SetSpriteSlotFocusFlag(s8 flag) {
    extern void *gSpriteSlotManager;
    M2C_FIELD(gSpriteSlotManager, s8 *, SPRITE_SLOT_MGR_HAS_FOCUS) = flag;
}

/* Hide one sprite slot by clearing its visible flag: the per-slot counterpart
 * of HideAllSpriteSlots, used as a slot callback. */
void HideSpriteSlot(void *slot) {
    M2C_FIELD(slot, u8 *, SPRITE_SLOT_VISIBLE) = 0;
}

/* Hide every touchable sprite slot: clear the visible flag of each slot. */
void HideAllSpriteSlots(void) {
    extern u8 gSpriteSlots[];
    s32 i = 0;
    u8 *slot = gSpriteSlots;
    u8 zero = i;
    do {
        i++;
        slot[SPRITE_SLOT_VISIBLE] = zero;
        slot += SPRITE_SLOT_STRIDE;
    } while (i < SPRITE_SLOT_COUNT);
}

/* Clear the active bit of every sprite slot that still has the enabled flag,
 * hiding the list's slots before the active ones are closed. */
void HideEnabledSpriteSlots(void) {
    extern u8 gSpriteSlots[];
    s32 slotIndex = 0;
    u8 *slot = gSpriteSlots;

    do {
        if (SpriteSlotHasFlags(slot, SPRITE_SLOT_FLAG_ENABLED) != 0) {
            slot[SPRITE_SLOT_VISIBLE] = 0;
        }
        slotIndex++;
        slot += SPRITE_SLOT_STRIDE;
    } while (slotIndex < SPRITE_SLOT_COUNT);
}

/* Disable touch-clicking on every sprite slot that is not enabled (won't take focus). */
void LockInactiveSpriteSlots(void) {
extern u8 gSpriteSlots[];
s32 i; u8 *slot;
slot=gSpriteSlots; i=0;
do { if(SpriteSlotHasFlags(slot,SPRITE_SLOT_FLAG_ENABLED)!=1) M2C_FIELD(slot,u16 *,SPRITE_SLOT_FLAGS)|=SPRITE_SLOT_FLAG_DISABLED; i++;slot+=SPRITE_SLOT_STRIDE; } while(i<SPRITE_SLOT_COUNT);
}

/* Clear the disabled flag on every sprite slot that is not enabled. */
void UnlockInactiveSpriteSlots(void) {
    extern u8 gSpriteSlots[];
    s32 slotIndex;
    u8 *slot;

    slot = gSpriteSlots;
    slotIndex = 0;
    do {
        if (SpriteSlotHasFlags(slot, SPRITE_SLOT_FLAG_ENABLED) != SPRITE_SLOT_FLAG_ENABLED) {
            M2C_FIELD(slot, u16 *, SPRITE_SLOT_FLAGS) &= ~SPRITE_SLOT_FLAG_DISABLED;
        }
        slotIndex++;
        slot += SPRITE_SLOT_STRIDE;
    } while (slotIndex < SPRITE_SLOT_COUNT);
}

/* Request the closing animation for every active sprite slot that has not started closing yet. */
void CloseAllActiveSpriteSlots(void) {
    extern u8 gSpriteSlots[];
    s32 slotIndex;
    u8 *slot;

    slot = gSpriteSlots;
    slotIndex = 0;
    do {
        if ((slot[SPRITE_SLOT_VISIBLE] != 0) && (slot[SPRITE_SLOT_ANIM] < SPRITE_SLOT_ANIM_CLOSING)) {
            slot[SPRITE_SLOT_ANIM] = SPRITE_SLOT_ANIM_CLOSING;
        }
        slotIndex += 1;
        slot += SPRITE_SLOT_STRIDE;
    } while (slotIndex < SPRITE_SLOT_COUNT);
}

/* Find the first free sprite slot and initialise it from `desc` at (x, y) with
 * id `id`.  Returns the new slot, or 0 when every slot is in use.  The scan
 * stops one short of SPRITE_SLOT_COUNT: the last slot is left reserved. */
s32 AddSpriteSlot(s32 x,s32 y,void *desc,s32 id) {
s32 InitSpriteSlotFromDef(s32,s32,void *,void *,s32);
extern u8 gSpriteSlots[];
u8 *slot=gSpriteSlots; s32 i=0;
do { if(slot[SPRITE_SLOT_VISIBLE]==0) return InitSpriteSlotFromDef(x,y,gSpriteSlots+i*SPRITE_SLOT_STRIDE,desc,id); i++;slot+=SPRITE_SLOT_STRIDE; } while(i<0x54);
return 0;
}

/* Initialize a 0x3C-byte sprite slot (arg2) at board position (x + arg3->dx,
   y + arg3->dy) from the spawn descriptor arg3 (size at +4/+6, rectangles and
   palette at +8..+0xE, six extra dwords at +0x10..+0x24); arg4 is the slot's id.
   The slot is marked visible (byte 1) and gSpriteSlotManager records which screen it
   was created on.  Returns the slot. */
s32 InitSpriteSlotFromDef(s32 x, s32 y, void *slot, void *desc, s32 id) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern void *gSpriteSlotManager;
    s16 t;
    u8 onUpperScreen;

    t = *(s16 *)((s8 *)desc + 0);
    *(s16 *)((s8 *)slot + 0x14) = (s16)(x + t);

    t = *(s16 *)((s8 *)desc + 2);
    *(s16 *)((s8 *)slot + 0x16) = (s16)(y + t);

    *(s16 *)((s8 *)slot + 0x18) = *(s16 *)((s8 *)desc + 4);
    *(s16 *)((s8 *)slot + 0x1a) = *(s16 *)((s8 *)desc + 6);
    *(u16 *)((s8 *)slot + 0x1c) = *(u16 *)((s8 *)desc + 8);
    *(u16 *)((s8 *)slot + 0x1e) = *(u16 *)((s8 *)desc + 0xa);
    *(u16 *)((s8 *)slot + 0x20) = *(u16 *)((s8 *)desc + 0xc);
    *(u16 *)((s8 *)slot + 0x22) = *(u16 *)((s8 *)desc + 0xe);
    *(s32 *)((s8 *)slot + 0x24) = *(s32 *)((s8 *)desc + 0x10);
    *(s32 *)((s8 *)slot + 0x28) = *(s32 *)((s8 *)desc + 0x14);
    *(s32 *)((s8 *)slot + 0x2c) = *(s32 *)((s8 *)desc + 0x18);
    *(s32 *)((s8 *)slot + 0x30) = *(s32 *)((s8 *)desc + 0x1c);
    *(s32 *)((s8 *)slot + 0x34) = *(s32 *)((s8 *)desc + 0x20);
    *(s32 *)((s8 *)slot + 0x38) = *(s32 *)((s8 *)desc + 0x24);

    *(u8 *)((s8 *)slot + 0) = (u8)id;
    *(u8 *)((s8 *)slot + 3) = 0;
    *(u8 *)((s8 *)slot + 4) = 0;

    t = *(s16 *)((s8 *)slot + 0x14);
    *(s16 *)((s8 *)slot + 0xa) = t;
    *(s16 *)((s8 *)slot + 0x6) = t;

    t = *(s16 *)((s8 *)slot + 0x16);
    *(s16 *)((s8 *)slot + 0xc) = t;
    *(s16 *)((s8 *)slot + 0x8) = t;

    *(s16 *)((s8 *)slot + 0xe) = 0;
    *(u8 *)((s8 *)slot + 1) = 1;

    onUpperScreen = (u8)(gCur3DSpriteEngine == g3DSpriteEngineMain);
    if (onUpperScreen) {
        M2C_FIELD(gSpriteSlotManager, u8 *, 0x24) = 0;
    } else {
        M2C_FIELD(gSpriteSlotManager, u8 *, 0x24) = 1;
    }

    return (s32)slot;
}

/* Runs one frame of the sprite-slot system: for the main and sub screens it focuses
 * the slot under the touch, animates every visible slot, handles touch on the active
 * ones (unless a slot already took focus), then calls each visible slot's per-frame
 * callback and the focused-slot key handler. */
void UpdateSpriteSlots(void) {
s32 IsSpriteDrawPaused(void); s32 IsSpriteUpdatePaused(void); s32 TryFocusSpriteSlot(u8 *);
void AnimateSpriteSlot(u8 *); s32 HandleSpriteSlotTouch(u8 *); void HandleFocusedSpriteSlotKey(void);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain,*g3DSpriteEngineSub,*gSpriteSlotManager;
extern u8 gSpriteSlots[];
s32 slotFocused=0; void *savedEngine; s32 pass; s32 i; u8 *slot;
if(IsSpriteDrawPaused())return;
if(IsSpriteUpdatePaused())return;
savedEngine=gCur3DSpriteEngine;
for(pass=0;pass<2;pass++){
void *engine=pass==0?g3DSpriteEngineMain:g3DSpriteEngineSub;
u8 slotScreen;
gCur3DSpriteEngine=engine;
slotScreen=M2C_FIELD(gSpriteSlotManager,u8 *,SPRITE_SLOT_MGR_SCREEN);
if(slotScreen==0 && engine!=g3DSpriteEngineMain)continue;
if(slotScreen==1 && engine!=g3DSpriteEngineSub)continue;
if(slotScreen==3 && engine!=savedEngine)continue;
slot=gSpriteSlots;
for(i=0;i<SPRITE_SLOT_COUNT;i++,slot+=SPRITE_SLOT_STRIDE){
if(slot[SPRITE_SLOT_VISIBLE] && TryFocusSpriteSlot(slot)){
if(M2C_FIELD(gSpriteSlotManager,u8 *,SPRITE_SLOT_MGR_HAS_FOCUS))slotFocused=1;
break;
}
}
slot=gSpriteSlots;
for(i=0;i<SPRITE_SLOT_COUNT;i++,slot+=SPRITE_SLOT_STRIDE)if(slot[SPRITE_SLOT_VISIBLE])AnimateSpriteSlot(slot);
if(slotFocused==0){
s32 touchResult=0;
slot=gSpriteSlots;
for(i=0;i<SPRITE_SLOT_COUNT;i++,slot+=SPRITE_SLOT_STRIDE){
if(slot[SPRITE_SLOT_VISIBLE]){
if(slot[SPRITE_SLOT_ANIM]==2)touchResult=HandleSpriteSlotTouch(slot);
if(touchResult)break;
}
}
}
slot=gSpriteSlots;
for(i=0;i<SPRITE_SLOT_COUNT;i++,slot+=SPRITE_SLOT_STRIDE){
if(slot[SPRITE_SLOT_VISIBLE]){
void (*updateCallback)(void *)=*(void (**)(void *))(slot+SPRITE_SLOT_UPDATE_CB);
if(updateCallback)updateCallback(slot);
}
}
HandleFocusedSpriteSlotKey();
}
gCur3DSpriteEngine=savedEngine;
}

