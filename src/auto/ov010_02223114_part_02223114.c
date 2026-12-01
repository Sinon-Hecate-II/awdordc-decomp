/* Split from ov010_02223114.c; original range 0x02223114–0x022232E0. */
#include "common.h"

/* The pending-send queue: +0x00 head (oldest packet), +0x04 tail. */
extern s32 gLinkPendingList;

s32 VoiceChat_DecodePendingPackets(void) {
    s32 Link_GetPendingHead(void);
    s32 Link_GetPendingCount(s32);
    M2C_UNK VoiceChat_DecodePacket(void *, void *, s32);
    void *Link_FindPendingPacket(s32);
    M2C_UNK Link_UnlinkPendingPacket(void *);
    void VoiceCodec_DecodeMuLaw();
    M2C_UNK VoiceCodec_DecodePcm8(void *, void *, s32);
    s32 Link_InsertPacket(void *, u8);
    M2C_UNK Link_FreePacket();
    s32 i;
    s32 type;
    s32 count;
    s32 id;
    void *head;
    void *item;
    void *old;
    head = (void *)Link_GetPendingHead();
    if (head == NULL) return 0;
    id = M2C_FIELD(head, u8 *, 0x11);
    count = Link_GetPendingCount(id);
    i = 0;
    if (count > 0) {
        do {
            item = Link_FindPendingPacket(id);
            type = M2C_FIELD(item, s32 *, 0xC);
            if (type >= 2) {
                VoiceChat_DecodePacket(M2C_FIELD(item, void **, 0x474), (s8 *)item + 0x1C, M2C_FIELD(item, s32 *, 0x14));
            } else {
                old = M2C_FIELD(item, void **, 0x474);
                if (type == 1) VoiceCodec_DecodeMuLaw(old, (s8 *)item + 0x1C);
                else VoiceCodec_DecodePcm8(old, (s8 *)item + 0x1C, M2C_FIELD(item, s32 *, 0x14));
            }
            M2C_FIELD(item, void **, 0x474) = (s8 *)item + 0x1C;
            Link_UnlinkPendingPacket(item);
            if (Link_InsertPacket(item, M2C_FIELD(item, u8 *, 0x11)) < 0) Link_FreePacket(item);
            i++;
        } while (i < count);
    }
    return count;
}

int __clz(unsigned int);
#pragma intrinsic on
s32 VoiceChat_PlayQueuedFrames(void) {
M2C_UNK SendDataToPlayer(u8,s32,s32);
s32 Link_BuildNextPacket(void);
extern M2C_UNK data_ov010_0222c960, data_ov010_0222edc0;
extern u8 data_ov010_0222be36[];
s32 t,k,idx,i; u8 n;
if(M2C_FIELD(&data_ov010_0222c960,s32*,0x20)==0)return 1;
if(M2C_FIELD(&data_ov010_0222c960,s32*,0xF08)==0){
t=Link_BuildNextPacket();M2C_FIELD(&data_ov010_0222c960,s32*,0xF08)=t;
if(t && M2C_FIELD(&data_ov010_0222c960,s32*,0x18)) t=0; else t=1; return t;
}
n=1;
if(M2C_FIELD(&data_ov010_0222edc0,s32*,0x10)==2){
idx=M2C_FIELD(&data_ov010_0222c960,s32*,0xF10)++;
n=(data_ov010_0222be36+M2C_FIELD(&data_ov010_0222c960,s32*,0xF14)*3)[idx];
}
i=0; goto test;
loop: {
u32 bits=M2C_FIELD(&data_ov010_0222c960,u32*,0xF0C);
k=__builtin_clz(bits);if(k==32)goto done;
M2C_FIELD(&data_ov010_0222c960,u32*,0xF0C)=bits&~(0x80000000U>>k);
SendDataToPlayer((u8)(31-k),M2C_FIELD(&data_ov010_0222c960,s32*,0xF08),M2C_FIELD(&data_ov010_0222c960,s32*,12));
if(!M2C_FIELD(&data_ov010_0222c960,s32*,0xF0C)){
M2C_FIELD(&data_ov010_0222c960,s32*,0xF00)++;
M2C_FIELD(&data_ov010_0222c960,s32*,0xF08)=0;
M2C_FIELD(&data_ov010_0222c960,s32*,0xF0C)=0;
goto done;
}
}i++; test: if(i<n)goto loop; done: return 1;
}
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
void Link_FreeChannelQueuedPackets(s32 channel);

/* Free every packet queued on all three link channels and reset each channel's
 * queue count, with the queue interrupt state saved and restored. */
void Link_FreeAllQueuedPackets(void);

#pragma opt_common_subs off
/* Insert a link packet into a channel's packet queue, keeping the queue ordered
   ascending by the packet's key field.  Returns the new queue length, or -1 for
   a null packet or a channel outside 0..LINK_CHANNEL_COUNT-1. */
s32 Link_InsertPacket(void *packet, u8 channel);
/* Return the packet at the head of link channel `channel`'s send queue without
 * removing it (NULL when the queue is empty), reading the head with interrupts
 * disabled. */
void *Link_PeekPacket(s32 channel);

/* Remove the first packet from `channel`'s link queue with interrupts disabled and
 * return how many packets the queue still holds. */
s32 Link_PopPacket(s32 channel);

/* Number of packets currently queued on link channel `channel` (0..2). */
s32 Link_GetQueueCount(s32 channel);

/* Resets one of the LINK_CHANNEL_COUNT link voice-channel states
 * (LinkChannelState, LINK_CHANNEL_STRIDE bytes) for channel `index` and
 * `channelId`: clears its playback timing, backlog and packet fields, restores
 * the two processing defaults at +4 and +0x8C and marks the channel ready at
 * +0x5C. */
void Link_InitChannelState(void *state, s32 index, s32 channelId);

/* Release a link voice-channel state: free the packet it is playing, clear that
 * slot and mark the state unused (channel id -1). */
void Link_ReleaseChannelState(LinkChannelState *channel);

/* Advance a link channel's packet playback: free the packet it is playing now,
 * make `packet` the channel's current packet and pop the next queued packet of
 * the channel's queue. */
void Link_AdvancePacket(void *state, void *packet);

/* Reset a link channel's sequence tracking to `sequence`: the last wire sequence,
 * the resync point, the rollover accumulator and the pending-init flag. */
void Link_ResetChannelSequence(LinkChannelState *channel, u32 sequence);

/* Keys an incoming link packet with its 32-bit sequence number: the wire carries
 * only the low 16 bits, so the channel's last sequence (+0x68) and its 0x10000
 * rollover accumulator (+0x60) extend it, and the result is stored as the
 * packet's ordering key (+0x18). A sequence just behind the last one is expected
 * after a gap (+0x64); anything else out of order returns 0 without keying. */
s32 Link_AssignPacketSequence(void *channel, void *packet, u32 seq);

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

