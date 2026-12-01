/* Split from ov010_02226D9C.c; original range 0x02227BC8–0x02227C5C. */
#include "common.h"
typedef struct { u32 magic; u8 kind; u8 channel:4; u8 flags:4; u16 id; u32 size; } Ov010Packet;
typedef struct { u8 bytes[26]; u16 count0, count1, count2; s8 state0, state1, state2; u8 pad[5]; } Ov010Entry;
typedef struct { u8 pad[0x2d4]; Ov010Entry entries[1]; } Ov010State;
extern unsigned char gOv010PlayerRecords[];

extern M2C_UNK gOv010OnlineSession;

static inline void QueuePop26d9c(void *packet){
void Ov010Online_InitPacketHeader(void *,u32,u32,u32,void *,u32,u32);void Ov010_FreeBlock(s32,void *,u32);
u32 saved=*(volatile u16 *)0x4000208;u8 *node;
*(volatile u16 *)0x4000208=0;
node=M2C_FIELD(&gOv010OnlineSession,void **,0x60);
if(!node){u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return;}
{Ov010Packet *h=(Ov010Packet *)(node+4);
Ov010Online_InitPacketHeader(packet,h->kind,h->channel,h->flags,node+16,M2C_FIELD(node,u32 *,12),M2C_FIELD(node,u16 *,10));}
{void *next=M2C_FIELD(node,void **,0);M2C_FIELD(&gOv010OnlineSession,void **,0x60)=next;
if(!next)M2C_FIELD(&gOv010OnlineSession,void **,0x64)=0;}
Ov010_FreeBlock(0,node,M2C_FIELD(node,u32 *,12)+16);
M2C_FIELD(&gOv010OnlineSession,u32 *,0x68)--;
{u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;}
}


static inline u32 PacketSize26d9c(Ov010Packet *p){Ov010Packet h=*p;return h.size;}
static inline u32 PacketChannel26d9c(Ov010Packet *p){Ov010Packet h=*p;return h.channel;}
static inline u32 PacketFlags26d9c(Ov010Packet *p){Ov010Packet h=*p;return h.flags;}
static inline u32 PacketId26d9c(Ov010Packet *p){Ov010Packet h=*p;return h.id;}

static inline u32 QueueCount26d9c(void){
u32 saved=*(volatile u16 *)0x4000208;u32 n;
*(volatile u16 *)0x4000208=0;
if(!M2C_FIELD(&gOv010OnlineSession,void **,0x60)){u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return 0;}
{u32 old=*(volatile u16 *)0x4000208;n=M2C_FIELD(&gOv010OnlineSession,u32 *,0x68);*(volatile u16 *)0x4000208=saved;}return n;
}
static inline u16 QueueMask26d9c(void){
u32 saved=*(volatile u16 *)0x4000208;void *p;u16 n;
*(volatile u16 *)0x4000208=0;p=M2C_FIELD(&gOv010OnlineSession,void **,0x60);
if(!p){u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return 0;}
n=M2C_FIELD(p,u16 *,10);{u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;}return n;
}
static inline u32 QueuePayload26d9c(void){
u32 saved=*(volatile u16 *)0x4000208;void *p;u32 n;
*(volatile u16 *)0x4000208=0;p=M2C_FIELD(&gOv010OnlineSession,void **,0x60);
if(!p){u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return 0;}
{u32 old=*(volatile u16 *)0x4000208;n=M2C_FIELD(p,u32 *,12);*(volatile u16 *)0x4000208=saved;}return n;
}
static inline u32 QueueSize26d9c(void){
u32 saved=*(volatile u16 *)0x4000208;u32 n;
*(volatile u16 *)0x4000208=0;
if(!M2C_FIELD(&gOv010OnlineSession,void **,0x60)){u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return 0;}
n=QueuePayload26d9c()+12;{u32 old=*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;}return n;
}


static inline u32 RxQueueSize26d9c(u8 **entry){
extern u8 data_ov010_0222ef58[];
u32 oldIme,tempIme,result;
oldIme=*(volatile u16 *)0x4000208;
*(volatile u16 *)0x4000208=0;

if(!*entry){(void)*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=oldIme;return 0;}
tempIme=*(volatile u16 *)0x4000208;
*(volatile u16 *)0x4000208=0;
if(!*entry){(void)*(volatile u16 *)0x4000208;result=0;*(volatile u16 *)0x4000208=tempIme;}
else{result=*(volatile u16 *)0x4000208;result=((Ov010Packet *)((u8 *)*entry+4))->size;*(volatile u16 *)0x4000208=tempIme;}
result+=12;
(void)*(volatile u16 *)0x4000208;
*(volatile u16 *)0x4000208=oldIme;
return result;
}

static inline void RxQueuePop26d9c(u8 *entry,void *buf){
extern u8 data_ov010_0222ef58[];
void Ov010_FreeBlock(s32,void *,u32);
void Ov010Online_InitPacketHeader(void *,u32,u32,u32,void *,u32,u32);
Ov010Packet *h;
void *node;
u32 saved;
saved=*(volatile u16 *)0x4000208;

*(volatile u16 *)0x4000208=0;
node=M2C_FIELD(entry,void **,0);
if(!node){(void)*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return;}
h=(Ov010Packet *)((u8 *)node+4);
Ov010Online_InitPacketHeader(buf,h->kind,h->channel,h->flags,(u8 *)node+0x10,h->size,h->id);
{void *next=M2C_FIELD(node,void **,0);
M2C_FIELD(entry,void **,0)=next;
if(!next)M2C_FIELD(entry,void **,4)=0;}
Ov010_FreeBlock(0,node,h->size+0x10);
M2C_FIELD(entry,s32 *,8)--;
(void)*(volatile u16 *)0x4000208;
*(volatile u16 *)0x4000208=saved;
}

