/* Split from ov010_02224080.c; original range 0x022248F4–0x02224F28. */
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
s32 VoiceLink_BuildStepPacket(void *context, s32 step, void *packet, u32 size);

/* Send the packet of one voice-link exchange step: the shared-context link mode
 * (2) has no per-peer exchange to step and refuses with -3. */
s32 VoiceLink_TrySendStep(VoiceLinkContext *context, s32 step);

#pragma opt_strength_reduction off
/* Initialise the voice-chat link from its config: use the caller's context pool
 * to build the state's free list, clear the working and scratch contexts, reset
 * the link state and seed the link's LCG. */
s32 VoiceLink_Init(VoiceLinkConfig *config);
#pragma opt_strength_reduction reset
/* Put both exchange-context lists of the voice-chat link back to empty: no
 * context is in use and none is idle. */
void VoiceLink_ResetContextLists(void);

/* Drops the voice-chat link's active exchange once it has been idle for longer
 * than gVoiceLinkTimeoutTicks: clear the activity stamp and the exchange state,
 * send a control packet and tell the link layer about the timeout. */
void VoiceLink_CheckTimeout(void);

/* Receive dispatcher for a voice-chat link packet: accept only a full-size packet
 * sent by the expected player to this one, then hand a short-header packet to the
 * short-packet handler and a full one to the peer or control handler, chosen by
 * the link config.  Returns whether a reply has to be sent. */
s32 VoiceLink_HandlePacket(s32 peerId, VoiceLinkPacket *packet, s32 size, M2C_UNK reply);

/* Take an idle exchange context off the link's free list, initialise it for peer
 * `peerId` and push it onto the active list. Returns NULL when the peer id is out
 * of range, is our own id, or no context is free. */
void *VoiceLink_AllocContext(u32 peerId);

/* Build the control packet (kind 0xFF) of one voice-link protocol step into a local
 * buffer and transmit it: the packet builder's error is returned as is, and a transmit
 * that reached no peer reports -4. */
s32 VoiceLink_SendControlPacket(void *context, s32 step);

/* Build the step packet of one voice-link protocol step into a local buffer and
 * transmit it: the packet builder's error is returned as is, and a transmit that
 * reached no peer reports -4. */
s32 VoiceLink_SendPacket(void *context, s32 step);

/* Fill a broadcast packet from its exchange context: for a packet whose flag byte
 * is 1, copy the context's peer id and the link's connected-peer mask into the
 * packet's peer id and sequence fields. */
void VoiceLink_SetPacketFromContext(VoiceLinkContext *context, VoiceLinkPacket *packet);

/* Send the reply packet to every connected peer except ourselves, counting the
 * sends that succeed; when the packet's flag asks for it, record the connected
 * peer set in the exchange context. Returns -4 when nothing could be sent. */
s32 VoiceLink_BroadcastPacket(void *context, void *packet);

/* Build and broadcast a voice-link control packet (kind 0xFF, handshake step 4):
 * `flag` is stored in the packet's flag byte, which the broadcast uses to record
 * or clear the exchange's peer mask. */
M2C_UNK VoiceLink_SendControl(s32 flag);

#pragma opt_propagation off
/* Recycle an exchange context for peer `peerId`: clear all 0x18 bytes, mark it in
 * use with the link config's mode and reset its protocol step. */
void VoiceLink_InitContext(void *context, s32 peerId);
#pragma opt_propagation reset
/* Send one packet of a voice-link exchange: a control packet of subtype 4 is
 * broadcast to the connected peer set, every other packet goes to the exchange's
 * own peer. Returns 0 when the send failed, 1 on success. */
s32 VoiceLink_TransmitPacket(void *context, void *packet);

/* Works out the reply type for a voice-chat link packet: control packets and
   non-first data subtypes take theirs from the packet subtype tables, while the
   first data subtype picks it from the exchange's current step.  Every answer
   records the packet's peer id in the context and refreshes its peer mask. */
u8 VoiceLink_GetReplyType(u8 *a,u8 *b);

/* Fill in the fixed header of a voice-link packet: the magic and header size, the
 * exchange step as the packet subtype, the local player as both sender and peer
 * id, the context's peer as the target, and a zero flag and sequence number. */
