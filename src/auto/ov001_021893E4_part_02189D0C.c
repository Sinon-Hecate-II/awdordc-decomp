/* Split from ov001_021893E4.c; original range 0x02189D0C–0x0218A01C. */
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
s32 Ov001_UtilityArchiveCommand(s32 request, s32 command) {
    void CARD_LockRom(u16);
    void CARD_UnlockRom(u16);
    extern void *gOv001UtilityState;

    switch (command) {
    case FS_EVENT_REQUEST:
        CARD_LockRom(M2C_FIELD(gOv001UtilityState, u16 *, UTILITY_LOCK_ID));
        return 0;
    case FS_EVENT_IDLE:
        CARD_UnlockRom(M2C_FIELD(gOv001UtilityState, u16 *, UTILITY_LOCK_ID));
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

void Ov001_UtilityArchiveReadDone(M2C_UNK arg0);

/* The ov001 utility archive's read procedure: start an asynchronous card read of
 * `length` bytes from `offset`, relative to the archive image, into `buffer`, and
 * report the request as still in progress (6) until the done callback runs. */
s32 Ov001_UtilityArchiveRead(void *archive, s32 buffer, s32 offset, s32 length) {
    void StartCardArchiveRead(s32, s32, s32, s32, s32, void *, s32);
    StartCardArchiveRead(-1, offset + M2C_FIELD(archive, s32 *, 0x28), buffer, length, (s32)Ov001_UtilityArchiveReadDone, archive, 1);
    return 6;
}

/* Completion callback of an ov001 utility-archive read: report the transfer as
 * successful to the file's operation completion. */
void Ov001_UtilityArchiveReadDone(M2C_UNK file) {
    M2C_UNK FileOperationCompleted(M2C_UNK, M2C_UNK);
    FileOperationCompleted(file, 0);
}

/* Write procedure of the read-only ov001 utility archive: it accepts no writes,
 * so it does nothing and just reports success. */
s32 Ov001_UtilityArchiveWrite(FSArchive *archive, void *buffer, s32 offset, s32 length) {
    return 1;
}

/* Loads a file into memory: reads the whole file into a raw buffer and returns it,
 * or, for a compressed (.lz) file, allocates the decompressed buffer from the size
 * word at the head of the file and returns that, freeing the raw read.  *outSize
 * gets the size of the returned buffer; alignment is the caller's unless the buffer
 * must be freed with the compressed helper. */
void *Ov001_LoadFile(void *path, u32 *outSize, s32 alignment) {
s32 Ov001_QueuePop(s32);
void InitFileRequest(void *);
s32 OpenFileRequest(void *, void *);
void SystemHalt(void);
void FileRead(void *, void *, s32);
void CloseFileRequest(void *);
void Ov001_DecompressBuffer(void *, void *);
void Ov001_FreeAlloc(void *);
s32 Ov001_Alloc(s32, s32);
extern void *gOv001UtilityState;
extern s32 gOv001CompressedFileSuffix;
void *raw;
u32 request[18];
u32 size;
s32 align;
void *out;
Ov001_QueuePop(M2C_FIELD(gOv001UtilityState, s32 *, 0x84));
InitFileRequest(request); if (!OpenFileRequest(request, path)) SystemHalt();
size = request[10] - request[9]; if (outSize) *outSize = size;
if (Ov001_FileHasSuffix(path, (s32)&gOv001CompressedFileSuffix, 2)) align = -4; else align = alignment;
raw = (void *)Ov001_Alloc(size, align);
FileRead(request, raw, size); CloseFileRequest(request);
if (align > 0) return raw;
size = *(u32 *)raw >> 8; if (outSize) *outSize = size;
out = (void *)Ov001_Alloc(size, alignment); Ov001_DecompressBuffer(raw, out); Ov001_FreeAlloc(&raw); return out;
}

/* Release a file buffer handed out by Ov001_LoadFile: free the block on the ov001
 * heap (which clears the pointer) and return its slot to the utility state's file
 * ring queue.  Declared variadic, as the original is, to keep its stack frame. */
void Ov001_FreeFile(s32 block, ...) {
    M2C_UNK Ov001_QueuePush(s32, void *);
    void Ov001_FreeAlloc(void *);
    extern void *gOv001UtilityState;

    Ov001_FreeAlloc(&block);
    Ov001_QueuePush(M2C_FIELD(gOv001UtilityState, s32 *, UTILITY_FILE_QUEUE), (void *)block);
}

/* Returns nonzero when the string `name` ends in the last `suffixLen` bytes of
 * `suffix` (both strings must be at least that long): the two tails are compared
 * byte for byte.  Used to spot the ".l" compressed-file suffix. */
s32 Ov001_FileHasSuffix(void *name, s32 suffix, s32 suffixLen) {
    s32 StringLength(void *);
    s32 ByteCompareN(void *, void *, s32);
    s32 nameLen;
    s32 suffixLength;

    nameLen = StringLength(name);
    suffixLength = StringLength(suffix);
    if (nameLen < suffixLen || suffixLength < suffixLen) {
        return 0;
    }
    if (ByteCompareN(name + (nameLen - suffixLen), suffix + (suffixLength - suffixLen), suffixLen) == 0) {
        return 1;
    }
    return 0;
}

/* Initializes the two ov001 sprite-object pools: allocates the pool array and,
 * for each pool, wires up its free-object queue and its allocation list, seeding
 * the list with the head and tail sentinels that bound the pool's 0x200-byte
 * block region in the sprite arena. */
void Ov001_InitSpritePools(void) {
    s32 Ov001_QueueCreateFromRange(s32, s32, s32);
    s32 Ov001_Alloc(s32, s32);
    s32 Ov001_ListCreate(void);
    void Ov001_ListPushBack(s32, void *);
    void Ov001_ListPushFront(s32, void *);
    s32 Ov001_SpriteObjAddr(s32, s32);
    extern s32 gOv001SpritePools;
    s32 i;
    Ov001SpritePool *p;

    gOv001SpritePools = Ov001_Alloc(sizeof(Ov001SpritePool) * OV001_SPRITE_POOL_COUNT, 4);
    for (i = 0; i < OV001_SPRITE_POOL_COUNT; i++) {
        /* 0x20 free-object slots of 0x10 bytes each fill the pool's first 0x200 bytes. */
        OV001_SPRITE_POOLS[i].freeObjs = Ov001_QueueCreateFromRange(0x20, (s32)&OV001_SPRITE_POOLS[i], 0x10);
        OV001_SPRITE_POOLS[i].list = Ov001_ListCreate();
        OV001_SPRITE_POOLS[i].head.start = Ov001_SpriteObjAddr(i, 0x40);
        OV001_SPRITE_POOLS[i].tail.start = Ov001_SpriteObjAddr(i, 0x7f) + 8;
        p = &OV001_SPRITE_POOLS[i];
        Ov001_ListPushFront(p->list, &p->head);
        p = &OV001_SPRITE_POOLS[i];
        Ov001_ListPushBack(p->list, &p->tail);
    }
}

#pragma opt_propagation off
void func_ov001_0218a01c(void);
#pragma opt_propagation reset
/* Give a free sprite object of pool `pool` the first run of `size` 8-byte entry
 * slots that fits in its arena, searching from the low addresses when `fromHead`
 * is set and from the high ones otherwise; the object is linked into the pool's
 * address-ordered list.  A run that fits nowhere aborts the program.  Returns
 * the object, ready for its layout to be loaded. */
void *Ov001_AllocSpriteBlock(s32 pool, s32 size, s32 fromHead);

/* Hides every OAM entry of a sprite-object block, unlinks the block from its
 * sprite pool's allocation list and returns it to that pool's queue of free
 * objects. */
void Ov001_DestroySprite(Ov001SpriteBlock *block);

/* Return the address of entry `index` (8 bytes each) in a sprite block's run. */
void *Ov001_GetSpriteObjEntry(Ov001SpriteBlock *block, s32 index);

/* Number of OAM entries in an allocated sprite-object block. */
u8 Ov001_GetSpriteEntryCount(Ov001SpriteBlock *block);

/* Sets the draw-mode attribute bits of a sprite object's entries: `flags` is the pair
 * of entry attribute bits to write (SPRITE_ENTRY_AFFINE / SPRITE_ENTRY_HIDDEN) and
 * `matrix` the rotation-scaling matrix index, written only into affine entries.
 * Entry `index` alone is changed, or every entry of the object when index is negative. */
void Ov001_SetSpriteEntryFlags(void *obj,s32 index,s32 flags,s32 matrix);

#pragma push
#pragma opt_strength_reduction off
/* Set the OAM draw mode and palette bank of a sprite object's entries: entry
 * `index` alone when it is not negative, otherwise every entry of the object. */
void Ov001_SetSpriteAttrs(void *obj, s32 index, u32 objMode, u32 palette);
#pragma pop
