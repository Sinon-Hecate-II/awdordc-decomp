/* Split from main_0202AE00.c; original range 0x0202B83C–0x0202BC7C. */
#include "common.h"
#include "sound.h"
void Sound_RecycleVoice();
typedef struct { u32 words[2]; } Unk02BDFileRange;
typedef struct { s32 pad[3]; s32 buffer0, buffer1, size, unk18, state, unk20, channel0, channel1, channel; } AudioBufferState;
extern s32 gSoundChannelSampleState[];
extern s32 gSoundSegmentOffsets[16];
void Sound_UnlinkPlayingVoice(void *);

/* Resets the sound driver's voices and channels: both voice lists are cleared
 * and all 16 voices parked on the free list, then each of the 32 channels gets
 * an empty voice list and sequence list, a voice limit of 1 and full volume. */
void Sound_InitVoices(void);

/* Per-frame driver voice update (Sound_UpdateDriver): start each pending voice once
 * its start command has been processed by the ARM7, drop voices whose hardware
 * channel the ARM7 no longer reports, fold the channel, voice and envelope levels
 * into each voice's channel volume and release the voices whose fade-out ended. */
void Sound_UpdateVoices(void);

/* Gives a player a driver voice on one of its channels: detaches the voice the
 * player already holds, frees the channel's lowest-priority voice when the
 * channel is full and the request's priority allows it, allocates a voice of
 * that priority, inserts it into the channel's priority-ordered list and links
 * it to the player.  Returns the voice, or NULL when the channel is full of
 * higher-priority voices or no voice can be taken. */
void *Sound_AcquireVoice(void *player, s32 channel, s32 priority);

/* Free a voice: alias for Sound_RecycleVoice, returning it to the free list. */
void Sound_FreeVoice(void *voice);

/* Start voice `voice` on its hardware channel: stop the channel, send it its
 * stored parameter, reset the voice's envelope, then mark it keyed on with the
 * ARM7 command counter its start command was queued at. */
void Sound_StartSequence(void *voice);

/* Release `voice`, fading its volume envelope to silence over `fadeLength` ticks
 * first; a length of 0 releases it immediately.  The voice's priority is dropped
 * so a new sound can take its channel, and it is marked playing so the per-frame
 * voice update releases it once the fade ends.  An idle voice is left alone. */
void Sound_FadeOutVoice(void *voice, s32 fadeLength);

/* Take the first preallocated sequence-player heap off `channel`'s list and give
 * it to `voice`: the voice records the heap at SOUND_VOICE_HEAP and the heap
 * node its owner, then the heap's blocks are cleared and the heap is returned.
 * Returns NULL when the channel has no heap left. */
void *Sound_LinkVoiceChannel(s32 channel,void *voice);

/* Reinitialise a driver voice for a fresh start: clear its started, stop-pending
 * and volume fields and ramp its volume envelope to full (0x7F00) in one tick, so
 * the voice comes back at full volume. */
void Sound_ResetVoice(void *voice);

/* Insert `voice` into a channel's voice list just before the first voice of
 * higher priority, keeping the list sorted by SOUND_VOICE_PRIORITY (lower
 * priority first, equal priorities after one another), and link the voice to
 * the channel that owns the list. */
M2C_UNK Sound_InsertChannelVoice(M2C_UNK *list,void *voice);

/* Insert `voice` into the active-voice list just before the first voice of
 * higher priority, keeping the list sorted by SOUND_VOICE_PRIORITY (lowest
 * priority first, equal priorities after one another). */
M2C_UNK Sound_InsertActiveVoice(void *voice);

/* Release driver voice `voice`: when it is playing, drive its hardware channel's
 * volume down to the release level (-0x2D3, the driver's near-silent value)
 * first, then release that channel and put the voice back on the free list. */
void Sound_ReleaseVoice(void *voice);

/* Take a voice of at least `priority`: the first free voice, or the lowest-priority
 * active voice when none is free (which is released for reuse).  Returns the voice
 * with its priority set, or NULL when every active voice outranks the request. */