M2C_UNK VoiceLink_InitPacket(void *context, void *packet, u8 step);

s32 VoiceLink_AdvanceStep(void *a, void *b);

/* Returns 1 when no exchange context other than `context` is waiting on
 * handshake step 2, i.e. when no other exchange has a reply in flight. */
s32 VoiceLink_NoOtherContextWaiting(void *context);

#pragma opt_propagation off
s32 VoiceLink_CheckStartStep(void *a,void *b);
#pragma opt_propagation reset
/* Find the exchange context serving peerId: link mode 2 keeps one shared context
 * (returned only for the peer being served), otherwise search the active list. */
s32 *VoiceLink_FindContext(u8 peerId){
extern M2C_UNK gLinkConfig;extern M2C_UNK gVoiceLinkState;extern M2C_UNK gVoiceLinkContext;
VoiceLinkContext *p=((VoiceLinkState *)&gVoiceLinkState)->activeList;
if(((LinkConfig *)&gLinkConfig)->mode==2){
if(((VoiceLinkState *)&gVoiceLinkState)->sessionState&&((VoiceLinkState *)&gVoiceLinkState)->peerId==peerId)return (s32 *)&gVoiceLinkContext;
return 0;}
while(p){if(p->valid&&p->peerId==peerId)return (s32 *)p;p=p->next;}return 0;
}

/* Serve a voice-chat peer packet: dispatch it to the exchange context of its
 * sender (starting one when there is none), advance the handshake and fill the
 * reply with the reply type and the context. Returns nonzero when there is a
 * reply to send. */
s32 VoiceLink_HandlePeerPacket(void *packet, M2C_UNK reply) {
void VoiceLink_ReleaseContext(void *);
extern M2C_UNK gVoiceLinkScratchContext;
VoiceLinkPacket *pkt=packet;
VoiceLinkReply *out=(VoiceLinkReply *)reply;
void *link,*context; s32 step,step2;
if(pkt->kind==255){
if(pkt->subtype==4)return VoiceLink_HandleConnectPacket(packet,(void*)reply);
if(pkt->subtype==3)return 0;
}
link=VoiceLink_FindContext(pkt->sender);
if(link){
step=VoiceLink_AdvanceStep(link,packet);
if(step!=-2){if(step==-1)return 0;}else{out->type=12;((VoiceLinkContext *)link)->valid=0;out->context=(VoiceLinkContext *)link;return 1;
}
out->type=VoiceLink_GetReplyType(packet,(u8*)link);
out->context=(VoiceLinkContext *)link;((VoiceLinkContext *)link)->step=step;
return out->type!=0;
}
context=VoiceLink_AllocContext(pkt->sender);
if(!context){VoiceLink_InitContext(&gVoiceLinkScratchContext,pkt->sender);VoiceLink_SendPacket(&gVoiceLinkScratchContext,3);return 0;}
step2=VoiceLink_AdvanceStep(context,packet);
if((u32)(step2+2)<=1){VoiceLink_ReleaseContext(context);return 0;}
out->type=VoiceLink_GetReplyType(packet,(u8*)context);out->context=(VoiceLinkContext *)context;((VoiceLinkContext *)context)->step=step2;
return out->type!=0;
}

/* Serve a voice-chat control packet: match it to the active exchange (or start
 * one for its sender), advance the handshake step, and fill out[0] with the
 * reply packet type and out[4] with the exchange context. */
