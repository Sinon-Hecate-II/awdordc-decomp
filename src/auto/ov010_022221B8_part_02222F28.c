/* Split from ov010_022221B8.c; original range 0x02222F28–0x02223114. */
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
void VoiceChat_ClearContextCount(void);

#pragma optimization_level 2
/* Attach a voice-exchange context (VoiceLinkContext: +5 packet peer id, +8 peer
 * mask, +0xC protocol step) to the voice chat.  Reject when three contexts are
 * already attached or the context is not at step 2 or 3; reuse the context if it
 * is already attached, otherwise take a free one of the three slots, OR its peer
 * mask into the aggregate mask and initialise the matching link channel.  The
 * first step-2 context starts the voice stream and clears its statistics.
 * Returns 1 when the context is attached. */
s32 VoiceChat_AttachContext(void *p);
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
s32 func_ov010_02222f28(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *Link_AllocPacket(void);
    void Link_FreeChannelQueuedPackets(u32);
    void Link_FreeChannelPendingPackets(u32);
    void Link_FreeAllQueuedPackets(void);
    void Link_FreeAllPendingPackets(void);
    s32 func_ov010_02223b18(void *, void *);
    void Link_AppendPendingPacket(void *);
    void Link_FreePacket(void *);
    void MI_CpuCopy8(void *, void *, s32);
    extern M2C_UNK gVoiceChatState;
    extern u8 gLinkChannelStates[];
    extern u8 gVoiceModePayloadExtraBytes[];
    extern u8 gVoiceModePayloadUnits[];

    void *item;
    u8 *slot;
    s32 id;
    s32 a4;
    s32 a2;
    s32 a1;
    s32 a0;
    s32 a3;
    u32 i;
    u8 *p;
    s32 len;
    void *src;

    a4 = arg4;
    a2 = arg2;
    a1 = (s32)arg1;
    a0 = arg0;
    a3 = arg3;

    slot = 0;
    if (M2C_FIELD(&gVoiceChatState, s32 *, 0x20) == 0)
        return (s32)slot;

    p = gLinkChannelStates;
    i = 0;
    do {
        if (a0 == M2C_FIELD(p, s32 *, 0x38)) {
            slot = gLinkChannelStates + i * 0x94;
            break;
        }
        i++;
        p += 0x94;
    } while (i < 3);
    if (!slot)
        return 0;

    if (M2C_FIELD(a1, u8 *, 4) == 0x41) {
        M2C_FIELD(slot, s32 *, 0x30) = M2C_FIELD(a1, u16 *, 6);
        M2C_FIELD(slot, s32 *, 0x4c) = 0;
        M2C_FIELD(slot, s32 *, 0x6c) = 1;
        return 0;
    }
    if (M2C_FIELD(a1, u8 *, 4) != 0x40)
        return 0;

    id = M2C_FIELD(a1, u8 *, 5) & 0x7f;
    M2C_FIELD(slot, s32 *, 0x24) = id;
    if (id >= 5)
        return 0;

    if (a2 != (s32)gVoiceModePayloadExtraBytes[id * 2] +
                (s32)gVoiceModePayloadUnits[id * 2] * 0x44 + 0xc)
        return 0;

    if (!(M2C_FIELD(&gVoiceChatState, u32 *, 4) &
          (a0 ? (1u << a0) : 1u)))
        return 0;

    item = Link_AllocPacket();
    if (!item) {
        Link_FreeChannelQueuedPackets((u32)M2C_FIELD(slot, s32 *, 0x34));
        Link_FreeChannelPendingPackets((u32)M2C_FIELD(slot, s32 *, 0x34));
        item = Link_AllocPacket();
        if (!item) {
            Link_FreeAllQueuedPackets();
            Link_FreeAllPendingPackets();
            item = Link_AllocPacket();
        }
    }
    if (!item)
        return 0;

    len = a2 - 0xc;
    src = (u8 *)item + 0x45c - len;
    MI_CpuCopy8((u8 *)a1 + 0xc, src, len);

    M2C_FIELD(item, u8 *, 0x11) = (u8)M2C_FIELD(slot, s32 *, 0x34);
    M2C_FIELD(item, s32 *, 0xc) = id;
    M2C_FIELD(item, void **, 0x474) = src;
    M2C_FIELD(item, s32 *, 0x14) = len;
    M2C_FIELD(item, s32 *, 0x464) = a3;
    M2C_FIELD(item, s32 *, 0x468) = a4;
    M2C_FIELD(item, u8 *, 0x10) = (u8)a0;
    M2C_FIELD(item, u32 *, 0x45c) = (u32)(M2C_FIELD(a1, u8 *, 5) & 0x80);
    M2C_FIELD(item, u32 *, 0x460) = M2C_FIELD(a1, u32 *, 8);
    M2C_FIELD(item, u32 *, 0x18) = M2C_FIELD(a1, u16 *, 6);

    if (func_ov010_02223b18(slot, item) == 0) {
        Link_FreePacket(item);
        return 0;
    }
    Link_AppendPendingPacket(item);
    return 1;
}

