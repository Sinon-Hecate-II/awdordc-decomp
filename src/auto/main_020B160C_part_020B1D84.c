/* Split from main_020B160C.c; original range 0x020B1D84–0x020B204C. */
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
void func_020b1d84(void *arg0, s32 arg1, void *arg2) {
extern void *gSpriteSlotManager, *gTouchState, *gCur3DSpriteEngine;
s32 FindSpriteSlotById();
void DrawFrameBorderPulse(s16,s16,s16,s16,u16,s32);
void *p,*q; s32 x,y,r,b,d,v,n,out; s32 force; u16 flags;
FocusSpriteSlotById(M2C_FIELD(gSpriteSlotManager,u8 *,8));
if (!IsFocusedSpriteSlotInteractive()) return;
p=gSpriteSlotManager; q=M2C_FIELD(p,void **,12);
x=M2C_FIELD(q,s16 *,20);y=M2C_FIELD(q,s16 *,22);
b=y+M2C_FIELD(q,s16 *,26); r=x+M2C_FIELD(q,s16 *,24);
force=M2C_FIELD(gTouchState,u8 *,18); if(force==0){
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,16);d=x-v;n=d<0?-d:d; if(n<=1)v=x; else v=M2C_FIELD(p,s16 *,16)+(d>>1); M2C_FIELD(p,s16 *,16)=v;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,18);d=y-v;n=d<0?-d:d; if(n<=1)out=y; else out=v+(d>>1); M2C_FIELD(p,s16 *,18)=out;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,20);d=r-v;n=d<0?-d:d; if(n<=1)out=r; else out=v+(d>>1); M2C_FIELD(p,s16 *,20)=out;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,22);d=y-v;n=d<0?-d:d; if(n>1)y=v+(d>>1); M2C_FIELD(p,s16 *,22)=y;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,24);d=x-v;n=d<0?-d:d; if(n>1)x=v+(d>>1); M2C_FIELD(p,s16 *,24)=x;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,26);d=b-v;n=d<0?-d:d; if(n<=1)out=b; else out=v+(d>>1); M2C_FIELD(p,s16 *,26)=out;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,28);d=r-v;n=d<0?-d:d; if(n>1)r=v+(d>>1); M2C_FIELD(p,s16 *,28)=r;
p=gSpriteSlotManager; v=M2C_FIELD(p,s16 *,30);d=b-v;n=d<0?-d:d; if(n>1)b=v+(d>>1); M2C_FIELD(p,s16 *,30)=b;
}else{
M2C_FIELD(gSpriteSlotManager,s16 *,16)=(s16)x;
M2C_FIELD(gSpriteSlotManager,s16 *,18)=(s16)y;
M2C_FIELD(gSpriteSlotManager,s16 *,20)=(s16)r;
M2C_FIELD(gSpriteSlotManager,s16 *,22)=(s16)y;
M2C_FIELD(gSpriteSlotManager,s16 *,24)=(s16)x;
M2C_FIELD(gSpriteSlotManager,s16 *,26)=(s16)b;
M2C_FIELD(gSpriteSlotManager,s16 *,28)=(s16)r;
M2C_FIELD(gSpriteSlotManager,s16 *,30)=(s16)b;
}
p=(void*)FindSpriteSlotById(M2C_FIELD(gSpriteSlotManager,u8 *,8));
if(!SpriteSlotHasFlags(p,1))return;
SpriteSlotHasFlags(p,0x800);
q=gSpriteSlotManager;
x=M2C_FIELD(q,s16 *,16);y=M2C_FIELD(q,s16 *,18);
flags=(u16)(((0x80 >> ((u32)(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x1000);
DrawFrameBorderPulse((s16)(x+M2C_FIELD(q,s16 *,32)),(s16)(y+M2C_FIELD(q,s16 *,34)),(s16)(M2C_FIELD(q,s16 *,28)-x),(s16)(M2C_FIELD(q,s16 *,30)-y),flags,0);
}
#pragma pop
/* Snap the manager's focus frame to the focused sprite slot: copy the slot's
 * rectangle into the frame's four corners (top-left, top-right, bottom-left,
 * bottom-right) without the easing the per-frame update applies. */
void SetSpriteSlotFrameToFocus(void);

/* Return the first active sprite slot whose id is `id`, or NULL when no slot
 * has that id. */
s32 FindSpriteSlotById();

/* Id of the sprite slot that currently has keyboard focus. */
u8 GetFocusedSpriteSlotId(void);

/* Clear the sprite-slot manager's "a slot took focus" flag. */
void ClearSpriteSlotFocusFlag(void);

/* Set the sprite-slot manager's "a slot took focus" flag (0 clears it, as
 * ClearSpriteSlotFocusFlag does). */
void SetSpriteSlotFocusFlag(s8 flag);

/* Hide one sprite slot by clearing its visible flag: the per-slot counterpart
 * of HideAllSpriteSlots, used as a slot callback. */
void HideSpriteSlot(void *slot);

/* Hide every touchable sprite slot: clear the visible flag of each slot. */
void HideAllSpriteSlots(void);

/* Clear the active bit of every sprite slot that still has the enabled flag,
 * hiding the list's slots before the active ones are closed. */
void HideEnabledSpriteSlots(void);

/* Disable touch-clicking on every sprite slot that is not enabled (won't take focus). */
void LockInactiveSpriteSlots(void);

/* Clear the disabled flag on every sprite slot that is not enabled. */
void UnlockInactiveSpriteSlots(void);

/* Request the closing animation for every active sprite slot that has not started closing yet. */
void CloseAllActiveSpriteSlots(void);

/* Find the first free sprite slot and initialise it from `desc` at (x, y) with
 * id `id`.  Returns the new slot, or 0 when every slot is in use.  The scan
 * stops one short of SPRITE_SLOT_COUNT: the last slot is left reserved. */
s32 AddSpriteSlot(s32 x,s32 y,void *desc,s32 id);

/* Initialize a 0x3C-byte sprite slot (arg2) at board position (x + arg3->dx,
   y + arg3->dy) from the spawn descriptor arg3 (size at +4/+6, rectangles and
   palette at +8..+0xE, six extra dwords at +0x10..+0x24); arg4 is the slot's id.
   The slot is marked visible (byte 1) and gSpriteSlotManager records which screen it
   was created on.  Returns the slot. */
s32 InitSpriteSlotFromDef(s32 x, s32 y, void *slot, void *desc, s32 id);

/* Runs one frame of the sprite-slot system: for the main and sub screens it focuses
 * the slot under the touch, animates every visible slot, handles touch on the active
 * ones (unless a slot already took focus), then calls each visible slot's per-frame
 * callback and the focused-slot key handler. */
void UpdateSpriteSlots(void);

