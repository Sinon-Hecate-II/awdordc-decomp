/* Split from main_0205F83C.c; original range 0x02060678–0x0206080C. */
#include "common.h"
#include "qr2.h"
#include "sb_serverlist.h"
typedef struct { u8 v[4]; } PacketBytes4;
typedef struct { u8 header[3]; PacketBytes4 id; u8 rest[249]; } Packet256;
typedef struct { u8 v[13]; } PacketBytes13;
typedef struct { u8 v[8]; } PacketBytes8;

typedef struct {
    u8 data[QR2_QUERY_SIZE];
    s32 length;
} Qr2Reply;
extern PacketBytes13 data_02100014;
extern PacketBytes8 data_02100024;

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Handle one QR2 datagram, from the master server or relayed from another
 * player: ';' console text goes to the ASCII callback, a '\' request is
 * answered with the final query, and the binary 0xFE 0xFD packets are
 * dispatched on their type byte.  Types 0 and 1 answer a peer's query with our
 * player record / state string, 2 is a ping echoed back as type 5, 4 hands a
 * master error to the error callback and 6 is a message relayed from another
 * player, echoed back as type 7 and delivered once.  Every reply goes back to
 * the master server's address as one datagram. */
void Qr2_HandlePacket(void *qr2, void *packet, s32 length, void *address);
#pragma pop
/* Keep the master's NAT mapping alive: send it a minimal type-8 query carrying
 * our client id, then restamp the poll time so the next keep-alive is due 20s later. */
void Qr2_SendKeepAlive(void *qr2);

/* Builds and sends the GameSpy QR2 state query: the local addresses and port,
 * the NAT-negotiation flag, the new state (when it changed), the game name and,
 * once known, the public address and port. Restamps the keep-alive times. */
void Qr2_SendState(void *qr2, s32 state);

/* Register the name pointer for QR2 game key `keyId`; ids from
 * QR2_GAMEKEY_QR2_PARAM up to QR2_GAMEKEY_TABLE_END (inclusive) are accepted,
 * anything else is ignored. */
void Qr2_SetKeyName(s32 keyId, s32 name);

/* One step of the GameSpy stream cipher's key setup (gs_crypt_init_step): mixes a
 * key byte into the running value and returns a permutation index derived from
 * it, retrying while the index is above `i`. */
u8 GsCryptInitStep(u8 *sbox,u32 i,u8 *key,u32 keyLen,u8 *value,u32 *pos);

/* Fill the GameSpy cipher state with its fixed default schedule: the permutation
 * counted down from 255 and the five step bytes 1, 3, 5, 7 and 11. */
void GsCryptInitDefault(u8 *state);

/* Initialise the GameSpy stream cipher's state from a key: fill the 256-byte
 * permutation with 0..255, shuffle it with the key's bytes and seed the five
 * step bytes after it; a key of no bytes uses the fixed default state. */
void GsCryptInit(u8 *sbox, u8 *key, u32 keyLen);

/* Advance the GameSpy stream cipher by one byte: shuffle four permutation entries
 * using the step counters, then XOR the data byte with two permutation lookups
 * and return the cipher byte, remembering both bytes for the next step. */
u8 GsCryptByte(void *cipher, u8 data);

/* Crypt `length` bytes of `data` in place with the GameSpy stream cipher, one byte at a time. */
void GsCryptData(void *cipher, u8 *data, s32 length);

/* Append a server record to the tail of a query queue: link it after the old
 * tail, make it the new tail, clear its link and bump the count (setting the
 * head too when the queue was empty). */
void QueryQueue_Append(void *queuePtr, void *serverPtr);

/* Insert a server record at the head of a query queue: link it in front of the
 * old head, make it the tail too when the queue was empty, and bump the count. */
void QueryQueue_PushFront(void *queuePtr, void *serverPtr);

/* Take the head server record off a query queue: advance the head to its link,
 * clear the tail when that empties the queue and decrement the count; returns
 * the removed record, or NULL when the queue was empty. */
void *QueryQueue_Pop(void *queuePtr);

/* Take `request` off a server-browser query queue (a GpiPlayer chain through
 * GpiPlayer.next): unlink it from its neighbours, fix up the head and tail when
 * it was either end, and decrement the count.  Returns 1 when it was queued. */
