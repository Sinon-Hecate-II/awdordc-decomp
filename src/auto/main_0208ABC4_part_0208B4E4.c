/* Split from main_0208ABC4.c; original range 0x0208B4E4–0x0208B884. */
#include "common.h"
#include "ds3dsprite.h"
#include "sound.h"
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;

/* Text layer panel state word (+0x58, TEXT_LAYER_PANEL_STATE) as a bitfield: the
 * low six bits hold the panel kind and animation mode, bits 6..7 the selected
 * two-option choice (0 = left/accept, 1 = right/cancel). */
typedef struct {
    u8 unk_0x00[0x58];
    s32 kindAndAnim : 6;
    s32 choice : 2;
    s32 rest : 24;
} TextLayerPanelState;

typedef struct { u32 width:9; u32 height:9; u32 rest:14; } WindowSize0208;
typedef struct { u16 low:6; u16 window:2; u16 high:8; } WindowControl0208;
u8 IsTextLayerActive(void);

/* Per-frame input of a text-layer panel.  Ignore input while the panel is
 * animating open or closed.  A panel showing text (kind 1 or 2) is dismissed by
 * A or B with the confirm sound; the two-option panel (kind 3) switches its
 * highlighted choice with left/right, accepts with A (setting the map-confirm
 * flag) and cancels with B, then closes with the matching menu sound. */
void UpdateTextLayerPanel(M2C_UNK arg0);

void UpdatePanelLinkedIcons(void *entity);

/* Set the two-option panel's highlighted choice (bits 6..7 of the panel state
 * word, TEXT_LAYER_PANEL_CHOICE_MASK) and return nonzero when it changed. */
u8 SetPanelChoice(TextLayerPanelState *panel, s32 choice);

/* Start a window opening: enter the opening animation mode, hide its two child
 * sprites, and hand off to the opened-window notification. */
void StartWindowOpen(void *window);

/* Start closing a window sprite: a sprite with no animation state is deleted
 * outright; otherwise it enters its closing mode, hides its two child sprites
 * and starts an eight-frame close, which NotifyWindowClosed then plays out. */
void StartWindowClose(void *window);

void func_0208af98(void *p);

/* Thunk forwarding to AcquireWindowResources: claim `window`'s sprite-engine and
 * map-view resources as its state flags allow (the counterpart of
 * ReleaseWindowResourcesThunk). */
void AcquireWindowResourcesThunk(void *window) {
    void AcquireWindowResources(void *);
    AcquireWindowResources(window);
}

/* Thunk forwarding to ReleaseWindowResources: release `window`'s sprite-engine
 * and map-view resources as its state flags allow. */
void ReleaseWindowResourcesThunk(void *window) {
    void ReleaseWindowResources(void *);
    ReleaseWindowResources(window);
}

/* Thunk forwarding to UpdateTextLayerRefreshTimer: tick `layer`'s refresh timer
 * down, returning non-zero while it still has time left. */
s32 UpdateTextLayerRefreshTimerThunk(void *layer) {
    s32 UpdateTextLayerRefreshTimer(void *);
    return UpdateTextLayerRefreshTimer(layer);
}

/* UI-mode dispatch thunk: rebuild the text-layer panel, forwarded to
 * func_02089d30, which frees the panel's child sprites, re-measures its text,
 * sizes the window and recreates its choice sprites. */
void RebuildTextLayerPanelThunk(void) {
    void func_02089d30();
    func_02089d30();
}

/* Text-layer update thunk: forward `window` to UpdateTextLayerPanel, which
 * advances the panel's open/close and scrolling animations. */
void UpdateTextLayerPanelThunk(M2C_UNK window) {
    UpdateTextLayerPanel(window);
}

/* Create a text-layer sprite under `owner` on the current 3D-sprite engine and
 * mark it TEXT_LAYER_PANEL_NESTED when another text layer was already up, so it
 * knows it is drawn over one. */
