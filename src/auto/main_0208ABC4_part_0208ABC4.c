/* Split from main_0208ABC4.c; original range 0x0208ABC4–0x0208AF98. */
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
void UpdateTextLayerPanel(M2C_UNK arg0) {
    void UpdatePanelLinkedIcons(void *);
    void StartWindowClose(void *);
    u8 SetPanelChoice(TextLayerPanelState *, s32);
    M2C_UNK PlaySoundEffect(s32);
    void EnableMapConfirm(void);
    void DisableMapConfirm(void);
    extern u16 *gKeyState;
    u32 panelKind;

    if (((u32)(M2C_FIELD(arg0, u8 *, TEXT_LAYER_PANEL_MODE) << 26) >> 30) != 0) {
        return;
    }
    UpdatePanelLinkedIcons(arg0);
    panelKind = (u8)((u32)(M2C_FIELD(arg0, s32 *, TEXT_LAYER_PANEL_STATE) << 29) >> 29);
    switch (panelKind) {
    case 1:
        if ((*(u16 *)gKeyState) & (KEY_A | KEY_B)) {
            PlaySoundEffect(SOUND_MENU_CONFIRM);
            StartWindowClose(arg0);
        }
        return;
    case 2:
        if ((*(u16 *)gKeyState) & (KEY_A | KEY_B)) {
            PlaySoundEffect(SOUND_MENU_CONFIRM);
            StartWindowClose(arg0);
        }
        return;
    case 3:
        if (((*(u16 *)gKeyState) & KEY_LEFT) && SetPanelChoice((TextLayerPanelState *)arg0, 0)) {
            PlaySoundEffect(SOUND_MENU_MOVE);
        }
        if (((*(u16 *)gKeyState) & KEY_RIGHT) && SetPanelChoice((TextLayerPanelState *)arg0, 1)) {
            PlaySoundEffect(SOUND_MENU_MOVE);
        }
        if ((*(u16 *)gKeyState) & KEY_A) {
            if (((M2C_FIELD(arg0, s32 *, TEXT_LAYER_PANEL_STATE) << 24) >> 30) == 0) {
                EnableMapConfirm();
                PlaySoundEffect(SOUND_MENU_CONFIRM);
            }
            if (((M2C_FIELD(arg0, s32 *, TEXT_LAYER_PANEL_STATE) << 24) >> 30) == 1) {
                DisableMapConfirm();
                PlaySoundEffect(SOUND_MENU_CANCEL);
            }
            StartWindowClose(arg0);
            return;
        }
        if ((*(u16 *)gKeyState) & KEY_B) {
            DisableMapConfirm();
            PlaySoundEffect(SOUND_MENU_CANCEL);
            StartWindowClose(arg0);
        }
        return;
    }
    return;
}

