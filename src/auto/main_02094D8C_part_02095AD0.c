/* Split from main_02094D8C.c; original range 0x02095AD0–0x02095C90. */
#include "common.h"
#include "ds3dsprite.h"

/* Frame countdown of the scene-script wait sprite: CreateScriptWaitSprite creates the
 * sprite (class gScriptWaitSpriteClass) with it and the sprite's update callback steps it,
 * resuming the script when it reaches 0 or the player skips the dialog. */
#define SCRIPT_WAIT_FRAMES 0x6C /* s16 frames left to wait */

typedef struct SpriteControl094df0 { u16 mode:3; u16 rest:13; } SpriteControl094df0;
typedef struct SpriteBuffer094df0 { u8 bytes[1]; } SpriteBuffer094df0;
static inline u8 IsMain094df0(void) { extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain; u8 value; if(gCur3DSpriteEngine==g3DSpriteEngineMain)value=1;else value=0; return value; }
static inline void *SpriteBufferAt094df0(s32 buffer,s32 offset) { return (u8*)buffer+offset; }

/* Highlight face `faceIndex` of the two-face scene panel, unless a message box is
 * up: while one is shown the panels belong to it. */
void HighlightScenePanelFaceUnlessMessageBox(s32 faceIndex);

/* Clears the current scene-panel highlight: with the single-panel layout (fewer
 * than two 3D sprites) it clears the panel highlight, with the two-face layout
 * (exactly two 3D sprites) it clears both faces. */
void ClearScenePanelHighlight(void);

#pragma inline_depth(2)
void func_02094df0(s32 arg0, s32 arg1, s32 arg2);
/* Play the records-screen track a script asked for: a gRecordTracks index plays
 * that record, RECORD_TRACK_STOP fades the music out and RECORD_TRACK_WAIT
 * starts a sprite that waits for the fade to finish. */
void RecordsMenu_PlayTrack(s32 track);

/* Whether the sprite that waits for the music to finish fading out (the one
 * RECORD_TRACK_WAIT creates) is still running. */
u8 IsMusicFadeWaitSpriteActive(void);

/* Text-script command: play the preset sound effect the command's operand
 * selects from the script's sound table, unless a message box is up. */
void ScriptCmd_PlaySound(s32 soundIndex);

/* Scene-script opcode: `isFade` 0 creates a screen transition object and 1 a
 * screen fade, in `mode` (dark, bright or split) for `duration` frames, on the
 * script's target screen and layer 7.  While a message box is up the change is
 * applied at once (duration 0). */
void StartScriptedScreenTransition(s32 isFade,s32 mode,s32 duration);

/* Resume the script after the fade ends or after skipping both screen transitions. */
void WaitForScreenFadeOrSkip(void *scriptSprite);

/* Create the screen-transition wait object: it holds the scene script until the
 * running screen transition or fade has finished (or the player skips it), then
 * resumes the script. */
void CreateScreenTransitionWaitSprite(void);

/* TRUE while the screen-transition wait sprite (gScreenTransitionWaitSpriteClass)
 * is on screen. */
u8 IsScreenTransitionWaitSpriteActive(void);

/* Scene-script wait sprite's update: resume the script after SCRIPT_WAIT_FRAMES
 * frames, or at once when the player skips the dialog. */
void WaitForScriptFramesOrSkip(void *sprite);

/* Create the scene-script wait sprite (class gScriptWaitSpriteClass) with a frame
 * countdown of `frames`; the sprite resumes the script when it reaches 0. */
void CreateScriptWaitSprite(s16 frames);

/* TRUE while a scene-script wait sprite (gScriptWaitSpriteClass) is on screen. */
u8 IsScriptWaitSpriteActive(void);

void func_02095490(void *arg0);

#pragma push
void func_0209583c(void *arg0);
#pragma pop
/* Advances a 3D sprite screen split by one frame: eases the two halves apart,
 * writes the split rows into the engine's bank for every screen the object
 * affects, and deletes the object once the split has run its full length. */
void Update3DSpriteSplit(DS3DSpriteSplit *split) {
    u8 GetOtherScreenMode(s32);
    s32 GetOther3DSpriteScreenMode(s32);
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    void DeleteSpriteObject(void *);
    extern s32 gCur3DSpriteEngine, g3DSpriteEngineSub, g3DSpriteEngineMain;
    u16 *volatile attrA;
    u16 *volatile attrB;
    s32 mode, screen;
    u32 topRows;
    u8 bottomRows;
    s32 saved, engine;
    s32 i;

    mode = GetOtherScreenMode(split->screen);
    GetOther3DSpriteScreenMode(split->screen);
    split->elapsed++;
    bottomRows = EaseInterpolate(0, 0, 16, split->elapsed, split->length);
    saved = gCur3DSpriteEngine;
    topRows = 16 - bottomRows;
    i = 0;
    do {
        if (i == 0) engine = g3DSpriteEngineMain; else engine = g3DSpriteEngineSub;
        gCur3DSpriteEngine = engine;
        screen = split->screen;
        if (screen == 0 && engine != g3DSpriteEngineMain) goto next;
        if (screen == 1 && engine != g3DSpriteEngineSub) goto next;
        if (screen == 3 && engine != saved) goto next;
        switch (mode) {
        case 2:
            attrA = (u16 *)(*(u8 **)engine + 18);
            *attrA = (*attrA & ~0xC0) | 0x40;
            ((DS3DSpriteBank *)(*(void **)gCur3DSpriteEngine))->rowsAbove = topRows;
            ((DS3DSpriteBank *)(*(void **)gCur3DSpriteEngine))->rowsBelow = bottomRows;
            break;
        case 3:
            attrB = (u16 *)(*(u8 **)engine + 18);
            *attrB = (*attrB & ~0xC0) | 0x40;
            ((DS3DSpriteBank *)(*(void **)gCur3DSpriteEngine))->rowsAbove = bottomRows;
            ((DS3DSpriteBank *)(*(void **)gCur3DSpriteEngine))->rowsBelow = topRows;
            break;
        }
next:
        i++;
    } while (i < 2);
    gCur3DSpriteEngine = saved;
    if (split->elapsed < split->length) return;
    DeleteSpriteObject(split);
}

/* Creates the 3D sprite that splits the 3D-sprite screen `screen` (0 main, 1 sub,
 * 3 the active one) in two over `length` frames; the sprite is owned by `owner`
 * (a parent sprite or a layer index).  Nothing is created while a message box is up. */
void CreateScreenSplitSprite(s32 screen, s32 length, M2C_UNK owner) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gScreenSplitClass;
    DS3DSpriteSplit *split;

    if (IsMessageBoxActive() != 0) {
        return;
    }
    split = CreateSpriteObject(&gScreenSplitClass, owner);
    split->screen = screen;
    split->length = length;
}

