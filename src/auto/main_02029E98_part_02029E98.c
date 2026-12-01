/* Split from main_02029E98.c; original range 0x02029E98–0x0202A1D0. */
#include "common.h"
#include "exp_heap.h"
#include "fs.h"
#include "sound.h"
typedef struct HeapRange { u8 *start; u8 *end; } HeapRange;

/* Initialise a heap header: store its signature, region and attribute, start its
 * child list and link the heap into the list of the heap that contains it (the
 * global heap list, initialised on first use, when no heap contains it). */
M2C_UNK InitHeapHead(void *heap, s32 signature, s32 start, M2C_UNK end, s32 attribute) {
    M2C_UNK ListInit(void *, s32);
    M2C_UNK ListAppend(M2C_UNK, void *);
    M2C_UNK GetHeapParentList(void *);
    extern s32 gHeapListInitialized;
    extern u8 gHeapList[];
    struct HeapAttribute { u32 value:8; u32 rest:24; };

    M2C_FIELD(heap, s32 *, 0) = signature;
    M2C_FIELD(heap, s32 *, 0x18) = start;
    M2C_FIELD(heap, s32 *, 0x1C) = end;
    M2C_FIELD(heap, s32 *, 0x20) = 0;
    M2C_FIELD(heap, struct HeapAttribute *, 0x20).value = *(u16 *)&attribute;
    ListInit(heap + 0xC, 4);
    if (gHeapListInitialized == 0) {
        ListInit(gHeapList, 4);
        gHeapListInitialized = 1;
    }
    ListAppend(GetHeapParentList(heap), heap);
}

/* Unlink heap block `address` from its parent heap's child list, e.g. when the
 * heap (which is itself a block) is destroyed. */
M2C_UNK UnlinkHeap(void *address) {
    M2C_UNK GetHeapParentList(void *);
    M2C_UNK ListRemove(M2C_UNK, void *);

    ListRemove(GetHeapParentList(address), address);
}

/* Fill `range` with the payload range of heap block `block`: the payload starts
 * back from the block header by the offset encoded in its attribute word (bits
 * 8..14), and ends after the header plus the block's payload size. */
void GetBlockRange(void *range, void *block) {
    s32 payloadEnd = (s32)(block + HEAP_BLOCK_HEADER_SIZE);
    M2C_FIELD(range, s32 *, 0) = (s32)(block - (u16)(((s32)M2C_FIELD(block, u16 *, 2) >> 8) & 0x7F));
    M2C_FIELD(range, s32 *, 4) = M2C_FIELD(block, s32 *, 4) + payloadEnd;
}

/* Remove `block` from the doubly-linked block list anchored at `list` (head at
 * HEAP_LIST_HEAD, tail at HEAP_LIST_TAIL) and return its previous neighbour,
 * the position where a merged block is put back. */
void *UnlinkBlock(void *list, void *block) {
    void *next;
    void *prev;

    prev = M2C_FIELD(block, void **, HEAP_BLOCK_LINK_PREV);
    next = M2C_FIELD(block, void **, HEAP_BLOCK_LINK_NEXT);
    if (prev != NULL) {
        M2C_FIELD(prev, void **, HEAP_BLOCK_LINK_NEXT) = next;
    } else {
        M2C_FIELD(list, void **, HEAP_LIST_HEAD) = next;
    }
    if (next != NULL) {
        M2C_FIELD(next, void **, HEAP_BLOCK_LINK_PREV) = prev;
    } else {
        M2C_FIELD(list, void **, HEAP_LIST_TAIL) = prev;
    }
    return prev;
}

/* Insert `block` into the free/used block list anchored at `list` (head at
 * HEAP_LIST_HEAD, tail at HEAP_LIST_TAIL), directly after `after`; a NULL
 * `after` inserts at the head. Returns the block. */
void *InsertBlock(void *list, void *block, void *after) {
    void *next;

    M2C_FIELD(block, void **, HEAP_BLOCK_LINK_PREV) = after;
    if (after != NULL) {
        next = M2C_FIELD(after, void **, HEAP_BLOCK_LINK_NEXT);
        M2C_FIELD(after, void **, HEAP_BLOCK_LINK_NEXT) = block;
    } else {
        next = M2C_FIELD(list, void **, HEAP_LIST_HEAD);
        M2C_FIELD(list, void **, HEAP_LIST_HEAD) = block;
    }
    M2C_FIELD(block, void **, HEAP_BLOCK_LINK_NEXT) = next;
    if (next != NULL) {
        M2C_FIELD(next, void **, HEAP_BLOCK_LINK_PREV) = block;
    } else {
        M2C_FIELD(list, void **, HEAP_LIST_TAIL) = block;
    }
    return block;
}

