/* Split from main_020E5080.c; original range 0x020E5678–0x020E5824. */
#include "common.h"
#include "sound.h"
#include "sound.h"
#include "sound.h"

#pragma opt_cse off
void func_020e5080(void *arg0);
#pragma opt_cse reset
/* Tear down the mic test screen: remove its wallpaper sprites, unduck the music,
 * wait for the ARM7 transfer to end and reset the amplifier's gain parameter. */
void TeardownMicTestScreen(void) {
    M2C_UNK Arm7TransferEndWait();
    M2C_UNK Arm7SetAmpParam2(M2C_UNK);
    M2C_UNK SetMusicVolumeLevel(M2C_UNK, M2C_UNK);
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    DeleteWallpaperSpritesOnAllEngines();
    SetMusicVolumeLevel(SOUND_VOLUME_LEVEL_FADE, SOUND_VOLUME_MAX);
    Arm7TransferEndWait();
    Arm7SetAmpParam2(0);
}

/* Create the mic test screen's object on the main engine: install its vtable,
 * clear its sprites and level history, start its measurement timer and
 * allocate the microphone sample buffer.  owner is the sprite layer (or parent
 * sprite) it is created under. */
void CreateMicTestObject(s32 owner) {
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);
    s16 Divide(s32, M2C_UNK);
    s32 AllocGameHeap(M2C_UNK, M2C_UNK);
    extern M2C_UNK gMicTestClass;
    extern M2C_UNK gMicTestVtbl;
    extern s32 gMicTestIpc, g3DSpriteEngineMain, gCur3DSpriteEngine;
    s32 saved;
    MicTestScreen *screen;
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    screen = (MicTestScreen *)CreateSpriteForOwner(&gMicTestClass, owner);
    if (screen != NULL) {
        screen->vtable = &gMicTestVtbl;
        screen->levelSprite = NULL;
        screen->menuSprite = NULL;
        screen->flags = 0;
        screen->timer = Divide(0x2BF20, 0x3E8);
        screen->levelIndex = 0;
        gMicTestIpc = AllocGameHeap(MIC_TEST_SAMPLE_COUNT, MIC_TEST_SAMPLE_COUNT);
        MI_CpuFill8(screen->levels, 0, sizeof(screen->levels));
    }
    gCur3DSpriteEngine = saved;
}

/* Mic test screen update: once a measurement is requested (or one is already
 * running) arm the 180-frame timer, clear the request and enter the running
 * state, starting the meter animation the first time round. */
void StartMicTestMeasurement(void) {
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);
    s16 Divide(s32, M2C_UNK);
    extern M2C_UNK gMicTestClass;
    MicTestScreen *screen;
    u8 flags;

    screen = (MicTestScreen *)FindObjectByClass(&gMicTestClass);
    if (screen == NULL) return;
    flags = screen->flags;
    if (!(flags & MIC_TEST_FLAG_RUNNING)) {
        if (!(flags & MIC_TEST_FLAG_START)) return;
    }
    screen->timer = Divide(0x2BF20, 0x3E8);
    if ((screen->flags &= ~MIC_TEST_FLAG_START) & MIC_TEST_FLAG_RUNNING) return;
    screen->flags |= MIC_TEST_FLAG_RUNNING;
    GotoSpriteAnimationLabel(screen, 1);
}

/* Destroy the mic test screen object: install the base vtable, free the
 * microphone sample buffer, then free the object itself. */
MicTestScreen *DestroyMicTestObject(MicTestScreen *screen) {
    extern M2C_UNK gMicTestVtbl;
    extern s32 gMicTestIpc;
    M2C_UNK HeapFreeBlock(s32);
    M2C_UNK MemFree(M2C_UNK **);

    screen->vtable = &gMicTestVtbl;
    if (gMicTestIpc != 0) HeapFreeBlock(gMicTestIpc);
    MemFree((M2C_UNK **) screen);
    return (MicTestScreen *)screen;
}

/* Non-freeing destructor of the mic test screen (vtable slot 0): restore the
 * class's vtable and free the microphone sample buffer, leaving the object for
 * the caller to release. */
MicTestScreen *MicTestScreen_Destructor(MicTestScreen *screen) {
    extern M2C_UNK gMicTestVtbl;
    extern s32 gMicTestIpc;
    M2C_UNK HeapFreeBlock(s32);

    screen->vtable = &gMicTestVtbl;
    if (gMicTestIpc != 0) {
        HeapFreeBlock(gMicTestIpc);
    }
    return screen;
}