void CreateTextLayerChild(s32 owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *InitTextLayer(void);
    extern M2C_UNK gTextLayerSpriteClass;
    s32 nested;
    void *layer;
    nested = IsTextLayerActive();
    layer = CreateSpriteFromClass(&gTextLayerSpriteClass, owner);
    if (layer != 0) layer = InitTextLayer();
    M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) = (M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) & ~TEXT_LAYER_PANEL_NESTED) | ((u32)(nested << 31) >> 18);
}

/* Create a text-layer sprite owned by `owner` and mark it TEXT_LAYER_PANEL_NESTED
 * when another text layer was already up, so it knows it is drawn over one. */
void CreateTextLayer(s32 owner) {
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    void *InitTextLayer(void);
    extern M2C_UNK gTextLayerSpriteClass;
    s32 nested;
    void *layer;
    nested = IsTextLayerActive();
    layer = CreateSpriteForOwner(&gTextLayerSpriteClass, owner);
    if (layer != 0) layer = InitTextLayer();
    M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) = (M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) & ~TEXT_LAYER_PANEL_NESTED) | ((u32)(nested << 31) >> 18);
}

/* True when a text-layer sprite is currently on screen. */
u8 IsTextLayerActive(void) {
    u8 active;
    if (FindTextLayer() != 0) active = 1;
    else active = 0;
    return active;
}

/* True when a text-layer panel is on screen and still animating: FindTextLayer's
 * layer pointer stays in the argument register and doubles as the sprite that
 * Is3DSpriteAnimating inspects (it reports fading or sliding in progress, so
 * input should wait). */
s32 IsTextLayerAnimating(void) {
    s32 Is3DSpriteAnimating(void);
    if ((FindTextLayer() != 0) && (Is3DSpriteAnimating() != 0)) return 1;
    return 0;
}

/* The first object of the text-layer sprite class, or NULL when no text-layer
 * panel is on screen. */
s32 FindTextLayer(void) {
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gTextLayerSpriteClass;
    return FindObjectByClass(&gTextLayerSpriteClass);
}

/* Per-frame step of a scrolling-text render-proxy sprite: draw the owner
 * scrolling-text sprite it keeps at SCROLLING_TEXT_RENDER_OWNER. */
void ScrollingTextRenderStep(void *sprite) {
    M2C_UNK DrawScrollingTextSprite(s32);
    DrawScrollingTextSprite(M2C_FIELD(sprite, s32 *, SCROLLING_TEXT_RENDER_OWNER));
}

/* Create the draw-proxy child sprite for a scrolling-text sprite: its per-frame
 * step draws `owner`'s text, which it keeps at +0x34. */
void *CreateScrollingTextRenderSprite(s32 owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gScrollingTextRenderSpriteClass;
    void *sprite = CreateSpriteFromClass(&gScrollingTextRenderSpriteClass, 1);
    M2C_FIELD(sprite, s32 *, 0x34) = owner;
    return sprite;
}

/* Constructor of the scrolling text sprite: run the sprite actor's shared base
   initialiser, install the scrolling text class, reset the rendered width, the
   scroll position and timer (one pixel every 60 frames), then start the sprite
   just below the screen and slide it up to y = 0xA0. */
void *InitScrollingTextSprite(void *sprite) {
    M2C_UNK Set3DSpriteSlideTargetAndStart(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK Init3DSpriteActor();
    extern M2C_UNK gScrollingTextSpriteVtable;
    Init3DSpriteActor();
    M2C_FIELD(sprite, M2C_UNK **, DS3D_SPRITE_CLASS) = &gScrollingTextSpriteVtable;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TEXT_WIDTH) = 0;
    M2C_FIELD(sprite, s16 *, SPRITE_TEXT_SCROLL) = 0;
    M2C_FIELD(sprite, s8 *, SPRITE_TEXT_SCROLL_TIMER) = 0;
    M2C_FIELD(sprite, s8 *, SPRITE_TEXT_SCROLL_PERIOD) = 0x3C;
    M2C_FIELD(sprite, s32 *, SPRITE_TEXT_HANDLE) = 0;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TILE) = 0;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_X) = 0;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_Y) = 0xC0;
    Set3DSpriteSlideTargetAndStart(sprite, 0, 0xA0, 0, 0xC0);
    return sprite;
}

