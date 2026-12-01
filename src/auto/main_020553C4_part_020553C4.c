/* Split from main_020553C4.c; original range 0x020553C4–0x0205575C. */
#include "common.h"
#include "gpi.h"
static inline s32 *Init55550(s32 *p) {s32 addr=(s32)p;M2C_FIELD(addr,s32 *,16)=0;M2C_FIELD(addr,s32 *,0)=0;M2C_FIELD(addr,s32 *,4)=0;M2C_FIELD(addr,s32 *,8)=0;M2C_FIELD(addr,s32 *,12)=0;M2C_FIELD(addr,s32 *,20)=0;return p;}
typedef struct { s32 unk_0; s32 unk_4; } Unk02050838Pair;

typedef struct { u8 bytes[8]; } UnkSocketAddress;

/* The search key gpiGetBuddyStatusByIndex hands to its buddy-table walk: the
 * buddy-list index looked for and the record that carries it. */
typedef struct BuddyIndexSearch {
    s32 index;    /* +0x00 buddy-list index looked for */
    void *buddy;  /* +0x04 the matching GpiBuddyStatus, NULL when none */
} BuddyIndexSearch;
static inline void InitSocketAddress(s32 *p) { s32 addr=(s32)p; M2C_FIELD(addr,s32 *,0)=0; M2C_FIELD(addr,s32 *,4)=0; }

/* Starts the TCP connection to a gpi peer: looks the peer's address record up
 * by profile id, opens a non-blocking stream socket, fills in the socket
 * address (IPv4 address and port) from the record, and connects.  On failure it
 * reports the error and returns 3 (1 when the error came from the connect); on
 * success the peer moves to GPI_PEER_STATE_CONNECTING and it returns 0. */
