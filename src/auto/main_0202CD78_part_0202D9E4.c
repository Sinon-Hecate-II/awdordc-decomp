/* Split from main_0202CD78.c; original range 0x0202D9E4–0x0202DAF4. */
#include "common.h"
#include "sound.h"

/* Load and cache sound sequence-archive file `fileId`: if it is already loaded
 * return that block, otherwise read it from `pool` with the sequence free
 * callback and, when `create` is set, record the loaded block.  Returns the
 * block, or 0 on failure. */
s32 LoadSoundSequenceArchiveFile(s32 fileId, s32 pool, s32 create);

/* Loads the sound-archive bank file `fileId` into a fresh block of `pool` unless
 * it is already loaded, and records it in the archive's file table when `create`
 * is set; returns the loaded bank archive, or 0 when it could not be loaded. */
s32 LoadSoundBankArchiveFile(M2C_UNK fileId, s32 pool, s32 create);

/* Load wave archive `fileId` from block pool `pool`: read it into a new block
 * (freed by FreeWaveArchiveFile and owned by the current archive when `cache` is
 * set) and, if `cache` is set, register the block in the archive's file table.
 * Returns the block, or the cached block when it was already loaded. */
s32 LoadWaveArchiveFile(s32 fileId, s32 pool, s32 cache);

#pragma opt_common_subs off
/* Loads the wave archive `fileId` whose own file carries its entry table, unless it
 * is already cached.  The file's header sizes the two tables the block keeps: a
 * table of per-entry data pointers (cleared so the entries load lazily) followed by
 * the entry-offset table copied out of the file.  The block is freed by
 * FreeWaveArchiveEntryTableBlock and, when `cache` is set, owned by and registered with the current
 * archive.  Returns the block, or 0 when it could not be loaded. */
M2C_UNK *LoadWaveArchiveFileWithEntryTable(s32 fileId, s32 pool, s32 cache);
#pragma opt_common_subs reset
/* Clear, in the archive `owner`'s loaded-file table, the cache slot for `fileId`
 * when the block being released is the one it holds.  The table is read through the
 * current-archive global, so the owner is installed around the lookup and the
 * previous archive put back afterwards; interrupts are masked meanwhile. */
s32 Sound_UntrackArchiveFile(s32 block, s32 owner, s32 fileId);

/* Free a loaded sequence archive block (`size` bytes, file `fileId` of the
 * `owner` archive): clear the block's cache slot in the owner's loaded-file
 * table and tell the ARM7 to release its memory. */
void FreeSequenceArchiveFile(s32 block, s32 size, s32 owner, s32 fileId);

/* Free a loaded bank archive block: untrack it from `owner`'s loaded-file table
 * (file `fileId`), tell the ARM7 to release its `size` bytes and drop the sound
 * slots that still point into the block. */
void FreeBankArchiveFile(s32 block, s32 size, s32 owner, s32 fileId);

/* Release the loaded wave archive block at `block` (`size` bytes, `fileId` in
 * `owner` archive): clear the block's cache slot in the owner's loaded-file
 * table, tell the ARM7 the wave-archive data is freed and clear the block's
 * link-slot chain. */
void FreeWaveArchiveFile(s32 block, s32 size, M2C_UNK owner, M2C_UNK fileId);

/* Free a wave-archive data block loaded together with its entry table: untrack
 * it from the owner archive's file table and clear the link slots pointing into
 * it.  The block's own memory belongs to the sound heap's block list, so the
 * payload size is unused here. */
void FreeWaveArchiveEntryTableBlock(s32 dataBlock, s32 size, s32 owner, s32 fileId);

/* Free a wave-archive entry block: clear its packed-table slot when the table
   still points at this block, then release the block back to the ARM7 sound heap. */
void FreeWaveArchiveEntry(s32 block, s32 size, M2C_UNK archive, M2C_UNK entryIndex);

/* LoadWaveArchiveEntry: give entry `entryIndex` of the wave archive its own
 * buffer, reading that entry's slice of archive file `fileId` into a block from
 * `pool` and recording the pointer in the table.  Returns 1 when the entry is
 * already loaded or was loaded now, 0 when it could not be. */
s32 LoadWaveArchiveEntry(s32 archive, u16 entryIndex, s32 fileId, s32 pool);