void *Sound_AllocVoice(s32 priority);

/* Detaches a driver voice from its player and channel and returns it to the
 * free voice list, marked free: the player forgets the voice, the voice leaves
 * the channel's voice list and the channel heap it holds goes back on the
 * channel's sequence list. */
void Sound_RecycleVoice(void *voice);

/* Frees a channel-heap node when its sequence player is done with it: destroy
 * the heap it holds, clear the owner voice's reference to it, and once no voice
 * owns it any more unlink it from its channel's sequence list. */
void Sound_FreeChannelHeap(void *node);

/* Give a voice a new priority: detach it from its channel's voice list and the
 * active-voice list, store the priority, then re-insert it into both lists in
 * priority order. */
void Sound_SetVoicePriority(void *voice, s8 priority);

/* Initialise a sound player object: set up the playing-voice list on first use,
 * install the player's stop and release hooks (both handed the player back),
 * clear its channel mask and note count and mark it as neither playing nor
 * holding hardware channels. */
void Sound_InitPlayer(void *a);

/* Give the player the `count` hardware channels listed in `channels`: store them
   as its note list, build their bit mask and reserve it with the sound driver.
   Returns 0 (leaving the player unchanged) when a channel is already taken. */
s32 Sound_AssignPlayerChannels(void *player, s32 count, u8 *channels);

/* Stop the voices of `player`: release the hardware channels the player has
 * reserved, then clear its channel mask and note count.  A player that holds no
 * channels is left alone. */
void Sound_StopVoices(void *player);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Starts one sound voice: splits its sample data into segments, loads each
 * note's channel start address and sound registers, installs the segment timer
 * callback, links the voice into the playing list and kicks off the first
 * segment with interrupts off. */
s32 Sound_StartVoice(void *player, s32 playMode, s32 sampleData, s32 channelBytes, s32 rate, s32 segments, s32 segmentCallback, s32 callbackArg);
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Starts the player's hardware channels and, the first time, registers the
 * player's pre/post-sleep hooks so it survives suspend/resume.  Returns the
 * player's channels flag; a player already set up is left alone. */
s32 Sound_StartPlayerChannels(void *player);

/* Stop the player's voice when its playing flag (bit 0 of SOUND_PLAYER_FLAGS)
 * is set: Sound_StopVoice stops its channels and unlinks it. */
void Sound_StopIfPlaying(void *player);

/* Set the player's volume and write it to each of the player's channels: compute
 * each channel's hardware volume from the player volume plus the channel's own
 * level and send it to the ARM7. */
void Sound_SetPlayerVolume(void *player, s32 volume);

#pragma opt_common_subs off
void Sound_SetNoteVolumeLevel(void *a,register s32 b,s32 c);
#pragma opt_common_subs on
/* Set the volume of the hardware channel that the sound player maps note `note`
 * to: do nothing when the note index is past the player's note count, otherwise
 * send the ARM7 the volume for the channel selected by the note's id. */
void Sound_SetChannelVolume(void *player, s32 note, M2C_UNK volume) {
    M2C_UNK Sound_SetHwChannelVolume(s32, M2C_UNK);
    if (note > (s32) (M2C_FIELD(player, s32 *, SOUND_PLAYER_NOTE_COUNT) - 1)) {
        return;
    }
    Sound_SetHwChannelVolume(1 << M2C_FIELD((player + note), u8 *, SOUND_PLAYER_NOTES), volume);
}

