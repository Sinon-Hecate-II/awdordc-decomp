/* Split from ov005_0221E5A0.c; original range 0x0221EEF4–0x0221F084. */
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
void UpdateResultsScreen(void *parent) {
    s32 CreateSpriteFromClass(s32 *, void *);
    u8 IsScreenFadeActive(void);
    extern u32 gFrameCounter;
    extern void **g3DSpriteEngineSub, **g3DSpriteEngineMain, **gCur3DSpriteEngine;
    extern u16 *gKeyState;
    extern s32 data_ov005_02220ad0[];
    volatile u16 *volatile offsetY;
    void **savedEngine;
    s32 screen;
    void **engine;

    if (!(gFrameCounter & 3)) {
        savedEngine = gCur3DSpriteEngine;
        screen = 0;
        do {
            if (screen == 0) engine = g3DSpriteEngineMain;
            else engine = g3DSpriteEngineSub;
            screen++;
            gCur3DSpriteEngine = engine;
            offsetY = (u16 *)((u8 *)*engine + DS3D_OFFSET_Y);
            *offsetY = *offsetY + 1;
        } while (screen < 2);
        gCur3DSpriteEngine = savedEngine;
    }
    if (*gKeyState & KEY_START) {
        if (!IsScreenFadeActive()) CreateSpriteFromClass(data_ov005_02220ad0, parent);
    }
}

/* Class-script action thunk: forward the results-screen object in r0 to UpdateResultsScreen. */
void UpdateResultsScreenEntry(void *parent) {
    void UpdateResultsScreen(void *);
    UpdateResultsScreen(parent);
}

/* Play the current map's battle music: the standard theme, except on the special
 * maps 0xAA, 0xB0, 0xB5 and 0xBA while the battle mode (the low three bits of
 * gMapConfig) is 0, which use the alternate theme. */
void PlayMapBattleMusic(void) {
    M2C_UNK PlayMusicTrack(s32);
    extern u16 gMapConfig;
    extern void **gCurrentMap;
    s32 track;
    u16 mapId;

    track = MUSIC_MAP_BATTLE;
    if (!(((u32) (gMapConfig << 0x1D) >> 0x1D) & 0xFF)) {
        mapId = M2C_FIELD(*gCurrentMap, u16 *, MAP_ID);
        if ((s32) mapId <= 0xB0) {
            if (((s32) mapId < 0xB0) && (mapId != 0xAA)) {

            } else {
                goto useSpecialTheme;
            }
        } else if ((s32) mapId <= 0xB5) {
            if (mapId != 0xB5) {

            } else {
                goto useSpecialTheme;
            }
        } else if (mapId == 0xBA) {
useSpecialTheme:
            track = MUSIC_MAP_BATTLE_SPECIAL;
        }
    }
    PlayMusicTrack(track);
}

/* Create the results screen object under `parent`: give it the results screen's
 * vtable and load the bird animation it shows from the /result directory. */
void CreateResultsScreen(M2C_UNK parent) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    M2C_UNK SetFileDirectory(M2C_UNK *);
    s32 LoadDecompressedFile(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gResultsDirectory;
    extern M2C_UNK gResultsBirdAnimation;
    extern M2C_UNK gResultsScreenClass;
    extern M2C_UNK gResultsScreenVtbl;
    void *screen;

    screen = CreateSpriteObject(&gResultsScreenClass, parent);
    if (screen == NULL) {
        return;
    }
    M2C_FIELD(screen, M2C_UNK **, 0) = &gResultsScreenVtbl;
    SetFileDirectory(&gResultsDirectory);
    M2C_FIELD(screen, s32 *, 0x34) = LoadDecompressedFile(&gResultsBirdAnimation, 1);
}

#pragma peephole off
void func_ov005_0221f084(void *arg0);
#pragma peephole reset
/* Per-frame handler of the results screen: once the player presses an action
 * key (A/B/START/X/Y) or starts a touch, hand the sprite back to its animation;
 * until then count the waiting frames at +0x38, capped at 0x84. */
void WaitForResultsInput(void *sprite);

/* Tear down the results screen's 3D sprite: hide it on both screens (clear the
 * sprite bank's OBJ priority and split) and free the two 0x200-byte graphic
 * buffers it loaded for the main and sub screens. */
void FreeResultsScreenGraphics(void *object);

