/* 16 functions from 0x022153FC to 0x022162F4 (ov006), found by ds-decomp. */
#include "common.h"
#include "sound.h"

extern s8 gFriendCodeKeyChars[];
extern s8 gFriendCodeInput[];
/* Creates the friend-code entry screen node from its descriptor and attaches
 * its two sub-panels, the cursor animation frame table and a 7-cell sprite grid. */
void FriendCodeEntry_Create(M2C_UNK parent) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    void *MemAlloc(M2C_UNK);
    void *CreateSpriteGrid(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK AcquireUsernameFont();
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gFriendCodeEntryDef;
    extern M2C_UNK gFriendCodeEntryVTable;
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineMain;
    s32 savedEngine;
    FriendCodeEntry *entry;
    u32 *spriteSlots;
    FriendCodeSubPanel *panel;
    MapInfoIconFrames *anim;
    void *grid;

    savedEngine = (s32)gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    entry = CreateSpriteObject(&gFriendCodeEntryDef, parent);
    if (entry != NULL) {
        entry->vtable = &gFriendCodeEntryVTable;
        entry->unk34 = 0;
        spriteSlots = MemAlloc(0x18);
        if (spriteSlots != NULL) {
            spriteSlots[0] = 0;
            spriteSlots[1] = 0;
            spriteSlots[2] = 0;
            spriteSlots[3] = 0;
            spriteSlots[4] = 0;
            spriteSlots[5] = 0;
        }
        entry->sprites = spriteSlots;
        panel = MemAlloc(0x2C);
        if (panel != NULL) {
            panel->vtable = &gHeapObjectVTable;
            panel->unk04 = 0;
            panel->unk12 = 0;
            panel->unk14 = 8;
            panel->unk15 = 8;
            panel->unk16 = 1;
            panel->unk17 = 8;
            panel->unk18 = 8;
            panel->flags.active = 0;
            panel->flags.mode = 0;
            panel->flags.kind = 2;
            panel->unk21 = 0;
            panel->unk24 = 0;
            panel->unk28 = (u8) (panel->unk28 & ~0xE0);
            panel->unk29 = 0;
        }
        entry->panelTop = panel;
        panel = MemAlloc(0x2C);
        if (panel != NULL) {
            panel->vtable = &gHeapObjectVTable;
            panel->unk04 = 0;
            panel->unk12 = 0;
            panel->unk14 = 8;
            panel->unk15 = 8;
            panel->unk16 = 1;
            panel->unk17 = 8;
            panel->unk18 = 8;
            panel->flags.active = 0;
            panel->flags.mode = 0;
            panel->flags.kind = 2;
            panel->unk21 = 0;
            panel->unk24 = 0;
            panel->unk28 = (u8) (panel->unk28 & ~0xE0);
            panel->unk29 = 0;
        }
        entry->panelBottom = panel;
        anim = MemAlloc(0x12);
        if (anim != NULL) {
            anim->first = 4;
            anim->unk01 = 0;
            anim->start = 0;
            anim->end = 0;
            anim->unk06 = 1;
            anim->unk08 = 0;
            anim->unk0A = 1;
            anim->unk0C = 1;
            anim->unk0E = 0;
            anim->unk10 = 0;
            anim->start = anim->end;
        }
        entry->anim = anim;
        grid = MemAlloc(0x3C);
        if (grid != NULL) {
            grid = CreateSpriteGrid(grid, 7, 1, 0xEF, 0x10, 6, 0x18);
        }
        entry->grid = grid;
        M2C_FIELD(grid, s16 *, 0xA) = 0x3C;
        AcquireUsernameFont();
    }
    gCur3DSpriteEngine = (u16 **)savedEngine;
}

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
