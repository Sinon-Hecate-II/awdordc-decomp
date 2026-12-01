/* Split from ov001_021724C0.c; original range 0x02172D8C–0x02173074. */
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
void func_ov001_02172d8c(void) {
    extern void *gOv001MenuState;
    extern u16 gTouchScreenRect[];
    extern u16 gKeyboardCharKeyPos[];
    extern u16 gKeyboardCharKeySize[];
    extern u8 *gKeyboardCharTables[];
    extern u16 data_ov001_0218f364[];
    extern u16 data_ov001_0218f354[];
    extern u8 gKeyboardSpecialChars[];
    extern u16 gKeyboardActionKeyPos[];
    extern u16 gKeyboardActionKeySize[];
    extern u8 gKeyboardActionChars[];
    extern u16 gKeyboardAuxKeyPos[];
    extern u16 gKeyboardAuxKeySize[];
    extern u16 data_ov001_0218f350[];
    extern u16 data_ov001_0218f360[];
    void BuildTouchRect(void *, void *, void *);
    s32 TouchRectHeld(void *);
    void Ov001_SetKeyboardPage(s32);
    s32 Ov001_UpdateKeyboardCursor(void);
    void Ov001_ToggleKeyboardCase(void);
    void Ov001_ToggleKeyboardSymbols(void);

    u8 buf[8];
    s32 i;
    u8 *p;
    u8 *q;
    Ov001KeyboardState *state;

    ((Ov001KeyboardState *)gOv001MenuState)->key = 0;
    if (TouchRectHeld(gTouchScreenRect) == 0) {
        return;
    }

    p = (u8 *)gKeyboardCharKeyPos;
    q = (u8 *)gKeyboardCharKeySize;
    for (i = 0; i < 0x2f; i++) {
        BuildTouchRect(p, q, buf);
        if (TouchRectHeld(buf) != 0) {
            state = (Ov001KeyboardState *)gOv001MenuState;
            if (state->touchKey != i) {
                return;
            }
            state->key = gKeyboardCharTables[state->page][i];
            if (((Ov001KeyboardState *)gOv001MenuState)->page == 1) {
                Ov001_SetKeyboardPage(0);
                ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = (u8)i;
                Ov001_UpdateKeyboardCursor();
                return;
            }
        }
        p += 4;
    }

    q = (u8 *)data_ov001_0218f364;
    p = (u8 *)data_ov001_0218f354;
    for (i = 2; i < 4; i++) {
        BuildTouchRect(p, q, buf);
        if (TouchRectHeld(buf) != 0) {
            state = (Ov001KeyboardState *)gOv001MenuState;
            if (state->touchKey != i + 0x2f) {
                return;
            }
            state->key = gKeyboardSpecialChars[i];
            if (((Ov001KeyboardState *)gOv001MenuState)->page == 1) {
                Ov001_SetKeyboardPage(0);
                ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = (u8)(i + 0x2f);
                Ov001_UpdateKeyboardCursor();
                return;
            }
        }
        p += 4;
        q += 4;
    }

    p = (u8 *)gKeyboardActionKeyPos;
    q = (u8 *)gKeyboardActionKeySize;
    for (i = 0; i < 2; i++) {
        BuildTouchRect(p, q, buf);
        if (TouchRectHeld(buf) != 0) {
            state = (Ov001KeyboardState *)gOv001MenuState;
            if (state->touchKey != i + 0x33) {
                return;
            }
            state->key = gKeyboardActionChars[i];
            ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = (u8)(i + 0x33);
            Ov001_UpdateKeyboardCursor();
            return;
        }
        p += 4;
    }

    BuildTouchRect(gKeyboardAuxKeyPos, gKeyboardAuxKeySize, buf);
    if (TouchRectHeld(buf) != 0) {
        if (((Ov001KeyboardState *)gOv001MenuState)->touchKey != 0x2f) {
            return;
        }
        Ov001_ToggleKeyboardCase();
        ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = 0x2f;
        Ov001_UpdateKeyboardCursor();
        return;
    }

    BuildTouchRect(data_ov001_0218f350, data_ov001_0218f360, buf);
    if (TouchRectHeld(buf) != 0) {
        if (((Ov001KeyboardState *)gOv001MenuState)->touchKey != 0x30) {
            return;
        }
        Ov001_ToggleKeyboardSymbols();
        ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = 0x30;
        Ov001_UpdateKeyboardCursor();
        return;
    }
    return;
}
#pragma opt_strength_reduction reset
/* Switch the on-screen keyboard between its lowercase and uppercase pages:
 * uppercase drops back to lowercase, and either other page becomes uppercase. */
void Ov001_ToggleKeyboardCase(void);

/* Switch the on-screen keyboard between its symbol page and its lowercase page,
 * away from whichever of the two is showing, and play the key sound. */
void Ov001_ToggleKeyboardSymbols(void);

/* Handles the stylus being released over the on-screen keyboard: selects the key
 * under the release, and while the delete key is held repeats the deletion after
 * a delay until the text can no longer be deleted. */
void Ov001_HandleKeyboardKeyRelease(void);

/* Moves the keyboard's touch highlight to `key`: clears the selected flag on the
 * key that had it, sets it on the new one and remembers it. */
void Ov001_SetSelectedKeyboardKey(s32 key);