/* Stops an active voice, unregisters its sleep hooks and waits for ARM7 before unlinking it. */
void Sound_StopVoice(void *player) {
    M2C_UNK Sound_StopChannels(s32, M2C_UNK, s32, M2C_UNK);
    M2C_UNK PM_DeletePreSleepCallback(void *);
    M2C_UNK PM_DeletePostSleepCallback(void *);
    M2C_UNK Sound_FlushCommands(M2C_UNK);
    M2C_UNK Sound_WaitForCommand(s32);
    s32 Sound_GetQueueMark();
    s32 commandTag;

    if (((s32)(M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) << 30) >> 31) != 0) {
        Sound_StopChannels(M2C_FIELD(player, s32 *, SOUND_PLAYER_CHANNEL_MASK),
                           0, 1 << M2C_FIELD(player, s32 *, SOUND_PLAYER_HW_CHANNEL), 0);
        PM_DeletePreSleepCallback(player + SOUND_PLAYER_STOP_CB);
        PM_DeletePostSleepCallback(player + SOUND_PLAYER_RELEASE_CB);
        M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) &= ~SOUND_PLAYER_FLAG_CHANNELS;
        commandTag = Sound_GetQueueMark();
        Sound_FlushCommands(SOUND_FLUSH_BLOCK);
        Sound_WaitForCommand(commandTag);
    }
    Sound_UnlinkPlayingVoice(player);
}

/* Detach a player's voice from the sound driver: free the hardware channel it was
 * allocated, drop it from the playing-voice list and clear its playing flag. */
void Sound_UnlinkPlayingVoice(void *player) {
    M2C_UNK ListRemove(M2C_UNK *, void *);
    M2C_UNK Sound_FreeChannel(s32);
    extern M2C_UNK gPlayingVoices;
    Sound_FreeChannel(M2C_FIELD(player, s32 *, SOUND_PLAYER_HW_CHANNEL));
    ListRemove(&gPlayingVoices, player);
    M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) = (s32)(M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) & ~SOUND_PLAYER_FLAG_PLAYING);
}

/* Segment-timer callback: advance the playing voice `player` to its next sample
 * segment. */
void Sound_AdvanceVoice(M2C_UNK player) {
    M2C_UNK Sound_StartSegment(M2C_UNK, M2C_UNK);
    Sound_StartSegment(player, 1);
}

/* Start the player's current sample segment: split its note bytes into one
   chunk per segment, move each hardware channel's sample address on to the
   segment, hand those addresses to the player's segment callback and advance the
   segment index, wrapping to 0 (also the return value) after the last segment. */
M2C_UNK Sound_StartSegment(M2C_UNK arg0, M2C_UNK mode) {
    s32 _u32_div_f(s32, s32);
    void *player = (void *)arg0;
    s32 size, offset, i, next, value;
    size = _u32_div_f(M2C_FIELD(player, s32 *, SOUND_PLAYER_NOTE_BYTES), M2C_FIELD(player, s32 *, SOUND_PLAYER_SEGMENTS));
    offset = size * M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT);
    for (i = 0; i < M2C_FIELD(player, s32 *, SOUND_PLAYER_NOTE_COUNT); i++) {
        value = M2C_FIELD(gSoundChannelSampleState, s32 *, M2C_FIELD(player + i, u8 *, SOUND_PLAYER_NOTES) * SOUND_CHANNEL_STATE_STRIDE);
        value += offset;
        gSoundSegmentOffsets[i] = value;
    }
    M2C_FIELD(player, void (**)(s32, s32, s32 *, s32, s32, s32), SOUND_PLAYER_SEGMENT_CB)(mode, M2C_FIELD(player, s32 *, SOUND_PLAYER_NOTE_COUNT), gSoundSegmentOffsets, size, M2C_FIELD(player, s32 *, SOUND_PLAYER_PLAY_MODE), M2C_FIELD(player, s32 *, SOUND_PLAYER_CB_ARG));
    i = M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT) + 1;
    M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT) = i;
    next = M2C_FIELD(player, s32 *, SOUND_PLAYER_SEGMENTS);
    if (i >= next) {
        next = 0;
        M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT) = next;
    }
    return next;
}

/* The sound player's stop hook (installed by Sound_InitPlayer): when the player
 * still holds its hardware channels, stop them, flush the queued commands and wait
 * for the driver to reach the command counter taken just before the flush. */
