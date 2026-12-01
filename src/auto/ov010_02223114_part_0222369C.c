/* Split from ov010_02223114.c; original range 0x0222369C–0x02223B18. */
#include "common.h"

/* The pending-send queue: +0x00 head (oldest packet), +0x04 tail. */
extern s32 gLinkPendingList;

s32 VoiceChat_DecodePendingPackets(void);

int __clz(unsigned int);
#pragma intrinsic on
s32 VoiceChat_PlayQueuedFrames(void);
#pragma intrinsic reset
/* Initialise the pending-send queue: empty its head and tail (gLinkPendingList)
 * and zero every link channel's queued-packet count. */
void Link_InitPendingPackets(void);

/* Free every packet still waiting to be sent on link channel `channel`, then
 * clear that channel's pending-packet count. */
void Link_FreeChannelPendingPackets(s32 channel);

/* Free every packet waiting to be sent (the whole pending list, head at
 * gLinkPendingList) and clear each channel's queued-packet count. */
void Link_FreeAllPendingPackets(void);

/* Append a packet to the tail of the pending-send list, increment its channel's
 * queued-packet count and return that count. */
s32 Link_AppendPendingPacket(void *packet);

/* Head of the pending-send queue: the oldest packet not yet sent, or NULL when
 * nothing is waiting (the queue's tail is at +0x04). */
s32 Link_GetPendingHead(void);

/* How many packets of the pending-send queue are waiting on link channel
 * `channel` (0..LINK_CHANNEL_COUNT-1). */
s32 Link_GetPendingCount(s32 channel);

/* Find the first packet still waiting to be sent on link channel `channel`
 * (the queue head is gLinkPendingList), or NULL when that channel has none. */
void *Link_FindPendingPacket(s32 channel);

/* Unlinks a packet from the pending-send list (head at gLinkPendingList, tail at
 * +4) and returns how many packets its channel still has queued. */
s32 Link_UnlinkPendingPacket(void *packet);

void VoiceCodec_EncodeMuLaw(u8 *out,s16 *in,u32 n);

/* Decode `count` bytes of 8-bit mu-law voice samples (the VOICE_CODEC_MULAW
 * codec) into signed 16-bit samples: each byte holds an inverted sign bit, a
 * 3-bit exponent and a 4-bit mantissa, scaled around the 132 midpoint. */
void VoiceCodec_DecodeMuLaw(const u8 *src,s16 *dst,u32 count);

/* Encode `count` signed 16-bit voice samples (the VOICE_CODEC_PCM8 codec) into
 * 8-bit signed PCM: keep the high byte of each sample. */
void VoiceCodec_EncodePcm8(s8 *out, s16 *in, u32 count);

#pragma opt_strength_reduction off
/* Decode `count` bytes of 8-bit signed PCM voice samples (the VOICE_CODEC_PCM8
 * codec) into signed 16-bit samples: each byte becomes the high half of a sample,
 * with the low half zero. */
s32 VoiceCodec_DecodePcm8(void *srcBytes, void *dstSamples, s32 count);
#pragma opt_strength_reduction reset
void func_ov010_02223654(s32 arg0);

/* Free every packet queued on link channel `channel` and clear its queue count. */
void Link_FreeChannelQueuedPackets(s32 channel) {
    void *Link_PeekPacket(s32);
    M2C_UNK Link_PopPacket(s32);
    M2C_UNK Link_FreePacket(void *);
    extern s32 gLinkQueueCount[];
    void *packet;

    packet = Link_PeekPacket(channel);
    if (packet != NULL) {
        do {
            Link_PopPacket(channel);
            Link_FreePacket(packet);
            packet = Link_PeekPacket(channel);
        } while (packet != NULL);
    }
    gLinkQueueCount[channel] = 0;
}

/* Free every packet queued on all three link channels and reset each channel's
 * queue count, with the queue interrupt state saved and restored. */
