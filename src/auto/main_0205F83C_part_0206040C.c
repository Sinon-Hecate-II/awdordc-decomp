/* Split from main_0205F83C.c; original range 0x0206040C–0x02060678. */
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
void Qr2Query_SetMasterAddress(void *list, s32 address) {
    M2C_FIELD(list, s32 *, SB_LIST_MASTER_ADDRESS) = address;
}

/* Empty both query queues of a server-browser list: the detail queries still
 * awaiting a reply and the ones that have not been sent yet. */
void Qr2Query_ResetQueues(void *list) {
    QueryQueue_Reset((u8 *)list + SB_LIST_WAITING);
    QueryQueue_Reset((u8 *)list + SB_LIST_REQUESTS);
}

/* Tear down the server browser's QR2 query socket: close it, mark it invalid and
 * empty the in-flight and waiting query queues. */
void Qr2Query_CloseSocket(void *list) {
    M2C_UNK ghiCloseSocket(s32);
    ghiCloseSocket(M2C_FIELD(list, s32 *, SB_LIST_QUERY_SOCKET));
    M2C_FIELD(list, s32 *, SB_LIST_QUERY_SOCKET) = -1;
    QueryQueue_Reset((u8 *)list + SB_LIST_WAITING);
    QueryQueue_Reset((u8 *)list + SB_LIST_REQUESTS);
}

/* Start a detail query for one server of the list: clear the record's query state
 * and set the kind of query asked for (GPI_PLAYER_QUERY_KEYS, or
 * GPI_PLAYER_QUERY_INFO when `queryKind` is 1; 2 asks for no query at all).  The
 * query is sent right away while fewer than SB_LIST_QUERY_LIMIT are in flight,
 * otherwise the record waits in the list's query queue, at its front when
 * `priority` is set. */
void Qr2Query_StartServerQuery(void *list, GpiPlayer *server, s32 priority, s32 queryKind) {
    void Qr2Query_SendQuery(void *, void *, s32);
    server->state = (u8)(server->state & 0xC3);
    if (queryKind == 0) server->state = (u8)(server->state | GPI_PLAYER_QUERY_KEYS);
    else if (queryKind == 1) server->state = (u8)(server->state | GPI_PLAYER_QUERY_INFO);
    else if (queryKind == 2) return;
    if (M2C_FIELD(list, s32 *, SB_LIST_PENDING) < M2C_FIELD(list, s32 *, SB_LIST_QUERY_LIMIT)) Qr2Query_SendQuery(list, server, priority);
    else if (priority) QueryQueue_PushFront((u8 *)list + SB_LIST_WAITING, server);
    else QueryQueue_Append((u8 *)list + SB_LIST_WAITING, server);
}

/* Dispatch each chunk of a typed message to its handlers found via a table, or fall back to a direct handler. */
void func_020604d8(void *owner, void *entry, s8 *payload, s32 length) {
    s32 GetSystemTickMilliseconds(void);
    void gpiPlayerSetString(void *, s32, void *);
    void func_02060e10(void *, void *, s32);
    s32 BoundedStringLength(void *, s32);
    extern s32 gQr2KeyNames[];
    s32 chunkLen;
    s32 index;

    if (*payload != 0) {
        return;
    }
    payload += 5;
    length -= 5;
    if (M2C_FIELD(entry, u8 *, 0x14) & 4) {
        index = 0;
        while (index < M2C_FIELD(owner, s32 *, 0x40)) {
            chunkLen = BoundedStringLength(payload, length);
            if (chunkLen < 0) {
                break;
            }
            gpiPlayerSetString(entry, gQr2KeyNames[M2C_FIELD(owner + index, u8 *, 0x2C)], payload);
            index++;
            payload += chunkLen;
            length -= chunkLen;
        }
        M2C_FIELD(entry, u8 *, 0x14) |= 0x41;
    } else {
        func_02060e10(entry, payload, length);
        M2C_FIELD(entry, u8 *, 0x14) |= 0x43;
    }
    M2C_FIELD(entry, u8 *, 0x14) &= 0xF3;
    M2C_FIELD(entry, s32 *, 0x1C) = GetSystemTickMilliseconds() - M2C_FIELD(entry, s32 *, 0x1C);
    Qr2Query_RemoveRequest((u8 *)owner + 8, entry);
    M2C_FIELD(owner, void (**)(void *, s32, void *, s32), 0x44)(owner, 0, entry, M2C_FIELD(owner, s32 *, 0x48));
}

/* Handles the text reply to one pending server query, a game server's
 * "\key\value..." answer: parses the fields into the server record and, when the
 * reply carries the \fin marker, marks the record complete, turns its send stamp
 * into the round-trip time, takes it off the pending list and reports the
 * finished query to the browser through its query callback. */
void Qr2Query_HandleTextReply(void *list, void *server, void *reply, s32 unused) {
    s32 GetSystemTickMilliseconds(void);
    M2C_UNK Qr2Query_RemoveRequest(void *, void *);
    M2C_UNK Qr2Query_ParseTextFields(void *, M2C_UNK);
    s32 StringFind(M2C_UNK, M2C_UNK *);
    extern M2C_UNK gQr2FinalMarker;
    GpiPlayer *player = server;
    s32 complete;
    u8 state;

    if (StringFind(reply, &gQr2FinalMarker) != 0) {
        complete = 1;
    } else {
        complete = 0;
    }
    Qr2Query_ParseTextFields(server, reply);
    if (complete == 0) {
        return;
    }
    state = player->state;
    if (state & GPI_PLAYER_QUERY_KEYS) {
        player->state = state | (GPI_PLAYER_STATE_COMPLETE | GPI_PLAYER_STATE_FIELDS);
    } else {
        player->state = state | (GPI_PLAYER_STATE_COMPLETE | GPI_PLAYER_STATE_KEYS);
    }
    player->state &= GPI_PLAYER_QUERY_CLEAR;
    player->ping = GetSystemTickMilliseconds() - player->ping;
    Qr2Query_RemoveRequest((u8 *)list + SB_LIST_REQUESTS, server);
    M2C_FIELD(list, M2C_UNK (**)(void *, M2C_UNK, void *, s32), SB_LIST_ON_QUERY_DONE)(
        list, 0, server, M2C_FIELD(list, s32 *, SB_LIST_QUERY_DATA));
}

/* Mode-1 (server-side) reply handler of the browser's query receive loop: the
 * datagram is consumed without being parsed, so the loop stops scanning records. */
s32 Qr2Query_AcceptReply(void *list, void *server, void *packet, s32 length) {
    return 1;
}

#pragma peephole off
void func_02060678(void *p,s32 mode);
#pragma peephole reset
