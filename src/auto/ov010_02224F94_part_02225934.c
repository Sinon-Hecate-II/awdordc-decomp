/* Split from ov010_02224F94.c; original range 0x02225934–0x02225F60. */
#include "common.h"
extern s16 data_ov010_0222c03c[];
extern s16 data_ov010_0222ddb4[];
extern s32 data_ov010_0222d95c[];
extern s32 data_ov010_0222d944[];
extern s32 data_ov010_0222d920[4];
extern s32 data_ov010_0222d914;
extern s32 gStreamVoiceState;

#pragma opt_strength_reduction off
s32 func_ov010_02224f94(s32 a, u32 b, u8 *c);
#pragma opt_strength_reduction reset
/* Size the voice-activity detector's silence window: a voice packet carries 16
 * payload units of VOICE_CODEC_PAYLOAD_UNIT_BYTES bytes each, so a burst ends
 * after 15 silent units (one unit short of a packet).  Then reset the detector. */
void VoiceActivity_InitWindow(void);

#pragma opt_instruction_scheduling off
s32 func_ov010_0222519c(s16 *a,u32 bytes);
#pragma opt_instruction_scheduling reset
/* Reset the voice codec's filter state: clear the sample history buffer, rewind
 * the two history indices (read at 0x19D, write at 0) and load the initial tap
 * coefficients into the two tap registers. */
void VoiceCodec_ResetState(void);

/* Copy `size` bytes of freshly received voice samples into the codec's shared
 * reference sample buffer. */
void VoiceCodec_LoadSampleBuffer(M2C_UNK samples, M2C_UNK size);

void VoiceCodec_ProcessFrame(M2C_UNK arg0, M2C_UNK *arg1, M2C_UNK arg2, M2C_UNK arg3);

/* Normalize one outgoing voice payload: run the codec's adaptive-gain stage over
 * `payload` (`size` bytes) at the given measured energy level, handing it the
 * shared codec sample buffer as the stage's reference. */
void VoiceCodec_NormalizePayload(void *payload, u32 size, u32 level);

/* Add two signed 16-bit sample buffers into `out`, four samples a turn, clamping
 * every sum to the 16-bit range; `size` is the buffer size in bytes. */
void func_ov010_02225558(s16 *a,s16 *b,s16 *out,u32 size);

s32 func_ov010_02225640(void *arg);

/* Tear down the voice-chat session: clear the attached-context count and the
 * link's context lists and packet pool, then mark the session inactive and its
 * connection kind unknown. */
void VoiceChat_ResetSession(void);

/* Per-frame update of a running voice-chat session: count the frames, check the
 * link for a timed-out exchange every 16 frames, then play the frames queued for
 * the codec and decode the packets that have arrived. */
void VoiceChat_Tick(void);

/* Feed one incoming voice-chat packet to the dispatcher; when it carried audio
 * (dispatcher result 1) hand the decoded left/right samples to the registered
 * stream callback.  Returns 0 for a packet with the wrong magic, 1 otherwise. */
s32 VoiceChat_ReceivePacket(s32 peer, s32 packet, s32 length);

#pragma opt_instruction_scheduling off
s32 VoiceChat_DispatchPacket(s32 a,s32 b,s32 c,s32 *out);
#pragma opt_instruction_scheduling reset
/* ARM7 transfer-end callback of DisableVoiceStream: mark the streaming voice paused
 * (read back by IsVoiceStreamPaused). */
void PauseVoiceStream(void) {
    extern s32 gStreamVoiceState;
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_PAUSED) = 1;
}

/* ARM7 transfer-end callback of the streamed voice (posted by
 * DisableVoiceStream): restart the voice-activity detector and clear the voice's
 * pause flag. */
void StreamedVoice_TransferEnded(void) {
    void VoiceActivity_Reset(void);
    extern s32 gStreamVoiceState;

    VoiceActivity_Reset();
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_PAUSED) = 0;
}

/* Segment callback of the streaming voice player (installed by
 * StartStreamedVoice).  On the voice's very first segment it only silences every
 * note's sample buffer.  On each later segment it flips between the two sample
 * buffers of the voice, fills the one being played with the next received link
 * packet, sends the finished buffer back over the link, and flushes the written
 * buffers and invalidates the one it hands to the link.  `altBuffer` is the
 * callback's SOUND_PLAYER_CB_ARG, the voice's alternate sample buffer. */
