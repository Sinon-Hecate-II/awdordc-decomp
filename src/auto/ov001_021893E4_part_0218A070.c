/* Split from ov001_021893E4.c; original range 0x0218A070–0x0218A384. */
#include "common.h"
#include "fs.h"
/* The ov001 profile / download-play setup state (gOv001ProfileState). */
#define PROFILE_STATE      0xA90 /* u8 current screen state */
#define PROFILE_PREV_STATE 0xA91 /* u8 state before the last change */
#define PROFILE_LIST_COUNT 0x200 /* u16 highlighted row of the profile list */
#define PROFILE_LIST_TIMER 0x204 /* u32 frames the list has been shown */
#define PROFILE_MAP_W      0x648 /* u16 */
#define PROFILE_MAP_H      0x64A /* u16 */
#define PROFILE_LIST_BASE  0xAA4 /* void * base of the profile list entries */
#define PROFILE_FILE       0xAB4 /* request block for the profile download */
#define PROFILE_ENTRY_BASE 0x100  /* first of two 0x44-byte slot entries (id, 0x40-byte data) */
#define PROFILE_ENTRY_SIZE 0x44   /* bytes per slot entry */
#define PROFILE_ENTRY_VALID 0x208 /* s32 per slot: its entry holds a received slot */
#define PROFILE_LINKED     0xA93 /* u8: the download-play link is connected */
#define PROFILE_LOCAL_BYTE 0xA92 /* u8: id this console advertises in the data-sharing connect entry */
#define PROFILE_SEND_ENTRY 0xAB0 /* void *: the outgoing data-sharing entry being built */
#define PROFILE_BUFFER_SIZE 0x100 /* bytes of each of the state's two cleared buffers (the outgoing entry and the entry area) */
#define PROFILE_LINK_TICKS 0xA94 /* s32: link ticks, a list move every other one */
#define PROFILE_CURSOR_MARK 0x202 /* u16 cursor id pushed to the connected players */
#define PROFILE_ROW_COUNT  0x24   /* rows in a profile list round */
#define PROFILE_ID_ROW     0x10   /* entry id: the row is selected */
#define PROFILE_ID_CONNECT 0xBC   /* entry id: wait for a connection */
#define PROFILE_ID_JOIN    0xBD   /* entry id: the joining player said yes */
/* The ov001 DWC utility state: the archive of
 * "rom:/dwc/utility.bin" and the lock id it takes the card ROM lock with. */
#define UTILITY_LOCK_ID    0xE4   /* u16 OS lock id CARD_LockRom/CARD_UnlockRom take */
#define UTILITY_FILE_QUEUE 0x84   /* s32 ring queue (OV001_QUEUE_*, 0x20 entries) of the file-buffer slots Ov001_LoadFile takes and Ov001_FreeFile returns */
/* One allocated run of 8-byte sprite object entries in a pool: the run's list
 * links, the address of its first entry (+0x08) and its entry count (+0x0C). */
typedef struct Ov001SpriteBlock { struct Ov001SpriteBlock *prev; struct Ov001SpriteBlock *next; s32 start; u8 size; u8 pad[3]; } Ov001SpriteBlock;
/* The ov001 sprite-object pools (gOv001SpritePools): each pool recycles 0x10-byte
 * sprite objects through freeObjs and keeps the blocks it has handed out in an
 * address-ordered list bookended by the head/tail sentinels. */
typedef struct Ov001SpritePool { u8 slots[0x200]; Ov001SpriteBlock head; Ov001SpriteBlock tail; s32 list; s32 freeObjs; } Ov001SpritePool;
#define OV001_SPRITE_POOL_COUNT 2
#define OV001_SPRITE_POOLS ((Ov001SpritePool *)gOv001SpritePools)

/* Advances the download-play (single-card) setup from the multiboot link status:
 * starts the profile transfer, waits for the connected players or drops them when a
 * link test fails, and moves the profile screen state to the matching next step. */
void Ov001_UpdateLinkState(void);

