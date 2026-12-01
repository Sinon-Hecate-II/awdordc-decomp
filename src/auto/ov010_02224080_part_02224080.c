/* Split from ov010_02224080.c; original range 0x02224080–0x02224748. */
#include "common.h"
typedef struct PoolEntry0222415c { u8 data[20]; struct PoolEntry0222415c *next; } PoolEntry0222415c;
extern s32 data_ov010_0222d920[4];
extern s32 data_ov010_0222d914[3];
extern u8 gControlReplyTypes[8];
extern u8 gDataReplyTypes[8];

/* Build the packet of an exchange step into the caller's buffer: check the
 * arguments and the step, write the packet header, and when the exchange starts
 * (step 0) set the context's peer mask and make sure no other exchange context
 * is waiting and that the first transition is allowed.  Returns 0 when the
 * packet may be sent, -1 for a bad argument and -3 for a refused step. */
s32 VoiceLink_BuildStepPacket(void *context, s32 step, void *packet, u32 size) {
    M2C_UNK VoiceLink_InitPacket(void *, void *, u8);
    s32 VoiceLink_NoOtherContextWaiting(void *);
    s32 VoiceLink_CheckStartStep(void *, void *);
    extern M2C_UNK gLinkConfig;

    if (context == NULL) {
        return -1;
    }
    if (size < 0x10) {
        return -1;
    }
    if ((step < 0) || (step >= 6)) {
        return -3;
    }
    ((VoiceLinkPacket *) packet)->kind = 0;
    VoiceLink_InitPacket(context, packet, (u8) step);
    if (step == 0) {
        if ((M2C_FIELD(&gLinkConfig, s32 *, LINK_CONFIG_MODE) == 1) && (((VoiceLinkContext *) context)->step == 4)) {
            if (VoiceLink_NoOtherContextWaiting(context) == 0) {
                return -3;
            }
        }
        ((VoiceLinkContext *) context)->peerMask = ((VoiceLinkContext *) context)->peerId ? (1 << ((VoiceLinkContext *) context)->peerId) : 1;
    }
    if (VoiceLink_CheckStartStep(context, packet) == 0) {
        return -3;
    }
    return 0;
}

/* Send the packet of one voice-link exchange step: the shared-context link mode
 * (2) has no per-peer exchange to step and refuses with -3. */
s32 VoiceLink_TrySendStep(VoiceLinkContext *context, s32 step) {
    s32 VoiceLink_SendPacket(void *, s32);
    extern M2C_UNK gLinkConfig;

    if (M2C_FIELD(&gLinkConfig, s32 *, LINK_CONFIG_MODE) == 2) return -3;
    return VoiceLink_SendPacket(context, step);
}

#pragma opt_strength_reduction off
/* Initialise the voice-chat link from its config: use the caller's context pool
 * to build the state's free list, clear the working and scratch contexts, reset
 * the link state and seed the link's LCG. */
s32 VoiceLink_Init(VoiceLinkConfig *config) {
extern M2C_UNK gVoiceLinkState,gVoiceLinkContext,gVoiceLinkScratchContext,gLinkConfig;
void MI_CpuFill8(void*,s32,u32);u64 GetSystemTick(void);
u32 i,offset;void *pool=config->contextPool;
if(!pool||!config->contextCount||config->contextCount>VOICE_LINK_CONTEXT_MAX)return 0;
((VoiceLinkState *)&gVoiceLinkState)->freeList=config->contextPool;
MI_CpuFill8(pool,0,config->contextCount*sizeof(VoiceLinkContext));
MI_CpuFill8(&gVoiceLinkContext,0,sizeof(VoiceLinkContext));
MI_CpuFill8(&gVoiceLinkScratchContext,0,sizeof(VoiceLinkContext));
i=0;
if(config->contextCount-1){offset=0;do{
M2C_FIELD((u8 *)((VoiceLinkState *)&gVoiceLinkState)->freeList+offset,void**,0x14)=(u8 *)((VoiceLinkState *)&gVoiceLinkState)->freeList+ (++i)*sizeof(VoiceLinkContext);
offset+=sizeof(VoiceLinkContext);
}while(i<config->contextCount-1);}
M2C_FIELD((u8 *)((VoiceLinkState *)&gVoiceLinkState)->freeList+config->contextCount*sizeof(VoiceLinkContext),s32*,-4)=0;
((VoiceLinkState *)&gVoiceLinkState)->activeList=0;
((VoiceLinkState *)&gVoiceLinkState)->peerMask=0;
((VoiceLinkState *)&gVoiceLinkState)->unk00=0;
M2C_FIELD(&gLinkConfig,s32*,0x14)=0;
((VoiceLinkState *)&gVoiceLinkState)->getTick=GetSystemTick;
((VoiceLinkState *)&gVoiceLinkState)->randMul=0x5d588b65;
((VoiceLinkState *)&gVoiceLinkState)->randAdd=0x269ec3;
return 1;
}
#pragma opt_strength_reduction reset
/* Put both exchange-context lists of the voice-chat link back to empty: no
 * context is in use and none is idle. */
