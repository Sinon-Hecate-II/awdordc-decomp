/* Split from main_0209DB48.c; original range 0x0209DB48–0x0209DC48. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
typedef struct { s32 values[16]; } ScenePanelMotionTable;
extern const ScenePanelMotionTable data_020f3b04;


typedef struct {
    void *next;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u8 lo : 4;
    u8 hi : 4;
} Unk0209Node;

typedef struct {
    u16 unk0, unk2, unk4, unk6;
} Unk0209Rect;

/* Walk the sprite list for each display engine, dispatch each entry by its packed type and flags, restore the previously selected engine, then reset both sprite lists.
 * Unlinked C draft: canonical global addresses confirmed by original relocations;
 * exact instruction generation is still under review. */
void func_0209db48(void){
void AppendSpriteDescToOam(u16,u16,u16,s32);void func_01ff8930(s16,s16,u16,u16,u16,s32);
void func_01ff8a8c(u16,u16,u16,s32);void func_01ff8c0c(s16,s16,u16,u16,u16,s32);
void Reset3DSpriteListsOnBothEngines(void);
extern void *g3DSpriteEngineSub,*g3DSpriteEngineMain,*gCur3DSpriteEngine;
void *cur,*saved; s32 i;
saved=gCur3DSpriteEngine;i=0;
do{void *head; s32 raw;
if(i==0)head=g3DSpriteEngineMain;else head=g3DSpriteEngineSub;
gCur3DSpriteEngine=head;cur=M2C_FIELD(head,void **,8);
while(cur){
raw=M2C_FIELD(cur,u8 *,0x12);
if(((u32)(raw<<24)>>28)!=0){
if(((u32)((s32)raw<<28)>>28)==0)
func_01ff8930(M2C_FIELD(cur,s16 *,8),M2C_FIELD(cur,s16 *,10),M2C_FIELD(cur,u16 *,12),M2C_FIELD(cur,u16 *,14),M2C_FIELD(cur,u16 *,16),M2C_FIELD(cur,s32 *,4));
else func_01ff8c0c(M2C_FIELD(cur,s16 *,8),M2C_FIELD(cur,s16 *,10),M2C_FIELD(cur,u16 *,12),M2C_FIELD(cur,u16 *,14),M2C_FIELD(cur,u16 *,16),M2C_FIELD(cur,s32 *,4));
}else{
if((raw<<28>>28)==0)AppendSpriteDescToOam(M2C_FIELD(cur,u16 *,12),M2C_FIELD(cur,u16 *,14),M2C_FIELD(cur,u16 *,16),M2C_FIELD(cur,s32 *,4));
else func_01ff8a8c(M2C_FIELD(cur,u16 *,12),M2C_FIELD(cur,u16 *,14),M2C_FIELD(cur,u16 *,16),M2C_FIELD(cur,s32 *,4));
}
cur=M2C_FIELD(cur,void **,0);
}
i++;
}while(i<2);
gCur3DSpriteEngine=saved;Reset3DSpriteListsOnBothEngines();
}

/* Panel input action for a message widget, from the keys pressed this frame:
 * A confirms, B cancels, Start skips; holding A with Down confirms as well. */
s32 GetMessageWidgetKeyAction(void);

/* Map the current key input to this text object's action mask: Start skips, B
 * cancels and A confirms (also while A and Down are held together). */
s32 GetTextObjectKeyAction(void);

/* Map the keys pressed this frame to this scene-panel widget's action mask:
 * Left and Right move the selection, A confirms and B cancels. */
s32 GetPanelKeyAction(void);

/* Fill `rect` with the whole touch screen: the top-left corner at (0, 0) and the
 * screen's full width and height. */
void InitFullScreenTouchRect(void *rect);

/* Return PANEL_INPUT_CONFIRM while a touch is held that began inside the whole
 * screen (the full-screen touch rectangle), else no action. */
s32 GetScreenTouchConfirm(void);

/* Text-object twin of GetScreenTouchConfirm: return PANEL_INPUT_CONFIRM while a
 * touch is held that began inside the whole screen, else no action. */
s32 GetTextObjectTouchConfirm(void);

/* Store one widget's touch rectangle into the shared table: slot 1 is the left
 * half and slot 2 the right half of the two-state widgets. */
void SetWidgetRect(s32 rectIndex, WidgetRect rect);

/* Return which of the widget's two touch halves the point (x, y) lies in: 1 for
 * the left half, 2 for the right half, 0 for neither. */
s32 GetTouchRegion(s32 x, s32 y);

/* Returns the action code for the current stylus interaction, based on which of two touch regions the point lies in. */
s32 GetPanelTouchAction(void);

/* Task-sprite per-frame handler: once the sprite's own OS thread has finished,
 * delete the sprite (its destructor frees the thread object and stack). */
void UpdateTaskSprite(void *sprite);

/* Task sprite's class destructor: free the thread object and stack block the
 * sprite owns, then run its cleanup callback, if it has one. */
void DestroyTaskSprite(void *sprite);

/* OS thread entry for a task sprite (see CreateTaskSprite): `entryField` is the
 * address of the sprite's TASK_SPRITE_ENTRY field, whose function pointer the
 * thread runs. */
void RunTaskSpriteEntry(void *entryField);

/* Start an OS thread owned by a new task sprite: allocate the thread object and
 * a `stackSize`-byte stack, record `cleanup` to be run with the sprite, start
 * `entry` on the thread at `priority` and wake it.  `z` is the sprite's depth,
 * also recorded as the value handed to the entry function. */