s32 VoiceLink_HandleControlPacket(void *arg0,M2C_UNK out) {
extern s32 gVoiceLinkState,gVoiceLinkContext;
u64 GetSystemTick(void);
s32 n;u32 mask; u8 *p=arg0;
if(((VoiceLinkState *)&gVoiceLinkState)->sessionState==2){
if(((VoiceLinkState *)&gVoiceLinkState)->peerId==((VoiceLinkPacket *)p)->sender){
n=VoiceLink_AdvanceStep(&gVoiceLinkContext,p);
switch(n){case -2:M2C_FIELD(out,s32 *,0)=12;M2C_FIELD(out,s32 *,4)=0;return 1;case -3:case -1:return 0;default:break;}
M2C_FIELD(out,s32 *,0)=VoiceLink_GetReplyType(p,(u8 *)&gVoiceLinkContext);
M2C_FIELD(out,void **,4)=&gVoiceLinkContext;
((VoiceLinkContext *)&gVoiceLinkContext)->step=n;
}else{VoiceLink_SendControl(1);return 0;}
}else{
mask=((VoiceLinkPacket *)p)->sender?(1<<((VoiceLinkPacket *)p)->sender):1;
if(!(((VoiceLinkState *)&gVoiceLinkState)->peerMask&mask))return 0;
((VoiceLinkState *)&gVoiceLinkState)->peerId=((VoiceLinkPacket *)p)->sender;
((VoiceLinkState *)&gVoiceLinkState)->sessionState=2;
((VoiceLinkState *)&gVoiceLinkState)->substate=0;
n=VoiceLink_AdvanceStep(&gVoiceLinkContext,p);
switch(n){case -3:case -2:case -1:((VoiceLinkState *)&gVoiceLinkState)->sessionState=0;return 0;default:break;}
M2C_FIELD(out,s32 *,0)=VoiceLink_GetReplyType(p,(u8 *)&gVoiceLinkContext);
M2C_FIELD(out,void **,4)=&gVoiceLinkContext;
((VoiceLinkContext *)&gVoiceLinkContext)->step=n;
}
if(M2C_FIELD(out,s32 *,0)==10){VoiceLink_SendControl(1);((VoiceLinkState *)&gVoiceLinkState)->lastActivity=GetSystemTick();}
else{VoiceLink_SendControl(0);((VoiceLinkState *)&gVoiceLinkState)->lastActivity=0;}
return 1;
}

/* Handle a voice-link packet whose header is shorter than a full packet: a
 * connect packet is ignored; otherwise the sender's exchange context (or the
 * scratch context when it has none) is released with a step-2 packet, and a
 * reply is queued when the sender has a context. */
s32 VoiceLink_HandleShortPacket(void *arg0, M2C_UNK arg1) {
    void VoiceLink_InitContext();
    s32 *VoiceLink_FindContext(u8);
    s32 VoiceLink_SendPacket(void *, s32);
    extern M2C_UNK gVoiceLinkScratchContext;
    VoiceLinkPacket *packet = (VoiceLinkPacket *) arg0;
    VoiceLinkReply *reply = (VoiceLinkReply *) arg1;
    s32 *context;

    if (packet->kind == 0xFF && packet->subtype == 4) {
        return 0;
    }
    context = VoiceLink_FindContext(packet->sender);
    if (context) {
        reply->type = 2;
        reply->context = (VoiceLinkContext *) context;
        *context = 0;
        VoiceLink_SendPacket(context, 2);
        return 1;
    }
    VoiceLink_InitContext(&gVoiceLinkScratchContext, packet->sender);
    VoiceLink_SendPacket(&gVoiceLinkScratchContext, 2);
    return 0;
}

/* Serve a voice-chat connect packet: set the reply's type and context for the
 * exchange (9/5 on a peer's connect, 7/6 on ours) and advance the link state's
 * session/substate machine; a packet flag other than 0 or 1 is ignored. */
s32 VoiceLink_HandleConnectPacket(void *packet,void *reply){
extern M2C_UNK gLinkConfig,gVoiceLinkState,gVoiceLinkContext;
if(M2C_FIELD(&gLinkConfig,s32*,16)!=2)return 0;
if(M2C_FIELD(&gLinkConfig,u8*,1)!=M2C_FIELD(packet,u8*,8))return 0;
switch(M2C_FIELD(packet,u8*,10)){
case 0:
if(!M2C_FIELD(&gVoiceLinkState,s32*,0x3c))return 0;
if(M2C_FIELD(&gVoiceLinkState,s32*,0x48)==5||M2C_FIELD(&gVoiceLinkState,s32*,0x48)==2)M2C_FIELD(reply,s32*,0)=9;
else M2C_FIELD(reply,s32*,0)=5;
M2C_FIELD(&gVoiceLinkState,s32*,0x3c)=0;
M2C_FIELD(&gVoiceLinkState,s32*,0x48)=0;
M2C_FIELD(reply,void**,4)=&gVoiceLinkContext;
break;
case 1:
M2C_FIELD(&gVoiceLinkState,s32*,0x3c)=2;
if(M2C_FIELD(packet,u8*,11)==M2C_FIELD(&gLinkConfig,u8*,0)){
M2C_FIELD(&gVoiceLinkState,s32*,0x48)=2;M2C_FIELD(reply,s32*,0)=7;
M2C_FIELD(&gVoiceLinkState,u32*,0x44)=M2C_FIELD(packet,u32*,12);
}else{
M2C_FIELD(&gVoiceLinkState,s32*,0x48)=3;M2C_FIELD(reply,s32*,0)=6;
M2C_FIELD(&gVoiceLinkState,u32*,0x44)=M2C_FIELD(packet,u8*,11)?1<<M2C_FIELD(packet,u8*,11):1;
}
M2C_FIELD(&gVoiceLinkState,u8*,0x41)=M2C_FIELD(packet,u8*,11);
M2C_FIELD(reply,void**,4)=&gVoiceLinkContext;
break;
default:return 0;
}
return 1;
}

