/* Split from ov001_021724C0.c; original range 0x02173074–0x0217332C. */
#include "common.h"
#include "ov001_wh.h"

#pragma cplusplus on
class KeyboardLabelRect {
public:
    u16 x, y, w, h;

    KeyboardLabelRect() {
        w = 0;
        h = 0;
        x = 0;
        y = 0;
    }
};
#pragma cplusplus off
void Ov001_HandleKeyboardKeyPress(void);
typedef struct SpritePosition { s32 x, y; } SpritePosition;
static inline void GetSpritePosition(const u32 *sprite, SpritePosition *pos) {
    u32 value = *sprite;
    pos->y = (value & 0x1ff0000) >> 16;
    pos->x = value & 255;
}

#pragma cplusplus on
extern "C" void Ov001_OpenKeyboard(void);
#pragma cplusplus off
/* Begin closing the ov001 on-screen keyboard: destroy the cursor sprite that marks
 * the selected key and hand the still-running slide-in task over to the closing step. */
void Ov001_StartKeyboardClose(void);

/* Return the character/action produced by the last key press, 0xFF when none. */
u8 Ov001_GetKeyboardKey(void);

/* Enable or disable the ov001 on-screen keyboard's delete key: it is disabled while
 * the entered text is empty. */
void Ov001_SetKeyboardCanDelete(s8 enabled);

/* Enable or disable the ov001 on-screen keyboard's character keys: they are
 * disabled while the entered text is full. */
void Ov001_SetKeyboardCanAdd(s8 enabled);

/* True while the ov001 on-screen keyboard is up (gOv001MenuState holds its state). */
s32 Ov001_IsMenuActive(void);

#pragma opt_common_subs off
void Ov001_KeyboardSlideStep1(s32 task);
#pragma optimization_level 2
/* Slide-in step for the second keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the third row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep2(s32 task);
#pragma optimization_level 3
/* Slide-in step for the third keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the fourth row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep3(s32 task);
#pragma peephole off
/* Slide-in step for the fourth keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the bottom action row just
 * off the right edge and queue that row's step. */
void Ov001_KeyboardSlideStep4(s32 task);
#pragma peephole reset
/* Slide-in step for the bottom action row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, update the cursor and finish
 * the slide-in. */
void Ov001_KeyboardSlideStep5(s32 task);

/* The keyboard's slide-in has finished: catch up with the touch state as it
 * stands (keys moved under a finger still down during the slide) by running the
 * keyboard's touch handlers once — press, hold, release — and then hand over to
 * the keyboard's regular key input. */
void Ov001_KeyboardSlideDone(void);

/* Handles the stylus being pressed on the on-screen keyboard: records the key under the press,
 * buzzing instead when the text is full and the key cannot be added, or the delete key when
 * nothing can be deleted. */
void Ov001_HandleKeyboardKeyPress(void);

#pragma opt_strength_reduction off
void func_ov001_02172d8c(void);
#pragma opt_strength_reduction reset
/* Switch the on-screen keyboard between its lowercase and uppercase pages:
 * uppercase drops back to lowercase, and either other page becomes uppercase. */
void Ov001_ToggleKeyboardCase(void) {
 extern void *gOv001MenuState;
 Ov001KeyboardState *state = (Ov001KeyboardState *)gOv001MenuState;
 s32 page;
 page=state->page==KBD_PAGE_UPPER?KBD_PAGE_LOWER:KBD_PAGE_UPPER;
 Ov001_SetKeyboardPage(page); Ov001_PlaySound(OV001_SOUND_KEY);
}

/* Switch the on-screen keyboard between its symbol page and its lowercase page,
 * away from whichever of the two is showing, and play the key sound. */
void Ov001_ToggleKeyboardSymbols(void) {
    extern void *gOv001MenuState;
    Ov001_SetKeyboardPage(((Ov001KeyboardState *)gOv001MenuState)->page != KBD_PAGE_SYMBOLS);
    Ov001_PlaySound(OV001_SOUND_KEY);
}

/* Handles the stylus being released over the on-screen keyboard: selects the key
 * under the release, and while the delete key is held repeats the deletion after
 * a delay until the text can no longer be deleted. */