/* Profile setup state 7: reset the profile-sharing buffers, install the
 * child-indicate callback that collects the children's profile entries, and move
 * on to the profile list states (8..10). */
void Ov001_EnterProfileListSharing(void);

/* Updates the profile / download-play setup screen while it is in one of its list states: it
 * feeds the profile entries to the underlying multiboot task and, when the list has settled,
 * turns the current input code into the next screen state. */
void Ov001_UpdateProfileTask(void);

/* Profile setup state 11: the profile has been obtained, so move the screen on
 * to the state whose handler saves it and reports the result. */
void Ov001_EnterProfileObtained(void);

/* Finish the download-play link teardown: when the multiboot task is running
 * (step 1), end the link and return to the initial setup state so the exit
 * result is processed; otherwise do nothing and report 0. */
s32 Ov001_FinishLinkTeardown(void);

/* WH data-sharing callback: look up the connected link player whose six-byte
 * link address sits at +0xA of `userInfo` and remember that player's link record
 * in the profile block's per-player pointer table (0xAA0 + (player - 1) * 4).
 * Returns 0 when no connected player matches. */
s32 Ov001_StoreLinkPlayerRecord(s32 userInfo);

/* Reset the profile-sharing state: clear the outgoing entry and the received-entry
 * area, then point the outgoing entry at the state's own first buffer. */
M2C_UNK Ov001_InitProfileSharing(void);

/* One step of the download-play profile data sharing: while the link is up send
 * the selected profile entry (id, row, 0x40-byte payload) to the children, else
 * count frames and advertise this console's connect id; once the exchange step
 * reports progress, collect the children's entries into this console's two profile
 * slots, or leave the list when not both children replied. */
void Ov001_StepProfileSharing(s32 entryId, s32 row, void *entry);

#pragma optimization_level 2
/* Advances the download-play link exchange from the player slots' reply entries:
 * while connected, counts link ticks and steps this console's list row every
 * other tick; otherwise pushes the wait-for-connection id, and starts the list
 * round (row 0, no ticks) once the joining player accepted. */
void Ov001_UpdateProfileLink(void);
#pragma optimization_level 4
/* Reads the command the other console sent in its profile entry: the id word at
 * the start of the second received entry, right after the first 0x44-byte one. */
u16 Ov001_ReadInputCode(void);

/* Loads the DWC utility data from "rom:/dwc/utility.bin" into the DWC utility
   state: opens the file, reads its two header words, opens the "dwc" archive
   through the registered callbacks, allocates and reads the data block, then
   sets the file directory to "dwc:/". */
void func_ov001_02189ad0(void);

void func_ov001_02189c80(void);

/* Card-archive command callback of the ov001 DWC utility archive: locks the card
 * ROM while a transfer request is in flight and unlocks it when the archive goes
 * idle; its own event 1 is acknowledged as handled (4) and any other command
 * returns 8 to the generic file command handler. */
s32 Ov001_UtilityArchiveCommand(s32 request, s32 command);

void Ov001_UtilityArchiveReadDone(M2C_UNK arg0);

/* The ov001 utility archive's read procedure: start an asynchronous card read of
 * `length` bytes from `offset`, relative to the archive image, into `buffer`, and
 * report the request as still in progress (6) until the done callback runs. */
s32 Ov001_UtilityArchiveRead(void *archive, s32 buffer, s32 offset, s32 length);

/* Completion callback of an ov001 utility-archive read: report the transfer as
 * successful to the file's operation completion. */
void Ov001_UtilityArchiveReadDone(M2C_UNK file);

/* Write procedure of the read-only ov001 utility archive: it accepts no writes,
 * so it does nothing and just reports success. */
s32 Ov001_UtilityArchiveWrite(FSArchive *archive, void *buffer, s32 offset, s32 length);

/* Loads a file into memory: reads the whole file into a raw buffer and returns it,
 * or, for a compressed (.lz) file, allocates the decompressed buffer from the size
 * word at the head of the file and returns that, freeing the raw read.  *outSize
 * gets the size of the returned buffer; alignment is the caller's unless the buffer
 * must be freed with the compressed helper. */
