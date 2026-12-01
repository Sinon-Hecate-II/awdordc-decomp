/* Split from ov006_022153FC.c; original range 0x02215B84–0x02215C6C. */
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
void FriendCodeKeypad_MoveDigitSelection(u8 *arg0);
#pragma opt_common_subs reset
/* Handle a press on one of the keypad's digit keys: store the key's digit at the
 * cursor in gFriendCodeInput, advance the cursor when the following slot holds a
 * digit or follows one, and play the key feedback sound. */
void FriendCodeKeypad_EnterDigit(void *arg0);

/* Focus callback of a keypad digit key: play the menu-select sound. */
void FriendCodeKeypad_PlayFocusSound(void);

/* Class-script action thunk for the keypad's clear/delete keys: draw the focused
 * key by forwarding the key event in r0 to FriendCodeKeypad_DrawKey. */
void FriendCodeKeypad_DrawEraseKeyEntry(void *key);

void func_ov006_02215b84(u8 *arg0) {
    M2C_UNK FocusSpriteSlotById(u8);
    M2C_UNK FriendCodeKeypad_Erase();
    extern void *gKeyState;
    u16 key0;
    u16 keys;
    u8 ip;
    u32 value;

    ip = *arg0;
    key0 = M2C_FIELD(gKeyState, u16 *, 0);
    value = ip;
    keys = M2C_FIELD(gKeyState, u16 *, 2);
    if (key0 & 1) {
        FriendCodeKeypad_Erase();
        return;
    }
    if (keys & 0x40) {
        switch (ip) {
        case 10:
            value = 8;
            break;
        case 11:
            value = 0xA;
            break;
        }
        if (value == 0xA || value == 0xB) {
            goto L;
        } else {
            goto done;
        }
    } else if (keys & 0x80) {
        switch (ip) {
        case 10:
            value = 0xB;
            break;
        case 11:
            value = 0xD;
            break;
        }
        if (value != 0xA && value != 0xB) {
            goto done;
        }
    }
L:
    if (keys & 0x20) {
        switch (value) {
        case 10:
            value = 9;
            break;
        case 11:
            break;
        }
        switch (value) {
        case 10:
            break;
        default:
            goto done;
        }
    } else if (keys & 0x10) {
        switch (value) {
        case 10:
            if (keys == key0) {
                value = 9;
            }
            break;
        case 11:
            break;
        }
    }
done:
    if (value != ip) FocusSpriteSlotById((u8)value);
}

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