void RefillStreamedVoiceSegment(s32 mode, s32 noteCount, s32 *noteOffsets, s32 segmentBytes, s32 playMode, s32 altBuffer) {
    extern s32 gStreamVoiceState;
    extern s32 data_ov010_0222edf8;
    void PauseVoiceStream(void);
    void MI_CpuFill8(void *, u32, u32);
    void Arm7TransferStart(void *, void *, u32);
    s32 Arm7TransferGetBytePosition(void);
    void *VoiceStream_ReceiveAudio(void *, s32, s32);
    void VoiceStream_SendAudio(s32, s32);
    void DC_FlushRange(void *, s32);
    void DC_InvalidateRange(s32, s32);

    s32 pos;
    u32 elapsed;
    s32 changed;
    s32 i;
    s32 zero;

    if (mode == 0) {
        i = 0;
        if (noteCount <= 0) {
            return;
        }
        zero = i;
        do {
            MI_CpuFill8((void *)noteOffsets[i], zero, segmentBytes);
            i++;
        } while (i < noteCount);
        return;
    }

    if (M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_ACTIVE) != 0) {
        if (M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_PAUSED) == 0) {
            Arm7TransferStart(&data_ov010_0222edf8, (void *)PauseVoiceStream, 0);
            M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_ACTIVE) = 0;
        }
    }

    pos = *(volatile s32 *)&altBuffer;
    elapsed = (u32)Arm7TransferGetBytePosition() - (u32)pos;
    changed = 0;
    if ((u32)elapsed < (u32)segmentBytes) {
        if (M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_FLIP) != 0) {
            M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_FLIP) = changed;
            pos += segmentBytes;
            changed = 1;
        }
    } else {
        if (M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_FLIP) != 1) {
            changed = 1;
            M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_FLIP) = 1;
        }
    }

    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_DATA_READY) = (s32)VoiceStream_ReceiveAudio((void *)noteOffsets[0], segmentBytes, 0);

    if (changed) {
        VoiceStream_SendAudio(pos, segmentBytes);
    }

    i = 0;
    if (i < noteCount) {
        do {
            DC_FlushRange((void *)noteOffsets[i], segmentBytes);
            i++;
        } while (i < noteCount);
    }

    if (changed) {
        DC_InvalidateRange(pos, segmentBytes);
    }
}

#pragma push
#pragma optimization_level 2
/* Allocates the two sample buffers of the streaming voice, configures its sound
 * player and starts the voice, letting the given refill callback feed the
 * buffers; the length is in milliseconds. */