void *Ov001_LoadFile(void *path, u32 *outSize, s32 alignment);

/* Release a file buffer handed out by Ov001_LoadFile: free the block on the ov001
 * heap (which clears the pointer) and return its slot to the utility state's file
 * ring queue.  Declared variadic, as the original is, to keep its stack frame. */
void Ov001_FreeFile(s32 block, ...);

/* Returns nonzero when the string `name` ends in the last `suffixLen` bytes of
 * `suffix` (both strings must be at least that long): the two tails are compared
 * byte for byte.  Used to spot the ".l" compressed-file suffix. */
s32 Ov001_FileHasSuffix(void *name, s32 suffix, s32 suffixLen);

/* Initializes the two ov001 sprite-object pools: allocates the pool array and,
 * for each pool, wires up its free-object queue and its allocation list, seeding
 * the list with the head and tail sentinels that bound the pool's 0x200-byte
 * block region in the sprite arena. */
void Ov001_InitSpritePools(void);

#pragma opt_propagation off
void func_ov001_0218a01c(void);
#pragma opt_propagation reset
/* Give a free sprite object of pool `pool` the first run of `size` 8-byte entry
 * slots that fits in its arena, searching from the low addresses when `fromHead`
 * is set and from the high ones otherwise; the object is linked into the pool's
 * address-ordered list.  A run that fits nowhere aborts the program.  Returns
 * the object, ready for its layout to be loaded. */
void *Ov001_AllocSpriteBlock(s32 pool, s32 size, s32 fromHead) {
    s32 Ov001_QueuePop(s32);
    s32 OS_DisableIrqMask(s32);
    void OS_EnableIrqMask(s32);
    void SystemHalt(void);
    void Ov001_ListInsertBefore(void *, void *);
    extern s32 gOv001SpritePools;

    Ov001SpriteBlock *block;
    Ov001SpriteBlock *cursor;
    s32 irqMask;

    block = (Ov001SpriteBlock *)Ov001_QueuePop(OV001_SPRITE_POOLS[pool].freeObjs);
    irqMask = OS_DisableIrqMask(1);
    if (fromHead) {
        cursor = &OV001_SPRITE_POOLS[pool].head;
        while (cursor != &OV001_SPRITE_POOLS[pool].tail) {
            Ov001SpriteBlock *next = cursor->next;
            u32 start = cursor->start + cursor->size * 8;
            if (start + size * 8 <= (u32)next->start) {
                block->start = start;
                Ov001_ListInsertBefore(next, block);
                break;
            }
            cursor = next;
        }
        if (cursor == &OV001_SPRITE_POOLS[pool].tail) {
            SystemHalt();
        }
    } else {
        cursor = &OV001_SPRITE_POOLS[pool].tail;
        while (cursor != &OV001_SPRITE_POOLS[pool].head) {
            Ov001SpriteBlock *prev = cursor->prev;
            u32 start = cursor->start - size * 8;
            if (start >= (u32)(prev->start + prev->size * 8)) {
                block->start = start;
                Ov001_ListInsertBefore(cursor, block);
                break;
            }
            cursor = prev;
        }
        if (cursor == &OV001_SPRITE_POOLS[pool].head) {
            SystemHalt();
        }
    }
    OS_EnableIrqMask(irqMask);
    block->size = size;
    return block;
}

/* Hides every OAM entry of a sprite-object block, unlinks the block from its
 * sprite pool's allocation list and returns it to that pool's queue of free
 * objects. */
void Ov001_DestroySprite(Ov001SpriteBlock *block) {
    s32 Ov001_QueuePush(s32, void *);
    void Ov001_ListRemove(void *);
    extern s32 gOv001SpritePools;
    u8 *entry;
    s32 i;
    s32 pool;

    pool = 0;
    i = 0;
    entry = (u8 *)block->start;
    if ((s32)block->size > 0) {
        do {
            i += 1;
            M2C_FIELD(entry, u32 *, 0) = (M2C_FIELD(entry, u32 *, 0) & SPRITE_ENTRY_ATTR_MASK) | SPRITE_ENTRY_HIDDEN;
            entry += 8;
        } while (i < (s32)block->size);
    }
    Ov001_ListRemove(block);
    if ((u32)block >= (u32)&OV001_SPRITE_POOLS[1]) {
        pool = 1;
    }
    Ov001_QueuePush(M2C_FIELD((pool * 0x228) + gOv001SpritePools, s32 *, 0x224), block);
}

