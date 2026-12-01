/* Split from ov001_0217416C.c; original range 0x0217416C–0x021744A8. */
#include "common.h"
#include "ov001_keypad.h"


#pragma scheduling on
void Ov001_OpenKeypad(void) {
    extern u8 gKeypadLayout[];
    extern u8 data_ov001_0218f5dc[], data_ov001_0218f5e0[];
    extern u16 data_ov001_0218f628[];
    extern void *gOv001Keypad;
    void *Ov001_Alloc(s32, s32);
    void *Ov001_CreateSpriteFromLayout(s32, s32);
    void *Ov001_CreateSprite(s32, s32, s32);
    void Ov001_SetSpriteEntryFlags(void *, s32, s32, s32);
    void Ov001_SetSpritePalette(void *, s32, s32);
    void *CreatePooledTextPanel(s32, s32, s32, s32, s32 *, s32);
    void DrawPanelText(void *, s32, s32, s32, s32, s32, s32, u16 *);
    void *Ov001_AllocSpriteBlock(s32, s32, s32);
    void *Ov001_AddTask(s32, void (*)(s32), s32, s32);
    void Ov001_KeypadSlideStep1(s32);
    void Ov001_PositionKeypadStep(s32, s32);
    void *sprite;
    s32 i, label, j;
    s32 extra;
    const u8 *extraIds;
    const u8 *ids;
    struct {
        s32 firstLabel;
        u16 text[2];
        s32 layout;
        u16 x;
        u16 y, width, height;
    } work;

    work.x = M2C_FIELD(gKeypadLayout, u16 *, 0x20);
    work.y = M2C_FIELD(gKeypadLayout, u16 *, 0x22);
    work.width = 28;
    work.height = 20;
    gOv001Keypad = Ov001_Alloc(0x6c, 4);
    M2C_FIELD(gOv001Keypad, u8 *, KEYPAD_CODE) = 31;
    M2C_FIELD(gOv001Keypad, u8 *, KEYPAD_LAST_KEY) = 0;
    M2C_FIELD(gOv001Keypad, u8 *, KEYPAD_CAN_DELETE) = 1;
    M2C_FIELD(gOv001Keypad, u8 *, KEYPAD_DIGITS_ON) = 1;
    M2C_FIELD(gOv001Keypad, u8 *, KEYPAD_CAN_NEXT) = 1;
    for (i = 0; i < KEYPAD_KEY_COUNT; i++) {
        (((void **)gOv001Keypad + i)[4]) = Ov001_CreateSpriteFromLayout(0, 0x36);
        sprite = (((void **)gOv001Keypad + i)[4]);
        *(u32 *)sprite = (*(u32 *)sprite & 0xc1fffcff) | 0x200;
        sprite = (((void **)gOv001Keypad + i)[4]);
        M2C_FIELD(sprite, u16 *, 4) = (M2C_FIELD(sprite, u16 *, 4) & ~0xc00) | 0xc00;
    }
    ids = data_ov001_0218f5dc;
    for (i = 0; i < 2; i++) {
        (((void **)gOv001Keypad + i)[14]) = Ov001_CreateSpriteFromLayout(0, *ids++);
        sprite = (((void **)gOv001Keypad + i)[14]);
        *(u32 *)sprite = (*(u32 *)sprite & 0xc1fffcff) | 0x200;
        sprite = (((void **)gOv001Keypad + i)[14]);
        M2C_FIELD(sprite, u16 *, 4) = (M2C_FIELD(sprite, u16 *, 4) & ~0xc00) | 0xc00;
    }
    extraIds = data_ov001_0218f5e0;
    for (extra = 0; extra < 2; extra++) {
        (((void **)gOv001Keypad + extra)[16]) = Ov001_CreateSprite(0, *extraIds++, 1);
        Ov001_SetSpriteEntryFlags((((void **)gOv001Keypad + extra)[16]), -1, 0x200, 0);
        Ov001_SetSpritePalette((((void **)gOv001Keypad + extra)[16]), -1, 3);
    }
    work.firstLabel = 0;
    work.text[1] = 0;
    for (i = 0; i < 4; i++) {
        void *panel = CreatePooledTextPanel(0, 12, 4, 0, &work.layout, 0);
        j = 0;
        ((void **)gOv001Keypad)[i] = panel;
        label = work.firstLabel;
        work.x = 0;
        for (; j < 3; j++, label++) {
            s32 character = data_ov001_0218f628[label];
            s32 height = work.height;
            s32 x = work.x;
            work.text[0] = character;
            DrawPanelText(((void **)gOv001Keypad)[i], x, work.y, work.width, height, 2, 0x480, work.text);
            work.x += 32;
        }
        sprite = Ov001_AllocSpriteBlock(0, work.layout, 0);
        work.firstLabel = label;
        (((void **)gOv001Keypad + i)[18]) = sprite;
    }
    M2C_FIELD(gOv001Keypad, void **, 0x58) = Ov001_CreateSprite(0, 0x44, 1);
    Ov001_SetSpriteEntryFlags(M2C_FIELD(gOv001Keypad, void **, 0x58), -1, 0x200, 0);
    Ov001_SetSpritePalette(M2C_FIELD(gOv001Keypad, void **, 0x58), -1, 2);
    M2C_FIELD(gOv001Keypad, void **, 0x5c) = Ov001_AddTask(0, Ov001_KeypadSlideStep1, 0, 0x78);
    Ov001_PositionKeypadStep(0, 192);
}
#pragma scheduling reset
/* Start closing the keypad: remove the sprite that marks the selected key and
 * retarget the highlight's slide task to the close animation's next step. */
