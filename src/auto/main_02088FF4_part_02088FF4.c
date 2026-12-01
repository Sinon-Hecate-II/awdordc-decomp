/* Split from main_02088FF4.c; original range 0x02088FF4–0x02089108. */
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
void Hide3DSpriteSlide(void *sprite) {
    M2C_UNK Hide3DSprite(void *);

    /* Hide immediately if reverse sliding is disabled; otherwise begin the slide-out animation. */
    if (!M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_SLIDE_BACK_LEN)) {
        M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_X) = M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_X);
        M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_Y) = M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_Y);
        M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_DELAY) = 0;
        M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (u8)(M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_SLIDE_MODE_MASK);
        Hide3DSprite(sprite);
        return;
    }
    if ((((u32)M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 24) >> 30) == SPRITE_SLIDE_REVERSE) {
        return;
    }
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_TIMER) = 0;
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_DELAY) = 0;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (u8)((M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_SLIDE_MODE_MASK) | SPRITE_ACTOR_SLIDE_MODE_MASK);
}
#pragma opt_common_subs reset
/* Nonzero while the sprite actor's visible bit (SPRITE_ACTOR_STATE bit 0) is set. */
u8 Is3DSpriteVisible(void *sprite) {
    u8 result;

    if (((u32)(M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 0x1F) >> 0x1F) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Nonzero while the sprite actor's visible bit (SPRITE_ACTOR_STATE bit 0) is
 * clear. */
u8 Is3DSpriteHidden(void *sprite) {
    u8 result;

    if (((u32)(M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 0x1F) >> 0x1F) == 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Nonzero while the sprite actor's fade mode (SPRITE_ACTOR_STATE bits 4-5) is
 * set, that is while UpdateSpriteFade is fading it. */
u8 Is3DSpriteFading(void *sprite) {
    u8 result;

    if (((u32)(M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 0x1A) >> 0x1E) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Nonzero while the sprite actor's slide mode (SPRITE_ACTOR_STATE bits 6-7) is
 * set, that is while UpdateSpriteSlide is moving it. */
u8 Is3DSpriteSliding(void *sprite) {
    u8 result;

    if (((u32)(M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 0x18) >> 0x1E) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Nonzero while the sprite actor is still animating: it is fading
 * (SPRITE_ACTOR_FADE_MASK) or sliding (SPRITE_ACTOR_SLIDE_MODE_MASK). */
u8 Is3DSpriteAnimating(void *sprite) {
    u8 result;

    if (Is3DSpriteFading(sprite)) return 1;
    if (Is3DSpriteSliding(sprite)) result = 1;
    else result = 0;
    return result;
}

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
void DrawFrameBorderSpriteThunk(void *sprite);

/* Create a frame-border sprite of `owner`'s and initialise it, if it was created. */
void CreateFrameBorderSprite(M2C_UNK owner);

/* Find the UI's frame-border sprite object, or NULL when none was created. */
void *FindFrameBorderSprite(void);

/* Hide the frame-border sprite, if the screen currently has one. */
void HideFrameBorderSprite(void);

/* Show the frame-border sprite, if the screen currently has one. */
void ShowFrameBorderSprite(void);

/* Draw callback of a text-layer panel proxy sprite: the sprite keeps a pointer
 * to the panel it stands for at +0x34, and drawing the proxy redraws that panel
 * on the current engine, passing the engine's sprite count.  Returns that count. */
u8 DrawTextLayerPanelProxy(void *proxy);

/* Create the proxy sprite that redraws `panel` (a text layer) whenever the proxy
 * is drawn; draw layer 6 puts it behind the screen's other UI sprites. */
void CreateTextLayerPanelProxy(s32 panel);

/* Delete every text-layer panel proxy sprite (the objects CreateTextLayerPanelProxy
 * makes). */
void DeleteTextLayerPanelProxies(void);

/* Draws the resting UI bar gradient: the gradient strip runs from UI colour 0xD
 * to UI colour 0xE (DrawUiGradientPulse is the highlighted variant). */
void DrawUiGradientStatic(void);

/* Fills the UI gradient palette with a gradient from UI colour 0xD to a colour
 * that cycles between the highlight colours 0xF and 0x10 on a 32-frame triangle
 * wave, then uploads the changed sprite data. */
void DrawUiGradientPulse(void);

/* Create the gradient-bar proxy sprite of text layer `panel` on the main engine
 * and keep the panel pointer the proxy's draw callbacks use. */
void CreateTextLayerGradientProxy(void *panel);

/* Delete every live gradient-bar proxy sprite of the text layers. */
void DeleteTextLayerGradientProxies(void);

/* Initializes a 3D text layer with no child sprites or text buffers. */
void *InitTextLayer(void *layer);

/* Destructor for a text layer: switch it to the class vtable, free its text and
 * its icon child sprites, then return the layer without freeing it. */
M2C_UNK **TextLayer_Destroy(M2C_UNK **layer);

/* Destroy a text layer: switch it to the class vtable, release its text and its
 * icon child sprites, then free the layer itself. */
M2C_UNK **TextLayer_Free(M2C_UNK **layer);

void RenderTextLayer(M2C_UNK, M2C_UNK, u32, s32);

/* Renders a localized message into a text layer using the default message panel
 * tileset (tile 0x4B80 of the panel texture). */
void RenderTextLayerMessageDefault(M2C_UNK layer, M2C_UNK style, M2C_UNK textId);

/* Show a message on a text layer: draw the localized string for message id
 * `textId`, passing the layer's draw mode and base tile straight through. */
void RenderTextLayerMessage(void *layer, s32 mode, s32 tile, u32 textId);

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

