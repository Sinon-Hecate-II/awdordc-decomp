/* Split from ov001_02184960.c; original range 0x02185024–0x02185544. */
#include "common.h"
#include "ov001_menu.h"
typedef struct { u8 bytes[240]; } UnkOv001SaveBlock;
typedef struct { u8 pad[0xe6]; u8 mode:2; u8 flags:6; u8 active; } SaveFlags84;

/* Fields of the ov001 sound block (gOv001SoundState, 0x9C bytes): the loaded
 * sound archive at its start, then the sound player and the per-frame update task. */
#define OV001_SOUND_PLAYER 0x90 /* s32 sound player handle the sound calls work on */
#define OV001_SOUND_FILE   0x94 /* void *base of the loaded sound archive file */
#define OV001_SOUND_TASK   0x98 /* s32 id of the sound update task */

/* Commits the working save slot into its physical slot: copies the slot image,
 * keeps, blanks or recomputes the optional player-code fields and the code's
 * set-bit count according to the "extra empty" flags, then refreshes the save
 * checksums. */
void CommitSaveSlot(void);

/* Store a received link-match setup - the map name, the shared name-length
 * class and four player names - into the working save slot and commit it. */
void StoreLinkMatchSetup(u8 *setup);

#pragma scheduling on
void Ov001_SaveRoomSetupPacket(u8 *src);
#pragma scheduling reset
/* Return the base address of the ov001 save data: four save-slot images followed
 * by the working copy of the current slot. */
s32 GetSaveData(void);

/* Erase the save slot at `slotIndex`: clear its image, mark the slot erased and
 * refresh the save checksums. */
void Ov001_EraseSaveSlot(s32 slotIndex);

/* Reset the save data: clear the four save slot images, mark the first three
 * erased, store the local Wi-Fi profile code in the first two slots and refresh
 * every slot's checksum. */
void ResetSaveSlotsWithWfcProfile(void);

#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Recompute and upload the CRC16 of the save slots.  Slot `slotIndex` is always
 * refreshed; for the first three slots, a change between erased and written also
 * updates the bitmap of written slots kept at SAVE_SLOT_FLAGS in the first two
 * slot images and refreshes slots 0 and 1. */
void UpdateSaveChecksums(s32 slotIndex);
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
/* Parse a 12-character player code into its four 3-character groups (values
 * [0..3]): each group is copied into a buffer whose leading zero bytes are
 * turned into spaces so the number parser stops there, then parsed. */
void ParsePlayerCode(u8 *text,u8 *values);

/* Value (0..15) of a hexadecimal digit character: '0'..'9', then 'A'..'F' or
 * 'a'..'f' (the caller only passes valid digits). */
s32 HexCharValue(u32 hexChar);

/* Start the ov001 sound system: load the sound archive file, initialise the
 * archive and its channels, reset the sound player and start the per-frame sound
 * update task. */
void Ov001_InitSound(void);

void func_ov001_02184ff8(void);

/* Play sound effect `soundId` on the ov001 sound player (archive 0). */
void Ov001_PlaySound(s32 soundId) {
    extern s32 gOv001SoundState;
    M2C_UNK Sound_PlaySequenceArchiveEntry(s32, s32, s32);
    Sound_PlaySequenceArchiveEntry(gOv001SoundState + OV001_SOUND_PLAYER, 0, soundId);
}

/* Set the expression (second volume) level of the ov001 sound player's voice:
 * the scrollbar drag tick uses it to sound louder the faster the handle moves. */
void Ov001_SetScrollDragSoundLevel(s32 level) {
    M2C_UNK Sound_SetVoiceExpression(s32, M2C_UNK);
    extern s32 gOv001SoundState;
    Sound_SetVoiceExpression(gOv001SoundState + OV001_SOUND_PLAYER, level);
}

/* Set the scroll-drag tick's pitch parameter (player parameter 0xC) on the ov001
 * sound player, faded in over `duration` frames. */