static inline void RxQueuePush26d9c(Ov010Packet *h,u32 channel,u8 *queues) {
void *Ov010_AllocBlock(s32,u32,u32);void MI_CpuFill8(void *,s32,u32);
void Ov010Online_InitPacketHeader(void *,u32,u32,u32,void *,u32,u32);
volatile u32 saved=*(volatile u16 *)0x4000208;void *node;u8 *entry;void *head;
*(volatile u16 *)0x4000208=0;
node=Ov010_AllocBlock(0,h->size+16,32);
if(!node){(void)*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;return;}
MI_CpuFill8(node,0,16);
Ov010Online_InitPacketHeader((u8 *)node+4,h->kind,h->channel,h->flags,(u8 *)h+12,h->size,h->id);
entry=queues+channel*12;head=M2C_FIELD(entry,void **,0);
if(!head){M2C_FIELD(entry,void **,4)=node;M2C_FIELD(entry,void **,0)=node;}
else{M2C_FIELD(node,void **,0)=head;M2C_FIELD(queues+channel*12,void **,0)=node;}
M2C_FIELD(entry,u32 *,8)++;
(void)*(volatile u16 *)0x4000208;*(volatile u16 *)0x4000208=saved;
}

#pragma opt_common_subs off
void func_ov010_02226d9c(void *a);
#pragma opt_common_subs reset
/* Finish an ov010 connection send once its chunk has gone out: while any peer the
 * packet is addressed to is still busy the send waits, then the sent packet is
 * released and the connection's animation resumes. */
void Ov010Connection_FinishSend(void *connection);

#pragma opt_common_subs off
void func_ov010_022272cc(void *arg0);
#pragma opt_common_subs reset
/* Install `handler` as the online session's pending-error callback at +0x40 (the
 * session calls it with the code GetLastNasError reports) and return the handler
 * it replaces. */
s32 Ov010Online_SetErrorHandler(s32 handler);

/* Forward the transfer layer's "a transfer starts" notification to the online
 * session's installed transfer-start callback: `size` bytes are about to be sent
 * to player `playerId`. */
void Ov010Online_OnTransferStart(s32 size, s32 playerId);

#pragma opt_common_subs off



#pragma opt_common_subs off
void func_ov010_02227954(s32 a,void *b,s32 c);
#pragma opt_common_subs reset
/* Tail-call thunk: disconnect player slot `peerId`, forwarding it to
 * DisconnectPeerSlotEntry. */
void DisconnectOnlinePeer(u8 peerId) {
    s32 DisconnectPeerSlotEntry(s32);
    DisconnectPeerSlotEntry(peerId);
}

#pragma opt_common_subs off
/* Handles a peer's connection ending: clears the peer's connected flag in its
 * online player record, sets the peer's bit in the session's changed-player
 * mask, then forwards the event to the installed session callback. */
void Ov010Online_OnPeerConnectionLost(s32 error, s32 wasConnected, s32 pending, s32 playerId, s32 playerSlot, s32 arg) {
    extern M2C_UNK gOv010OnlineSession;
    extern u8 gOv010PlayerRecords[];
    void (*cb)(s32,s32,s32,s32,s32,s32);
    u8 *record;
    u8 recordFlags;
    u16 changedPlayers;
    u16 newChangedPlayers;
    record = &gOv010PlayerRecords[playerId*ONLINE_PLAYER_RECORD_SIZE];
    recordFlags = M2C_FIELD(record,u8 *,ONLINE_PLAYER_FLAGS);
    changedPlayers = M2C_FIELD(&gOv010OnlineSession,u16 *,OV010_SESSION_CHANGED_PLAYERS);
    recordFlags = recordFlags & ~1;
    newChangedPlayers = (u16)(changedPlayers | (1 << playerId));
    M2C_FIELD(record,u8 *,ONLINE_PLAYER_FLAGS) = recordFlags;
    M2C_FIELD(&gOv010OnlineSession,u16 *,OV010_SESSION_CHANGED_PLAYERS) = newChangedPlayers;
    cb = M2C_FIELD(&gOv010OnlineSession,void (**)(s32,s32,s32,s32,s32,s32),OV010_SESSION_PEER_CALLBACK);
    if (!cb) return;
    cb(error,wasConnected,pending,playerId,playerSlot,arg);
}
#pragma opt_common_subs reset
/* Forward a match session's player-slot change to the app's callback, which the
 * middleware calls through the slot callback registered at session start with the
 * changed slot and the data registered with it. */
void Ov010Online_OnPlayerSlotChanged(s32 slot, s32 data) {
    extern M2C_UNK gOv010OnlineSession;
    void (*callback)(s32, s32) = M2C_FIELD(&gOv010OnlineSession, void (**)(s32, s32), OV010_SESSION_SLOT_CALLBACK);

    if (!callback) return;
    callback(slot, data);
}

#pragma opt_common_subs on
void func_ov010_02227c5c(s32 arg0, s32 arg1, s32 arg2);
