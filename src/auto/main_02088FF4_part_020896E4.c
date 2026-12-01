/* Split from main_02088FF4.c; original range 0x020896E4–0x020899FC. */
#include "common.h"
#pragma push
#pragma optimization_level 0
static inline s32 SmoothSpritePosition(s32 next,s32 current) {
s32 delta=next-current;
s32 magnitude=delta<0?-delta:delta;
if(magnitude>1)next=current+(delta>>1);
return next;
}
#pragma pop
void TextLayer_SetText(void *, s32);
extern M2C_UNK gTextLayerVtable;

#pragma opt_common_subs off
void Hide3DSpriteSlide(void *sprite);
#pragma opt_common_subs reset
/* Nonzero while the sprite actor's visible bit (SPRITE_ACTOR_STATE bit 0) is set. */
u8 Is3DSpriteVisible(void *sprite);

/* Nonzero while the sprite actor's visible bit (SPRITE_ACTOR_STATE bit 0) is
 * clear. */
u8 Is3DSpriteHidden(void *sprite);

/* Nonzero while the sprite actor's fade mode (SPRITE_ACTOR_STATE bits 4-5) is
 * set, that is while UpdateSpriteFade is fading it. */
u8 Is3DSpriteFading(void *sprite);

/* Nonzero while the sprite actor's slide mode (SPRITE_ACTOR_STATE bits 6-7) is
 * set, that is while UpdateSpriteSlide is moving it. */
u8 Is3DSpriteSliding(void *sprite);

/* Nonzero while the sprite actor is still animating: it is fading
 * (SPRITE_ACTOR_FADE_MASK) or sliding (SPRITE_ACTOR_SLIDE_MODE_MASK). */
u8 Is3DSpriteAnimating(void *sprite);

#pragma scheduling on
M2C_UNK Init3DSpriteActor(void *arg0);
void Init3DSprite(void *arg0);

/* Advance a 3D sprite actor's fade and slide animations, then draw it.  The
 * second argument is forwarded to the fade step (which ignores it). */
M2C_UNK UpdateAndDraw3DSpriteActor(void *sprite, s32 fadeArg);

/* Tail-call thunk: update a sprite actor's fade and slide, then draw it
 * (forwards to UpdateAndDraw3DSpriteActor). */
M2C_UNK UpdateAndDraw3DSpriteActorThunk(void *sprite, s32 fadeArg);


/* Create a plain 3D sprite owned by `owner` and initialise it to the base actor
 * state, unless it could not be created. */
void Create3DSprite(M2C_UNK owner);


/* Resets a new frame-border sprite to the plain 3D sprite actor state and gives
 * it this class's vtable: it starts with no rectangle, an animated highlight and
 * its position still to be synced. */
void *InitFrameBorderSprite(void *sprite);

/* Give frame-border sprite `sprite` the pattern at `vramOffset`: its tile row,
 * OBJ palette row `palette` and highlight colour `color`; load the pattern's
 * graphics and reset the sprite's first tile and priority. */
void SetFrameBorderSpritePattern(void *sprite, u32 vramOffset, s32 palette, s32 color);

/* Load a frame-border sprite's pattern, tinted with the UI's frame-border
 * colour (the sprite's VRAM offset and palette are given by the caller). */
M2C_UNK LoadFrameBorderSpritePattern(M2C_UNK sprite, M2C_UNK vramOffset, M2C_UNK palette);

/* Give frame-border sprite `sprite` the standard frame-border pattern: the UI's
 * fixed texture offset and palette, tinted with the frame-border colour. */
void LoadFrameBorderSpriteDefaultPattern(void *sprite);

/* Snap a frame-border sprite actor's drawn rectangle to its target: copy the
 * actor's target position (SPRITE_ACTOR_X/Y) and the width and height packed into
 * SPRITE_ACTOR_SPLIT (bits 0..8 and 9..17) into the frame rectangle fields
 * (FRAME_ACTOR_X/Y/WIDTH/HEIGHT). */
void Sync3DSpriteToTarget(void *sprite);

#pragma push
#pragma opt_strength_reduction off
void func_0208946c(void *p);
#pragma pop
/* Tail-call thunk: interpolate the frame-border sprite toward its target and
 * draw it (forwards to func_0208946c). */
void DrawFrameBorderSpriteThunk(void *sprite) {
    void func_0208946c();
    func_0208946c(sprite);
}

/* Create a frame-border sprite of `owner`'s and initialise it, if it was created. */
void CreateFrameBorderSprite(M2C_UNK owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gFrameBorderSpriteClass;
    void *sprite = CreateSpriteFromClass(&gFrameBorderSpriteClass, owner);
    if (sprite == NULL) return;
    InitFrameBorderSprite(sprite);
}