void Ov001_HandleKeyboardKeyRelease(void) {
    extern u16 gTouchScreenRect[];
    extern u16 gKeyboardCharKeyPos[];
    extern u16 gKeyboardCharKeySize[];
    extern u16 data_ov001_0218f364[];
    extern u16 data_ov001_0218f354[];
    extern u16 gKeyboardActionKeyPos[];
    extern u16 gKeyboardActionKeySize[];
    extern void *gOv001MenuState;
    void BuildTouchRect(void *, void *, void *);
    s32 TouchRectReleased(void *);
    void Ov001_SetSelectedKeyboardKey(s32);
    M2C_UNK Ov001_PlaySound(M2C_UNK);

    s32 i;
    u8 buf[8];
    u8 *keySize;
    u8 *keyPos;

    if (TouchRectReleased(gTouchScreenRect) == 0) {
        goto fail;
    }

    keyPos = (u8 *)gKeyboardCharKeyPos;
    for (i = 0; i < KBD_CHAR_KEY_COUNT; i++) {
        BuildTouchRect(keyPos, gKeyboardCharKeySize, buf);
        if (TouchRectReleased(buf) != 0) {
            if (((Ov001KeyboardState *)gOv001MenuState)->touchKey != i) {
                goto fail;
            }
            Ov001_SetSelectedKeyboardKey(i);
            goto tail;
        }
        keyPos += 4;
    }

    keySize = (u8 *)data_ov001_0218f364;
    keyPos = (u8 *)data_ov001_0218f354;
    for (i = 2; i < 4; i++) {
        BuildTouchRect(keyPos, keySize, buf);
        if (TouchRectReleased(buf) != 0) {
            if (((Ov001KeyboardState *)gOv001MenuState)->touchKey != i + KBD_CHAR_KEY_COUNT) {
                goto fail;
            }
            Ov001_SetSelectedKeyboardKey(i + KBD_CHAR_KEY_COUNT);
            if (i != 3) {
                return;
            }
            ((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat =
                (u8)(((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat + 1);
            {
                u8 repeat = ((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat;
                if (repeat < KBD_DELETE_REPEAT_DELAY) {
                    return;
                }
            }
            if (((Ov001KeyboardState *)gOv001MenuState)->canDelete == 0) {
                Ov001_PlaySound(9);
                ((Ov001KeyboardState *)gOv001MenuState)->touchKey = -1;
                return;
            } else {
                ((Ov001KeyboardState *)gOv001MenuState)->key = KBD_KEY_DELETE;
                ((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat =
                    (u8)(((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat - KBD_DELETE_REPEAT_STEP);
                return;
            }
        }
        keySize += 4;
        keyPos += 4;
    }

    keyPos = (u8 *)gKeyboardActionKeyPos;
    for (i = 0; i < 2; i++) {
        BuildTouchRect(keyPos, gKeyboardActionKeySize, buf);
        if (TouchRectReleased(buf) != 0) {
            if (((Ov001KeyboardState *)gOv001MenuState)->touchKey != i + KBD_ACTION_KEY_BASE) {
                goto fail;
            }
            Ov001_SetSelectedKeyboardKey(i + KBD_ACTION_KEY_BASE);
            goto tail;
        }
        keyPos += 4;
    }

fail:
    Ov001_SetSelectedKeyboardKey(-1);

tail:
    ((Ov001KeyboardState *)gOv001MenuState)->deleteRepeat = 0;
    return;
}

/* Moves the keyboard's touch highlight to `key`: clears the selected flag on the
 * key that had it, sets it on the new one and remembers it. */
void Ov001_SetSelectedKeyboardKey(s32 key) {
 extern void *gOv001MenuState;
 if(key==((Ov001KeyboardState *)gOv001MenuState)->highlightedKey) return;
 Ov001_SetKeyboardKeySelected(key,1);
 Ov001_SetKeyboardKeySelected(((Ov001KeyboardState *)gOv001MenuState)->highlightedKey,0);
 ((Ov001KeyboardState *)gOv001MenuState)->highlightedKey=key;
}