s32 gpiPeerBeginConnect(M2C_UNK connection, void *peer) {
    s32 ghiSetNonBlocking(s32, M2C_UNK);
    s32 ghiSocket(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 ghiConnect(s32, UnkSocketAddress *, u8);
    s32 ghiGetLastSocketError(s32);
    void gpiCallErrorCallback(void *, s32, s32);
    M2C_UNK gpiSetSocketBuffers(s32);
    void gpiSetError(void **, s32, M2C_UNK);
    s32 gpiSetErrorString(M2C_UNK, M2C_UNK *);
    extern M2C_UNK gGpiErrorConnectPeer;
    extern M2C_UNK gGpiErrorCreateSocket;
    extern M2C_UNK gGpiErrorSetNonBlocking;
    extern M2C_UNK gGpiErrorConnectSocket;
    s32 socketAddress[2];
    s32 peerRecord;
    s32 *record;

    if (gpiFindBuddyStatus(connection, M2C_FIELD(peer, s32 *, 0xc), &peerRecord) == 0) {
        gpiSetErrorString(connection, &gGpiErrorConnectPeer);
        return 3;
    }
    M2C_FIELD(peer, s32 *, 0x8) = ghiSocket(2, 1, 0);
    if (M2C_FIELD(peer, s32 *, 0x8) == -1) {
        gpiSetError(connection, 5, &gGpiErrorCreateSocket);
        gpiCallErrorCallback(connection, 3, 0);
        return 3;
    }
    if (ghiSetNonBlocking(M2C_FIELD(peer, s32 *, 0x8), 0) == 0) {
        gpiSetError(connection, 5, &gGpiErrorSetNonBlocking);
        gpiCallErrorCallback(connection, 3, 0);
        return 3;
    }
    gpiSetSocketBuffers(M2C_FIELD(peer, s32 *, 0x8));
    InitSocketAddress(socketAddress);
    *((u8 *)socketAddress + 1) = 2;
    record = (s32 *)peerRecord;
    socketAddress[1] = M2C_FIELD(M2C_FIELD(record, void **, 8), s32 *, 0x10);
    *((s16 *)socketAddress + 1) = (s16) M2C_FIELD(M2C_FIELD(record, void **, 8), s32 *, 0x14);
    if (ghiConnect(M2C_FIELD(peer, s32 *, 0x8), (UnkSocketAddress *)socketAddress, 8) == -1) {
        s32 socketError = ghiGetLastSocketError(M2C_FIELD(peer, s32 *, 0x8));
        if ((socketError != -6) && (socketError != -0x1a) && (socketError != -0x4c)) {
            gpiSetError(connection, 5, &gGpiErrorConnectSocket);
            gpiCallErrorCallback(connection, 3, 1);
            return 3;
        }
    }
    M2C_FIELD(peer, s32 *, 0x0) = GPI_PEER_STATE_CONNECTING;
    return 0;
}

#pragma opt_dead_code off
/* Builds a gpiPeer "\\m\\<id>\\len\\<len>\\msg\\\n<message>" record into a buffer
 * and queues it on the peer's message vector, then arms the peer's send timeout. */
s32 gpiPeerAddMessage(s32 connection,void *peer,s32 id,s32 message) {
s32 StringLength(s32 *);s32 gpiAppendStringField();s32 gpiAppendIntField();s32 gpiAppendStringToBufferLen();s32 gpiAppendChar();s32 gpiGetTime(s32);
extern s32 sGpiAssertPeerNotNull,sGpiPeerSourceFile,data_020fead4,data_020fed34,gGpiMsgTag,gGpiLenTag,gGpiMsgBodyTag;
s32 buffer[6];s32 len,result;
if(!peer)AssertFailed(&sGpiAssertPeerNotNull,&sGpiPeerSourceFile,&data_020fead4,0x340);
if(!message)AssertFailed(&data_020fed34,&sGpiPeerSourceFile,&data_020fead4,0x341);
len=StringLength((s32 *)message);
Init55550(buffer);buffer[4]=id;
result=gpiAppendStringField(connection,buffer,&gGpiMsgTag);if(result)return result;
result=gpiAppendIntField(connection,buffer,id);if(result)return result;
result=gpiAppendStringField(connection,buffer,&gGpiLenTag);if(result)return result;
result=gpiAppendIntField(connection,buffer,len);if(result)return result;
result=gpiAppendStringField(connection,buffer,&gGpiMsgBodyTag);if(result)return result;
buffer[5]=buffer[2];
result=gpiAppendStringToBufferLen(connection,buffer,message,len);if(result)return result;
result=gpiAppendChar(connection,buffer,0);if(result)return result;
Vector_Append(M2C_FIELD(peer,s32 *,0x38),buffer);
M2C_FIELD(peer,s32 *,16)=gpiGetTime(0)+300;
return 0;
}
/* Send the gpi transfer-start header "\\m\\<type>\\xfer\\<id> <u> <u>",
 * carrying the request type and its three values, and return the send result. */
s32 gpiPeerStartTransferMessage(s32 connection, s32 peer, s32 type, s32 *values) {
M2C_UNK gpiSendString(s32,s32,void *);
M2C_UNK AssertFailed(void *,void *,void *,s32);
M2C_UNK StringFormat(void *,void *,...);
extern M2C_UNK gGpiAssertTransferId,sGpiPeerSourceFile,gGpiPeerStartTransferMessageName,gGpiTransferHeaderFormat;
u8 header[64];s32 second,first,third;
first=values[0];second=values[1];third=values[2];
if(!values)AssertFailed(&gGpiAssertTransferId,&sGpiPeerSourceFile,&gGpiPeerStartTransferMessageName,0x376);
StringFormat(header,&gGpiTransferHeaderFormat,type,first,second,third);
return gpiSendString(connection,peer,header);
}

/* Queues a gpi message to a peer: sends the "\len\<n>\msg\\n" header (the
 * length being the string's when -1 is passed, an empty string when none), the
 * message bytes themselves and the terminating NUL, then sets the peer's
 * deadline to 300 ticks from now.  Returns a nonzero error code on failure. */
s32 gpiSendFramedMessage(M2C_UNK connection, void *peer, M2C_UNK *message, s32 length);

/* Hashtable hash callback: the bucket a buddy profile id belongs in, i.e. the id
 * divided by the table's bucket count. */
s32 HashBuddyProfileId(s32 *key, s32 bucketCount);

/* Hashtable compare callback: order two buddy records by profile id. */
s32 CompareBuddyProfileId(s32 *keyA, s32 *keyB);

/* Release callback of the buddy table: free a GpiBuddyStatus record's presence
 * details, cached profile info and owned strings, then clear their pointers. */
void FreeGpiBuddyStatus(GpiBuddyStatus *status);

/* Creates the connection's buddy-status table: a hashtable of GpiBuddyStatus
 * records keyed by profile id, with HashBuddyProfileId/CompareBuddyProfileId as
 * its callbacks and FreeGpiBuddyStatus as the record release callback.  Clears
 * the buddy counters and returns 1 when the table was created, 0 on failure. */
s32 gpiCreateBuddyTable(void **connection);

/* Handles a GameSpy GPI '\npr\' (new player) packet: after the shared header
   check it reads the \profileid\ field and, if the player callback is set, queues
   it with the profile id; the packet is otherwise ignored. */
s32 gpiProcessNewPlayer(void **connection,void *request,s32 command);

/* Get the buddy status record of player `playerId`, creating an empty (zeroed)
   record in the connection's buddy table when there is none yet.  Returns 1 when
   the record exists afterwards, 0 for an invalid id. */
s32 func_02055aa0(void **connection, s32 playerId);

/* GameSpy gpi: look up the buddy-status record for `profileId` in the
 * connection's buddy table; store it in *buddyOut and return whether it exists. */
s32 gpiFindBuddyStatus(void **connection,s32 profileId,s32 *buddyOut);

/* Remove the buddy-status record of player `profileId` from the connection's
 * buddy table, freeing it; does nothing when the connection has no such record. */
void gpiRemoveBuddyStatus(void **connection, s32 profileId);

/* Remove the buddy status record `buddy` from `connection`'s buddy table, the
 * table gpiCreateBuddyTable fills. */
void gpiFreeBuddyList(void **connection, void *buddy);

/* Table-walk callback of gpiFindBuddyByNickEmail: when this buddy record has a
   cached profile whose nick and email equal the search's two keys, store the
   record in the search's result slot, set its found flag, and stop the walk
   (return 0); otherwise let the walk continue (return 1). */
s32 gpiMatchBuddyNickEmail(s32 connection, void *entry, void *search);

/* Find the connection's buddy whose cached profile has the given nick and email:
 * walk the buddy table with the matching predicate and clear `result` when no
 * record matched.  Always returns 0; the found record (or 0) comes back through
 * `result`. */
s32 gpiFindBuddyByNickEmail(void **connection, s32 nick, s32 email, s32 *result);

/* TableMapSafe2 callback of gpiWalkBuddyTable: hand the buddy record `buddy` to
 * the walk's callback as (connection, buddy, userData), where `walk` holds the
 * connection at +0, the callback at +4 and its user data at +8. */
void gpiWalkBuddyTableCallback(M2C_UNK buddy, void *walk);

/* Run `callback` over every buddy-status record of the connection's buddy
 * table; returns 1 when the callback accepted one of them, 0 when none was
 * accepted. */
s32 gpiWalkBuddyTable(void **connection,s32 (*callback)(s32,void *,void *),void *userData);

/* Table-walk predicate of gpiGetBuddyStatusByIndex: accept the buddy record
 * whose presence details carry the searched list index (store the record in the
 * search key and stop the walk with 0); every other record is skipped (1). */
s32 gpiMatchBuddyIndex(s32 connection, void *entry, void *key);

/* Return the record of the connection's buddy whose list index is `index`,
 * or NULL when the buddy table has no buddy with that index. */
void *gpiGetBuddyStatusByIndex(void **connection, s32 index);

/* Whether a gpi peer record holds no live connection state: its player id,
 * socket, receive buffer and handshake deadline are all clear. */
s32 gpiPeerConnectionDone(void *peer);

/* Connects to the GameSpy profile search manager: allocates the search's
 * receive buffer, opens a TCP socket, resolves gpsp.gs.nintendowifi.net and
 * starts a non-blocking connect to it on port 0x74CD (0xcd74 in network byte
 * order). */
s32 gpiStartProfileSearch(void **connection, void *search);

s32 gpiCreateSearchData(M2C_UNK arg0, void **arg1, s32 arg2);

/* Queues a profile search on the connection (bumping its pending-search count),
 * opens the search manager connection, and, for a blocking call, waits for the
 * search to complete.  Returns the operation's error code, 0 on success. */
s32 gpiStartSearch(void **connection, GpiSearchRequest *search, s32 blocking, s32 callback, s32 callbackParam);

s32 gpiSearchProfiles(void **connection,s8 *nick,s8 *uniquenick,s8 *email,s8 *firstname,s8 *lastname,s32 icq,s32 countrycode,s32 flags,s32 callback,s32 callbackParam);

