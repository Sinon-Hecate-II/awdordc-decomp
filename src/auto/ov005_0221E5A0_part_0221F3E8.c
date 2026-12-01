/* Split from ov005_0221E5A0.c; original range 0x0221F3E8–0x0221F4F8. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
extern u8 data_ov005_02220b70[];
extern u8 gResultsMapVtbl[];
extern u8 data_ov005_02220a34[];
extern u8 data_ov005_02220f3c[];
extern u8 data_ov005_02220eac[];
extern u8 data_ov005_02220ecc[];
extern u8 data_ov005_02220f0c[];
extern u8 data_ov005_02220e8c[];
extern u8 data_ov005_02220e3c[];
extern u8 data_ov005_02220e6c[];
extern u8 data_ov005_02220e4c[];
extern u8 data_ov005_02220edc[];
extern u8 data_ov005_02220a1c[];
extern u8 data_ov005_02220f1c[];
extern u8 data_ov005_02220e5c[];
extern u8 data_ov005_02220eec[];

/* Music tracks handed to PlayMusicTrack. */
#define MUSIC_MAP_BATTLE          0x10017 /* the standard map battle theme */
#define MUSIC_MAP_BATTLE_SPECIAL  0x10018 /* the theme of maps 0xAA, 0xB0, 0xB5 and 0xBA */

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_lifetimes off
void func_ov005_0221e5a0(M2C_UNK parent);
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
void func_ov005_0221e88c(void *arg0);
#pragma opt_strength_reduction on
/* Per-frame update of the results-screen object: on every fourth frame it scrolls
 * both 3D sprite screens down one pixel, and when START is pressed it creates the
 * object described by data_ov005_02220ad0 (unless a screen fade is running). */
void UpdateResultsScreen(void *parent);

/* Class-script action thunk: forward the results-screen object in r0 to UpdateResultsScreen. */
void UpdateResultsScreenEntry(void *parent);

/* Play the current map's battle music: the standard theme, except on the special
 * maps 0xAA, 0xB0, 0xB5 and 0xBA while the battle mode (the low three bits of
 * gMapConfig) is 0, which use the alternate theme. */
void PlayMapBattleMusic(void);

/* Create the results screen object under `parent`: give it the results screen's
 * vtable and load the bird animation it shows from the /result directory. */
void CreateResultsScreen(M2C_UNK parent);

#pragma peephole off
void func_ov005_0221f084(void *arg0);
#pragma peephole reset
/* Per-frame handler of the results screen: once the player presses an action
 * key (A/B/START/X/Y) or starts a touch, hand the sprite back to its animation;
 * until then count the waiting frames at +0x38, capped at 0x84. */
void WaitForResultsInput(void *sprite) {
    M2C_UNK Sprite_ResumeAnimation();
    extern u16 *gKeyState;
    extern void *gTouchState;
    s32 waitFrames;

    if (*gKeyState & (KEY_A | KEY_B | KEY_START | KEY_X | KEY_Y)) {
        Sprite_ResumeAnimation();
        return;
    }
    if (M2C_FIELD(gTouchState, u8 *, TOUCH_STARTED) != 0) {
        Sprite_ResumeAnimation();
        return;
    }
    waitFrames = M2C_FIELD(sprite, s32 *, 0x38);
    if (waitFrames < 0x84) {
        M2C_FIELD(sprite, s32 *, 0x38) = (s32) (waitFrames + 1);
    }
}

/* Tear down the results screen's 3D sprite: hide it on both screens (clear the
 * sprite bank's OBJ priority and split) and free the two 0x200-byte graphic
 * buffers it loaded for the main and sub screens. */
void FreeResultsScreenGraphics(void *object) {
    s32 HeapFreeBlock(s32);
    extern void **g3DSpriteEngineSub, **g3DSpriteEngineMain, **gCur3DSpriteEngine;
    u16 *volatile oamAttr;
    void **savedEngine;
    s32 screen;
    void **engine;

    screen = 0;
    savedEngine = gCur3DSpriteEngine;
    do {
        if (screen == 0) engine = g3DSpriteEngineMain;
        else engine = g3DSpriteEngineSub;
        screen++;
        gCur3DSpriteEngine = engine;
        oamAttr = (u16 *)((u8 *)*engine + DS3D_BANK_OAMATTR);
        *oamAttr = *oamAttr & ~DS3D_BANK_OAMATTR_PRIORITY;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, DS3D_BANK_ROWS_ABOVE) = 0;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, DS3D_BANK_ROWS_BELOW) = 0;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, DS3D_BANK_BLEND) = 0;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
    HeapFreeBlock(M2C_FIELD(object, s32 *, 0x3C));
    HeapFreeBlock(M2C_FIELD(object, s32 *, 0x40));
}

