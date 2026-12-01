/* Split from ov006_022153FC.c; original range 0x02215950–0x02215B84. */
#include "common.h"
#include "sound.h"

extern s8 gFriendCodeKeyChars[];
extern s8 gFriendCodeInput[];
/* Creates the friend-code entry screen node from its descriptor and attaches
 * its two sub-panels, the cursor animation frame table and a 7-cell sprite grid. */
void FriendCodeEntry_Create(M2C_UNK parent);

void *func_ov006_02215620(void *p);

#pragma scheduling off
void *func_ov006_022156e4(void *arg0);
#pragma scheduling reset
M2C_UNK FriendCodeKeypad_DrawKey(void *arg0);

#pragma opt_common_subs off
/* D-pad navigation for the digit keys of the friend-code entry keypad: steps the
 * focused key by one key (three per keypad row, wrapping at the row ends) and,
 * on the initial press of up or down, jumps to the clear, cancel or confirm key. */
void FriendCodeKeypad_MoveDigitSelection(u8 *arg0) {
    M2C_UNK FocusSpriteSlotById(u8);
    void FriendCodeKeypad_EnterDigit(void *);
    extern void *gKeyState;
    u16 pressed;
    u16 repeat;
    u8 target;
    u8 key;

    key = *arg0;
    pressed = M2C_FIELD(gKeyState, u16 *, 0);
    target = key;
    repeat = M2C_FIELD(gKeyState, u16 *, 2);
    if (pressed & KEY_A) {
        FriendCodeKeypad_EnterDigit(arg0);
        return;
    }
    if (repeat & KEY_UP) {
        switch (key) {
        case 0:
            if (repeat == pressed) {
                target = FRIEND_CODE_KEYPAD_CANCEL;
            }
            break;
        case 1:
        case 2:
            if (repeat == pressed) {
                target = FRIEND_CODE_KEYPAD_CONFIRM;
            }
            break;
        default:
            target = (u8)(key - FRIEND_CODE_KEYPAD_COLUMNS);
            break;
        }
        if (target < FRIEND_CODE_KEYPAD_CLEAR) {
            goto middle;
        }
        goto done;
    } else if (repeat & KEY_DOWN) {
        switch (key) {
        case 9:
            target = FRIEND_CODE_KEYPAD_CANCEL;
            break;
        case 7:
        case 8:
            target = FRIEND_CODE_KEYPAD_CLEAR;
            break;
        default:
            target = (u8)(key + FRIEND_CODE_KEYPAD_COLUMNS);
            break;
        }
        if (target >= FRIEND_CODE_KEYPAD_CLEAR) {
            goto done;
        }
    }
middle:
    if (repeat & KEY_LEFT) {
        switch (target) {
        case 9:
            if (repeat == pressed) {
                target = FRIEND_CODE_KEYPAD_CLEAR;
            }
            break;
        case 0:
        case 3:
        case 6:
            if (repeat == pressed) {
                target = (u8)(target + 2);
            }
            break;
        default:
        case 1:
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
            target = (u8)(target - 1);
            break;
        }
    } else if (repeat & KEY_RIGHT) {
        switch (target) {
        case 9:
            if (repeat == pressed) {
                target = FRIEND_CODE_KEYPAD_CLEAR;
            }
            break;
        case 2:
        case 5:
        case 8:
            if (repeat == pressed) {
                target = (u8)(target - 2);
            }
            break;
        default:
        case 0:
        case 1:
        case 3:
        case 4:
        case 6:
        case 7:
            target = (u8)(target + 1);
            break;
        }
    }
done:
    if (key != target) {
        FocusSpriteSlotById(target);
    }
}
#pragma opt_common_subs reset
/* Handle a press on one of the keypad's digit keys: store the key's digit at the
 * cursor in gFriendCodeInput, advance the cursor when the following slot holds a
 * digit or follows one, and play the key feedback sound. */
void FriendCodeKeypad_EnterDigit(void *arg0) {
    s8 *state;
    M2C_UNK PlaySoundEffect(s32);
    s8 next;

    state = M2C_FIELD(arg0, void **, FRIEND_CODE_KEY_STATE);
    gFriendCodeInput[M2C_FIELD(state, s8 *, FRIEND_CODE_CURSOR)] =
        gFriendCodeKeyChars[M2C_FIELD(arg0, u8 *, FRIEND_CODE_KEY_ID) * FRIEND_CODE_KEY_RECORD];
    next = (s8)(M2C_FIELD(state, s8 *, FRIEND_CODE_CURSOR) + 1);
    if (next >= 0 && next < FRIEND_CODE_LENGTH &&
        (gFriendCodeInput[next] != 0 ||
         (next > 0 && gFriendCodeInput[next - 1] != 0))) {
        M2C_FIELD(state, s8 *, FRIEND_CODE_CURSOR) = next;
    }
    PlaySoundEffect(0x1000D);
}

/* Focus callback of a keypad digit key: play the menu-select sound. */
void FriendCodeKeypad_PlayFocusSound(void)
{
  M2C_UNK PlaySoundEffect(s32);
  volatile long new_var;
  ;
  PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Class-script action thunk for the keypad's clear/delete keys: draw the focused
 * key by forwarding the key event in r0 to FriendCodeKeypad_DrawKey. */
void FriendCodeKeypad_DrawEraseKeyEntry(void *key) {
    M2C_UNK FriendCodeKeypad_DrawKey(void *);
    FriendCodeKeypad_DrawKey(key);
}

void func_ov006_02215b84(u8 *arg0);

#pragma opt_common_subs off
/* The friend-code keypad's clear and delete keys: CLEAR wipes the entered code
 * and puts the cursor back at the start; DELETE removes the digit under the
 * cursor (or the last one) and pulls the rest of the code left. */
M2C_UNK FriendCodeKeypad_Erase(void *arg0);
#pragma opt_common_subs reset
/* Friend-code entry screen action: play the menu-select sound (same behaviour as
 * PlayFriendCodeSelectSound, but called from the screen's class script). */
void FriendCodeEntry_SelectSound(void);

/* Class-script action thunk: forward the keypad key in r0 to FriendCodeKeypad_DrawKey. */
void FriendCodeKeypad_DrawKeyEntry(void *key);

/* D-pad navigation for the friend-code keypad's action keys: up selects DELETE,
 * the initial down press jumps into the digit grid (0 from CANCEL, 2 from
 * CONFIRM), left/right swap CANCEL and CONFIRM, and A submits the code. */
void FriendCodeKeypad_MoveActionSelection(u8 *arg0);

/* Confirms the friend code entered on the friend-roster screen: a valid, new code
 * is stored into the entry, while a duplicate, the player's own code or an
 * unreadable code picks the matching error state; then updates the panel sprite
 * and plays the result sound. */
M2C_UNK ConfirmFriendCode(void *entry);

/* Play the sound that tells the friend-code entry screen its selection changed. */
void PlayFriendCodeSelectSound(void);

extern u16 **gCur3DSpriteEngine;
extern u16 **g3DSpriteEngineMain;
#pragma optimization_level 2
void FriendCodeEntry_DrawPanel(void *arg0);
#pragma optimization_level 4
