/* Split from ov006_022153FC.c; original range 0x0221619C–0x022162F4. */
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
void FriendCodeEntry_DrawPanel(void *arg0) {
M2C_UNK DrawFrameBorderPulse(s16,s16,s32,s32,s32,s32);
s32 GetSpriteAnimValue(s32);M2C_UNK SetTextSpriteValue(void *,s32);M2C_UNK DrawTextSprite(void *);M2C_UNK SetSpriteSlotScroll(s32,s32);
extern u16 **gCur3DSpriteEngine;extern u16 **g3DSpriteEngineMain;extern s8 gFriendCodeInput[];
u16 **saved;u16 neg;s32 i,x,y,reset;void *p;s32 offset;
offset=GetSpriteAnimValue(M2C_FIELD(arg0,s32 *,0x48));
SetSpriteSlotScroll(offset,0);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;neg=-offset;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x3a)=neg;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x42)=0;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x38)=neg;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x40)=0;
DrawFrameBorderPulse((s16)(offset+(M2C_FIELD(arg0,s16 *,0x3a)+1)),(s16)(M2C_FIELD(arg0,s16 *,0x3c)+1),22,22,(u16)((0x3ff&(0x80>>((u32)(**gCur3DSpriteEngine<<17)>>30)))|0x1000),0);
i=0;x=60;y=12;
if(gFriendCodeInput[0]){reset=x;do{
if(i==6){y+=24;x=reset;}
p=M2C_FIELD(arg0,void **,0x44);M2C_FIELD(p,u16 *,6)=offset+x;M2C_FIELD(p,u16 *,8)=y;
SetTextSpriteValue(M2C_FIELD(arg0,void **,0x44),gFriendCodeInput[i]-48);
DrawTextSprite(M2C_FIELD(arg0,void **,0x44));i++;x+=24;
}while(gFriendCodeInput[i]);}
gCur3DSpriteEngine=saved;
}
#pragma optimization_level 4
