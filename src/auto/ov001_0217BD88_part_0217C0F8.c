/* Split from ov001_0217BD88.c; original range 0x0217C0F8–0x0217C2C4. */
#include "common.h"
#include "gx.h"
#include "ov001_keypad.h"

typedef struct { void (*handlers[5])(void *); } CodeHandlers;
extern const CodeHandlers gCodeEntrySaveHandlers;
extern const CodeHandlers gCodeEntryLoadHandlers;
extern const u16 data_ov001_0218f848[];
extern void *gOv001FriendCodeState;
extern u32 data_ov001_02190770;

/* Decides whether the name just entered on the ov001 name-entry screen is
 * acceptable: entry mode 0 accepts any non-empty name; otherwise only certain
 * lengths pass, and the 10, 26 and 32-character forms (a code) must be all
 * hexadecimal.  A rejected attempt plays the error sound. */
s32 IsNameEntryValid(void);

/* Name-entry region menu answer: when option 0 (retry) is picked, play the
 * confirm sound, close the menu and return to the name-entry keyboard. */
void Ov001_RetryNameEntry(void);

/* Step run after the name-entry region menu closes: clear the cursor sprite's
 * attribute bits and re-open the name-entry keyboard. */
void Ov001_ReopenNameEntryKeyboard(void);

#pragma peephole off
void func_ov001_0217bf84(void);
#pragma peephole reset
/* Load the code-entry screen's OBJ palette, background tiles, palette and
 * tilemap, and set its background layers' priorities: the sub BG0/BG1 and main
 * BG1/BG2 layers lowest (3), the main BG0 layer above them (2). */
void Ov001_LoadCodeEntryGraphics(void) {
    M2C_UNK Ov001_LoadAsset(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK gOv001CodeEntryObjPalettePath;
    extern M2C_UNK gOv001CodeEntryTilesPath;
    extern M2C_UNK gOv001CodeEntryPalettePath;
    extern M2C_UNK gOv001CodeEntryTilemapPath;
    extern M2C_UNK GX_LoadBGPltt;
    extern M2C_UNK GX_LoadOBJPltt;
    extern M2C_UNK GX_LoadBG2Scr;
    extern M2C_UNK GX_LoadBG2Char;
    Ov001_LoadAsset(&gOv001CodeEntryObjPalettePath, &GX_LoadOBJPltt);
    Ov001_LoadAsset(&gOv001CodeEntryTilesPath, &GX_LoadBG2Char);
    Ov001_LoadAsset(&gOv001CodeEntryPalettePath, &GX_LoadBGPltt);
    Ov001_LoadAsset(&gOv001CodeEntryTilemapPath, &GX_LoadBG2Scr);
    REG_SUB_BG0CNT = (u16)((REG_SUB_BG0CNT & ~BG_PRIORITY_MASK) | 3);
    REG_SUB_BG1CNT = (u16)((REG_SUB_BG1CNT & ~BG_PRIORITY_MASK) | 3);
    REG_BG0CNT = (u16)((REG_BG0CNT & ~BG_PRIORITY_MASK) | 2);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~BG_PRIORITY_MASK) | 3);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~BG_PRIORITY_MASK) | 3);
}

/* Fades in the ov001 friend-code entry screen: start the sub and main fades from
 * white, enable its background and object planes, then move on to the step that
 * opens the keypad. */
void Ov001_FadeInCodeEntryScreen(void) {
    extern M2C_UNK Ov001_OpenCodeEntryKeypad;
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_SUB, GX_PLANEMASK_BG0, 8);
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_MAIN, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, 8);
    Ov001_EnableVisiblePlanes(OV001_FADE_SUB, GX_PLANEMASK_BG0);
    Ov001_EnableVisiblePlanes(OV001_FADE_MAIN, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    Ov001_SetStepCallback(&Ov001_OpenCodeEntryKeypad);
}

/* Step that runs once the code-entry screen has faded in: opens the keypad and
 * sets its keys for the current group - the first group starts with nothing
 * enabled, a later one keeps the digits off once its last group is complete -
 * then waits for the first key. */
void Ov001_OpenCodeEntryKeypad(void) {
    s32 IsCodeGroupComplete(s32);
    extern M2C_UNK Ov001_WaitKeypadFirstKey;
    extern void *gOv001FriendCodeState;
    if (Ov001_IsFadeActive(1) != 0) return;
    if (Ov001_IsFadeActive(0) != 0) return;
    Ov001_OpenKeypad();
    Ov001_PlaySound(0x14);
    if (M2C_FIELD(gOv001FriendCodeState, u8 *, CODE_ENTRY_GROUP) == 0) {
        Ov001_SetKeypadDeleteEnabled(0);
        Ov001_SetKeypadNextEnabled(0);
    } else {
        if (IsCodeGroupComplete(CODE_ENTRY_LAST_GROUP_MIN) != 0) Ov001_SetKeypadDigitsEnabled(0);
        Ov001_SetKeypadNextEnabled(0);
    }
    Ov001_SetStepCallback(&Ov001_WaitKeypadFirstKey);
}