void VoiceLink_ResetContextLists(void) {
    extern M2C_UNK gVoiceLinkState;

    ((VoiceLinkState *)&gVoiceLinkState)->activeList = NULL;
    ((VoiceLinkState *)&gVoiceLinkState)->freeList = NULL;
}

/* Drops the voice-chat link's active exchange once it has been idle for longer
 * than gVoiceLinkTimeoutTicks: clear the activity stamp and the exchange state,
 * send a control packet and tell the link layer about the timeout. */
void VoiceLink_CheckTimeout(void) {
    u64 GetSystemTick(void);
    M2C_UNK VoiceLink_SendControl(s32);
    extern M2C_UNK gLinkConfig;
    extern M2C_UNK gVoiceLinkState;
    extern M2C_UNK gVoiceLinkTimeoutTicks;
    extern M2C_UNK gVoiceLinkContext;
    u64 now;
    u64 last;

    now = GetSystemTick();
    if (((LinkConfig *) &gLinkConfig)->mode != 2) {
        return;
    }
    if (((LinkConfig *) &gLinkConfig)->control == 0) {
        return;
    }
    last = ((VoiceLinkState *) &gVoiceLinkState)->lastActivity;
    if (last == 0) {
        return;
    }
    if (now - last <= M2C_FIELD(&gVoiceLinkTimeoutTicks, u64 *, 0)) {
        return;
    }
    M2C_FIELD(&gVoiceLinkState, s32 *, 8) = 0;
    M2C_FIELD(&gVoiceLinkState, s32 *, 0xC) = 0;
    ((VoiceLinkState *) &gVoiceLinkState)->sessionState = 0;
    ((VoiceLinkState *) &gVoiceLinkState)->substate = 0;
    VoiceLink_SendControl(0);
    ((LinkConfig *) &gLinkConfig)->notify(
        ((VoiceLinkState *) &gVoiceLinkState)->peerId, LINK_NOTIFY_TIMEOUT, &gVoiceLinkContext,
        ((LinkConfig *) &gLinkConfig)->notifyArg);
}

/* Receive dispatcher for a voice-chat link packet: accept only a full-size packet
 * sent by the expected player to this one, then hand a short-header packet to the
 * short-packet handler and a full one to the peer or control handler, chosen by
 * the link config.  Returns whether a reply has to be sent. */
s32 VoiceLink_HandlePacket(s32 peerId, VoiceLinkPacket *packet, s32 size, M2C_UNK reply) {
    s32 VoiceLink_HandlePeerPacket(void *, M2C_UNK);
    s32 VoiceLink_HandleControlPacket(void *, M2C_UNK);
    s32 VoiceLink_HandleShortPacket(void *, M2C_UNK);
    extern M2C_UNK gLinkConfig;

    if (size != VOICE_LINK_PACKET_SIZE) {
        return 0;
    }
    if ((packet->sender != peerId) || (packet->target != M2C_FIELD(&gLinkConfig, u8 *, LINK_CONFIG_LOCAL_ID))) {
        return 0;
    }
    if (packet->headerSize != VOICE_LINK_PACKET_SIZE) {
        return VoiceLink_HandleShortPacket(packet, reply);
    }
    if (M2C_FIELD(&gLinkConfig, s32 *, LINK_CONFIG_CONTROL) == 0) {
        return VoiceLink_HandlePeerPacket(packet, reply);
    }
    return VoiceLink_HandleControlPacket(packet, reply);
}

