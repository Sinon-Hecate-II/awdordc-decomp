/* Split from ov001_02184960.c; original range 0x02184C60–0x02184FF8. */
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
s32 GetSaveData(void) {
    extern s32 gSaveData;

    return gSaveData;
}

/* Erase the save slot at `slotIndex`: clear its image, mark the slot erased and
 * refresh the save checksums. */
void Ov001_EraseSaveSlot(s32 slotIndex) {
    void UpdateSaveChecksums(s32);
    M2C_UNK MI_CpuFill8(void *,s32,s32);
    extern s32 gSaveData;
    u8 *slot=(u8 *)(gSaveData+(slotIndex<<8));
    MI_CpuFill8(slot,0,SAVE_SLOT_CLEAR_SIZE);
    slot[SAVE_SLOT_STATUS_REL]=SAVE_SLOT_STATUS_ERASED;
    UpdateSaveChecksums(slotIndex);
}

/* Reset the save data: clear the four save slot images, mark the first three
 * erased, store the local Wi-Fi profile code in the first two slots and refresh
 * every slot's checksum. */
void ResetSaveSlotsWithWfcProfile(void) {
void FillU16(s32,s32,s32);void BuildWfcProfile(void *);void *EncodeWfcProfileBlob(void *);M2C_UNK MI_CpuCopy8(void *,void *,s32);void UpdateSaveChecksums(s32);extern s32 gSaveData;
u8 profile[20];register s32 i;void *code;register u8 *q;register u32 fill=255;s32 offset;
FillU16(0,gSaveData,1024);
i=0;do{q=(u8 *)(gSaveData+((u32)i<<8));q[SAVE_SLOT_STATUS_REL]=fill;i++;}while(i<3);
BuildWfcProfile(profile);code=EncodeWfcProfileBlob(profile);
i=0;offset=0;do{MI_CpuCopy8(code,(void *)(gSaveData+offset+SAVE_SLOT_CODE),SAVE_SLOT_PROFILE_CODE_SIZE);i++;offset+=SAVE_SLOT_SIZE;}while(i<2);
for(i=0;i<4;i++)UpdateSaveChecksums(i);
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Recompute and upload the CRC16 of the save slots.  Slot `slotIndex` is always
 * refreshed; for the first three slots, a change between erased and written also
 * updates the bitmap of written slots kept at SAVE_SLOT_FLAGS in the first two
 * slot images and refreshes slots 0 and 1. */
void UpdateSaveChecksums(s32 slotIndex) {
 M2C_UNK MI_CpuFill8(void *, s32, s32);
 u16 Crc16Block(void *, void *, s32);
 s32 FifoUploadSelectedBlocks(s32, s32 *, s32);
 s32 Ov001_Alloc(s32, s32);
 M2C_UNK Ov001_FreeAlloc(void *);
 extern s32 gSaveData;
 s32 blocks[4], readback, one=1, status, inUse=0, i, offset, v;
 status=((u8 *)gSaveData+(slotIndex<<8))[SAVE_SLOT_STATUS_REL];
 MI_CpuFill8(blocks,0,16);
 blocks[slotIndex]=1;
 if(slotIndex<=2){
 if(((u8 *)gSaveData)[SAVE_SLOT_FLAGS] & (one<<slotIndex)) inUse=1;
 if(status==SAVE_SLOT_STATUS_ERASED && inUse){
 ((u8 *)gSaveData)[SAVE_SLOT_FLAGS]&=~(one<<slotIndex);
 ((u8 *)gSaveData)[SAVE_SLOT_SIZE+SAVE_SLOT_FLAGS]&=~(one<<slotIndex);
 blocks[1]=1; blocks[0]=1;
 }else if(status!=SAVE_SLOT_STATUS_ERASED && !inUse){
 ((u8 *)gSaveData)[SAVE_SLOT_FLAGS]|=one<<slotIndex;
 ((u8 *)gSaveData)[SAVE_SLOT_SIZE+SAVE_SLOT_FLAGS]|=one<<slotIndex;
 blocks[1]=1; blocks[0]=1;
 }}
 i=0; offset=0; do {
 if(blocks[i]){
 u16 res=Crc16Block((u8 *)gSaveData+SAVE_CRC_TABLE,(u8 *)gSaveData+offset,SAVE_SLOT_CRC_SIZE);
 *(u16 *)((u8 *)gSaveData+(i<<8)+SAVE_SLOT_CRC)=res;
 } i++; offset+=SAVE_SLOT_SIZE; }while(i<4);
 readback=Ov001_Alloc(SAVE_SLOT_SIZE,32);
 FifoUploadSelectedBlocks(gSaveData,blocks,readback);
 Ov001_FreeAlloc(&readback);
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
/* Parse a 12-character player code into its four 3-character groups (values
 * [0..3]): each group is copied into a buffer whose leading zero bytes are
 * turned into spaces so the number parser stops there, then parsed. */
void ParsePlayerCode(u8 *text,u8 *values) {
M2C_UNK MI_CpuFill8(void *,s32,s32); M2C_UNK MI_CpuCopy8(void *,void *,s32); s32 ParseInt(void *);
u8 digits[4]; s32 i,j,offset; u8 *p;
MI_CpuFill8(digits,0,4);
for(i=0,offset=0;i<4;i++,offset+=3) {
MI_CpuCopy8(text+offset,digits,3);
for(j=0,p=digits;j<3;j++) { if(*p) break; *p++=32; }
values[i]=ParseInt(digits);
}
}

/* Value (0..15) of a hexadecimal digit character: '0'..'9', then 'A'..'F' or
 * 'a'..'f' (the caller only passes valid digits). */
s32 HexCharValue(u32 hexChar) {
    if (hexChar <= '9') {
        return hexChar - '0';
    }
    if (hexChar <= 'F') {
        return hexChar - 'A' + 10;
    }
    return hexChar - 'a' + 10;
}

/* Start the ov001 sound system: load the sound archive file, initialise the
 * archive and its channels, reset the sound player and start the per-frame sound
 * update task. */
void Ov001_InitSound(void) {
    void Ov001_UpdateSoundTask(void);
    extern s32 gOv001SoundState;
    extern M2C_UNK sOv001SoundArchivePath;
    s32 Ov001_Alloc(s32, s32);
    s32 Ov001_LoadFile(void *, void *, s32);
    void InitSoundDriver(void);
    M2C_UNK InitSoundArchive(s32, s32);
    M2C_UNK Sound_InitArchiveChannels(s32);
    M2C_UNK Sound_ClearPlayerVoice(s32);
    s32 Ov001_AddTask(s32, void (*)(void), s32, s32);
    s32 fileSize;

    gOv001SoundState = Ov001_Alloc(0x9C, 4);
    M2C_FIELD(gOv001SoundState, s32 *, OV001_SOUND_FILE) = Ov001_LoadFile(&sOv001SoundArchivePath, &fileSize, 32);
    InitSoundDriver();
    InitSoundArchive(gOv001SoundState, M2C_FIELD(gOv001SoundState, s32 *, OV001_SOUND_FILE));
    Sound_InitArchiveChannels(0);
    Sound_ClearPlayerVoice(gOv001SoundState + OV001_SOUND_PLAYER);
    M2C_FIELD(gOv001SoundState, s32 *, OV001_SOUND_TASK) = Ov001_AddTask(0, Ov001_UpdateSoundTask, 0, 200);
}

void func_ov001_02184ff8(void);

/* Play sound effect `soundId` on the ov001 sound player (archive 0). */
void Ov001_PlaySound(s32 soundId);

/* Set the expression (second volume) level of the ov001 sound player's voice:
 * the scrollbar drag tick uses it to sound louder the faster the handle moves. */
void Ov001_SetScrollDragSoundLevel(s32 level);

/* Set the scroll-drag tick's pitch parameter (player parameter 0xC) on the ov001
 * sound player, faded in over `duration` frames. */
void Ov001_SetScrollDragSoundPitch(s32 value, s32 duration);

/* Stop the ov001 sound player's voice: fade it out over 0 frames, which ends it
 * at once.  The menu code calls it when it leaves a screen that played a jingle. */
void Ov001_StopSound(void);

/* Per-frame ov001 sound task callback: advance the sound driver. */
void Ov001_UpdateSoundTask(void);

/* Builds the five-row ov001 option menu: allocates its handles, creates one
 * sprite per row from the variant's icon and attribute tables, places each row
 * off-screen at its resting y, queues the slide-in task, loads the menu layout
 * resource and plays the menu-open sound. */
void Ov001_OpenMenu(s32 variant);

/* First step of the ov001 option menu slide-in: slides the five option rows
 * right by 8 pixels a frame until the first row rests at x 32, then passes the
 * slide task on to the next step. */
void Ov001_SlideMenuStep0(s32 task);

/* Third step of the ov001 option menu slide-in: drops rows 1..4 by 8 pixels a
 * frame until the second row rests at y 80, then passes the slide task on to
 * the next step. */
void Ov001_SlideMenuStep1(s32 task);

/* Fourth step of the ov001 option menu slide-in: drops rows 2..4 by 8 pixels a
 * frame until the third row rests at y 104, then passes the slide task on to
 * the next step. */
void Ov001_SlideMenuStep2(s32 task);

/* Fourth step of the ov001 option menu slide-in: slides rows 3 and 4 right by 8
 * pixels a frame until they rest at x 152, then passes the slide task on to the
 * last step. */
void Ov001_SlideMenuStep3(s32 task);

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

