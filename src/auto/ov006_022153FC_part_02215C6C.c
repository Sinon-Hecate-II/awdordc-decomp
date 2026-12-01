/* Split from ov006_022153FC.c; original range 0x02215C6C–0x0221619C. */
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

void func_ov006_02215b84(u8 *arg0);

#pragma opt_common_subs off
/* The friend-code keypad's clear and delete keys: CLEAR wipes the entered code
 * and puts the cursor back at the start; DELETE removes the digit under the
 * cursor (or the last one) and pulls the rest of the code left. */
M2C_UNK FriendCodeKeypad_Erase(void *arg0) {
void MI_CpuFill8(void *,s32,s32);s32 PlaySoundEffect(s32);
u8 key=M2C_FIELD(arg0,u8 *,0);void *state=M2C_FIELD(arg0,void **,16);s32 cursor,shift;s8 prev;s8 *dst;
switch(key) {
case FRIEND_CODE_KEYPAD_CLEAR:MI_CpuFill8(gFriendCodeInput,0,13);M2C_FIELD(state,s8 *,FRIEND_CODE_CURSOR)=0;PlaySoundEffect(0x1000d);return;
case FRIEND_CODE_KEYPAD_DELETE:
cursor=M2C_FIELD(state,s8 *,FRIEND_CODE_CURSOR);
if(cursor>0) {
if(cursor==FRIEND_CODE_LENGTH-1&&gFriendCodeInput[cursor])gFriendCodeInput[cursor]=0;
else {
prev=cursor-1;
if(prev>=0&&prev<FRIEND_CODE_LENGTH&&(gFriendCodeInput[prev]||(prev>0&&gFriendCodeInput[prev-1])))M2C_FIELD(state,s8 *,FRIEND_CODE_CURSOR)=prev;
shift=M2C_FIELD(state,s8 *,FRIEND_CODE_CURSOR);
if(shift<FRIEND_CODE_LENGTH-1){dst=gFriendCodeInput+shift;do {shift++;*dst=dst[1];dst++;}while(shift<FRIEND_CODE_LENGTH-1);}
gFriendCodeInput[FRIEND_CODE_LENGTH-1]=0;
}PlaySoundEffect(0x1000d);return;
}
if(cursor==0&&gFriendCodeInput[cursor]) {
if(cursor<FRIEND_CODE_LENGTH-1){dst=gFriendCodeInput+cursor;do{cursor++;*dst=dst[1];dst++;}while(cursor<FRIEND_CODE_LENGTH-1);}
gFriendCodeInput[FRIEND_CODE_LENGTH-1]=0;PlaySoundEffect(0x1000d);return;
}
PlaySoundEffect(0x1001d);return;
}
}
#pragma opt_common_subs reset
/* Friend-code entry screen action: play the menu-select sound (same behaviour as
 * PlayFriendCodeSelectSound, but called from the screen's class script). */