/* Take an idle exchange context off the link's free list, initialise it for peer
 * `peerId` and push it onto the active list. Returns NULL when the peer id is out
 * of range, is our own id, or no context is free. */
void *VoiceLink_AllocContext(u32 peerId) {
void VoiceLink_InitContext(); extern M2C_UNK gLinkConfig,gVoiceLinkState;
VoiceLinkContext *context;
if(peerId>=32)return 0;
if(peerId==M2C_FIELD(&gLinkConfig,u8 *,LINK_CONFIG_LOCAL_ID))return 0;
context=((VoiceLinkState *)&gVoiceLinkState)->freeList;
if(!context)return 0;
((VoiceLinkState *)&gVoiceLinkState)->freeList=context->next;
VoiceLink_InitContext(context,peerId);
context->next=((VoiceLinkState *)&gVoiceLinkState)->activeList;
((VoiceLinkState *)&gVoiceLinkState)->activeList=context;
return context;
}

/* Build the control packet (kind 0xFF) of one voice-link protocol step into a local
 * buffer and transmit it: the packet builder's error is returned as is, and a transmit
 * that reached no peer reports -4. */
s32 VoiceLink_SendControlPacket(void *context, s32 step) {
    s32 VoiceLink_BuildControlPacket(void *, M2C_UNK, void *, u32);
    s32 VoiceLink_TransmitPacket(void *, void *);
    u8 packet[0x10];
    s32 result;

    result = VoiceLink_BuildControlPacket(context, step, packet, 0x10);
    if (result != 0) {
        return result;
    }
    if (VoiceLink_TransmitPacket(context, packet) != 0) {
        return 0;
    }
    return -4;
}

/* Build the step packet of one voice-link protocol step into a local buffer and
 * transmit it: the packet builder's error is returned as is, and a transmit that
 * reached no peer reports -4. */
s32 VoiceLink_SendPacket(void *context, s32 step) {
    u8 packet[0x10];
    s32 result;
    s32 VoiceLink_TransmitPacket(void *, void *);

    result = VoiceLink_BuildStepPacket(context, step, packet, 0x10);
    if (result != 0) {
        return result;
    }
    if (VoiceLink_TransmitPacket(context, packet) != 0) {
        return 0;
    }
    return -4;
}

/* Fill a broadcast packet from its exchange context: for a packet whose flag byte
 * is 1, copy the context's peer id and the link's connected-peer mask into the
 * packet's peer id and sequence fields. */
void VoiceLink_SetPacketFromContext(VoiceLinkContext *context, VoiceLinkPacket *packet) {
    extern M2C_UNK gVoiceLinkState;

    if (packet->flag != 1) {
        return;
    }
    packet->peerId = context->peerId;
    packet->sequence = ((VoiceLinkState *) &gVoiceLinkState)->peerMask;
}

/* Send the reply packet to every connected peer except ourselves, counting the
 * sends that succeed; when the packet's flag asks for it, record the connected
 * peer set in the exchange context. Returns -4 when nothing could be sent. */
s32 VoiceLink_BroadcastPacket(void *context, void *packet) {
    s32 SendTransferToPeer(u8, void *, u32);
    extern M2C_UNK gLinkConfig;
    extern M2C_UNK gVoiceLinkState;
    M2C_UNK contextPtr;
    s32 mask;
    s32 sent;
    u8 peer;
    u8 flag;

    contextPtr = (M2C_UNK) context;
    sent = 0;
    VoiceLink_SetPacketFromContext(context, packet);
    peer = 0;
    do {
        if (peer != 0) {
            mask = 1 << peer;
        } else {
            mask = 1;
        }
        if ((M2C_FIELD(&gVoiceLinkState, u32 *, 4) & mask) &&
            (peer != M2C_FIELD(&gLinkConfig, u8 *, 0))) {
            M2C_FIELD(packet, u8 *, 9) = peer;
            if (SendTransferToPeer(peer, packet, 0x10) != 0) {
                sent += 1;
            }
        }
        peer += 1;
    } while (peer < 0x20);
    flag = M2C_FIELD(packet, u8 *, 0xa);
    if (flag == 1) {
        M2C_FIELD((void *) contextPtr, s32 *, 8) = M2C_FIELD(&gVoiceLinkState, s32 *, 4);
    } else if (flag == 0) {
        M2C_FIELD((void *) contextPtr, s32 *, 8) = 0;
    }
    if (sent == 0) {
        return -4;
    }
    return 0;
}

