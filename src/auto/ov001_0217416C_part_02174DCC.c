/* Split from ov001_0217416C.c; original range 0x02174DCC–0x02174F68. */
#include "common.h"
#include "ov001_keypad.h"


#pragma scheduling on
void Ov001_OpenKeypad(void);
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

void Ov001_KeypadButtonInput(void) {
    extern void *gOv001Keypad;
    extern u8 gKeypadDigitChars[];
    extern u8 gKeypadAuxCodes[];
    extern u8 gKeypadActionCodes[];
    void Ov001KeypadMoveSelection(s32);
    s32 KeyPressed(s32);
    s32 KeyHeld(s32);
    s32 KeyReleased(s32);
    void Ov001_PlaySound(s32);
    register s8 k;

    if (KeyHeld(0x20)) {
        Ov001KeypadMoveSelection(0);
    }
    if (KeyHeld(0x40)) {
        Ov001KeypadMoveSelection(1);
    }
    if (KeyHeld(0x10)) {
        Ov001KeypadMoveSelection(2);
    }
    if (KeyHeld(0x80)) {
        Ov001KeypadMoveSelection(3);
    }
    if (KeyPressed(1)) {
        k = M2C_FIELD(gOv001Keypad, s8 *, 0x63);
        if (k < 10) {
            if (M2C_FIELD(gOv001Keypad, u8 *, 0x67) != 0) {
                M2C_FIELD(gOv001Keypad, u8 *, 0x60) = gKeypadDigitChars[k];
            } else {
                Ov001_PlaySound(9);
            }
            return;
        }
        if (k - 10 < 2) {
            if ((k - 10 == 0 && M2C_FIELD(gOv001Keypad, u8 *, 0x66) == 0) ||
                (k - 10 == 1 && M2C_FIELD(gOv001Keypad, u8 *, 0x68) == 0)) {
                Ov001_PlaySound(9);
                return;
            }
            M2C_FIELD(gOv001Keypad, u8 *, 0x60) = gKeypadAuxCodes[k - 10];
            return;
        }
        M2C_FIELD(gOv001Keypad, u8 *, 0x60) = gKeypadActionCodes[k - 12];
    }
    if (KeyHeld(2)) {
        if (M2C_FIELD(gOv001Keypad, u8 *, 0x66) == 0) {
            if (M2C_FIELD(gOv001Keypad, u8 *, 0x69) == 0) {
                Ov001_PlaySound(9);
                M2C_FIELD(gOv001Keypad, u8 *, 0x69) = 1;
            }
        } else {
            M2C_FIELD(gOv001Keypad, u8 *, 0x60) = 0x10;
        }
    } else {
        if (KeyReleased(2)) {
            M2C_FIELD(gOv001Keypad, u8 *, 0x69) = 0;
        }
    }
}