s32 StartStreamedVoice(M2C_UNK *refillCallback, M2C_UNK lengthMs) {
extern s32 gStreamVoiceState;
extern s32 gStreamSoundPlayer;
extern const u8 gStreamChannels[];
void Arm7TransferInit(void);
void Arm7CommandInit(void);
void Arm7SetAmpParam2(s32);
void func_0200e880(s32);
s32 AllocAlignedBuffer(s32,s32);
void FreeBuffer(s32,s32);
void Sound_InitPlayer(void *);
void Sound_AssignPlayerChannels(void *,s32,u8 *);
void Sound_SetPlayerVolume(void *,s32);
void Sound_SetNoteVolumeLevel(void *,s32,s32);
s32 Sound_StartVoice(void *,s32,s32,s32,s32,s32,void *,s32);
u8 channelList[1];
u8 *channelCursor;
u32 channelIndex;
u32 sampleBytes;
s32 bufferSize;
s32 result;
s32 buffer2;
u8 channel;
Arm7TransferInit();Arm7CommandInit();Arm7SetAmpParam2(1);func_0200e880(3);
sampleBytes=((u32)(lengthMs*8000)*2)/1000;
bufferSize=sampleBytes*2;
M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1_SIZE)=sampleBytes*4;M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE)=bufferSize;
if(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)==0){
M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)=AllocAlignedBuffer(sampleBytes*4,32);
if(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)==0){FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)=0;FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2)=0;return 0;}
}
buffer2=M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2);
if(buffer2==0){
buffer2=AllocAlignedBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE),32);
M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2)=buffer2;
if(buffer2==0){FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)=0;FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2)=0;return 0;}
}
M2C_FIELD(&gStreamVoiceState,s32 *,0)=0;M2C_FIELD(&gStreamVoiceState,s32 *,0x20)=3;M2C_FIELD(&gStreamVoiceState,s32 *,0x24)=buffer2;M2C_FIELD(&gStreamVoiceState,s32 *,0x28)=M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE);M2C_FIELD(&gStreamVoiceState,s32 *,0x2c)=0x1040;M2C_FIELD(&gStreamVoiceState,s32 *,0x30)=1;channel=gStreamChannels[0];M2C_FIELD(&gStreamVoiceState,s32 *,0x34)=0;M2C_FIELD(&gStreamVoiceState,s32 *,0x38)=0;
M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_ACTIVE)=0;M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_PAUSED)=0;
channelList[0]=channel;
Sound_InitPlayer(&gStreamSoundPlayer);
Sound_AssignPlayerChannels(&gStreamSoundPlayer,1,channelList);
Sound_SetPlayerVolume(&gStreamSoundPlayer,127);
channelCursor=channelList;
channelIndex=0;do {Sound_SetNoteVolumeLevel(&gStreamSoundPlayer,*channelCursor++,0);channelIndex++;}while(channelIndex<1);
result=Sound_StartVoice(&gStreamSoundPlayer,1,M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1),bufferSize,0x41,2,refillCallback,M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2));
if(result==0){FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER1)=0;FreeBuffer(M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2),M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2_SIZE));M2C_FIELD(&gStreamVoiceState,s32 *,STREAM_VOICE_BUFFER2)=0;}
return result;
}
#pragma pop
/* Start the streamed voice the voice chat talks over, letting
 * RefillStreamedVoiceSegment feed its sample buffers in 0x44-ms segments. */
void StartVoiceChatStream(void) {
    M2C_UNK StartStreamedVoice(M2C_UNK *, M2C_UNK);
    StartStreamedVoice((void *)&RefillStreamedVoiceSegment, 0x44);
}

/* Nonzero once the stream's segment callback has received a voice packet: set on
 * every buffer refill from the received-audio result (STREAM_VOICE_DATA_READY). */
s32 IsVoiceDataReady(void) {
    return M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_DATA_READY);
}

/* Start the streamed voice's sound player channels and let the sound driver run
 * for four frames, each waiting for the VBlank event, so the ARM7 has applied
 * the channel start before the voice is used. */
void StartStreamSoundChannels(void) {
    extern M2C_UNK gStreamSoundPlayer;
    void Sound_StartPlayerChannels(void *);
    void Sound_UpdateDriver(void);
    void OS_WaitIrq(s32, s32);
    s32 frame;

    Sound_StartPlayerChannels(&gStreamSoundPlayer);
    for (frame = 0; frame < 4; frame++) {
        Sound_UpdateDriver();
        OS_WaitIrq(1, OS_EVENT_VBLANK);
    }
}

/* Stop the streamed voice's sound output: wait for the ARM7 audio transfer to
 * finish, then stop the stream's sound player if it is playing. */
void VoiceChat_StopStreamSound(void) {
    void Arm7TransferEndWait(void);
    void Sound_StopIfPlaying(void *);
    extern s32 gStreamSoundPlayer;
    Arm7TransferEndWait();
    Sound_StopIfPlaying(&gStreamSoundPlayer);
}

/* Turn the streaming voice on; DisableVoiceStream turns it off again. */
void EnableVoiceStream(void) {
    extern s32 gStreamVoiceState;
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_ACTIVE) = 1;
}

/* Turn the streaming voice off: finish the ARM7 audio transfer with the callback
 * that clears the voice's pause flag, and mark the voice inactive. */
void DisableVoiceStream(void) {
    extern s32 gStreamVoiceState;
    void Arm7TransferEnd(void (*)(void), s32);
    Arm7TransferEnd(StreamedVoice_TransferEnded, 0);
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_ACTIVE) = 0;
}

/* Whether the streaming voice is paused (STREAM_VOICE_PAUSED, set when the
 * stream was disabled). */
s32 IsVoiceStreamPaused(void) {
    extern M2C_UNK gStreamVoiceState;
    return M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_PAUSED);
}

