/* Split from ov006_022153FC.c; original range 0x022153FC–0x02215620. */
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
void FriendCodeEntry_DrawPanel(void *arg0);
#pragma optimization_level 4