void Ov001_SetScrollDragSoundPitch(s32 value, s32 duration) {
    extern s32 gOv001SoundState;
    M2C_UNK Sound_SetPlayerPitch(s32, s32, s32);
    Sound_SetPlayerPitch(gOv001SoundState + OV001_SOUND_PLAYER, value, duration);
}

/* Stop the ov001 sound player's voice: fade it out over 0 frames, which ends it
 * at once.  The menu code calls it when it leaves a screen that played a jingle. */
void Ov001_StopSound(void) {
    M2C_UNK Sound_FadeOutPlayerVoice(s32, s32);
    extern s32 gOv001SoundState;
    Sound_FadeOutPlayerVoice(gOv001SoundState + OV001_SOUND_PLAYER, 0);
}

/* Per-frame ov001 sound task callback: advance the sound driver. */
void Ov001_UpdateSoundTask(void) {
    M2C_UNK Sound_UpdateDriver();
    Sound_UpdateDriver();
}

/* Builds the five-row ov001 option menu: allocates its handles, creates one
 * sprite per row from the variant's icon and attribute tables, places each row
 * off-screen at its resting y, queues the slide-in task, loads the menu layout
 * resource and plays the menu-open sound. */
void Ov001_OpenMenu(s32 variant) {
extern M2C_UNK gOv001MenuLayout;
extern u8 Ov001MenuIconTiles[];
extern u8 Ov001MenuRowAttrs[];
extern const u16 Ov001MenuRowPositions[];
s32 Ov001_Alloc(s32,s32);
s32 Ov001_CreateSprite();
void Ov001_SetSpritePalette();
void Ov001_MoveSpriteLayout();
void Ov001_SetSpriteAttrs();
void Ov001_SlideMenuStep0();
s32 Ov001_AddTask(s32,void (*)(void),s32,s32);
void Ov001_LoadMenuResource();
u8 *attrs;
s32 i;
u8 *tiles;
M2C_FIELD(&gOv001MenuLayout,s32 *,OV001_MENU_SPRITES)=Ov001_Alloc(OV001_MENU_HANDLES*4,4);
tiles=Ov001MenuIconTiles+variant*OV001_MENU_ROWS;attrs=Ov001MenuRowAttrs+variant*OV001_MENU_ROWS;
for(i=0;i<OV001_MENU_ROWS;i++){
((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,OV001_MENU_SPRITES))[i]=Ov001_CreateSprite(1,*tiles++,1);
Ov001_SetSpritePalette(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,OV001_MENU_SPRITES))[i],-1,0);
Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,OV001_MENU_SPRITES))[i],-1,-42,((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);
Ov001_SetSpriteAttrs(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,OV001_MENU_SPRITES))[i],-1,0,*attrs++);
}
((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,OV001_MENU_SPRITES))[OV001_MENU_TASK_SLOT]=Ov001_AddTask(0,Ov001_SlideMenuStep0,0,120);
Ov001_LoadMenuResource(variant);Ov001_PlaySound(13);
}

/* First step of the ov001 option menu slide-in: slides the five option rows
 * right by 8 pixels a frame until the first row rests at x 32, then passes the
 * slide task on to the next step. */
void Ov001_SlideMenuStep0(s32 task) {
extern M2C_UNK gOv001MenuLayout; extern const u16 Ov001MenuRowPositions[];
void Ov001_GetSpritePosition(); void Ov001_MoveSpriteLayout(); void Ov001_SetSlideStep(); void Ov001_SlideMenuStep1();
s32 pos[2]; s32 i;
Ov001_GetSpritePosition(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[0],0,&pos[1],&pos[0]);
pos[1]+=8;
if(pos[1]<32 || pos[1]>256){
for(i=0;i<5;i++){
Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);
}
return;
}
pos[1]=32;
for(i=0;i<5;i++){
Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);
}
Ov001_SetSlideStep(task,(M2C_UNK)Ov001_SlideMenuStep1);
}

/* Third step of the ov001 option menu slide-in: drops rows 1..4 by 8 pixels a
 * frame until the second row rests at y 80, then passes the slide task on to
 * the next step. */