void Link_FreeAllQueuedPackets(void) {
 s32 OS_DisableInterrupts(void);void OS_RestoreInterrupts(s32);M2C_UNK Link_FreePacket(void *);
 extern s32 gLinkQueueIrq,gLinkQueueHead[],gLinkQueueCount[];
 s32 channel;void *packet;void *next;
 gLinkQueueIrq=OS_DisableInterrupts();
 channel=0;goto check;
 loop: packet=(void *)gLinkQueueHead[channel];while(packet){next=M2C_FIELD(packet,void **,LINK_PACKET_NEXT);gLinkQueueHead[channel]=(s32)next;if(next)M2C_FIELD(next,s32 *,LINK_PACKET_PREV)=0;Link_FreePacket(packet);packet=(void *)gLinkQueueHead[channel];}gLinkQueueCount[channel]=0;channel++;
 check:if(channel<LINK_CHANNEL_COUNT)goto loop;
 OS_RestoreInterrupts(gLinkQueueIrq);
}

#pragma opt_common_subs off
/* Insert a link packet into a channel's packet queue, keeping the queue ordered
   ascending by the packet's key field.  Returns the new queue length, or -1 for
   a null packet or a channel outside 0..LINK_CHANNEL_COUNT-1. */
s32 Link_InsertPacket(void *packet, u8 channel){
s32 OS_DisableInterrupts(void);void OS_RestoreInterrupts(s32);
extern s32 gLinkQueueHead[],gLinkQueueTail[],gLinkQueueCount[];
extern s32 gLinkQueueIrq;
void *node;
if(!packet)return -1;
if(channel>=3)return -1;
gLinkQueueIrq=OS_DisableInterrupts();
if(!gLinkQueueHead[channel]){
gLinkQueueHead[channel]=(s32)packet;
M2C_FIELD(packet,s32*,LINK_PACKET_PREV)=0;
M2C_FIELD((void*)gLinkQueueHead[channel],s32*,LINK_PACKET_NEXT)=0;
gLinkQueueTail[channel]=gLinkQueueHead[channel];
}else{
node=(void*)gLinkQueueTail[channel];
while(node){
if(M2C_FIELD(node,u32*,LINK_PACKET_KEY)<M2C_FIELD(packet,u32*,LINK_PACKET_KEY)){
M2C_FIELD(packet,s32*,LINK_PACKET_PREV)=(s32)node;
M2C_FIELD(packet,s32*,LINK_PACKET_NEXT)=M2C_FIELD(node,s32*,LINK_PACKET_NEXT);
M2C_FIELD(node,s32*,LINK_PACKET_NEXT)=(s32)packet;
if(M2C_FIELD(packet,s32*,LINK_PACKET_NEXT))M2C_FIELD((void*)M2C_FIELD(packet,s32*,LINK_PACKET_NEXT),s32*,LINK_PACKET_PREV)=(s32)packet;
if(node==(void*)gLinkQueueTail[channel])gLinkQueueTail[channel]=(s32)packet;
goto done;
}
node=(void*)M2C_FIELD(node,s32*,LINK_PACKET_PREV);
}
M2C_FIELD(packet,s32*,LINK_PACKET_PREV)=0;
M2C_FIELD(packet,s32*,LINK_PACKET_NEXT)=gLinkQueueHead[channel];
M2C_FIELD((void*)gLinkQueueHead[channel],s32*,LINK_PACKET_PREV)=(s32)packet;
gLinkQueueHead[channel]=(s32)packet;
}
done:
gLinkQueueCount[channel]++;
OS_RestoreInterrupts(gLinkQueueIrq);
return gLinkQueueCount[channel];
}
/* Return the packet at the head of link channel `channel`'s send queue without
 * removing it (NULL when the queue is empty), reading the head with interrupts
 * disabled. */
void *Link_PeekPacket(s32 channel) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern s32 gLinkQueueIrq;
    extern s32 gLinkQueueHead[];
    gLinkQueueIrq = OS_DisableInterrupts();
    if (gLinkQueueHead[channel] != 0) {
        OS_RestoreInterrupts(gLinkQueueIrq);
        return (void *)gLinkQueueHead[channel];
    }
    OS_RestoreInterrupts(gLinkQueueIrq);
    return NULL;
}

