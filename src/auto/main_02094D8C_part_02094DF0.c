/* Split from main_02094D8C.c; original range 0x02094DF0–0x02095250. */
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
void func_02094df0(s32 arg0, s32 arg1, s32 arg2) {
u8 GetOtherScreenMode(s32);
extern s32 g3DSpriteEngineSub,g3DSpriteEngineMain,gCur3DSpriteEngine;
extern M2C_UNK data_02102d0c;
s32 saved, i, bank, engine;
s32 amount, buffer;
u16 *volatile p28; u16 *volatile p24; u16 *volatile p20; u16 *volatile p1c; u16 *volatile p18; u16 *volatile p14; u16 *volatile p10;
if(IsMessageBoxActive())return;
saved=gCur3DSpriteEngine;
i=0;
do {
if(i==0)engine=g3DSpriteEngineMain;else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
if(arg0==0 && engine!=g3DSpriteEngineMain)goto end;
if(arg0==1 && engine!=g3DSpriteEngineSub)goto end;
if(arg0==3 && engine!=saved)goto end;
bank=0;
p28=*(u16**)engine; *p28 = *p28 & ~0x40;
p24=*(u16**)gCur3DSpriteEngine; *p24 = *p24 & ~0x80;
SetFileDirectory(&data_02102d0c);
BuildMapBackgroundNarcName(arg2);OpenNarcArchive();
if(arg2==0x4a){
BuildMapBackgroundCgName(arg2);LoadNarcFileDecompressed(GetLocalizedFileName(),M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0xc));
BuildMapBackgroundScName(arg2);LoadNarcFileDecompressed(GetLocalizedFileName(),M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0x20));
}else {
LoadNarcFileDecompressed(BuildMapBackgroundCgName(arg2),M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0xc));
LoadNarcFileDecompressed(BuildMapBackgroundScName(arg2),M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0x20));
}
if(arg1==2)bank=0;
if(arg1==3)bank=1;
BuildMapBackgroundClName(arg2);
switch(GetNarcMemberSize()){
case 0x100:
amount=(u8)(bank*6+4); bank=amount<<5;
M2C_FIELD((s32)(*(u16**)gCur3DSpriteEngine+3+arg1),u16*,0)&=~0x80;
LoadNarcFileToSpriteBuffer(BuildMapBackgroundClName(arg2),bank,0xc0);
ApplyFacePaletteStyle((u8)GetFacePaletteStyle(),M2C_FIELD(gCur3DSpriteEngine,s32*,0x30)+(bank&~1),0xc0);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0x20),(u16)Get3DSpriteLayerSize((u8)((*(SpriteControl094df0**)gCur3DSpriteEngine)->mode),(u8)arg1),(u16)((amount&15)<<12));
break;
case 0x200:
M2C_FIELD((s32)(*(u16**)gCur3DSpriteEngine+3+(u32)arg1),u16*,0)|=0x80;
buffer=LoadNarcFileToNewBuffer(BuildMapBackgroundClName(arg2),0x200);
ApplyFacePaletteStyle((u8)GetFacePaletteStyle(),buffer,0x200);
QueueBGExtPaletteUpload(buffer,arg1,bank<<9,0x200,1);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine+arg1*4,s32*,0x20),(u16)Get3DSpriteLayerSize((u8)((*(SpriteControl094df0**)gCur3DSpriteEngine)->mode),(u8)arg1),(u16)((bank&15)<<12));
break;
}
M2C_FIELD(*(s32*)gCur3DSpriteEngine+(u8)arg1*2,u16*,0x38)=0;
M2C_FIELD(*(s32*)gCur3DSpriteEngine+(u8)arg1*2,u16*,0x40)=0;
M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=1<<arg1;
switch((u8)GetOtherScreenMode(((u8)(gCur3DSpriteEngine==g3DSpriteEngineMain))!=1)){
case 0:p20=*(u16**)gCur3DSpriteEngine;*p20=*p20|0x10;break;
case 1:p1c=*(u16**)gCur3DSpriteEngine;*p1c=*p1c|0x20;break;
case 2:p18=*(u16**)gCur3DSpriteEngine;*p18=*p18|0x40;break;
case 3:p14=*(u16**)gCur3DSpriteEngine;*p14=*p14|0x80;break;
case 4:p10=*(u16**)gCur3DSpriteEngine;*p10=*p10|0x100;break;
}
MarkMapBackgroundSeen(arg2);CloseNarcArchive();
end:i++;
}while(i<2);
gCur3DSpriteEngine=saved;
}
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
void Update3DSpriteSplit(DS3DSpriteSplit *split);

/* Creates the 3D sprite that splits the 3D-sprite screen `screen` (0 main, 1 sub,
 * 3 the active one) in two over `length` frames; the sprite is owned by `owner`
 * (a parent sprite or a layer index).  Nothing is created while a message box is up. */
void CreateScreenSplitSprite(s32 screen, s32 length, M2C_UNK owner);