/* Build the link's packet free list: the caller's 32-byte aligned buffer of
 * size bytes is cleared and carved into LINK_PACKET_SIZE-byte packets that are
 * threaded onto gLinkPacketPool.freeList. The packet count must be within
 * LINK_PACKET_POOL_MIN..LINK_PACKET_POOL_MAX. Returns 1 on success, 0 when the
 * buffer or its size is unusable. */
s32 VoiceLink_InitPacketPool(void *buf,u32 size) {
extern M2C_UNK gLinkPacketPool;
void MI_CpuFill32(s32,void *,u32);
u32 count=size/LINK_PACKET_SIZE; s32 i;
((LinkPacketPool *)&gLinkPacketPool)->base=buf;
if(count<LINK_PACKET_POOL_MIN||count>LINK_PACKET_POOL_MAX)return 0;
if(!buf)return 0;
if((u32)buf&31){((LinkPacketPool *)&gLinkPacketPool)->base=0;return 0;}
MI_CpuFill32(0,buf,size);
for(i=0;i<count-1;i++) {
void *base=((LinkPacketPool *)&gLinkPacketPool)->base;
M2C_FIELD(base+i*LINK_PACKET_SIZE,void **,0)=base+(i+1U)*LINK_PACKET_SIZE;
}
M2C_FIELD(((LinkPacketPool *)&gLinkPacketPool)->base+count*LINK_PACKET_SIZE,void **,-LINK_PACKET_SIZE)=0;
((LinkPacketPool *)&gLinkPacketPool)->freeList=((LinkPacketPool *)&gLinkPacketPool)->base;
return 1;
}

/* Empty the link's packet allocator: no packet buffer is free and the pool has
 * no base buffer. */
void VoiceLink_ResetPacketPool(void) {
    extern M2C_UNK gLinkPacketPool;

    ((LinkPacketPool *)&gLinkPacketPool)->freeList = NULL;
    ((LinkPacketPool *)&gLinkPacketPool)->base = NULL;
}

/* Take a packet buffer off the link's packet free list with interrupts held off;
 * returns NULL when the pool has no free buffer. */
void *Link_AllocPacket(void) {
    extern M2C_UNK gLinkPacketPool;
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void *packet = 0;
    void *freeList;

    ((LinkPacketPool *)&gLinkPacketPool)->intrState = OS_DisableInterrupts();
    freeList = ((LinkPacketPool *)&gLinkPacketPool)->freeList;
    if (freeList) {
        packet = freeList;
        ((LinkPacketPool *)&gLinkPacketPool)->freeList = M2C_FIELD(freeList, void **, 0);
    }
    OS_RestoreInterrupts(((LinkPacketPool *)&gLinkPacketPool)->intrState);
    return packet;
}

/* Give a packet buffer back to the link's packet pool: push it onto the free
 * list with interrupts held off. */
void Link_FreePacket(void *packet) {
    extern M2C_UNK gLinkPacketPool;
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    ((LinkPacketPool *)&gLinkPacketPool)->intrState = OS_DisableInterrupts();
    M2C_FIELD(packet, void **, 0) = ((LinkPacketPool *)&gLinkPacketPool)->freeList;
    ((LinkPacketPool *)&gLinkPacketPool)->freeList = packet;
    OS_RestoreInterrupts(((LinkPacketPool *)&gLinkPacketPool)->intrState);
}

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