/* Code-entry step run once the keypad has opened: wait until a key produces a
 * code (KEYPAD_CODE stays at KEYPAD_CODE_NONE until the first key is pressed),
 * then hand over to the step that applies entered keys. */
void Ov001_WaitKeypadFirstKey(void) {
    s32 Ov001_GetKeypadCode();
    extern M2C_UNK Ov001_CodeEntryKeyStep;
    if (Ov001_GetKeypadCode() == KEYPAD_CODE_NONE) {
        return;
    }
    Ov001_SetStepCallback(&Ov001_CodeEntryKeyStep);
}

/* Code-entry step: consume the keypad key that produced the current code
 * (ApplyCodeEntryKey), then run the empty per-key repeat pass. */
void Ov001_CodeEntryKeyStep(void) {
    s32 ApplyCodeEntryKey(void);
    void CodeEntryKeyRepeat(void);
    ApplyCodeEntryKey();
    CodeEntryKeyRepeat();
}

s32 ApplyCodeEntryKey(void);

/* Test whether the friend-code group being edited (CODE_ENTRY_GROUP of the
 * four 3-digit groups at CODE_ENTRY_TEXT) is complete: a group that already has
 * a leading digit counts, a shorter one only once its value reaches `minimum`.
 * NUL padding is turned into spaces before the group is parsed. */
s32 IsCodeGroupComplete(s32 minimum);

/* Empty per-key key-repeat pass of the friend-code entry step; intentionally
 * empty in this build. */
void CodeEntryKeyRepeat(void);

/* Step run after the friend code is confirmed or cancelled: wait 8 frames, then
 * hand over to Ov001_CloseCodeEntryKeypad, which closes the keypad. */
void Ov001_DelayCodeEntryClose(void);

/* Step run 8 frames after the friend code is confirmed or rejected: wait for the
 * fade to finish, start closing the code-entry keypad and hand over to
 * Ov001_HandleCodeEntryResult, which applies the result once the keypad is gone. */
void Ov001_CloseCodeEntryKeypad(void);

/* Acts on the friend-code entry screen's result once its keypad has closed: a
 * cancelled entry (0) leaves for the map list, a rejected code (2) shows the
 * "invalid code" message and reopens the entry screen, and an accepted code shows
 * the completion message before the region menu's answer is applied. */
void Ov001_HandleCodeEntryResult(void);

#pragma opt_common_subs off
#pragma opt_propagation off
void Ov001_LeaveCodeEntry(void);
#pragma opt_common_subs reset
#pragma opt_propagation reset
M2C_UNK func_ov001_0217c7e8(void);
#pragma opt_store reset
void func_ov001_0217c8ac(void);
#pragma scheduling on
/* Step run once the code-entry confirmation menu (the "region menu") has been
 * answered: store its answer as the entry result, play the matching sound, close
 * the menu and move on to Ov001_FinishCodeEntry. Any other answer is ignored. */
void Ov001_HandleCodeEntryRegionChoice(void);

/* Final code-entry step, run once the region menu has been answered: waits for the
 * menu to close, then either clears the cursor's code digit and resumes the entry
 * screen (result 0) or stores the entered code in the chosen save slot with that
 * entry mode's handler and leaves the screen. */
void Ov001_FinishCodeEntry(void);

/* Pad the friend code just entered before the entry screen redraws it: in each
 * 3-digit group, leading blanks (NULs and spaces) become spaces, except the
 * group's last digit, which becomes a '0'. */
void TrimCodeEntryDigits(void);

/* Validate the four 3-digit groups just entered on the ov001 code-entry screen:
 * each group must be a decimal number no greater than 255, then the groups are
 * packed into four bytes and checked - mode 1 wants the 32-bit value's set bits
 * to all sit together at the top, any other mode wants the first byte to be a
 * valid text character. */
s32 IsCodeEntryValid(void);

/* Code-entry retry answer: when the region menu's option 0 (retry) is picked,
 * play the confirm sound, close the menu and reopen the code-entry keypad. */
void Ov001_RetryCodeEntry(void);

/* Step run after a code-entry retry: once the region menu has closed, clear the
 * code-entry sprite's display flags and open the keypad again. */
void Ov001_OpenKeypadAfterRegionMenu(void);

/* Step that opens the ov001 Wi-Fi error screen: load its background map, draw
 * the error text panel and hand over to the step that fades the screen in. */
void Ov001_ShowWfcErrorScreen(void);

/* Load the Wi-Fi error background map (char/jb4Error.nsc.l) into BG2 and put
 * BG0..BG2 of the main engine and BG0/BG1 of the sub engine at the lowest
 * priority, so that the map covers them. */
void Ov001_LoadWfcErrorBackground(void);