/* Remove the first packet from `channel`'s link queue with interrupts disabled and
 * return how many packets the queue still holds. */
s32 Link_PopPacket(s32 channel) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern s32 gLinkQueueIrq;
    extern s32 gLinkQueueHead[];
    extern s32 gLinkQueueCount[];
    void *packet;
    gLinkQueueIrq = OS_DisableInterrupts();
    packet = (void *)gLinkQueueHead[channel];
    if (packet != NULL) {
        void *next = M2C_FIELD(packet, void **, LINK_PACKET_NEXT);
        gLinkQueueHead[channel] = (s32)next;
        gLinkQueueCount[channel] = gLinkQueueCount[channel] - 1;
        if (next != NULL) {
            M2C_FIELD(next, s32 *, LINK_PACKET_PREV) = 0;
        }
    }
    OS_RestoreInterrupts(gLinkQueueIrq);
    return gLinkQueueCount[channel];
}

/* Number of packets currently queued on link channel `channel` (0..2). */
s32 Link_GetQueueCount(s32 channel) {
    extern s32 gLinkQueueCount[];
    return gLinkQueueCount[channel];
}

/* Resets one of the LINK_CHANNEL_COUNT link voice-channel states
 * (LinkChannelState, LINK_CHANNEL_STRIDE bytes) for channel `index` and
 * `channelId`: clears its playback timing, backlog and packet fields, restores
 * the two processing defaults at +4 and +0x8C and marks the channel ready at
 * +0x5C. */
void Link_InitChannelState(void *state, s32 index, s32 channelId) {
    M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);
    MI_CpuFill8(state, 0, 0x28);
    M2C_FIELD(state, s32 *, 4) = 0x134DF;
    M2C_FIELD(state, s32 *, 0x28) = 0;
    M2C_FIELD(state, s32 *, 0x2C) = 0;
    M2C_FIELD(state, s32 *, 0x34) = index;
    M2C_FIELD(state, s32 *, 0x38) = channelId;
    M2C_FIELD(state, s32 *, 0x7C) = 0;
    M2C_FIELD(state, s32 *, 0x80) = 0;
    M2C_FIELD(state, s32 *, 0x84) = 0;
    M2C_FIELD(state, s32 *, 0x88) = 0;
    M2C_FIELD(state, s32 *, 0x8C) = 0x134DF;
    M2C_FIELD(state, s32 *, 0x90) = 0;
    M2C_FIELD(state, s32 *, 0x4C) = 0;
    M2C_FIELD(state, s32 *, 0x44) = 0;
    M2C_FIELD(state, s32 *, 0x48) = 0;
    M2C_FIELD(state, s32 *, 0x6C) = 0;
    M2C_FIELD(state, s32 *, 0x70) = 0;
    M2C_FIELD(state, s32 *, 0x50) = 0;
    M2C_FIELD(state, s32 *, 0x54) = 0;
    M2C_FIELD(state, s32 *, 0x58) = 0;
    M2C_FIELD(state, s32 *, 0x5C) = 1;
    M2C_FIELD(state, s32 *, 0x3C) = 0;
    M2C_FIELD(state, s32 *, 0x40) = 0;
    M2C_FIELD(state, s32 *, 0x30) = 0;
}

/* Release a link voice-channel state: free the packet it is playing, clear that
 * slot and mark the state unused (channel id -1). */
void Link_ReleaseChannelState(LinkChannelState *channel) {
    M2C_UNK Link_FreePacket();
    if (channel->current != NULL) {
        Link_FreePacket(channel->current);
        channel->current = NULL;
    }
    channel->id = -1;
}

/* Advance a link channel's packet playback: free the packet it is playing now,
 * make `packet` the channel's current packet and pop the next queued packet of
 * the channel's queue. */