/* Initialise the heap block whose header starts at area->start: set its signature,
 * clear its attribute word and list links, and store the payload size from the end
 * of the header up to area->end.  Returns the block. */
void *InitBlock(void *area, s16 signature) {
    void *block = M2C_FIELD(area, void **, 0);
    M2C_FIELD(block, s16 *, 0) = signature;
    M2C_FIELD(block, s16 *, 2) = 0;
    M2C_FIELD(block, s32 *, 4) = M2C_FIELD(area, s32 *, 4) - (s32)(block + 16);
    M2C_FIELD(block, void **, HEAP_BLOCK_LINK_PREV) = NULL;
    M2C_FIELD(block, void **, HEAP_BLOCK_LINK_NEXT) = NULL;
    return block;
}

/* Creates an expanded heap ('EXPH') over the memory from `heap` up to
 * `endAddress`: initialises the heap header, turns the whole area into one free
 * block and links that block at both ends of the heap's free list. */
void *CreateExpHeap(void *heap, u32 endAddress, s32 attribute) {
    void *InitBlock(void *, s16);
    s32 area[2];
    void *block;

    InitHeapHead(heap, HEAP_SIGNATURE_EXP, (s32)((u8 *)heap + 0x38), endAddress, attribute);
    M2C_FIELD(heap, s16 *, 0x34) = 0;
    M2C_FIELD(heap, u16 *, HEAP_FLAGS) = 0;
    M2C_FIELD(heap, u16 *, HEAP_FLAGS) &= ~1;
    area[0] = M2C_FIELD(heap, s32 *, HEAP_AREA_START);
    area[1] = M2C_FIELD(heap, s32 *, HEAP_AREA_END);
    block = InitBlock(area, HEAP_BLOCK_FREE);
    M2C_FIELD(heap, void **, HEAP_FREE_LIST) = block;
    M2C_FIELD(heap, void **, HEAP_FREE_LIST + 4) = block;
    M2C_FIELD(heap, s32 *, HEAP_USED_LIST) = 0;
    M2C_FIELD(heap, s32 *, HEAP_USED_LIST + 4) = 0;
    return heap;
}

/* Carves an allocation of `size` bytes at `address` out of the free heap block
 * `block`: unlinks the block, turns the free space in front of and behind the
 * allocation back into free blocks (absorbing a remainder too small to hold a
 * header), clears the payload when the heap asks for it, and links the new used
 * block in front of the heap's used-list anchor.  `fromTail` marks the block as
 * tail-allocated.  Returns the payload address. */
s32 AllocFromBlock(void *freeList, void *block, s32 address, s32 size, u16 fromTail) {
    void GetBlockRange(void *, void *);
    void *InitBlock(void *, s16);
    void *UnlinkBlock(void *, void *);
    void *InsertBlock(void *, void *, void *);
    M2C_UNK CpuFill(M2C_UNK, u32, s32);
    HeapRange front;
    HeapRange back;
    HeapRange used;
    void *node;
    void *usedBlock;
    s32 blockEnd;
    s32 blockHeader;
    s32 gap;
    s32 allocStart;
    u16 heapTag;

    GetBlockRange(&front, block);
    blockEnd = (s32)front.end;
    blockHeader = address - 0x10;
    front.end = (u8 *)blockHeader;
    back.end = (u8 *)blockEnd;
    back.start = (u8 *)(size + address);
    node = UnlinkBlock(freeList, block);
    if ((u32)(front.end - front.start) < 0x14U) {
        front.end = front.start;
    } else {
        node = InsertBlock(freeList, InitBlock(&front, HEAP_BLOCK_FREE), node);
    }
    if ((u32)(back.end - back.start) < 0x14U) {
        back.start = back.end;
    } else {
        node = InsertBlock(freeList, InitBlock(&back, HEAP_BLOCK_FREE), node);
    }
    gap = (s32)back.start - (s32)front.end;
    if ((u8)M2C_FIELD(freeList, s32 *, -4) & 1) {
        CpuFill(0, (u32)front.end, gap);
    }
    used.start = (u8 *)blockHeader;
    used.end = back.start;
    usedBlock = InitBlock(&used, HEAP_BLOCK_USED);
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) & ~HEAP_BLOCK_ATTR_FROM_TAIL);
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) | (u16)(fromTail << 15));
    allocStart = (s32)front.end;
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) & ~HEAP_BLOCK_ATTR_OFFSET);
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) | ((((u16)((u32)usedBlock - allocStart)) & 0x7F) << 8));
    heapTag = (u8)M2C_FIELD(freeList, u16 *, 0x10);
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) & ~HEAP_BLOCK_ATTR_TAG);
    M2C_FIELD(usedBlock, u16 *, 2) = (u16)(M2C_FIELD(usedBlock, u16 *, 2) | heapTag);
    InsertBlock((void *)((char *)freeList + 8), usedBlock, M2C_FIELD(freeList, s32 *, 0xC));
    return address;
}