/* Return the address of entry `index` (8 bytes each) in a sprite block's run. */
void *Ov001_GetSpriteObjEntry(Ov001SpriteBlock *block, s32 index) {
    return (void *)(block->start + index * 8);
}

/* Number of OAM entries in an allocated sprite-object block. */
u8 Ov001_GetSpriteEntryCount(Ov001SpriteBlock *block) {
    return block->size;
}

/* Sets the draw-mode attribute bits of a sprite object's entries: `flags` is the pair
 * of entry attribute bits to write (SPRITE_ENTRY_AFFINE / SPRITE_ENTRY_HIDDEN) and
 * `matrix` the rotation-scaling matrix index, written only into affine entries.
 * Entry `index` alone is changed, or every entry of the object when index is negative. */
void Ov001_SetSpriteEntryFlags(void *obj,s32 index,s32 flags,s32 matrix){
u32 (*entries)[2]=*(u32 (**)[2])((u8 *)obj+8);
u32 value;
if(index>=0){
if(flags!=SPRITE_ENTRY_AFFINE && flags!=SPRITE_ENTRY_AFFINE_DOUBLE){value=entries[index][0]&SPRITE_ENTRY_ATTR_MASK;value|=flags;entries[index][0]=value;}
else{value=entries[index][0]&SPRITE_ENTRY_ATTR_MASK;value|=flags;value|=matrix<<SPRITE_ENTRY_MATRIX_SHIFT;entries[index][0]=value;}
}else{
for(index=0;index<M2C_FIELD(obj,u8 *,12);index++){
if(flags!=SPRITE_ENTRY_AFFINE && flags!=SPRITE_ENTRY_AFFINE_DOUBLE){value=entries[index][0]&SPRITE_ENTRY_ATTR_MASK;value|=flags;}
else {value=entries[index][0]&SPRITE_ENTRY_ATTR_MASK;value|=flags;value|=matrix<<SPRITE_ENTRY_MATRIX_SHIFT;}
entries[index][0]=value;
}
}
}

#pragma push
#pragma opt_strength_reduction off
/* Set the OAM draw mode and palette bank of a sprite object's entries: entry
 * `index` alone when it is not negative, otherwise every entry of the object. */
void Ov001_SetSpriteAttrs(void *obj, s32 index, u32 objMode, u32 palette) {
 u8 *entries=M2C_FIELD(obj,u8**,8);
 s32 i;
 if(index>=0) {
  M2C_FIELD(entries+index*8,u32*,0)=(M2C_FIELD(entries+index*8,u32*,0)&~SPRITE_ENTRY_OBJ_MODE_MASK)|(objMode<<SPRITE_ENTRY_OBJ_MODE_SHIFT);
  M2C_FIELD(entries+index*8,u16*,4)=(M2C_FIELD(entries+index*8,u16*,4)&~SPRITE_ENTRY_PALETTE_MASK)|(palette<<SPRITE_ENTRY_PALETTE_SHIFT);
 } else {
  for(i=0;i<M2C_FIELD(obj,u8*,12);i++) {
   M2C_FIELD(entries+i*8,u32*,0)=(M2C_FIELD(entries+i*8,u32*,0)&~SPRITE_ENTRY_OBJ_MODE_MASK)|(objMode<<SPRITE_ENTRY_OBJ_MODE_SHIFT);
   M2C_FIELD(entries+i*8,u16*,4)=(M2C_FIELD(entries+i*8,u16*,4)&~SPRITE_ENTRY_PALETTE_MASK)|(palette<<SPRITE_ENTRY_PALETTE_SHIFT);
  }
 }
}
#pragma pop