void UpdatePanelLinkedIcons(void *entity) {
    unsigned flagRight;
    unsigned flagLeft;
    void *objLeft;
    void *objRight;

    objLeft = M2C_FIELD(entity, void **, 0x5C);
    objRight = M2C_FIELD(entity, void **, 0x60);
    if ((u8) ((u32) (M2C_FIELD((int)entity, s32 *, 0x58) << 0x1D) >> 0x1D) != 3) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(objLeft, void **, 0x64), s8 *, 0xC) == 1) {
        flagLeft = 1;
    } else {
        flagLeft = 0;
    }
    if (flagLeft & 0xFF) {
        M2C_FIELD(entity, s32 *, 0x58) = (s32) (M2C_FIELD(entity, s32 *, 0x58) & ~0xC0);
    }
    if (M2C_FIELD(M2C_FIELD(objRight, void **, 0x64), s8 *, 0xC) == 1) {
        flagRight = 1;
    } else {
        flagRight = 0;
    }
    if (flagRight & 0xFF) {
        M2C_FIELD(entity, s32 *, 0x58) = (s32) ((M2C_FIELD(entity, s32 *, 0x58) & ~0xC0) | 0x40);
    }
    if (((s32) (M2C_FIELD(entity, s32 *, 0x58) << 0x18) >> 0x1E) == 0) {
        M2C_FIELD(objLeft, s32 *, 0x40) = (s32) ((M2C_FIELD(objLeft, s32 *, 0x40) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(objLeft, u8 *, 0x59) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        M2C_FIELD(objRight, s32 *, 0x40) = (s32) ((M2C_FIELD(objRight, s32 *, 0x40) & ~0x03FC0000) | ((u32) ((u16) ((u32) (M2C_FIELD(objRight, u8 *, 0x59) << 0x1C) >> 0x1C) << 0x18) >> 6));
    }
    if (((s32) (M2C_FIELD(entity, s32 *, 0x58) << 0x18) >> 0x1E) != 1) {
        return;
    }
    M2C_FIELD(objLeft, s32 *, 0x40) = (s32) ((M2C_FIELD(objLeft, s32 *, 0x40) & ~0x03FC0000) | ((u32) ((u16) ((u32) (M2C_FIELD(objLeft, u8 *, 0x59) << 0x1C) >> 0x1C) << 0x18) >> 6));
    M2C_FIELD(objRight, s32 *, 0x40) = (s32) ((M2C_FIELD(objRight, s32 *, 0x40) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(objRight, u8 *, 0x59) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
}

/* Set the two-option panel's highlighted choice (bits 6..7 of the panel state
 * word, TEXT_LAYER_PANEL_CHOICE_MASK) and return nonzero when it changed. */
u8 SetPanelChoice(TextLayerPanelState *panel, s32 choice) {
    s32 changed;
    changed = panel->choice != choice;
    panel->choice = choice;
    return changed;
}

/* Start a window opening: enter the opening animation mode, hide its two child
 * sprites, and hand off to the opened-window notification. */
void StartWindowOpen(void *window) {
    M2C_UNK Hide3DSprite();
    M2C_UNK NotifyWindowOpened(void *);
    M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) = (s32) ((M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) & ~TEXT_LAYER_PANEL_ANIMATION_MASK) | TEXT_LAYER_PANEL_ANIM_OPEN);
    M2C_FIELD(window, u8 *, TEXT_LAYER_PANEL_MODE) = (u8) ((M2C_FIELD(window, u8 *, TEXT_LAYER_PANEL_MODE) & ~TEXT_LAYER_PANEL_MODE_MASK) | TEXT_LAYER_PANEL_MODE_OPEN);
    M2C_FIELD(window, s8 *, TEXT_LAYER_PANEL_FRAME) = 0;
    M2C_FIELD(window, s8 *, TEXT_LAYER_PANEL_FRAMES) = 6;
    if (M2C_FIELD(window, s32 *, TEXT_LAYER_LEFT_ICON) != 0) {
        Hide3DSprite();
    }
    if (M2C_FIELD(window, s32 *, TEXT_LAYER_RIGHT_ICON) != 0) {
        Hide3DSprite();
    }
    NotifyWindowOpened(window);
}

/* Start closing a window sprite: a sprite with no animation state is deleted
 * outright; otherwise it enters its closing mode, hides its two child sprites
 * and starts an eight-frame close, which NotifyWindowClosed then plays out. */
void StartWindowClose(void *window) {
    M2C_UNK NotifyWindowClosed(void *);
    s32 flags;
    u32 state;

    flags = M2C_FIELD(window, s32 *, 0x58);
    state = (u32) (flags << 0x1A) >> 0x1D;
    if (state == 0) {
        DeleteSpriteObject(window, flags, state);
    } else {
        M2C_FIELD(window, s32 *, 0x58) = (s32) ((flags & ~0x38) | 0x18);
        M2C_FIELD(window, u8 *, 0x48) = (u8) ((M2C_FIELD(window, u8 *, 0x48) & ~0x30) | 0x20);
        M2C_FIELD(window, s8 *, 0x4B) = 0;
        M2C_FIELD(window, s8 *, 0x4A) = 8;
        if (M2C_FIELD(window, s32 *, 0x5C) != 0) {
            Hide3DSprite();
        }
        if (M2C_FIELD(window, s32 *, 0x60) != 0) {
            Hide3DSprite();
        }
    }
    NotifyWindowClosed(window);
}

void func_0208af98(void *p);

/* Thunk forwarding to AcquireWindowResources: claim `window`'s sprite-engine and
 * map-view resources as its state flags allow (the counterpart of
 * ReleaseWindowResourcesThunk). */
void AcquireWindowResourcesThunk(void *window);

/* Thunk forwarding to ReleaseWindowResources: release `window`'s sprite-engine
 * and map-view resources as its state flags allow. */
void ReleaseWindowResourcesThunk(void *window);

/* Thunk forwarding to UpdateTextLayerRefreshTimer: tick `layer`'s refresh timer
 * down, returning non-zero while it still has time left. */
s32 UpdateTextLayerRefreshTimerThunk(void *layer);

/* UI-mode dispatch thunk: rebuild the text-layer panel, forwarded to
 * func_02089d30, which frees the panel's child sprites, re-measures its text,
 * sizes the window and recreates its choice sprites. */
void RebuildTextLayerPanelThunk(void);

/* Text-layer update thunk: forward `window` to UpdateTextLayerPanel, which
 * advances the panel's open/close and scrolling animations. */
void UpdateTextLayerPanelThunk(M2C_UNK window);

/* Create a text-layer sprite under `owner` on the current 3D-sprite engine and
 * mark it TEXT_LAYER_PANEL_NESTED when another text layer was already up, so it
 * knows it is drawn over one. */
void CreateTextLayerChild(s32 owner);

/* Create a text-layer sprite owned by `owner` and mark it TEXT_LAYER_PANEL_NESTED
 * when another text layer was already up, so it knows it is drawn over one. */
void CreateTextLayer(s32 owner);

/* True when a text-layer sprite is currently on screen. */
u8 IsTextLayerActive(void);

/* True when a text-layer panel is on screen and still animating: FindTextLayer's
 * layer pointer stays in the argument register and doubles as the sprite that
 * Is3DSpriteAnimating inspects (it reports fading or sliding in progress, so
 * input should wait). */
s32 IsTextLayerAnimating(void);

/* The first object of the text-layer sprite class, or NULL when no text-layer
 * panel is on screen. */
s32 FindTextLayer(void);

/* Per-frame step of a scrolling-text render-proxy sprite: draw the owner
 * scrolling-text sprite it keeps at SCROLLING_TEXT_RENDER_OWNER. */
void ScrollingTextRenderStep(void *sprite);

/* Create the draw-proxy child sprite for a scrolling-text sprite: its per-frame
 * step draws `owner`'s text, which it keeps at +0x34. */
void *CreateScrollingTextRenderSprite(s32 owner);

/* Constructor of the scrolling text sprite: run the sprite actor's shared base
   initialiser, install the scrolling text class, reset the rendered width, the
   scroll position and timer (one pixel every 60 frames), then start the sprite
   just below the screen and slide it up to y = 0xA0. */
void *InitScrollingTextSprite(void *sprite);

/* Render `text` into a sprite actor's text texture on every display engine the
   actor's screen mode selects, storing the rendered width and resetting the
   actor's text animation. */
void SetSpriteText(M2C_UNK arg0, M2C_UNK arg1);

/* Draw the localized message `textId` into a text sprite's text texture. */
void SetTextById(M2C_UNK sprite, M2C_UNK textId);

/* Refresh the display banks selected by the entity's mode, then allocate and link a handle for it. */
void SetupScrollingTextRender(void *entity);

/* Delete the render-handle sprite owned by a scrolling-text sprite. */
void DeleteScrollingTextRenderSprite(void *scrollingTextSprite);

/* UI-mode dispatch thunk: advance every sprite slide, forwarded to
 * UpdateSpriteSlide. */
void UpdateSpriteSlideThunk(void);

