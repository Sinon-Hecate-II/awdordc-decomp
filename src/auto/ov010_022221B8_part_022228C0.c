/* Split from ov010_022221B8.c; original range 0x022228C0–0x02222F28. */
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
s32 Link_PullChannelPacket(void *dst,s32 size,u32 channel,s32 *flag){
s32 Link_GetQueueCount(s32);
s64 GetSystemTick(void);
void *Link_PeekPacket(s32);
s32 Link_AdvancePacket(void *,void *);
void MI_CpuCopy32(void *,void *,s32);
void Link_FreePacket(void *);
extern u8 gLinkChannelStates[];
s32 count;
void *packet;
void *state=gLinkChannelStates+channel*LINK_CHANNEL_STRIDE;
s32 first=1;
u64 now;
count=Link_GetQueueCount(channel);
while(count!=0){
now=GetSystemTick();
packet=Link_PeekPacket(channel);
if(!packet)goto empty;
if(M2C_FIELD(packet,u64 *,0x46c)>now+0x34){
if(M2C_FIELD(packet,s32 *,0x45c)==0 && M2C_FIELD(state,void **,0x3c)!=0){
M2C_FIELD(state,s32 *,0x20)++;
MI_CpuCopy32(M2C_FIELD(M2C_FIELD(state,void **,0x3c),void **,0x474),dst,size);
Link_FreePacket(M2C_FIELD(state,void **,0x3c));
M2C_FIELD(state,void **,0x3c)=0;
if(flag)*flag|=1<<M2C_FIELD(packet,u8 *,0x10);
return 1;
}
return 0;
}
if(now>M2C_FIELD(packet,u64 *,0x46c)+0x8b4c){
M2C_FIELD(state,u32 *,0x58)=M2C_FIELD(packet,u32 *,0x18);
count=Link_AdvancePacket(state,packet);
Link_PeekPacket(channel);
first=0;
}else{

if(M2C_FIELD(state,u32 *,0x58)+1!=M2C_FIELD(packet,u32 *,0x18) && M2C_FIELD(state,u32 *,0x58)!=0 && M2C_FIELD(state,u32 *,0x58)<=M2C_FIELD(packet,u32 *,0x18)){
if(M2C_FIELD(packet,s32 *,0x45c)==0)M2C_FIELD(state,s32 *,0x14)++;
}
M2C_FIELD(state,u32 *,0x58)=M2C_FIELD(packet,u32 *,0x18);
if(first && M2C_FIELD(state,s32 *,0x70)){
count=Link_AdvancePacket(state,packet);
Link_PeekPacket(channel);
M2C_FIELD(state,s32 *,0x70)--;
}else{
u32 t=(u32)(now-M2C_FIELD(packet,u64 *,0x464));
u32 x=M2C_FIELD(state,u32 *,0x28);
u32 z=t-x;
M2C_FIELD(state,u32 *,0x28)=t;
z-=M2C_FIELD(state,u32 *,0x28);
{u32 smooth=t+(z>>4);M2C_FIELD(state,u32 *,0x2c)=smooth;M2C_FIELD(state,u32 *,0)=smooth;}
MI_CpuCopy32(M2C_FIELD(packet,void **,0x474),dst,size);
Link_AdvancePacket(state,packet);
if(flag)*flag|=1<<M2C_FIELD(packet,u8 *,0x10);
return 1;
}
}
continue;
empty:
M2C_FIELD(state,s32 *,8)=count;return 0;
}
if(M2C_FIELD(state,void **,0x3c)){Link_FreePacket(M2C_FIELD(state,void **,0x3c));M2C_FIELD(state,void **,0x3c)=0;}
return 0;
}
#pragma optimization_level reset
/* Receive one link packet of packetSize bytes into buffer: try each of the three
 * channels in turn; when one delivers, pull the other channels' queued packets into a
 * scratch buffer and merge them into the same packet. `players` collects the bits of
 * the players whose packets were used. Returns 1 when a packet was received. */