void CreateTaskSprite(s32 entry, s32 z, u32 stackSize, s32 priority, s32 cleanup);

/* True while the task sprite created by CreateTaskSprite (class gTaskSpriteClass)
 * is alive at sprite depth `z`; a sprite with no depth set is never found. */
u8 IsTaskSpriteRunning(u16 z);

/* Load the dialogue window's graphics into `dest`: pick window_talk.cg or
 * window_body.cg from the window directory according to the panel layout. */
void LoadWindowGraphics(s32 layout, M2C_UNK dest);

/* Load the scene window's 16-colour palette from window.cl into the 3D sprite
 * palette slot `paletteSlot`. */
void LoadWindowPalette(s32 paletteSlot);

/* Configure a freshly allocated scene-panel sprite: its window layout (talk or
 * body), the texture row its tiles are drawn from (arg2 in 32-unit steps) and its
 * OBJ palette row, then hide it so the change takes effect. */
void ConfigureScenePanelSprite(void *sprite, s8 layout, u32 tileRow, s32 paletteRow);

/* Load the dialogue window's graphics into each screen the panel is shown on:
 * the panel's layout picks window_talk.cg or window_body.cg, decompressed to its
 * tile row in the selected engine's VRAM, then recolour the window palette. */
void ReloadScenePanelGraphics(void *panel);

/* Configure a scene panel's cursor motion mode and its horizontal and vertical offsets. */
void SetScenePanelMotion(void *panel, s8 motion, s16 offsetX, s16 offsetY);

/* Set the scene panel's face display state and apply it to both of its face
 * children, refreshing each, then rebuild the panel's palette. */
void SetScenePanelFaceState(void *panel, s8 faceState);

/* Set whether scene panel `panel` swaps its two face children (SCENE_PANEL_FLIP). */
void SetScenePanelChildFlip(void *panel, s8 flip);

/* Return scene-panel child sprite `slot` (0 or 1): the pointer stored at
 * SCENE_PANEL_FACE0 or SCENE_PANEL_FACE1, swapped when the panel's flip flag is
 * set. */
s32 Get3DSpriteChild(void *panel, s32 slot);

/* The scene panel's face sprite that is in use: the first of its two face
 * children (in flip order) that has a face loaded and its active-face flag set,
 * or NULL when neither is showing. */
void *GetActivePanelFace(void *panel);

/* Blend sprite palette colors for animation transitions. */
void UpdateScenePanelPalette(void *arg0);

/* Set up a scene panel's pair of CO faces: clear its flip flag, face state,
 * layout, motion and the two half sprite sources, then create one face child per
 * half and give the two faces their layout slots and variant flags. */
M2C_UNK InitScenePanelFaces(void *panel);

/* Reset the current 3D sprite bank's row split for `sprite`, unless the sprite's
 * cell grid is not split at all (SPRITE_ACTOR_SPLIT = 16, the whole sprite). */
M2C_UNK Reset3DSpriteBankSplitForSprite(void *sprite);

/* Per-frame update of a scene panel: advance its fade and slide, re-split the
   sprite bank, bob the panel with the motion table, place its two face children
   with their linked faces and draw the two panel halves. */
void UpdateScenePanel(void *arg0);

/* Vtable thunk: initialise the two scene-panel face sprites, forwarding its
 * implicit `this` (the panel, in r0) to InitScenePanelFaces. */
void InitScenePanelFacesThunk(void *panel);

/* Vtable thunk: reset the 3D sprite bank's row split for this scene panel
 * (implicit `this`, in r0), forwarding to Reset3DSpriteBankSplitForSprite. */
void Reset3DSpriteBankSplitThunk(void *sprite);

/* Vtable thunk: per-frame update of a scene panel (gScenePanelSpriteClass
 * slot +0x24), forwarding its implicit `this` (r0) to UpdateScenePanel. */
void UpdateScenePanelThunk(void *panel);

/* Create a scene-panel 3D sprite from gScenePanelSpriteClass, defaulting the layer
 * to 7, and install its vtable.  Returns the new sprite, or NULL. */
void **Alloc3DSprite(s32 layer);

/* Find the scene panel sprite at panel slot `panelIndex` (each panel is a separate
 * depth in the panel sprite class), or NULL when that panel is not on screen. */
s32 FindScenePanel(u16 panelIndex);

/* Remove every 3D sprite of the scene-panel sprite class (the panels' faces). */
void DeleteScenePanelSprites(void);

/* Non-deleting destructor of the scene-panel sprite (gScenePanelSpriteVtbl slot
 * 0): the sprite owns nothing, so it does nothing.  Slot 1 holds the deleting
 * twin, ScenePanelSprite_Delete. */
void ScenePanelSprite_Destroy(void);

/* Deleting destructor of the scene-panel sprite (gScenePanelSpriteVtbl slot 1):
 * free the object and return it.  The vtable's slot 0 holds the non-deleting
 * twin. */
s32 ScenePanelSprite_Delete(s32 sprite);

#pragma opt_propagation off
/* Starts the battle preview for the target on tile (x, y): finds the map feature
 * anchored there, saves the battle RNG seed, forecasts the fight against the
 * cursor unit and subtracts the resulting damage from the feature's hit points,
 * then opens the battle preview panel on it.  Falls back to the plain unit path
 * when the tile holds no feature. */
void StartBattlePreviewOnFeature(s32 x, s32 y, s32 arg2);
#pragma opt_propagation reset