/* Build and broadcast a voice-link control packet (kind 0xFF, handshake step 4):
 * `flag` is stored in the packet's flag byte, which the broadcast uses to record
 * or clear the exchange's peer mask. */
M2C_UNK VoiceLink_SendControl(s32 flag) {
 extern M2C_UNK gVoiceLinkContext;
 M2C_UNK VoiceLink_InitPacket(void *,void *,u8);
 u8 packet[VOICE_LINK_PACKET_SIZE];
 ((VoiceLinkPacket *)packet)->kind=0xff;
 VoiceLink_InitPacket(&gVoiceLinkContext,packet,4);
 ((VoiceLinkPacket *)packet)->flag=flag;
 VoiceLink_BroadcastPacket(&gVoiceLinkContext,packet);
}

#pragma opt_propagation off
/* Recycle an exchange context for peer `peerId`: clear all 0x18 bytes, mark it in
 * use with the link config's mode and reset its protocol step. */
void VoiceLink_InitContext(void *context, s32 peerId) {
 extern M2C_UNK gLinkConfig;
 u8 zero;
 u32 i;
 u8 *ptr;
 ptr=(u8 *)context;i=6;zero=0;
 do {ptr[0]=zero;ptr[1]=zero;ptr[2]=zero;ptr[3]=zero;ptr+=4;}while(--i);
 ((VoiceLinkContext *)context)->valid=M2C_FIELD(&gLinkConfig,s32 *,LINK_CONFIG_MODE);
 ((VoiceLinkContext *)context)->step=0;
 ((VoiceLinkContext *)context)->peerId=peerId;
}
#pragma opt_propagation reset
/* Send one packet of a voice-link exchange: a control packet of subtype 4 is
 * broadcast to the connected peer set, every other packet goes to the exchange's
 * own peer. Returns 0 when the send failed, 1 on success. */
s32 VoiceLink_TransmitPacket(void *context, void *packet) {
    s32 SendTransferToPeer(u8, void *, u32);
    if (((VoiceLinkPacket *) packet)->kind == 0xff && ((VoiceLinkPacket *) packet)->subtype == 4) {
        VoiceLink_BroadcastPacket(context, packet);
    } else {
        if (SendTransferToPeer(((VoiceLinkContext *) context)->peerId, packet, VOICE_LINK_PACKET_SIZE) == 0) return 0;
    }
    return 1;
}

/* Works out the reply type for a voice-chat link packet: control packets and
   non-first data subtypes take theirs from the packet subtype tables, while the
   first data subtype picks it from the exchange's current step.  Every answer
   records the packet's peer id in the context and refreshes its peer mask. */
u8 VoiceLink_GetReplyType(u8 *a,u8 *b){
    VoiceLinkPacket *packet=(VoiceLinkPacket *)a;
    VoiceLinkContext *context=(VoiceLinkContext *)b;
    s32 step;
    context->packetPeerId = packet->peerId;
    if (packet->kind == 0xFF) {
        if (packet->subtype == 0) {
            context->peerMask = context->peerId ? (1 << context->peerId) : 1;
        }
        return gControlReplyTypes[packet->subtype];
    }
    if (packet->kind == 0) {
        if (packet->subtype == 0) {
            step = context->step;
            if (step == 1) {
                context->peerMask = context->peerId ? (1 << context->peerId) : 1;
                return 7;
            }
            if (step == 5) return 9;
            return 12;
        }
        return gDataReplyTypes[packet->subtype];
    }
    return 12;
}