s32 VoiceStream_ReceiveAudio(void *buffer,s32 packetSize,s32 *players){
s32 Link_PullChannelPacket(void*,s32,u32,s32*);
void func_ov010_02225558(void*,void*,void*,s32);
void MI_CpuFill32(s32,void*,s32);
void VoiceCodec_LoadSampleBuffer(void*,s32);
extern s32 gVoiceChatState;
extern u8 data_ov010_0222cb54[];
s32 received;u32 channel,nextChannel;
if(players)*players=0;
received=0;
if(packetSize==M2C_FIELD(&gVoiceChatState,s32*,0x24)&&M2C_FIELD(&gVoiceChatState,s32*,0x20)){
for(channel=0;channel<3;channel++){
if(Link_PullChannelPacket(buffer,packetSize,channel,players)==1){received=1;break;}
}
if(received){
nextChannel=channel+1;
if(nextChannel==3)received=1;
else for(;nextChannel<3;nextChannel++){
if(Link_PullChannelPacket(data_ov010_0222cb54,packetSize,nextChannel,players)==1)
func_ov010_02225558(buffer,data_ov010_0222cb54,buffer,packetSize);
}
}else MI_CpuFill32(0,buffer,packetSize);
}else{MI_CpuFill32(0,buffer,packetSize);received=0;}
if(M2C_FIELD(&gVoiceChatState,s32*,0x18))VoiceCodec_LoadSampleBuffer(buffer,packetSize);
return received;
}

#pragma pop
/* Selects the voice codec, records its wire packet size and resets the ADPCM encoder state. */
s32 VoiceChat_SetCodecMode(s32 codecMode) {
    extern M2C_UNK gLinkConfig;
    extern u8 gVoiceModePayloadExtraBytes[];
    extern u8 gVoiceModePayloadUnits[];
    extern M2C_UNK gVoiceChatState;

    if (codecMode >= VOICE_CODEC_MODE_COUNT) return 0;
    if (M2C_FIELD(&gLinkConfig, s32 *, LINK_CONFIG_MODE) != 1 &&
        (u32)codecMode <= VOICE_CODEC_MULAW) return 0;

    M2C_FIELD(&gVoiceChatState, s32 *, VOICE_CHAT_WIRE_PACKET_BYTES) =
        gVoiceModePayloadExtraBytes[codecMode * VOICE_CODEC_SIZE_ENTRY_BYTES] +
        gVoiceModePayloadUnits[codecMode * VOICE_CODEC_SIZE_ENTRY_BYTES] * VOICE_CODEC_PAYLOAD_UNIT_BYTES +
        VOICE_AUDIO_HEADER_BYTES;
    M2C_FIELD(&gVoiceChatState, s32 *, VOICE_CHAT_CODEC_MODE) = codecMode;
    M2C_FIELD(&gVoiceChatState, s16 *, VOICE_CHAT_ADPCM_PREDICTOR) = 0;
    M2C_FIELD(&gVoiceChatState, u8 *, VOICE_CHAT_ADPCM_STEP_INDEX) = 0;
    return 1;
}