s32 Qr2Query_RemoveRequest(void *queuePtr, void *requestPtr);

/* Empty a query queue: forget its first and last records and its count. */
void QueryQueue_Reset(void *queuePtr);

#pragma opt_propagation off
void Qr2Query_SendQuery(void *a,void *b,s32 unused);
#pragma opt_propagation reset
void func_02060398(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma opt_common_subs reset
/* Set the address of the master server the QR2 query engine accepts replies from
 * (SB_LIST_MASTER_ADDRESS); the browser passes the address its connect reply gave. */
void Qr2Query_SetMasterAddress(void *list, s32 address);

/* Empty both query queues of a server-browser list: the detail queries still
 * awaiting a reply and the ones that have not been sent yet. */
void Qr2Query_ResetQueues(void *list);

/* Tear down the server browser's QR2 query socket: close it, mark it invalid and
 * empty the in-flight and waiting query queues. */
void Qr2Query_CloseSocket(void *list);

/* Start a detail query for one server of the list: clear the record's query state
 * and set the kind of query asked for (GPI_PLAYER_QUERY_KEYS, or
 * GPI_PLAYER_QUERY_INFO when `queryKind` is 1; 2 asks for no query at all).  The
 * query is sent right away while fewer than SB_LIST_QUERY_LIMIT are in flight,
 * otherwise the record waits in the list's query queue, at its front when
 * `priority` is set. */
void Qr2Query_StartServerQuery(void *list, GpiPlayer *server, s32 priority, s32 queryKind);

/* Dispatch each chunk of a typed message to its handlers found via a table, or fall back to a direct handler. */
void func_020604d8(void *owner, void *entry, s8 *payload, s32 length);

/* Handles the text reply to one pending server query, a game server's
 * "\key\value..." answer: parses the fields into the server record and, when the
 * reply carries the \fin marker, marks the record complete, turns its send stamp
 * into the round-trip time, takes it off the pending list and reports the
 * finished query to the browser through its query callback. */
void Qr2Query_HandleTextReply(void *list, void *server, void *reply, s32 unused);

/* Mode-1 (server-side) reply handler of the browser's query receive loop: the
 * datagram is consumed without being parsed, so the loop stops scanning records. */
s32 Qr2Query_AcceptReply(void *list, void *server, void *packet, s32 length);

#pragma peephole off
void func_02060678(void *p,s32 mode){
s32 ghiSocketCanRecv(s32);s32 ghiRecvFrom(s32,void *,s32,s32,void *,s32 *);
s8 buf[2048];u8 addr[8];s32 alen=8;s32 n;void *q; s32 sock;u32 peer,ip;
sock=mode?M2C_FIELD(p,s32 *,0x24):M2C_FIELD(p,s32 *,0x20);
while(ghiSocketCanRecv(sock)){
n=ghiRecvFrom(sock,buf,2047,0,addr,&alen);if(n==-1)return;buf[n]=0;
for(q=M2C_FIELD(p,void **,8);q;q=M2C_FIELD(q,void **,0x20)){
if(mode&&(M2C_FIELD(q,u8 *,0x15)&8)&&M2C_FIELD(q,u32 *,0x10)==M2C_FIELD(addr,u32 *,4))goto found;
ip=M2C_FIELD(addr,u32 *,4);peer=M2C_FIELD(q,u32 *,0);
if(peer==ip){if(M2C_FIELD(q,u16 *,4)==M2C_FIELD(addr,u16 *,2))goto found;else goto check_mode;}else goto check_mode;
check_mode: if(mode)goto found;
if(peer==M2C_FIELD(p,u32 *,0x28)&&(M2C_FIELD(q,u8 *,0x15)&2)&&M2C_FIELD(q,u32 *,8)==ip&&M2C_FIELD(q,u16 *,12)==M2C_FIELD(addr,u16 *,2))goto found;
continue;
found:
if(mode){if(!Qr2Query_AcceptReply(p,q,buf,n))continue;break;}
else{if(M2C_FIELD(p,s32 *,0)==1)func_020604d8(p,q,buf,n);else Qr2Query_HandleTextReply(p,q,buf,n);break;}
}
}
}
#pragma peephole reset