void Sound_StopPlayerChannels(void *player) {
    M2C_UNK Sound_StopChannels(s32, M2C_UNK, s32, M2C_UNK);
    M2C_UNK Sound_FlushCommands(M2C_UNK);
    M2C_UNK Sound_WaitForCommand(s32);
    s32 Sound_GetQueueMark();
    s32 commandMark;

    if (((s32) (M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) << 0x1E) >> 0x1F) == 0) {
        return;
    }
    Sound_StopChannels(M2C_FIELD(player, s32 *, SOUND_PLAYER_CHANNEL_MASK), 0, 1 << M2C_FIELD(player, s32 *, SOUND_PLAYER_HW_CHANNEL), 0);
    commandMark = Sound_GetQueueMark();
    Sound_FlushCommands(1);
    Sound_WaitForCommand(commandMark);
}

/* Post-sleep resume callback: ends the player's pending sample segments, then
 * re-arms its hardware channels. Returns 0 when the player holds no channels. */
s32 Sound_ResumePlayer(void *player) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 active;
    s32 irqState;

    active = (s32) (M2C_FIELD(player, s32 *, SOUND_PLAYER_FLAGS) << 0x1E) >> 0x1F;
    if (active == 0) {
        return active;
    }
    if (M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT) != 0) {
        do {
            irqState = OS_DisableInterrupts();
            Sound_StartSegment(player, 1);
            OS_RestoreInterrupts(irqState);
        } while (M2C_FIELD(player, s32 *, SOUND_PLAYER_CURRENT_SEGMENT) != 0);
    }
    return Sound_StartChannels(M2C_FIELD(player, s32 *, SOUND_PLAYER_CHANNEL_MASK), 0, 1 << M2C_FIELD(player, s32 *, SOUND_PLAYER_HW_CHANNEL), 0);
}

/* Clear the streamed sound state and its voice's active flag, called while the
 * sound driver is set up. */
void ResetStreamState(void) {
    extern M2C_UNK gStreamSoundState;
    M2C_FIELD(&gStreamSoundState, s32 *, STREAM_STATE_ACTIVE) = 0;
    M2C_FIELD(&gStreamSoundState, s32 *, STREAM_STATE_VOICE) = 0;
}

/* Per-frame volume update of the streamed voice: advances the open voice's fade
 * and, once the fade has run out while a refill is pending, stops the stream;
 * otherwise it writes the fade's volume to the stream's channels as soon as it
 * changes. */
void UpdateStreamVoiceVolume(void){
    void AdvanceFade(void *);s32 IsFadeDone(void *);s32 GetFadeValue(void *);void StopStreamVoice(void);M2C_UNK Sound_SetHwChannelVolumes();
    extern M2C_UNK gStreamSoundState,gStreamVoice;
    void *voice=&gStreamVoice;
    s32 volume;
    if(!M2C_FIELD(&gStreamSoundState,s32 *,STREAM_STATE_VOICE))return;
    if(M2C_FIELD(voice,s32 *,STREAM_VOICE_ENDED))return;
    AdvanceFade((u8 *)voice+STREAM_VOICE_ENVELOPE);
    if(M2C_FIELD(voice,s32 *,STREAM_VOICE_REFILL)&&IsFadeDone((u8 *)voice+STREAM_VOICE_ENVELOPE)){StopStreamVoice();return;}
    volume=GetFadeValue((u8 *)voice+STREAM_VOICE_ENVELOPE)>>8;
    if(volume==M2C_FIELD(voice,s32 *,STREAM_VOICE_VOLUME))return;
    Sound_SetHwChannelVolumes(M2C_FIELD(voice,s32 *,STREAM_VOICE_MASK_A),volume,0);
    M2C_FIELD(voice,s32 *,STREAM_VOICE_VOLUME)=volume;
}

/* Stops the streamed sound voice: silences its channel masks, waits for the
 * sound driver to apply the stop, frees the channel allocations and clears the
 * voice. */