/* Find the UI's frame-border sprite object, or NULL when none was created. */
void *FindFrameBorderSprite(void) {
    void *FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gFrameBorderSpriteClass;
    return FindObjectByClass(&gFrameBorderSpriteClass);
}

/* Hide the frame-border sprite, if the screen currently has one. */
void HideFrameBorderSprite(void) {
 M2C_UNK Hide3DSprite();
 if (FindFrameBorderSprite() == 0) return;
 Hide3DSprite();
}

/* Show the frame-border sprite, if the screen currently has one. */
void ShowFrameBorderSprite(void) {
 M2C_UNK Show3DSprite();
 if (FindFrameBorderSprite() == 0) return;
 Show3DSprite();
}

/* Draw callback of a text-layer panel proxy sprite: the sprite keeps a pointer
 * to the panel it stands for at +0x34, and drawing the proxy redraws that panel
 * on the current engine, passing the engine's sprite count.  Returns that count. */
u8 DrawTextLayerPanelProxy(void *proxy) {
    M2C_UNK func_0208af98(s32, u8);
    extern void *gCur3DSpriteEngine;
    func_0208af98(M2C_FIELD(proxy, s32 *, 0x34), M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x49));
    return M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x49);
}

/* Create the proxy sprite that redraws `panel` (a text layer) whenever the proxy
 * is drawn; draw layer 6 puts it behind the screen's other UI sprites. */
void CreateTextLayerPanelProxy(s32 panel) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gTextLayerPanelProxyClass;

    M2C_FIELD(CreateSpriteFromClass(&gTextLayerPanelProxyClass, 6), s32 *, TEXT_LAYER_PANEL_PROXY_PANEL) = panel;
}

/* Delete every text-layer panel proxy sprite (the objects CreateTextLayerPanelProxy
 * makes). */
void DeleteTextLayerPanelProxies(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gTextLayerPanelProxyClass;
    DeleteSpriteObjectsOfClass(&gTextLayerPanelProxyClass);
}

/* Draws the resting UI bar gradient: the gradient strip runs from UI colour 0xD
 * to UI colour 0xE (DrawUiGradientPulse is the highlighted variant). */
void DrawUiGradientStatic(void) {
    M2C_UNK DrawUiGradient(M2C_UNK, M2C_UNK, s32, s32);
    s32 GetUiColor(M2C_UNK);
    s32 startColor;

    startColor = GetUiColor(UI_GRADIENT_COLOR_START);
    DrawUiGradient(UI_GRADIENT_TILE, UI_GRADIENT_PALETTE, startColor, GetUiColor(UI_GRADIENT_COLOR_END));
}

/* Fills the UI gradient palette with a gradient from UI colour 0xD to a colour
 * that cycles between the highlight colours 0xF and 0x10 on a 32-frame triangle
 * wave, then uploads the changed sprite data. */
void DrawUiGradientPulse(void) {
    M2C_UNK Update3DSpriteVram();
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    s32 GetUiColor(M2C_UNK);
    s32 BlendRgb555_32(s32, s32, u8, u8);
    M2C_UNK DrawUiGradient(M2C_UNK, M2C_UNK, s32, s32);
    extern volatile s32 gVBlankCount;
    s32 highlightColor;
    s32 blendedColor;
    u8 pulse;

    pulse = (u32)(gVBlankCount & 0x1F) < UI_GRADIENT_PULSE_HALF ?
        EaseInterpolate(0, 0, UI_GRADIENT_PULSE_FRAMES, gVBlankCount & 0x1F, UI_GRADIENT_PULSE_HALF) :
        EaseInterpolate(0, UI_GRADIENT_PULSE_FRAMES, 0, (gVBlankCount & 0x1F) - UI_GRADIENT_PULSE_HALF, UI_GRADIENT_PULSE_HALF);
    highlightColor = GetUiColor(0xF);
    blendedColor = BlendRgb555_32(highlightColor, GetUiColor(0x10), pulse, (u8)(UI_GRADIENT_PULSE_FRAMES - pulse));
    DrawUiGradient(UI_GRADIENT_TILE, UI_GRADIENT_PALETTE, GetUiColor(0xD), blendedColor);
    Update3DSpriteVram();
}

/* Create the gradient-bar proxy sprite of text layer `panel` on the main engine
 * and keep the panel pointer the proxy's draw callbacks use. */
void CreateTextLayerGradientProxy(void *panel) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gTextLayerGradientProxyClass;

    M2C_FIELD(CreateSpriteFromClass(&gTextLayerGradientProxyClass, 1), s32 *, 0x34) = (s32) panel;
}