/* Whether the voice-activity detector currently hears a voice burst (the
 * snapshot's VOICE_ACTIVITY_SPEAKING flag). */
s32 VoiceActivity_IsSpeaking(void) {
    void VoiceActivity_CopyState(s32 *);
    s32 state[VOICE_ACTIVITY_STATE_SIZE / 4];
    VoiceActivity_CopyState(state);
    return state[VOICE_ACTIVITY_SPEAKING / 4];
}

/* Stop the streaming voice, free its two sample buffers and switch the sound
 * amplifier back off. */
void StopStreamedVoice(void) {
    extern s32 gStreamSoundPlayer;
    extern s32 gStreamVoiceState;
    void Sound_StopVoices(void *);
    void FreeBuffer(s32, s32);
    void Arm7SetAmpParam2(s32);

    Sound_StopIfPlaying(&gStreamSoundPlayer);
    Sound_StopVoices(&gStreamSoundPlayer);
    FreeBuffer(M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER1), M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER1_SIZE));
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER1) = 0;
    FreeBuffer(M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER2), M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER2_SIZE));
    M2C_FIELD(&gStreamVoiceState, s32 *, STREAM_VOICE_BUFFER2) = 0;
    Arm7SetAmpParam2(0);
}

/* Detach a voice exchange's context from the voice-chat link: when it is the one
 * currently attached, close its channel first; then release it either way. */
void VoiceChat_DetachContext(s32 context) {
    extern s32 gVoiceChatLink;
    void VoiceChat_RemoveChannel(s32);
    void VoiceLink_ReleaseContext(s32);

    if (context == M2C_FIELD(&gVoiceChatLink, s32 *, VOICE_CHAT_LINK_CONTEXT)) {
        VoiceChat_RemoveChannel(context);
        VoiceLink_ReleaseContext(context);
        M2C_FIELD(&gVoiceChatLink, s32 *, VOICE_CHAT_LINK_CONTEXT) = 0;
    } else VoiceLink_ReleaseContext(context);
}

/* Voice link event callback: event 1 is a peer asking to open an exchange
 * (start one unless another is already attached), events 7/8 attach the
 * exchange's channel, and the remaining events detach and release its context. */
void VoiceLink_HandleEvent(s32 unused, u32 event, VoiceLinkContext *context) {
    M2C_UNK VoiceChat_AttachContext(s32);
    void VoiceLink_ReleaseContext(s32);
    s32 VoiceLink_TrySendStep(s32, M2C_UNK);
    void VoiceChat_DetachContext(s32);
    extern M2C_UNK gVoiceChatLink;

    switch (event) {
    case 1:
        if (M2C_FIELD(&gVoiceChatLink, VoiceLinkContext **, VOICE_CHAT_LINK_CONTEXT) != NULL) {
            VoiceLink_TrySendStep((s32) context, 3);
            VoiceLink_ReleaseContext((s32) context);
            return;
        }
        if (VoiceLink_TrySendStep((s32) context, 0) != 0) {
            VoiceLink_ReleaseContext((s32) context);
            return;
        }
        M2C_FIELD(&gVoiceChatLink, VoiceLinkContext **, VOICE_CHAT_LINK_CONTEXT) = context;
        VoiceChat_AttachContext((s32) context);
        return;
    case 8:
        VoiceLink_TrySendStep((s32) context, 0);
        VoiceChat_DetachContext((s32) context);
        return;
    case 9:
        VoiceChat_DetachContext((s32) context);
        return;
    case 7:
        VoiceChat_AttachContext((s32) context);
        return;
    case 2:
        VoiceChat_DetachContext((s32) context);
        return;
    case 3:
        VoiceChat_DetachContext((s32) context);
        return;
    case 11:
        VoiceChat_DetachContext((s32) context);
        return;
    case 12:
        VoiceChat_DetachContext((s32) context);
        return;
    default:
        break;
    }
}

/* Voice-chat receive callback (OV010_SESSION_VOICE_CALLBACK): forward one received
 * voice-chat packet to VoiceChat_ReceivePacket (tail-call thunk). */
void VoiceChat_ReceivePacketCallback(s32 peer, void *packet, s32 length) {
    s32 VoiceChat_ReceivePacket(s32, s32, s32);
    VoiceChat_ReceivePacket(peer, (s32) packet, length);
}