s32 AllocFromExpHeapHead(void *arg0, s32 arg1, s32 arg2);

s32 AllocFromExpHeapTail(void *arg0, s32 arg1, s32 arg2);

/* Frees again a used-block range that was cut out of the heap at `range`
 * (the SDK's free-walk): unlinks the block that starts at range->start,
 * merges the free block in front of it when they are adjacent, and puts the
 * resulting free block back on `freeList`.  Returns 0 when what is left is
 * too small to be a block (16 bytes), 1 when a free block was inserted. */
s32 FreeBlockRange(void *freeList, HeapRange *range);

/* Create an expanded heap on the 4-byte-aligned range of `size` bytes starting
 * at `base`: NULL when the range is empty or smaller than the 0x4C-byte heap
 * header. */
void *CreateExpHeapInRange(u32 base, u32 size, s32 attribute);

/* Destroy the expanded heap at `heap` (NitroSDK DestroyExpHeap): unlink it from
 * the OS heap list; freeing its area is the caller's job. */
void DestroyExpHeap(void *heap);

/* Allocate `size` bytes with `alignment` from an expanded heap: round the size up
 * to a 4-byte multiple, then take the block from the front of the heap for a
 * non-negative alignment or from the rear for a negative one. */
s32 AllocFromExpHeap(void *heap, s32 size, s32 alignment);

/* Free the used block `block` of expanded heap `heap`: derive its range, unlink
 * it from the used list and merge the range back into the free list. */
void FreeExpHeapBlock(s32 heap, s32 block);

#pragma opt_propagation off
/* Set the heap's allocation flag (HEAP_FLAGS bit 0: allocate from the smallest
 * free block) from the low bit of `flags` and return the bit's old value. */
s32 SetHeapFlags(void *heap, u32 flags);
#pragma opt_propagation reset
/* Initialise a frame heap ('FRMH') over the memory the caller hands in: set up its
 * heap header, then point the frame's head and tail at the start and end of its
 * area and clear its recorded-state list. */
void *InitFrameHeapArea(void *heap, M2C_UNK endAddress, s32 attribute);

/* Frame-heap allocation from the front: align the heap's head pointer up to
 * `alignment`, fail when the block would run past the heap's tail (returns NULL),
 * zero-fill the newly claimed bytes when the heap asks for it, and advance the
 * head.  Returns the aligned payload address. */
void *AllocFromFrameHeapHead(void *heap, s32 size, s32 alignment);

/* Frame-heap allocation from the tail: lower the heap's tail by `size`, rounded
 * down to `alignment`; fail when that would cross the heap's head (returns 0),
 * zero-fill the newly claimed bytes when the heap asks for it, and store the new
 * tail.  Returns the aligned payload address. */
u32 AllocFromFrameHeapTail(void *heapPtr, s32 size, s32 alignment);

/* Free everything the frame heap allocated from its head: point the frame's head
 * back at the start of the heap's area and clear its recorded-state list. */
void FreeFrameHeapToHead(void *heap);

/* Free everything the frame heap allocated from its tail: point the heap's tail
 * at the end of its area and move the saved tail of every recorded state there
 * too. */
void FreeFrameHeapToTail(void *heap);

/* Create a frame heap ('FRMH') in the caller's buffer of `size` bytes that starts
 * at `startAddress`: both ends are aligned to 4 bytes and the buffer must hold the
 * heap header (FRAME_HEAP_DATA bytes).  Returns the heap, or NULL when the buffer
 * is too small. */
void *CreateFrameHeap(u32 startAddress, u32 size, s32 attribute);