void Link_AdvancePacket(void *state, void *packet) {
    M2C_UNK Link_PopPacket(s32);
    if (((LinkChannelState *)state)->current != 0) {
        Link_FreePacket();
    }
    ((LinkChannelState *)state)->current = packet;
    Link_PopPacket(((LinkChannelState *)state)->index);
}

/* Reset a link channel's sequence tracking to `sequence`: the last wire sequence,
 * the resync point, the rollover accumulator and the pending-init flag. */
void Link_ResetChannelSequence(LinkChannelState *channel, u32 sequence) {
    channel->lastWireSeq = (s16)sequence;
    channel->resyncSeq = 0x10001;
    channel->seqRollover = 0;
    channel->seqInitPending = 0;
}

/* Keys an incoming link packet with its 32-bit sequence number: the wire carries
 * only the low 16 bits, so the channel's last sequence (+0x68) and its 0x10000
 * rollover accumulator (+0x60) extend it, and the result is stored as the
 * packet's ordering key (+0x18). A sequence just behind the last one is expected
 * after a gap (+0x64); anything else out of order returns 0 without keying. */
s32 Link_AssignPacketSequence(void *channel, void *packet, u32 seq) {
    u16 lastSeq;
    u16 delta;

    lastSeq = M2C_FIELD(channel, u16 *, 0x68);
    delta = (u16)(seq - lastSeq);
    if (delta < 0xBB8U) {
        if (seq < (u32)lastSeq) {
            M2C_FIELD(channel, s32 *, 0x60) = M2C_FIELD(channel, s32 *, 0x60) + 0x10000;
        }
        M2C_FIELD(channel, u16 *, 0x68) = (u16)seq;
    } else if (delta <= 0xFF9CU) {
        if (seq == M2C_FIELD(channel, s32 *, 0x64)) {
            Link_ResetChannelSequence(channel, seq);
            M2C_FIELD(channel, s32 *, 0x54) = (s32)(u16)(seq - 1);
        } else {
            M2C_FIELD(channel, s32 *, 0x64) = (s32)(u16)(seq + 1);
            return 0;
        }
    } else {
        u32 extendedSeq = seq + M2C_FIELD(channel, s32 *, 0x60);
        if (extendedSeq > (u32)(M2C_FIELD(channel, s32 *, 0x54) + 0xFF9C)) {
            M2C_FIELD(packet, s32 *, 0x18) = (s32)(extendedSeq - 0x10000);
            return 1;
        }
    }
    M2C_FIELD(packet, s32 *, 0x18) = (s32)(seq + M2C_FIELD(channel, s32 *, 0x60));
    return 1;
}

#pragma opt_propagation off
#pragma optimization_level 3
s32 func_ov010_02223b18(void *arg0, void *arg1);
#pragma opt_propagation reset
#pragma optimization_level reset
/* Create a per-peer voice-link exchange context for `peerId`: nothing is done
 * while the link is off (mode 0) or runs through the single shared context
 * (mode 2); otherwise a context is taken from the free list. */
s32 VoiceLink_CreatePeerContext(s32 peerId);

/* Release a voice-chat context: clear its valid flag and put it back at the head
 * of the link state's free list (unlinking it from the active list), or in the
 * link's single-context mode only clear the global context's session state. */
s32 VoiceLink_ReleaseContext(VoiceLinkContext *context);

/* Build one control packet (kind 0xFF) for a voice-link protocol step: check the
 * context and the buffer, write the packet header for `step` and check that step
 * against the protocol table.  In link mode 1 starting an exchange is refused
 * while another context is still waiting.  Returns 0 on success, -1 for a bad
 * argument and -3 when the link refuses the step. */
s32 VoiceLink_BuildControlPacket(void *context, s32 step, void *packet, u32 size);

/* Try to send a voice-link control step: in link mode 2 (the single shared
 * context) the step is refused with -3, otherwise it goes out to the peer. */
s32 VoiceLink_TrySendControlStep(s32 context, s32 step);

