/* Split from ov001_021724C0.c; original range 0x02172824–0x02172D8C. */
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
void Ov001_StartKeyboardClose(void) {
    extern void *gOv001MenuState;
    void Ov001_KeyboardCloseStep5(void);
    Ov001_DestroySprite(((Ov001KeyboardState *)gOv001MenuState)->cursor);
    Ov001_SetSlideStep(((Ov001KeyboardState *)gOv001MenuState)->slideTask, Ov001_KeyboardCloseStep5);
}

/* Return the character/action produced by the last key press, 0xFF when none. */
u8 Ov001_GetKeyboardKey(void) {
    extern void *gOv001MenuState;
    return ((Ov001KeyboardState *)gOv001MenuState)->key;
}

/* Enable or disable the ov001 on-screen keyboard's delete key: it is disabled while
 * the entered text is empty. */
void Ov001_SetKeyboardCanDelete(s8 enabled) {
    extern void *gOv001MenuState;
    ((Ov001KeyboardState *)gOv001MenuState)->canDelete = enabled;
}

/* Enable or disable the ov001 on-screen keyboard's character keys: they are
 * disabled while the entered text is full. */
void Ov001_SetKeyboardCanAdd(s8 enabled) {
    extern void *gOv001MenuState;
    ((Ov001KeyboardState *)gOv001MenuState)->canAdd = enabled;
}

/* True while the ov001 on-screen keyboard is up (gOv001MenuState holds its state). */
s32 Ov001_IsMenuActive(void) {
    extern void *gOv001MenuState;
    if (gOv001MenuState != 0) return 1;
    return 0;
}

#pragma opt_common_subs off
void Ov001_KeyboardSlideStep1(s32 task){
extern void *gOv001MenuState;
void Ov001_KeyboardSlideStep2(s32);
u32 sprite; s32 keyX; u32 keyY; s32 pos[2];
sprite=*(u32 *)((Ov001KeyboardState *)gOv001MenuState)->charKeys[0];
keyY=sprite&0x1ff0000;
keyX=(sprite&255)-12;
((volatile s32 *)pos)[1]=keyY>>16;
pos[0]=keyX;
if(pos[0]>KBD_ROW_REST_X0){Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page,0,pos[0]);return;}
Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page,0,KBD_ROW_REST_X0);
Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page,1,KBD_ROW_HIDDEN_X);
Ov001_SetSlideStep(task,Ov001_KeyboardSlideStep2);
}
#pragma optimization_level 2
/* Slide-in step for the second keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the third row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep2(s32 task) {
    extern void *gOv001MenuState;
    void Ov001_KeyboardSlideStep3(s32);
    u32 sprite;
    s32 keyX;
    u32 keyY;
    s32 pos[2];
    sprite = *(u32 *)((Ov001KeyboardState *)gOv001MenuState)->charKeys[12];
    keyY = sprite & 0x1ff0000;
    keyX = (sprite & 255) - 12;
    ((volatile s32 *)pos)[1] = keyY >> 16;
    pos[0] = keyX;
    if (pos[0] > KBD_ROW_REST_X1) {
        Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 1, pos[0]);
        return;
    }
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 1, KBD_ROW_REST_X1);
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 2, KBD_ROW_HIDDEN_X);
    Ov001_SetSlideStep(task, Ov001_KeyboardSlideStep3);
}
#pragma optimization_level 3
/* Slide-in step for the third keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the fourth row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep3(s32 task) {
    extern void *gOv001MenuState;
    void Ov001_KeyboardSlideStep4(s32);
    u32 sprite;
    s32 keyX;
    u32 keyY;
    s32 pos[2];
    sprite = *(u32 *)((Ov001KeyboardState *)gOv001MenuState)->charKeys[24];
    keyY = sprite & 0x1ff0000;
    keyX = (sprite & 255) - 12;
    ((volatile s32 *)pos)[1] = keyY >> 16;
    pos[0] = keyX;
    if (pos[0] > KBD_ROW_REST_X2) {
        Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 2, pos[0]);
        return;
    }
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 2, KBD_ROW_REST_X2);
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 3, KBD_ROW_HIDDEN_X);
    Ov001_SetSlideStep(task, Ov001_KeyboardSlideStep4);
}
#pragma peephole off
/* Slide-in step for the fourth keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the bottom action row just
 * off the right edge and queue that row's step. */
void Ov001_KeyboardSlideStep4(s32 task) {
    extern void *gOv001MenuState;
    void Ov001_KeyboardSlideStep5(s32);
    u32 sprite;
    s32 keyX;
    u32 keyY;
    s32 pos[2];
    sprite = *(u32 *)((Ov001KeyboardState *)gOv001MenuState)->charKeys[36];
    keyY = sprite & 0x1ff0000;
    keyX = (sprite & 255) - 12;
    ((volatile s32 *)pos)[1] = keyY >> 16;
    pos[0] = keyX;
    if (pos[0] > KBD_ROW_REST_X3) {
        Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 3, pos[0]);
        return;
    }
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 3, KBD_ROW_REST_X3);
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 4, KBD_ROW_HIDDEN_X);
    Ov001_SetSlideStep(task, Ov001_KeyboardSlideStep5);
}
#pragma peephole reset
/* Slide-in step for the bottom action row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, update the cursor and finish
 * the slide-in. */