/* Destroy the frame heap at `heap` by unlinking it from the heap that contains
 * it (as a block of its parent heap). */
void DestroyFrameHeap(void *heap);

/* Allocate `size` bytes from the frame heap of the sound heap `heap`: round the
 * size up to 4 bytes (a zero size still claims one byte) and allocate with
 * `alignment` from the front, or from the tail when the alignment is negative
 * (the tail allocation takes its absolute value). */
void Sound_HeapAlloc(void *heap, s32 size, s32 alignment);

/* Free what has been allocated from the frame heap `heap`: from the frame's head,
 * from its tail, or both, by the FRAME_HEAP_FREE_TO_* bits of `mode`. */
void FreeToFrameHeap(void *heap, s32 mode);

#pragma opt_propagation off
/* Largest block a frame heap can still allocate with the given alignment: round
 * the frame head up to the alignment and return the bytes left before the tail,
 * or 0 when the tail is already below it. */
s32 GetAllocatableSizeForFrameHeap(void *heap, M2C_UNK alignment);
#pragma opt_propagation reset
/* Records a frame-heap state tagged `tag`: allocates a state node from the heap,
 * saves the heap's current head and tail in it, pushes it on the heap's state
 * list and returns 1, or 0 when the node cannot be allocated. */
s32 RecordFrameHeapState(void *heap, s32 tag);

/* Restore the frame heap to a recorded state: find the saved-state node whose tag
 * is `tag` (the newest node when tag is 0) and put back the frame head and tail
 * it recorded, dropping that node and every newer one.  Returns 0 when no node
 * matches. */
s32 UnrecordFrameHeapState(void *heap, s32 tag);

/* True when `header` starts with a NARC archive header: the "NARC" magic, the
 * little-endian byte-order mark and version 0x0100. */
s32 IsValidNarcHeader(void *header);

/* Initialise a NARC archive handle from its loaded image: check the NARC
 * header, find the file-allocation (BTAF), file-name (BTNF) and image (GMIF)
 * blocks, register the handle under `name` and give it the block layout the
 * file lookups use. Returns 0 on a bad archive or a failed registration. */
s32 InitNarcArchive(void *archive, M2C_UNK name, void *data);

/* Close the archive handle `archive`: shut the archive's file down and, when
 * that succeeded, release the archive's registered name.  Returns 0 when the
 * archive's file could not be closed. */
s32 CloseArchive(FSArchive *archive);

/* Sets the sound driver up once: shorts out if it is already up, initializes the
 * sound command queue, installs the handlers that reset the driver's channels,
 * then starts the voice allocator and the streamed sound state.  The driver's id
 * (-1 = none) and state are left at their start values. */
void InitSoundDriver(void);

/* One frame of the sound driver, run by the main loop: apply every command the
 * ARM7 has finished, start and update the voices, streamed voice volumes and
 * player channels, then flush the commands queued here to the ARM7. */
void Sound_UpdateDriver(void);

void Sound_StopAllChannels(void);

/* Sound driver's silence handler (SOUND_INIT_SILENCE): silence the streamed
 * voice by clearing and restarting its sample buffers. */
void Sound_SilenceStream(void);

/* Reserve the hardware channels in `channelMask` for the game: succeed trivially
 * when none are asked for, fail when any is already reserved, otherwise tell the
 * sound driver (its ARM7 side) to reserve them and record the mask as reserved. */
s32 Sound_ReserveChannels(s32 channelMask);

/* Release the hardware channels in `channelMask` (and, on ARM7, tell the sound
 * driver to stop holding them), then clear them from the reserved mask. */
void Sound_ReleaseChannels(s32 channelMask);

/* Clear the voice channels in `channelMask` from the voice mask
 * (gSoundChannelMasks word 0) once the streaming voice has been stopped. */
void Sound_ClearVoiceChannels(s32 channelMask);

#pragma push
#pragma opt_common_subs off
/* Hand out the first free hardware channel (the lowest clear bit of the
 * allocated-channel mask), mark it allocated and return its index, or -1 when
 * none of the eight channels is free. */
s32 Sound_AllocChannel(void);
#pragma pop
/* Release a hardware channel handed out by Sound_AllocChannel: clear its bit in
 * the allocated-channel mask. */
void Sound_FreeChannel(s32 channel);

/* Clear the sound driver's channel masks when it starts: no voice is running, no
 * hardware channel is allocated and none is reserved by the sound library. */