/* Load every entry of the wave archive that the sound bank's packed entry table
   references for archive slot `archiveSlot`: for each type-1 record whose wave
   archive slot matches, load that entry (from file `waveFileId`) into `archive`.
   Returns 0 when a load fails, 1 when all are loaded. */
s32 LoadBankWaveArchiveEntries(s32 archive,s32 bankTable,s32 archiveSlot,s32 waveFileId,s32 pool);

/* Initialise the 32 sound channels from the current sound archive's channel
 * table: store each channel's record values, then preallocate its sequence heaps
 * from `pool`.  Returns 0 if a heap cannot be allocated. */
s32 Sound_InitArchiveChannels(s32 pool);

/* Play sequence `sequenceId` of the current sound archive on `player`, with the
 * channel, bank and priority its own sequence record carries. */
s32 Sound_PlaySequenceRecord(M2C_UNK player, s32 sequenceId);

/* Play sequence `sequenceId` of the current sound archive on `player`: a
 * negative channel, bank or priority takes the sequence record's own value. */
s32 Sound_PlaySequence(s32 player, s32 channel, s32 bankId, s32 priority, s32 sequenceId);

/* Play entry `entryIndex` of sequence archive `archiveId` on `player`, using the
 * channel, bank and priority the entry itself carries.  Returns 0 when the
 * archive record, the loaded archive or the entry cannot be found. */
s32 Sound_PlaySequenceArchiveEntry(s32 player, s32 archiveId, s32 entryIndex);

/* Play entry `entryIndex` of the loaded sound archive `archiveId` on `player`: a
 * negative channel, bank or priority takes the entry's own value.  Returns 0 when
 * the archive record, the loaded archive or the entry cannot be found. */
s32 Sound_PlayArchiveEntry(s32 player,s32 channel,s32 bankId,s32 priority,s32 archiveId,s32 entryIndex);

/* Plays sequence `sequenceId` of the current sound archive on `player`: takes a
 * voice for `channel` at `priority`, links it to the channel, loads the entry's
 * bank and the sequence archive, starts the voice on the archive's data block,
 * applies the entry's volume and pan, and records the sequence as the player's
 * sound source.  Returns 1, or 0 when a voice or a resource cannot be taken. */
s32 Sound_PlaySequenceById(s32 player, s32 channel, s32 bankId, s32 priority,
                           void *record, s32 sequenceId);

/* Plays entry `entry` of the loaded sound archive `archive` on `player`: takes a
 * voice for player channel `channel` at `priority` (a priority below the voice's
 * own is refused), loads sound bank `bankId` into it, starts the voice on the
 * archive's sequence data, applies the entry's volume and pan, and records the
 * sound (archive id + entry index) on the player so its restart callback can
 * find it again.  Returns 1, or 0 when no voice or no bank could be taken. */
s32 Sound_PlaySequenceEntry(s32 player, s32 channel, s32 bankId, s32 priority,
                            void *entry, s32 archive, s32 archiveId, s32 entryIndex);

#pragma opt_strength_reduction off
/* Bring the sound worker up: mark it ready, put the request nodes on the free
 * list, start the decode lock, initialise the four player slots and create the
 * worker task.  When the worker already exists, only refresh the slots. */
void Sound_StartWorker(M2C_UNK taskPriority, M2C_UNK heap);
#pragma opt_strength_reduction reset
s32 InitSoundPlayerSlots(s32 heap);

/* Start sound `soundId` of the current sound archive on the player `handle`: look
 * the sound up in the sound table and start it on a player slot with the record's
 * own priority, for `lengthMs` (0 = play to the end).  Returns 0 when the sound is
 * not in the archive, else the result of Sound_StartPlayer. */
s32 Sound_StartArchiveRecord(s32 handle,s32 soundId,s32 lengthMs);

/* Mark the sound player held by the handle variable at `handle` as waiting for
 * its first segment (SOUND_HANDLE_BIT_PENDING); an empty handle is left alone.
 * Returns the player's new flags. */
s32 Sound_SetPlayerPending(s32 handle);

/* Start the sound `soundId` of the current sound archive on the player the
 * handle variable at `handle` names, for `lengthMs` (0 = play to the end), then
 * mark the player as waiting for its first segment.  Returns 0 when the sound is
 * not in the archive, else 1. */