void Ov001_KeyboardSlideStep5(s32 task) {
 extern void *gOv001MenuState;
 void Ov001_KeyboardSlideDone(void);
 s32 pos[2];
 Ov001_GetSpritePosition(M2C_FIELD(gOv001MenuState,s32 *,0xfc),0,&pos[1],&pos[0]);
 pos[0]-=12;
 if(pos[0]>KBD_ROW_REST_X4) {Ov001_LayoutKeyboardRow(M2C_FIELD(gOv001MenuState,u8 *,0x11d),4,pos[0]);return;}
 Ov001_LayoutKeyboardRow(M2C_FIELD(gOv001MenuState,u8 *,0x11d),4,KBD_ROW_REST_X4);
 Ov001_UpdateKeyboardCursor(); Ov001_SetSlideStep(task,Ov001_KeyboardSlideDone);
}

/* The keyboard's slide-in has finished: catch up with the touch state as it
 * stands (keys moved under a finger still down during the slide) by running the
 * keyboard's touch handlers once — press, hold, release — and then hand over to
 * the keyboard's regular key input. */
void Ov001_KeyboardSlideDone(void) {
    void func_ov001_02172d8c(void); /* the keyboard's held-touch handler */
    void Ov001_HandleKeyboardKeyRelease(void);
    M2C_UNK Ov001_KeyboardInput();
    Ov001_HandleKeyboardKeyPress();
    func_ov001_02172d8c();
    Ov001_HandleKeyboardKeyRelease();
    Ov001_KeyboardInput();
}

/* Handles the stylus being pressed on the on-screen keyboard: records the key under the press,
 * buzzing instead when the text is full and the key cannot be added, or the delete key when
 * nothing can be deleted. */
void Ov001_HandleKeyboardKeyPress(void) {
    extern void *gOv001MenuState;
    extern u16 gTouchScreenRect[];
    extern u16 gKeyboardCharKeyPos[];
    extern u16 gKeyboardCharKeySize[];
    extern u16 gKeyboardAuxKeyPos[];
    extern u16 gKeyboardAuxKeySize[];
    extern u16 gKeyboardActionKeyPos[];
    extern u16 gKeyboardActionKeySize[];
    extern s32 gKeyboardAuxKeySound[];
    s32 TouchRectPressed(void *);
    void BuildTouchRect(void *, void *, void *);
    void Ov001_PlaySound(s32);
    u16 buf[4];
    s32 i;
    if (!TouchRectPressed(gTouchScreenRect)) return;
    ((Ov001KeyboardState *)gOv001MenuState)->touchKey = -1;
    {
        u16 *keyPos = gKeyboardCharKeyPos;
        for (i = 0; i < KBD_CHAR_KEY_COUNT; i++) {
            BuildTouchRect(keyPos, gKeyboardCharKeySize, buf);
            if (TouchRectPressed(buf)) {
                if (((Ov001KeyboardState *)gOv001MenuState)->canAdd == 0) {
                    Ov001_PlaySound(9);
                    return;
                }
                Ov001_PlaySound(0);
                ((Ov001KeyboardState *)gOv001MenuState)->touchKey = (u8)i;
                return;
            }
            keyPos += 2;
        }
    }
    {
        u16 *keySize = gKeyboardAuxKeySize;
        u16 *keyPos = gKeyboardAuxKeyPos;
        for (i = 0; i < 4; i++) {
            BuildTouchRect(keyPos, keySize, buf);
            if (TouchRectPressed(buf)) {
                if ((i == 3 && ((Ov001KeyboardState *)gOv001MenuState)->canDelete == 0) ||
                    (i == 2 && ((Ov001KeyboardState *)gOv001MenuState)->canAdd == 0)) {
                    Ov001_PlaySound(9);
                    return;
                }
                Ov001_PlaySound(gKeyboardAuxKeySound[i]);
                ((Ov001KeyboardState *)gOv001MenuState)->touchKey = (u8)(i + KBD_CHAR_KEY_COUNT);
                return;
            }
            keySize += 2;
            keyPos += 2;
        }
    }
    {
        u16 *keySize;
        u16 *keyPos;
        keyPos = gKeyboardActionKeyPos;
        keySize = gKeyboardActionKeySize;
        for (i = 0; i < 2; i++) {
            BuildTouchRect(keyPos, keySize, buf);
            if (TouchRectPressed(buf)) {
                Ov001_PlaySound(0);
                ((Ov001KeyboardState *)gOv001MenuState)->touchKey = (u8)(i + KBD_ACTION_KEY_BASE);
                return;
            }
            keyPos += 2;
        }
    }
    return;
}

#pragma opt_strength_reduction off
void func_ov001_02172d8c(void);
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