void Sound_ResetChannelMasks(void);

/* Set the mix volume (0..SOUND_VOLUME_MAX) of sound channel `channel`, in its
 * entry of the per-channel mix-volume table. */
void Sound_SetChannelMixVolume(s32 channel, s8 volume);

/* Store the SOUND_CHANNEL_VOICE_LIMIT word of sound `channel`: how many voices,
 * and so how many sequence-player heaps, the channel accepts. */
void Sound_SetChannelVoiceLimit(s32 channel, s32 voiceLimit);

/* Store the volume of sound channel `channel` from its archive channel record. */
void Sound_SetChannelBaseVolume(s32 channel, s32 volume);

/* Allocates one of a channel's preallocated sequence-player heaps: a sound data
 * block of heapSize usable bytes plus its node header, holding a heap that the
 * channel's sequence players claim through Sound_LinkVoiceChannel.  The node
 * waits on the channel's sequence list until a player takes it.  Returns 0 when
 * the block or the heap inside it cannot be created. */
s32 Sound_CreateChannelHeap(s32 channel, void *soundPlayer, s32 heapSize);

/* Fade the driver voice attached to sound player `player` out over `fadeLength`
 * frames (0 releases it at once); a player with no voice is left alone. */
void Sound_FadeOutPlayerVoice(void *volatile *player, s32 fadeLength);

/* Fade every active driver voice out over `fadeLength` frames; 0 releases the
 * voices at once. */
void Sound_FadeOutAllVoices(s32 fadeLength);

/* Clear a sound player's attached driver voice pointer (SOUND_PLAYER_VOICE):
 * the player starts out with no voice. */
void Sound_ClearPlayerVoice(s32 *playerVoice);

/* Detach the driver voice currently attached to sound `player`: clear the
 * voice's owner pointer (SOUND_VOICE_PLAYER) and the player's
 * SOUND_PLAYER_VOICE, leaving the voice to be reused.  A player with no voice
 * is left alone. */
void Sound_DetachPlayerVoice(void *volatile *player);

/* Set the expression level (the second volume level, 0..127) of the driver voice
 * attached to a sound player; nothing happens while the player has no voice. */
void Sound_SetVoiceExpression(void *player, s8 expression);

/* Set the volume level (0..127) of the driver voice attached to a sound player;
 * nothing happens while the player has no voice. */
void Sound_SetVoiceVolume(void *player, s8 volume);

#pragma push
#pragma optimizewithasm off
#pragma peephole off
/* Fade the volume of the sound held by the `player` handle to `volume` (0..0x7F)
 * over `frames` frames.  A detached handle, or a voice that is already fading
 * out, is left alone; the fade envelope works in Q8.8, so the volume is scaled
 * up by 8 bits before it is handed over. */
void Sound_StartPlayerVolumeFade(void * volatile *player, s32 volume, s32 frames);
#pragma pop
/* Set the stereo pan of the voice attached to `player` on its hardware channel
 * (ARM7 sound command 6, parameter 4); a detached handle is left alone. */
void Sound_SetChannelPan(void * volatile *player, s32 pan);

/* Hand channel `level` to the voice attached to `player`, run in over `duration`
 * frames (ARM7 sound command 8); a detached handle is left alone. */
void Sound_SetPlayerChannelLevel(void *player, s32 level, s32 duration);

/* Move the voice attached to `player` to pitch `value` over `duration` frames
 * (ARM7 player parameter 0xC); a detached handle is left alone. */
void Sound_SetPlayerPitch(void *player, s32 value, s32 duration);

/* Set the stereo pan of the voice attached to `player` (ARM7 player parameter 9):
 * `value` is passed through (0xFFFF keeps the current volume) and `pan` is the
 * new position; a detached handle is left alone. */
void Sound_SetPlayerPan(void *player, s32 value, s32 pan);

#pragma opt_common_subs off
/* Record on the player that it plays sequence `sequenceId`, so the player's
 * restart callback can find the sequence again.  A detached player (a NULL
 * handle) is left alone. */
void Sound_SetSequenceSource(void **player, s32 sequenceId);
#pragma opt_common_subs reset
/* Record on the player that it plays sound entry `entryIndex` of sound archive
 * `archiveId`, so the player's restart callback can find the sound again.  A
 * detached player (a NULL handle) is left alone. */
void Sound_SetSoundSource(void **owner, s16 archiveId, s16 entryIndex);