/* Render `text` into a sprite actor's text texture on every display engine the
   actor's screen mode selects, storing the rendered width and resetting the
   actor's text animation. */
void SetSpriteText(M2C_UNK arg0, M2C_UNK arg1) {
extern void *g3DSpriteEngineSub;extern void *g3DSpriteEngineMain;extern void *gCur3DSpriteEngine;
s16 RenderTextToBitmap(M2C_UNK,M2C_UNK);
void *old; s32 i; void *p; u32 mode;
old=gCur3DSpriteEngine;i=0;
do {
if(i==0)p=g3DSpriteEngineMain;else p=g3DSpriteEngineSub;
gCur3DSpriteEngine=p;
mode=(u32)(M2C_FIELD(arg0,u8 *,0x48)<<28)>>29;
if(((mode!=0)||(p==g3DSpriteEngineMain))&&((mode!=1)||(p==g3DSpriteEngineSub))&&((mode!=3)||(p==old))){
M2C_FIELD(arg0,s16 *,SPRITE_ACTOR_TEXT_WIDTH)=RenderTextToBitmap((u8 *)M2C_FIELD(p,void **,0x1c)+((M2C_FIELD(arg0,u16 *,SPRITE_ACTOR_TILE_ROW)<<5)+0x400),arg1);
M2C_FIELD(arg0,s16 *,0x5a)=0;M2C_FIELD(arg0,u8 *,0x5c)=0;
}i++;
}while(i<2);
gCur3DSpriteEngine=old;
}

/* Draw the localized message `textId` into a text sprite's text texture. */
void SetTextById(M2C_UNK sprite, M2C_UNK textId) {
    s32 GetLocalizedText(M2C_UNK);
    SetSpriteText(sprite, GetLocalizedText(textId));
}

/* Refresh the display banks selected by the entity's mode, then allocate and link a handle for it. */
void SetupScrollingTextRender(void *entity) {
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain;
    extern u8 data_0211e1ec[], gUiSpritePalette[];
    void *savedBank;
    void *bank;
    u32 mode;
    s32 i;

    savedBank = gCur3DSpriteEngine;
    i = 0;
    do {
        if (i == 0) {
            bank = g3DSpriteEngineMain;
        } else {
            bank = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = bank;
        mode = (u32)(M2C_FIELD(entity, u8 *, 0x48) << 28) >> 29;
        if ((mode != 0 || bank == g3DSpriteEngineMain) &&
            (mode != 1 || bank == g3DSpriteEngineSub) &&
            (mode != 3 || bank == savedBank)) {
            LoadGraphicsBlock(data_0211e1ec, M2C_FIELD(bank, u8 **, 0x1C) + (M2C_FIELD(entity, u16 *, 0x3E) << 5));
            CopyToObjPaletteShadow(gUiSpritePalette, ((u16)((u32)(M2C_FIELD(entity, u32 *, 0x40) << 6) >> 24) + 16) << 5, 32);
            LoadScenePanelPalette(18);
        }
        i++;
    } while (i < 2);
    gCur3DSpriteEngine = savedBank;
    M2C_FIELD(entity, void **, 0x60) = CreateScrollingTextRenderSprite((s32)entity);
}

/* Delete the render-handle sprite owned by a scrolling-text sprite. */
void DeleteScrollingTextRenderSprite(void *scrollingTextSprite) {
    M2C_UNK DeleteSpriteObject(s32);
    DeleteSpriteObject(M2C_FIELD(scrollingTextSprite, s32 *, SPRITE_TEXT_HANDLE));
}

/* UI-mode dispatch thunk: advance every sprite slide, forwarded to
 * UpdateSpriteSlide. */
void UpdateSpriteSlideThunk(void) {
    void UpdateSpriteSlide();
    UpdateSpriteSlide();
}