/* Delete every live gradient-bar proxy sprite of the text layers. */
void DeleteTextLayerGradientProxies(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gTextLayerGradientProxyClass;
    DeleteSpriteObjectsOfClass(&gTextLayerGradientProxyClass);
}

/* Initializes a 3D text layer with no child sprites or text buffers. */
void *InitTextLayer(void *layer) {
    Init3DSpriteActor(layer);
    M2C_FIELD(layer, M2C_UNK **, 0) = &gTextLayerVtable;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_ANIMATION_MASK;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_POSITION_MASK;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_CHOICE_MASK;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_ICON_COUNT;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_LINE_COUNT;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_REFRESH_TIMER;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_SAVED_MODE;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~0x800;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_WINDOW_MASK;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~0x1000;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_NESTED;
    M2C_FIELD(layer, u32 *, TEXT_LAYER_PANEL_STATE) &= ~TEXT_LAYER_PANEL_LINK_SOUND;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_LEFT_ICON) = 0;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_RIGHT_ICON) = 0;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_STRING) = 0;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_BUFFER_A) = 0;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_BUFFER_B) = 0;
    M2C_FIELD(layer, s32 *, TEXT_LAYER_TEXT_DATA) = 0;
    return layer;
}

/* Destructor for a text layer: switch it to the class vtable, free its text and
 * its icon child sprites, then return the layer without freeing it. */
M2C_UNK **TextLayer_Destroy(M2C_UNK **layer) {
    M2C_UNK TextLayer_FreeChildSprites(M2C_UNK **);
    extern M2C_UNK gTextLayerVtable;
    *layer = &gTextLayerVtable;
    TextLayer_FreeText();
    TextLayer_FreeChildSprites(layer);
    return layer;
}

/* Destroy a text layer: switch it to the class vtable, release its text and its
 * icon child sprites, then free the layer itself. */
M2C_UNK **TextLayer_Free(M2C_UNK **layer) {
 M2C_UNK TextLayer_FreeChildSprites(M2C_UNK **);
 M2C_UNK MemFree(M2C_UNK **);
 *layer=&gTextLayerVtable;
 TextLayer_FreeText();TextLayer_FreeChildSprites(layer);MemFree(layer);return layer;
}

void RenderTextLayer(M2C_UNK, M2C_UNK, u32, s32);

/* Renders a localized message into a text layer using the default message panel
 * tileset (tile 0x4B80 of the panel texture). */
void RenderTextLayerMessageDefault(M2C_UNK layer, M2C_UNK style, M2C_UNK textId) {
    s32 GetLocalizedText(M2C_UNK);
    RenderTextLayer(layer, style, 0x4B80, GetLocalizedText(textId));
}

/* Show a message on a text layer: draw the localized string for message id
 * `textId`, passing the layer's draw mode and base tile straight through. */
void RenderTextLayerMessage(void *layer, s32 mode, s32 tile, u32 textId) {
    RenderTextLayer(layer, mode, tile, GetLocalizedText(textId));
}

void RenderTextLayer(M2C_UNK entity, M2C_UNK arg1, u32 arg2, s32 arg3);

/* Replace a text layer's accumulated text: drop the old string, then append the
 * new one. */
void TextLayer_ReplaceText(M2C_UNK layer, M2C_UNK text);

#pragma opt_common_subs off
/* Append a string to a text layer's accumulated text (reallocating it), give the
 * layer its two 8-byte render buffers, and hand the whole text to the renderer. */
M2C_UNK TextLayer_AppendText(M2C_UNK arg0,M2C_UNK arg1);
#pragma opt_common_subs reset
/* Free a text layer's owned accumulated text and its two render buffers and
 * forget the text it currently draws. */
M2C_UNK TextLayer_FreeText(void *layer);

#pragma peephole off
/* Point the text layer at `text` and pick its panel kind: text holding a line
 * break becomes a dismissable text panel, otherwise the panel's saved mode is
 * restored over the kind. */
void TextLayer_SetText(void *layer, s32 text);
#pragma peephole reset
/* Advance a text panel to its next page: if the layer's text still holds a line
 * break, show the rest and restart the panel's animation, otherwise delete the
 * panel. */
void TextLayer_AdvancePageOrClose(void *layer);

/* Count a text panel's refresh timer (TEXT_LAYER_PANEL_REFRESH_TIMER) down one
 * frame; return 1 while the panel still has frames left, 0 once it has run out. */
s32 UpdateTextLayerRefreshTimer(void *layer);

/* Release a text layer's two icon child sprites, then delete any objects of the
 * icon sprite classes they were created from. */
M2C_UNK TextLayer_FreeChildSprites(M2C_UNK **layer);