void Ov001_StartKeypadClose(void);

/* Return the key code produced by the last keypad press (KEYPAD_CODE_NONE when none). */
u8 Ov001_GetKeypadCode(void);

/* Enable or disable the ov001 keypad's delete key: it is disabled while the
 * entered code is empty. */
void Ov001_SetKeypadDeleteEnabled(s8 enabled);

/* Enable or disable the ov001 keypad's number keys: they are disabled while the
 * entered code is full. */
void Ov001_SetKeypadDigitsEnabled(s8 enabled);

/* Enable or disable the ov001 keypad's next-slot key: it is disabled while the
 * entered code is full. */
void Ov001_SetKeypadNextEnabled(s8 enabled);

/* Whether the ov001 on-screen keypad is up (its object has been created and not
 * yet freed). */
s32 Ov001_IsKeypadOpen(void);

#pragma opt_propagation off
/* Keypad slide-in step for the first number row: while its leftmost key is still
 * right of where the row comes to rest, move the whole row along with it; once it
 * has arrived, snap the row into place, park the second row just off the right
 * edge and queue that row's step. */
void Ov001_KeypadSlideStep1(s32 task);
#pragma opt_propagation reset
/* Keypad slide-in step for the second number row: while its leftmost key is
 * still right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the third row just off the
 * right edge and queue that row's step. */
void Ov001_KeypadSlideStep2(s32 task);

#pragma opt_propagation off
/* Keypad slide-in step for the third number row: while its leftmost key is still
 * right of where the row comes to rest, move the whole row along with it; once it
 * has arrived, snap the row into place, park the next row just off the right edge
 * and queue that row's step. */
void Ov001_KeypadSlideStep3(s32 task);
#pragma opt_propagation off
/* Keypad slide step 3: read the row sprite at +0x34's packed position and, once
 * its x has passed 145, snap rows 3 and 4 to their final x and hand over to the
 * last slide step. */
void Ov001_KeypadSlideStep4(s32 task);
#pragma opt_propagation on
/* Keypad slide-in step for the bottom action row: while the row's first action
 * sprite is still right of its resting x, keep sliding the row; once it has
 * arrived, snap it into place, update the highlighted key and switch the task to
 * the keypad's input step. */
void Ov001_KeypadSlideStep5(s32 task);

void Ov001KeypadTouchHeld(void);
void Ov001KeypadTouchPressed(void);
void Ov001KeypadTouchReleased(void);
/* One frame of the keypad's input: run the stylus pressed/held/released
 * handlers, then the d-pad and button handler that edits the code. */
void Ov001_KeypadInputStep(void);

/* Handles the start of a stylus touch on the numeric keypad: remembers the key the touch landed
 * on, buzzing instead when a key that cannot be used yet is touched (the digit keys while the
 * code is full, delete with nothing to remove, next with no free slot). */
void Ov001KeypadTouchPressed(void);

/* Stylus held on the numeric keypad: resets the produced key code and then, if the
 * touch has not moved off the key it started on, commits the key under the finger
 * (number keys, then delete/next, then clear/confirm) to KEYPAD_CODE. */
void Ov001KeypadTouchHeld(void);

/* Handle the end of a stylus touch on the numeric keypad: whichever key was
 * released is committed only if it is still the key the touch started on.  The
 * delete key auto-repeats while the stylus is held and produces its code every
 * few releases once the repeat delay is reached; any other key just ends the
 * repeat and resets it. */
void Ov001KeypadTouchReleased(void);

/* Move the keypad's highlight to `key`: give the newly highlighted key its pressed
 * frame, return the previously highlighted key to its normal frame, and remember
 * the new one (nothing happens when it is already highlighted). */
void Ov001_SetKeypadHighlight(s32 key);

void Ov001_KeypadButtonInput(void);

