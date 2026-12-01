/* Split from ov010_022221B8.c; original range 0x022226FC–0x022228C0. */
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
void VoiceChat_RemoveChannel(void *arg0) {
extern void *gVoiceChatContexts[]; extern u8 gLinkChannelStates[]; extern M2C_UNK gVoiceChatState;
void Link_ReleaseChannelState(void *); void Link_FreeChannelQueuedPackets(u32); void Link_FreeChannelPendingPackets(u32); void VoiceActivity_Reset(void);
u32 i;
for(i=0;i<3;i++) {
if(gVoiceChatContexts[i]==arg0) {
void *channel = gLinkChannelStates + i * 0x94;
s32 count=M2C_FIELD(&gVoiceChatState,s32 *,0x20);
void *empty = 0;
gVoiceChatContexts[i]=empty;
M2C_FIELD(&gVoiceChatState,s32 *,0x20)=count-1;
Link_ReleaseChannelState(channel);
Link_FreeChannelQueuedPackets(i);
Link_FreeChannelPendingPackets(i);
{
    u32 *state = (u32 *)&gVoiceChatState;
    u32 flags = state[1];
    u32 mask = M2C_FIELD(arg0,u32 *,8);
    mask = ~mask;
    mask &= flags;
    state[1] = mask;
}
break;
}
}
if(M2C_FIELD(&gVoiceChatState,s32 *,0x20)!=0) return;
{
M2C_FIELD(&gVoiceChatState,s32 *,0x14)=1;
VoiceActivity_Reset();
M2C_FIELD(&gVoiceChatState,s32 *,4)=0;
}
}

#pragma push
#pragma opt_strength_reduction off
s32 VoiceStream_SendAudio(void *src,s32 len){
extern M2C_UNK gVoiceChatState; extern void *gVoiceChatContexts[];extern u8 gLinkPacketBuffers[];
void MI_CpuCopy32(void *,void *,s32);s64 GetSystemTick(void);s32 _ll_udiv(s64,s32,s32);
u32 i; s32 found=0; s32 off;u8 *p;u16 n;s32 mode;u32 magic=0x5f564354;
if(len!=M2C_FIELD(&gVoiceChatState,s32 *,0x24))return found;
if(!M2C_FIELD(&gVoiceChatState,s32 *,0x20))return found;
{i=0;goto test;loop:{if(gVoiceChatContexts[i] && M2C_FIELD(gVoiceChatContexts[i],s32 *,12)==2){found=1;goto done;}i++;}test:if((u32)i<3)goto loop;done:;}
if(!found)return 0;
p=gLinkPacketBuffers;
off = (M2C_FIELD(&gVoiceChatState,u32 *,0xf04)&1) ? 0 : 0x460;
mode=M2C_FIELD(&gVoiceChatState,s32 *,0x1c);
M2C_FIELD(p+off,u32 *,0)=magic;
p=(u8 *)((u32)p+off);
if(mode>=2)MI_CpuCopy32(src,p+16,len);else MI_CpuCopy32(src,p+12,len);
n=M2C_FIELD(&gVoiceChatState,u16 *,0);
M2C_FIELD(p,u8 *,4)=64;
M2C_FIELD(&gVoiceChatState,u16 *,0)=n+1;
M2C_FIELD(p,u16 *,6)=n;
M2C_FIELD(p,s32 *,8)=_ll_udiv(GetSystemTick(),64,0);
{u32 count=M2C_FIELD(&gVoiceChatState,u32 *,0xf04);M2C_FIELD(&gVoiceChatState,s32 *,0xf04)=count+1;}
return 1;
}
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