/* Fill in the fixed header of a voice-link packet: the magic and header size, the
 * exchange step as the packet subtype, the local player as both sender and peer
 * id, the context's peer as the target, and a zero flag and sequence number. */
M2C_UNK VoiceLink_InitPacket(void *context, void *packet, u8 step) {
    extern M2C_UNK gLinkConfig;
    VoiceLinkPacket *p = packet;
    VoiceLinkContext *ctx = context;

    p->magic = VOICE_LINK_PACKET_MAGIC;
    p->headerSize = VOICE_LINK_PACKET_SIZE;
    p->subtype = step;
    p->sender = ((LinkConfig *) &gLinkConfig)->localId;
    p->target = ctx->peerId;
    p->flag = 0;
    p->peerId = ((LinkConfig *) &gLinkConfig)->localId;
    p->sequence = 0;
    return 0;
}

s32 VoiceLink_AdvanceStep(void *a, void *b);

/* Returns 1 when no exchange context other than `context` is waiting on
 * handshake step 2, i.e. when no other exchange has a reply in flight. */
s32 VoiceLink_NoOtherContextWaiting(void *context);

#pragma opt_propagation off
s32 VoiceLink_CheckStartStep(void *a,void *b);
#pragma opt_propagation reset
/* Find the exchange context serving peerId: link mode 2 keeps one shared context
 * (returned only for the peer being served), otherwise search the active list. */
s32 *VoiceLink_FindContext(u8 peerId);

/* Serve a voice-chat peer packet: dispatch it to the exchange context of its
 * sender (starting one when there is none), advance the handshake and fill the
 * reply with the reply type and the context. Returns nonzero when there is a
 * reply to send. */
s32 VoiceLink_HandlePeerPacket(void *packet, M2C_UNK reply);

/* Serve a voice-chat control packet: match it to the active exchange (or start
 * one for its sender), advance the handshake step, and fill out[0] with the
 * reply packet type and out[4] with the exchange context. */
s32 VoiceLink_HandleControlPacket(void *arg0,M2C_UNK out);

/* Handle a voice-link packet whose header is shorter than a full packet: a
 * connect packet is ignored; otherwise the sender's exchange context (or the
 * scratch context when it has none) is released with a step-2 packet, and a
 * reply is queued when the sender has a context. */
s32 VoiceLink_HandleShortPacket(void *arg0, M2C_UNK arg1);

/* Serve a voice-chat connect packet: set the reply's type and context for the
 * exchange (9/5 on a peer's connect, 7/6 on ours) and advance the link state's
 * session/substate machine; a packet flag other than 0 or 1 is ignored. */
s32 VoiceLink_HandleConnectPacket(void *packet,void *reply);

/* Build the link's packet free list: the caller's 32-byte aligned buffer of
 * size bytes is cleared and carved into LINK_PACKET_SIZE-byte packets that are
 * threaded onto gLinkPacketPool.freeList. The packet count must be within
 * LINK_PACKET_POOL_MIN..LINK_PACKET_POOL_MAX. Returns 1 on success, 0 when the
 * buffer or its size is unusable. */
s32 VoiceLink_InitPacketPool(void *buf,u32 size);

/* Empty the link's packet allocator: no packet buffer is free and the pool has
 * no base buffer. */
void VoiceLink_ResetPacketPool(void);

/* Take a packet buffer off the link's packet free list with interrupts held off;
 * returns NULL when the pool has no free buffer. */
void *Link_AllocPacket(void);

/* Give a packet buffer back to the link's packet pool: push it onto the free
 * list with interrupts held off. */
void Link_FreePacket(void *packet);

#pragma optimization_level 3
#pragma peephole off
void VoiceActivity_Reset(void);
#pragma scheduling reset
#pragma opt_common_subs reset
#pragma peephole reset
#pragma optimization_level 4
/* Copy the voice-activity detector's state into the caller's snapshot: the
 * speaking flag, the last level, and the silence tuning and window.  A null
 * destination is ignored. */
void VoiceActivity_CopyState(s32 *out);