void StopStreamVoice(void) {
extern M2C_UNK gStreamSoundState,gStreamVoice,gSoundCommandQueue;
s32 OS_ReceiveMessage(); M2C_UNK Sound_ClearVoiceChannels(); M2C_UNK Sound_ReleaseChannels(); M2C_UNK Sound_FreeChannel(s32); M2C_UNK Sound_EndStreamSound();
s32 Sound_GetQueueMark(); M2C_UNK Sound_FlushCommands(M2C_UNK); M2C_UNK Sound_WaitForCommand(s32);
void *voice=&gStreamVoice; s32 channelUsed,mark;
if(!M2C_FIELD(&gStreamSoundState,s32 *,STREAM_STATE_VOICE))return;
channelUsed=M2C_FIELD(voice,s32 *,STREAM_VOICE_CHANNEL)>=0;
Sound_StopChannels(M2C_FIELD(voice,s32 *,STREAM_VOICE_MASK_A),M2C_FIELD(voice,s32 *,STREAM_VOICE_MASK_B),channelUsed?1<<M2C_FIELD(voice,s32 *,STREAM_VOICE_CHANNEL):0,0);
if(channelUsed){mark=Sound_GetQueueMark();Sound_FlushCommands(1);Sound_WaitForCommand(mark);while(OS_ReceiveMessage(&gSoundCommandQueue,0,0)){}}
if(M2C_FIELD(voice,s32 *,STREAM_VOICE_MASK_B))Sound_ClearVoiceChannels(M2C_FIELD(voice,s32 *,STREAM_VOICE_MASK_B));
if(M2C_FIELD(voice,s32 *,STREAM_VOICE_RESERVED))Sound_ReleaseChannels(M2C_FIELD(voice,s32 *,STREAM_VOICE_RESERVED));
if(channelUsed)Sound_FreeChannel(M2C_FIELD(voice,s32 *,STREAM_VOICE_CHANNEL));
if(M2C_FIELD(voice,s32 *,STREAM_VOICE_ENDED)==1)Sound_EndStreamSound(0,0,0,0);
M2C_FIELD(voice,s32 *,STREAM_VOICE_ACTIVE)=0;
}

/* Stop the streamed voice's hardware channels and wait for the sound driver to
 * apply the stop; the voice itself stays open. */
void StopStreamChannels(void) {
    M2C_UNK Sound_StopChannels(s32, s32, s32, s32);
    s32 Sound_GetQueueMark();
    M2C_UNK Sound_FlushCommands(s32);
    M2C_UNK Sound_WaitForCommand(s32);
    extern M2C_UNK gStreamSoundState, gStreamVoice;
    s32 mark;
    void *voice = &gStreamVoice;
    s32 channel;
    if (!M2C_FIELD(&gStreamSoundState, s32 *, STREAM_STATE_VOICE)) return;
    channel = M2C_FIELD(voice, s32 *, STREAM_VOICE_CHANNEL);
    Sound_StopChannels(M2C_FIELD(voice, s32 *, STREAM_VOICE_MASK_A), M2C_FIELD(voice, s32 *, STREAM_VOICE_MASK_B), channel >= 0 ? 1 << channel : 0, 0);
    mark = Sound_GetQueueMark();
    Sound_FlushCommands(SOUND_FLUSH_BLOCK);
    Sound_WaitForCommand(mark);
}

#pragma opt_common_subs off
void func_0202bc7c(void);
#pragma opt_common_subs on
/* Opens the sound archive whose file path is `path` into `archive`: clears the
 * archive's loaded-section pointers, resolves the path and opens the file range
 * through the archive's own file request, marks the archive open, then loads its
 * sections into `pool` (plus the optional extra section when `loadExtra` is set);
 * on success the archive becomes the current sound archive. */
void Sound_OpenArchive(void *archive, s32 path, s32 pool, s32 loadExtra);