/* Enable or disable adaptive normalization of received and outgoing voice samples. */
void VoiceChat_SetSampleNormalization(s32 enabled) {
    extern M2C_UNK gVoiceChatState;
    M2C_FIELD(&gVoiceChatState, s32 *, VOICE_CHAT_NORMALIZE_SAMPLES) = enabled;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Build and encode the next outgoing wireless-link packet: pick the next
 * queued sequence, measure the payload energy and its hardware square root,
 * set the header flags from the link state, encode the payload for the
 * current mode and update the sequence/timer state. Returns the packet to
 * transmit, or 0 when there is nothing to send. */
s32 Link_BuildNextPacket(void) {
extern M2C_UNK gVoiceChatState;
extern u8 gLinkPacketBuffers[];
extern s32 data_ov010_0222c000;
extern M2C_UNK gLinkCodecState;
extern M2C_UNK gLinkConfig;
u32 func_ov010_0222519c(void *,u32);
void VoiceCodec_NormalizePayload(void *,u32,u32);
s32 func_ov010_02224f94(u32,u32,s32);
void VoiceCodec_EncodeMuLaw(void *,void *,u32);
void VoiceCodec_EncodePcm8(void *,void *,u32);
s32 CountBits(void);
u32 n;
u32 packetFlags;
u8 *payload,*packet;
u32 energy,energyRoot;
s32 mode;
mode=M2C_FIELD(&gVoiceChatState,s32 *,0x1c);
n=M2C_FIELD(&gVoiceChatState,u32 *,0xf04)-M2C_FIELD(&gVoiceChatState,u32 *,0xf00);
if(n>1){M2C_FIELD(&gVoiceChatState,u32 *,0xf00)=M2C_FIELD(&gVoiceChatState,u32 *,0xf04)-1;n=1;}
if(n==0)return 0;
packet=gLinkPacketBuffers+((M2C_FIELD(&gVoiceChatState,u32 *,0xf00)&1)?0:0x460);
payload=packet+12;
if(mode>=2)payload+=4;
energy=func_ov010_0222519c(payload,M2C_FIELD(&gVoiceChatState,u32 *,0x24));
*(volatile u16 *)0x040002b0=0;
*(volatile u32 *)0x040002b8=energy;
while(*(volatile u16 *)0x040002b0&0x8000){}
energyRoot=*(volatile u32 *)0x040002b4;
if(M2C_FIELD(&gVoiceChatState,s32 *,0x18))VoiceCodec_NormalizePayload(payload,M2C_FIELD(&gVoiceChatState,u32 *,0x24),energyRoot);
packet[5]=mode;
if(data_ov010_0222c000){
s32 energyCheck=func_ov010_02224f94(energy,energyRoot,0);
M2C_FIELD(&gVoiceChatState,s32 *,0x28)=energyCheck;
switch(energyCheck){
case 0: n=M2C_FIELD(&gVoiceChatState,u32 *,0xf00)+1;M2C_FIELD(&gVoiceChatState,u32 *,0xf00)=n;return 0;
case 1: packet[5]|=0x80;break;
case 3: packet[4]=0x41;break;
}
}
if(!data_ov010_0222c000 && M2C_FIELD(&gVoiceChatState,s32 *,8)){
packetFlags=packet[5];M2C_FIELD(&gVoiceChatState,s32 *,8)=0;packet[5]=packetFlags|0x80;
}
if(M2C_FIELD(&gVoiceChatState,s32 *,0x14)){
packetFlags=packet[5];M2C_FIELD(&gVoiceChatState,s32 *,0x14)=0;packet[5]=packetFlags|0x80;
}
if(mode>=2){
if(packet[5]&0x80){M2C_FIELD(&gVoiceChatState,s16 *,0x10)=0;M2C_FIELD(&gVoiceChatState,u8 *,0x12)=0;}
VoiceChat_EncodePacket(payload-4,(s32)payload,M2C_FIELD(&gVoiceChatState,u32 *,0x24)>>1,&gLinkCodecState,mode);
}else if(mode==1){
VoiceCodec_EncodeMuLaw(payload,payload,M2C_FIELD(&gVoiceChatState,u32 *,0x24)>>1);
}else if(mode==0){
VoiceCodec_EncodePcm8(payload,payload,M2C_FIELD(&gVoiceChatState,u32 *,0x24)>>1);
}
n=M2C_FIELD(&gVoiceChatState,u32 *,4);
M2C_FIELD(&gVoiceChatState,u32 *,0xf0c)=n;
n&=~(1U<<M2C_FIELD(&gLinkConfig,u8 *,0));
M2C_FIELD(&gVoiceChatState,u32 *,0xf0c)=n;
M2C_FIELD(&gVoiceChatState,s32 *,0xf14)=CountBits()-1;
if(M2C_FIELD(&gVoiceChatState,s32 *,0xf14)>7)return 0;
M2C_FIELD(&gVoiceChatState,s32 *,0xf10)=0;
return (s32)packet;
}
#pragma pop
s32 func_ov010_02222f28(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