void FriendCodeEntry_SelectSound(void) {
    M2C_UNK PlaySoundEffect(s32);
    PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Class-script action thunk: forward the keypad key in r0 to FriendCodeKeypad_DrawKey. */
void FriendCodeKeypad_DrawKeyEntry(void *key) {
    M2C_UNK FriendCodeKeypad_DrawKey(void *);
    FriendCodeKeypad_DrawKey(key);
}

/* D-pad navigation for the friend-code keypad's action keys: up selects DELETE,
 * the initial down press jumps into the digit grid (0 from CANCEL, 2 from
 * CONFIRM), left/right swap CANCEL and CONFIRM, and A submits the code. */
void FriendCodeKeypad_MoveActionSelection(u8 *arg0) {
    M2C_UNK FocusSpriteSlotById(u8);
    M2C_UNK ConfirmFriendCode();
    extern void *gKeyState;
    u16 pressed;
    u16 held;
    u8 target;
    u8 key;

    key = *arg0;
    held = M2C_FIELD(gKeyState, u16 *, 0);
    target = key;
    pressed = M2C_FIELD(gKeyState, u16 *, 2);
    if (held & KEY_A) {
        ConfirmFriendCode(arg0);
        return;
    }
    if (pressed & KEY_UP) {
        if (key != FRIEND_CODE_KEYPAD_CANCEL && key != FRIEND_CODE_KEYPAD_CONFIRM) {
        } else {
            target = FRIEND_CODE_KEYPAD_DELETE;
        }
        if (target == FRIEND_CODE_KEYPAD_CANCEL || target == FRIEND_CODE_KEYPAD_CONFIRM) {
            goto L;
        }
        goto done;
    } else if (pressed & KEY_DOWN) {
        switch (key) {
        case FRIEND_CODE_KEYPAD_CANCEL:
            if (held == pressed) {
                target = 0;
            }
            break;
        case FRIEND_CODE_KEYPAD_CONFIRM:
            if (held == pressed) {
                target = 2;
            }
            break;
        }
        if (target != FRIEND_CODE_KEYPAD_CANCEL && target != FRIEND_CODE_KEYPAD_CONFIRM) {
            goto done;
        }
    }
L:
    if (pressed & KEY_LEFT) {
        switch (target) {
        case FRIEND_CODE_KEYPAD_CANCEL:
            if (held == pressed) {
                target = FRIEND_CODE_KEYPAD_CONFIRM;
            }
            break;
        case FRIEND_CODE_KEYPAD_CONFIRM:
            target = FRIEND_CODE_KEYPAD_CANCEL;
            break;
        }
        if (target >= FRIEND_CODE_KEYPAD_CANCEL && target <= FRIEND_CODE_KEYPAD_CONFIRM) goto done;
    } else if (pressed & KEY_RIGHT) {
        switch (target) {
        case FRIEND_CODE_KEYPAD_CANCEL:
            target = FRIEND_CODE_KEYPAD_CONFIRM;
            break;
        case FRIEND_CODE_KEYPAD_CONFIRM:
            if (held == pressed) {
                target = FRIEND_CODE_KEYPAD_CANCEL;
            }
            break;
        }
    }
done:
    if (key != target) {
        FocusSpriteSlotById(target);
    }
}

/* Confirms the friend code entered on the friend-roster screen: a valid, new code
 * is stored into the entry, while a duplicate, the player's own code or an
 * unreadable code picks the matching error state; then updates the panel sprite
 * and plays the result sound. */
M2C_UNK ConfirmFriendCode(void *entry){
void GotoSpriteAnimationLabel(void *,s32);void MI_CpuCopy8(void *,s32,s32);void Hide3DSpriteSlide(s32);void DisableMapConfirm(void);void EnableMapConfirm(void);s32 PlaySoundEffect(s32);u64 GetOwnFriendCode(s32);u64 ParseFriendCodeDigitsThunk(void *);s32 IsPlayerCodeValidForProfile(u64);void InitPlayerCodeRecordThunk(void *,u64);s32 BattleSaveSlotInUse(void *);void PauseSpriteUpdate(void);void *CreateTextLayer(void *);void RenderTextLayerMessage(void *,s32,s32,s32);
extern u16 **gCur3DSpriteEngine;extern u16 **g3DSpriteEngineMain;
u32 codeWords[3];u64 enteredCode,ownCode;void *panel=M2C_FIELD(entry,void **,0x10);void *part;u16 **savedEngine;
if(M2C_FIELD(entry,u8 *,0)==12){
part=M2C_FIELD(panel,void **,0x48);M2C_FIELD(part,s16 *,14)=0;M2C_FIELD(part,s16 *,16)=256;M2C_FIELD(part,s16 *,12)=12;M2C_FIELD(part,u16 *,2)=M2C_FIELD(part,u16 *,4);
Hide3DSpriteSlide(M2C_FIELD(panel,s32 *,0x4c));DisableMapConfirm();GotoSpriteAnimationLabel(panel,3);PlaySoundEffect(0x1000f);return;}
ownCode=GetOwnFriendCode(0);enteredCode=ParseFriendCodeDigitsThunk(gFriendCodeInput);
if((ownCode==0||enteredCode==0||ownCode!=enteredCode)&&IsPlayerCodeValidForProfile(enteredCode)){
InitPlayerCodeRecordThunk(codeWords,enteredCode);if(!BattleSaveSlotInUse(codeWords)){
MI_CpuCopy8(gFriendCodeInput,M2C_FIELD(panel,s32 *,0x34),13);
part=M2C_FIELD(panel,void **,0x48);M2C_FIELD(part,s16 *,14)=0;M2C_FIELD(part,s16 *,16)=256;M2C_FIELD(part,s16 *,12)=12;M2C_FIELD(part,u16 *,2)=M2C_FIELD(part,u16 *,4);
Hide3DSpriteSlide(M2C_FIELD(panel,s32 *,0x4c));EnableMapConfirm();GotoSpriteAnimationLabel(panel,3);PlaySoundEffect(0x1000e);return;}
PauseSpriteUpdate();savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;part=CreateTextLayer(panel);RenderTextLayerMessage(part,2,0x4480,0x42000003);M2C_FIELD(part,u32 *,0x58)|=0x1000;gCur3DSpriteEngine=savedEngine;GotoSpriteAnimationLabel(panel,5);PlaySoundEffect(0x1001d);return;
}
if(ownCode!=0&&enteredCode!=0&&ownCode==enteredCode){
PauseSpriteUpdate();savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;part=CreateTextLayer(panel);RenderTextLayerMessage(part,2,0x4480,0x42000002);M2C_FIELD(part,u32 *,0x58)|=0x1000;gCur3DSpriteEngine=savedEngine;GotoSpriteAnimationLabel(panel,4);
}else{
PauseSpriteUpdate();savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;part=CreateTextLayer(panel);RenderTextLayerMessage(part,2,0x4480,0x42000004);M2C_FIELD(part,u32 *,0x58)|=0x1000;gCur3DSpriteEngine=savedEngine;GotoSpriteAnimationLabel(panel,6);}
PlaySoundEffect(0x1001d);
}

/* Play the sound that tells the friend-code entry screen its selection changed. */
void PlayFriendCodeSelectSound(void) {
    M2C_UNK PlaySoundEffect(s32);
    PlaySoundEffect(SOUND_MENU_SELECT);
}

extern u16 **gCur3DSpriteEngine;
extern u16 **g3DSpriteEngineMain;
#pragma optimization_level 2
void FriendCodeEntry_DrawPanel(void *arg0);
#pragma optimization_level 4