s32 Sound_StartArchiveSound(s32 handle, s32 soundId, s32 lengthMs);

/* Fade the sound player named by the handle variable at `handle` out over `frames`
 * frames; nothing happens when the handle is empty. */
void Sound_FadeOutPlayerHandle(volatile s32 *handle, s32 frames);

void Sound_StartHandleFade(void *volatile *a,s32 b);

/* Set the volume of a sound player's voice from a level index: map the level
 * through gSoundVoiceVolumeTable and hand the note's channel its new level. */
void Sound_SetVoiceVolumeFromLevel(volatile s32 *player,s32 note,s32 level);

/* Empty a sound-player handle variable so it refers to no player. */
void Sound_ResetPlayerHandle(s32 *handle);

/* Detach the caller's handle variable from the sound player it owns: clear the
 * player's owner back-pointer and the handle, leaving the player slot itself. */
void Sound_ClearPlayerHandle(void **handle);

#pragma opt_instruction_scheduling off
/* Visit the four 0x174-byte player slots. Stop a slot with no assigned channels, start pending channels, advance the fade at +0xe8, then update hardware volume when the combined attenuation changes. Flag bit 3 requests stop after fade completion.
 * Unlinked C draft: canonical global addresses confirmed by original relocations;
 * exact instruction generation is still under review. */
void Sound_UpdatePlayerChannels(void) {
    void Sound_StartPlayerChannels(void *);
    void Sound_SetPlayerVolume(void *, s32);
    void Sound_StopPlayer(void *);
    s32 GetFadeValue(void *);
    void AdvanceFade(void *);
    s32 IsFadeDone(void *);
    extern u8 gSoundPlayerSlots[];
    extern s16 gSoundVoiceVolumeTable[];
    s32 slotIndex;
    s16 baseVolume;
    s32 newVolume;
    u8 *slot = gSoundPlayerSlots;
    slotIndex = 0;
    do {
        u32 flags = M2C_FIELD(slot, u32 *, 0x110);
        if (flags & 1) {
            if (!M2C_FIELD(slot, s32 *, 0x114)) {
                Sound_StopPlayer(slot);
            } else {
                if ((flags & 4) && M2C_FIELD(slot, s32 *, 0x118)) {
                    Sound_StartPlayerChannels(slot);
                    M2C_FIELD(slot, u32 *, 0x110) = (M2C_FIELD(slot, u32 *, 0x110) | 2) & ~4u;
                }
                if (M2C_FIELD(slot, u32 *, 0x110) & 2) {
                    AdvanceFade(slot + 0xe8);
                    baseVolume = gSoundVoiceVolumeTable[M2C_FIELD(slot, s32 *, 0x154)];
                    newVolume = gSoundVoiceVolumeTable[M2C_FIELD(slot, s32 *, 0x158)]
                              + (gSoundVoiceVolumeTable[GetFadeValue(slot + 0xe8) >> 8] + baseVolume);
                    if (newVolume != M2C_FIELD(slot, s32 *, 0x15c)) {
                        Sound_SetPlayerVolume(slot, newVolume);
                        M2C_FIELD(slot, s32 *, 0x15c) = newVolume;
                    }
                    if ((M2C_FIELD(slot, u32 *, 0x110) & 8) && IsFadeDone(slot + 0xe8))
                        Sound_StopPlayer(slot);
                }
            }
        }
        slotIndex++;
        slot += 0x174;
    } while (slotIndex < 4);
}
#pragma opt_instruction_scheduling reset
/* Takes the sound player slot at slotIndex for the caller, storing it in *handle
 * (after detaching whatever slot that handle held). The slot is usable only when
 * it has sample data; when it is already active, the sound in it is stopped and
 * replaced unless its priority is above `priority`. Marks the slot active and
 * records its new priority. Returns the slot, or 0 when it cannot be taken. */
void *Sound_AcquirePlayer(void **handle,s32 slotIndex,s32 priority);

/* Release the sound player `player`: detach the caller's handle variable it still
 * owns, clear the player's active, playing and waiting (pending) flags, and leave
 * the slot free for Sound_AcquirePlayer to hand out again. */
void Sound_ReleasePlayer(void *player);