void Ov001_SlideMenuStep1(s32 task) {
extern M2C_UNK gOv001MenuLayout; extern const u16 Ov001MenuRowPositions[];
void Ov001_GetSpritePosition(); void Ov001_MoveSpriteLayout(); void Ov001_SetSlideStep(); void Ov001_SlideMenuStep2();
s32 pos[2]; s32 i;
Ov001_GetSpritePosition(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[1],0,&pos[1],&pos[0]);
pos[1]+=8;
if(pos[1]<80 || pos[1]>256){for(i=1;i<5;i++){Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);}return;}
pos[1]=80;
for(i=1;i<5;i++){Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);}
Ov001_SetSlideStep(task,Ov001_SlideMenuStep2);
}

/* Fourth step of the ov001 option menu slide-in: drops rows 2..4 by 8 pixels a
 * frame until the third row rests at y 104, then passes the slide task on to
 * the next step. */
void Ov001_SlideMenuStep2(s32 task) {
extern M2C_UNK gOv001MenuLayout; extern const u16 Ov001MenuRowPositions[];
void Ov001_GetSpritePosition(); void Ov001_MoveSpriteLayout(); void Ov001_SetSlideStep(); void Ov001_SlideMenuStep3();
s32 pos[2]; s32 i;
Ov001_GetSpritePosition(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[2],0,&pos[1],&pos[0]);
pos[1]+=8;
if(pos[1]<104 || pos[1]>256){for(i=2;i<5;i++){Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);}return;}
pos[1]=104;
for(i=2;i<5;i++){Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);}
Ov001_SetSlideStep(task,Ov001_SlideMenuStep3);
}

/* Fourth step of the ov001 option menu slide-in: slides rows 3 and 4 right by 8
 * pixels a frame until they rest at x 152, then passes the slide task on to the
 * last step. */
void Ov001_SlideMenuStep3(s32 task) {
extern M2C_UNK gOv001MenuLayout; extern const u16 Ov001MenuRowPositions[];
void Ov001_GetSpritePosition(); void Ov001_MoveSpriteLayout(); void Ov001_SetSlideStep(); void Ov001_SlideMenuStep4();
s32 pos[2]; s32 i;
Ov001_GetSpritePosition(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[3],0,&pos[1],&pos[0]);
pos[1]+=8;
if(pos[1]<152 || pos[1]>256){
for(i=3;i<5;i++){
Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);
}
return;
}
pos[1]=152;
for(i=3;i<5;i++){
Ov001_MoveSpriteLayout(((s32 *)M2C_FIELD(&gOv001MenuLayout,void **,4))[i],-1,pos[1],((const u16 (*)[2])Ov001MenuRowPositions)[i][1]);
}
Ov001_SetSlideStep(task,Ov001_SlideMenuStep4);
}

#pragma scheduling off
void Ov001_SlideMenuStep4(s32 a);
#pragma scheduling reset
/* Last step of the option menu slide-in: end the task that drove the slide (task
 * message 0) and clear the menu's task handle, so the menu counts as idle
 * again. */
void Ov001_EndMenuSlide(s32 task);
#pragma opt_instruction_scheduling reset
/* Start closing the ov001 option menu: flag it as closing and give the menu a
 * task that slides the rows out (Ov001_SlideMenuCloseStep0). */
void Ov001_CloseMenu(void);

/* Load the ov001 option menu's row sprites for one variant, reusing the sprite
 * objects the rows already have: for every second row (0, 2, 4) it loads the
 * row's icon into that row's sprite object, then sets the sprite's palette, its
 * position from the variant's row table and its attributes; it finishes by
 * loading the menu layout resource. */
void Ov001_LoadMenuRows(s32 variant);

/* Nonzero while the ov001 option menu's slide (or close) task is running. */
s32 Ov001_IsMenuAnimating(void);

#pragma push
#pragma scheduling off
void Ov001_SlideMenuCloseStep0(s32 a);
#pragma pop
/* Second step of the ov001 option menu slide-out: slides rows 3 and 4 left by 8
 * pixels a frame until the row at index 3 rests at x 104, then passes the slide
 * task on to the next step. */
void Ov001_SlideMenuCloseStep1(s32 task);

