/* Split from ov010_022221B8.c; original range 0x022225B0–0x022226FC. */
#include "common.h"

typedef struct UnkOv010Header { s16 unk0; u8 unk2; u8 unk3; } UnkOv010Header;

static inline u8 Encode2BitSample(s16 sample,UnkOv010Header *state) {
 extern s16 gAdpcmStepTable[];
 extern s8 gAdpcmIndexTable2[];
 s32 index=state->unk2,pred=state->unk0,step=gAdpcmStepTable[index],diff=sample-pred,code;
 if(diff<0){code=2;diff=-diff;}else code=0;
 if(diff>=step)code|=1;
 if(!(code&1))step=0;
 if(code&2)step=-step;
 pred+=step;
 if(pred < -32768)pred=-32768;
 if(pred > 32767)pred=32767;
 index+=gAdpcmIndexTable2[code];
 if(index<0)index=0;else if(index>88)index=88;
 state->unk0=pred;state->unk2=index;
 return code;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
void EncodeAdpcm2Bit(void *arg0,s32 arg1,s32 arg2,void *arg3);
#pragma pop
/* Decode one voice-chat packet: read the ADPCM codec state from the packet's
 * 4-byte header (predicted sample at +0x00, step-table index at +0x02) and decode
 * the payload after it with the codec named by `codecMode` (VOICE_CODEC_*). */
void VoiceChat_DecodePacket(void *packet,s32 samples,s32 payloadBytes,s32 codecMode);

/* Build a voice audio packet: copy the codec state into the packet's 4-byte
 * ADPCM header and encode `sampleCount` samples into the body with the encoder
 * for `codecMode` (VOICE_CODEC_ADPCM2/3/4). */
void VoiceChat_EncodePacket(void *packet,s32 samples,s32 sampleCount,void *codecState,s32 codecMode);

#pragma opt_strength_reduction off
s32 VoiceChat_InitState(void);
#pragma opt_strength_reduction reset
/* Detach every voice-exchange context at once by clearing the attached count. */
void VoiceChat_ClearContextCount(void) {
    extern s32 gVoiceChatState;
    M2C_FIELD(&gVoiceChatState, s32 *, VOICE_CHAT_CONTEXT_COUNT) = 0;
}

#pragma optimization_level 2
/* Attach a voice-exchange context (VoiceLinkContext: +5 packet peer id, +8 peer
 * mask, +0xC protocol step) to the voice chat.  Reject when three contexts are
 * already attached or the context is not at step 2 or 3; reuse the context if it
 * is already attached, otherwise take a free one of the three slots, OR its peer
 * mask into the aggregate mask and initialise the matching link channel.  The
 * first step-2 context starts the voice stream and clears its statistics.
 * Returns 1 when the context is attached. */
s32 VoiceChat_AttachContext(void *p)
{
    void Link_InitChannelState(void*,u32,s32);
    void func_ov010_02223654(u32);
    void VoiceActivity_Reset(void);
    s32 GetTimer0Counter(void);
    extern s32 gVoiceChatState;
    extern void *gVoiceChatContexts[];
    extern u8 gLinkChannelStates[];
    s32 i;
    s32 *state;
    void *channel;
    u32 oldMask, newMask;

    if (!p) return 0;
    if (M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_CONTEXT_COUNT) == VOICE_CHAT_CONTEXT_MAX) return 0;
    if (M2C_FIELD(p,s32*,12) != 2 && M2C_FIELD(p,s32*,12) != 3) return 0;
    i = 0;
    goto checkExisting;
existing:
    if (gVoiceChatContexts[i] == p) return 1;
    i++;
checkExisting:
    if ((u32)i < VOICE_CHAT_CONTEXT_MAX) goto existing;
    i = 0;
    goto checkFree;
freeSlot:
    if (!gVoiceChatContexts[i]) {
        gVoiceChatContexts[i] = p;
        goto found;
    }
    i++;
checkFree:
    if ((u32)i < VOICE_CHAT_CONTEXT_MAX) goto freeSlot;
found:
    state = &gVoiceChatState;
    channel = gLinkChannelStates + i * LINK_CHANNEL_STRIDE;
    state[8]++;
    oldMask = (u32)state[1];
    newMask = M2C_FIELD(p,u32*,8);
    state[1] = oldMask | newMask;
    Link_InitChannelState(channel,i,M2C_FIELD(p,u8*,5));
    func_ov010_02223654(i);
    if (M2C_FIELD(p,s32*,12) != 2) return 1;
    if (M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_CONTEXT_COUNT) == 1) {
        VoiceActivity_Reset();
        M2C_FIELD(&gVoiceChatState,u16*,VOICE_CHAT_STREAM_TICK) = GetTimer0Counter();
        M2C_FIELD(&gVoiceChatState,u16*,VOICE_CHAT_ADPCM_PREDICTOR) = 0;
        M2C_FIELD(&gVoiceChatState,u8*,VOICE_CHAT_ADPCM_STEP_INDEX) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_ACTIVE) = 1;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x00) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x04) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x0C) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x08) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x10) = 0;
        M2C_FIELD(&gVoiceChatState,s32*,VOICE_CHAT_STREAM_STATS + 0x14) = 0;
    }
    return 1;
}
#pragma optimization_level reset
void VoiceChat_RemoveChannel(void *arg0);

#pragma push
#pragma opt_strength_reduction off
s32 VoiceStream_SendAudio(void *src,s32 len);
/* Pulls the next queued packet for one link channel and plays it into `dst`:
 * keeps the channel's playback clock in step with the packet timestamps, skips
 * packets that arrived too late, and reports the packet's player bit in `flag`.
 * Returns 1 when a packet was delivered. */
s32 Link_PullChannelPacket(void *dst,s32 size,u32 channel,s32 *flag);
#pragma optimization_level reset
/* Receive one link packet of packetSize bytes into buffer: try each of the three
 * channels in turn; when one delivers, pull the other channels' queued packets into a
 * scratch buffer and merge them into the same packet. `players` collects the bits of
 * the players whose packets were used. Returns 1 when a packet was received. */
s32 VoiceStream_ReceiveAudio(void *buffer,s32 packetSize,s32 *players);

#pragma pop
/* Selects the voice codec, records its wire packet size and resets the ADPCM encoder state. */
s32 VoiceChat_SetCodecMode(s32 codecMode);

/* Enable or disable adaptive normalization of received and outgoing voice samples. */
void VoiceChat_SetSampleNormalization(s32 enabled);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Build and encode the next outgoing wireless-link packet: pick the next
 * queued sequence, measure the payload energy and its hardware square root,
 * set the header flags from the link state, encode the payload for the
 * current mode and update the sequence/timer state. Returns the packet to
 * transmit, or 0 when there is nothing to send. */
s32 Link_BuildNextPacket(void);
#pragma pop
s32 func_ov010_02222f28(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

