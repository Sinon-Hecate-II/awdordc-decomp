/* Split from ov006_022153FC.c; original range 0x02215620–0x02215950. */
#include "common.h"
#include "sound.h"

extern s8 gFriendCodeKeyChars[];
extern s8 gFriendCodeInput[];
/* Creates the friend-code entry screen node from its descriptor and attaches
 * its two sub-panels, the cursor animation frame table and a 7-cell sprite grid. */
void FriendCodeEntry_Create(M2C_UNK parent);

void *func_ov006_02215620(void *p){
extern M2C_UNK gFriendCodeEntryVTable;
M2C_UNK DeleteSpriteObject(M2C_UNK);M2C_UNK MemFree(M2C_UNK);M2C_UNK ReleaseUsernameFont();
s32 *arr;void *q=0;
M2C_FIELD(p,void **,0)=&gFriendCodeEntryVTable;
arr=M2C_FIELD(p,s32 **,0x3c);
if(arr){DeleteSpriteObject(arr[0]);DeleteSpriteObject(arr[1]);DeleteSpriteObject(arr[2]);DeleteSpriteObject(arr[3]);DeleteSpriteObject(arr[4]);DeleteSpriteObject(arr[5]);MemFree((s32)arr);}
q=M2C_FIELD(p,void **,0x40);if(q)M2C_FIELD(M2C_FIELD(q,void **,0),void (**)(void *),4)(q);
q=M2C_FIELD(p,void **,0x44);if(q)M2C_FIELD(M2C_FIELD(q,void **,0),void (**)(void *),4)(q);
q=M2C_FIELD(p,void **,0x48);if(q)MemFree((s32)q);
q=M2C_FIELD(p,void **,0x4c);if(q)M2C_FIELD(M2C_FIELD(q,void **,0),void (**)(void *),4)(q);
ReleaseUsernameFont();MemFree((s32)p);return (void*)p;
}

#pragma scheduling off
void *func_ov006_022156e4(void *arg0) {
    M2C_UNK DeleteSpriteObject(M2C_UNK);
    M2C_UNK MemFree(M2C_UNK);
    M2C_UNK ReleaseUsernameFont();
    extern M2C_UNK gFriendCodeEntryVTable;
    register void **sprites;
    void *child;

    M2C_FIELD(arg0, void **, 0) = &gFriendCodeEntryVTable;
    sprites = M2C_FIELD(arg0, void ***, 0x3C);
    if (sprites == 0) goto children;

    DeleteSpriteObject(sprites[0]);
    DeleteSpriteObject(sprites[1]);
    DeleteSpriteObject(sprites[2]);
    DeleteSpriteObject(sprites[3]);
    DeleteSpriteObject(sprites[4]);
    DeleteSpriteObject(sprites[5]);
    MemFree(sprites);
children:;
    child = M2C_FIELD(arg0, void **, 0x40);
    if (child != 0) {
        M2C_FIELD(M2C_FIELD(child, void **, 0), void (**)(void *), 4)(child);
    }
    child = M2C_FIELD(arg0, void **, 0x44);
    if (child != 0) {
        M2C_FIELD(M2C_FIELD(child, void **, 0), void (**)(void *), 4)(child);
    }
    child = M2C_FIELD(arg0, void **, 0x48);
    if (child != 0) {
        MemFree(child);
    }
    child = M2C_FIELD(arg0, void **, 0x4C);
    if (child != 0) {
        M2C_FIELD(M2C_FIELD(child, void **, 0), void (**)(void *), 4)(child);
    }
    ReleaseUsernameFont();
    return arg0;
}
#pragma scheduling reset
M2C_UNK FriendCodeKeypad_DrawKey(void *arg0) {
    extern void *gKeyState;
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineSub;
    extern u16 **g3DSpriteEngineMain;
    extern void *gTouchState;
    M2C_UNK RectContainsPoint(M2C_UNK, M2C_UNK, void *);
    M2C_UNK GetFocusedSpriteSlotId(void);
    void SetTileRectPalette(void *, M2C_UNK, M2C_UNK, M2C_UNK);

    u16 **saved;
    u16 **cur;
    u16 buf[4];
    s32 screen;
    s32 bit;
    s32 mode;
    void *base;
    void *ptr;

    saved = gCur3DSpriteEngine;
    bit = *(u16 *)((char *)gKeyState + 6) & 1;
    screen = 0;

    do {
        cur = (screen == 0) ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        gCur3DSpriteEngine = cur;

        mode = *(u8 *)((char *)arg0 + 2);
        if (mode == 0 && cur != g3DSpriteEngineMain) goto mark;
        if (mode == 1 && cur != g3DSpriteEngineSub) goto mark;
        if (mode == 3 && cur != saved) goto mark;
        if (*(u8 *)((char *)arg0 + 1) == 0) goto mark;

        buf[0] = (u16)*(s16 *)((char *)arg0 + 0x14);
        buf[1] = (u16)*(s16 *)((char *)arg0 + 0x16);
        buf[2] = (u16)*(s16 *)((char *)arg0 + 0x18);
        buf[3] = (u16)*(s16 *)((char *)arg0 + 0x1A);

        if ((*(u8 *)((char *)gTouchState + 0x12) != 0 &&
             RectContainsPoint(
                 (M2C_UNK)*(u16 *)gTouchState,
                 (M2C_UNK)*((u16 *)gTouchState + 1),
                 buf) != 0) ||
            (*(u8 *)arg0 == (s32)GetFocusedSpriteSlotId() && bit != 0)) {
            goto draw2;
        }
        goto draw0;

draw2:
        base = *(void **)((char *)gCur3DSpriteEngine + 0x20);
        ptr = (void *)((char *)base +
            (*(s16 *)((char *)arg0 + 0x14) >> 3) * 2 +
            (*(s16 *)((char *)arg0 + 0x16) >> 3) * 64);
        SetTileRectPalette(ptr,
            (u16)(M2C_FIELD(arg0, s16 *, 0x18) >> 3),
            (u16)(M2C_FIELD(arg0, s16 *, 0x1a) >> 3),
            2);
        goto mark;

draw0:
        base = *(void **)((char *)gCur3DSpriteEngine + 0x20);
        ptr = (void *)((char *)base +
            (*(s16 *)((char *)arg0 + 0x14) >> 3) * 2 +
            (*(s16 *)((char *)arg0 + 0x16) >> 3) * 64);
        SetTileRectPalette(ptr,
            (u16)(M2C_FIELD(arg0, s16 *, 0x18) >> 3),
            (u16)(M2C_FIELD(arg0, s16 *, 0x1a) >> 3),
            0);

mark:
        *(u8 *)((char *)gCur3DSpriteEngine + 0x46) |= 0x1;
    } while (++screen < 2);

    gCur3DSpriteEngine = saved;
}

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
