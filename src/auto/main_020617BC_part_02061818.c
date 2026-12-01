/* Split from main_020617BC.c; original range 0x02061818–0x020618F0. */
#include "common.h"
#include "ghttp.h"
#include "sb_serverlist.h"
typedef struct Addr617BC { u8 len, family; u16 port; u32 addr; } Addr617BC;
typedef struct Bytes617BC { u8 b[4]; } Bytes617BC;
typedef struct Pair617BC { u8 b[2]; } Pair617BC;
#pragma push
#pragma opt_propagation off
static inline void CopyHeaderBytes617BC(u8 *dst,u8 *src) {
u8 hi=src[1],lo=src[0];dst[1]=hi;dst[0]=lo;
}
#pragma pop
static inline void CopyPair617BC(u8 *d,u8 *s) { *(Pair617BC *)d=*(Pair617BC *)s; }
static inline void Copy617BC(u8 *d,u8 *s) { *(Bytes617BC *)d=*(Bytes617BC *)s; }
extern u8 sSbAssertInterned[];
extern u8 sSbFileName[];
extern u8 sSbReleaseStrName[];
extern void *sSbQueryErrorPrefix;
extern s32 sSbNoServer[2];

/* Server-list sort callback for an integer key: compare the two servers' values of
 * the list's sort key, negated when the list sorts ascending. */
s32 SBServerListCompareInt(s32 *serverA, s32 *serverB);

/* Server-list sort callback for a floating-point key: compare the two servers'
 * values of the sort key as doubles and return the sign of their difference, inverted when the list sorts
 * ascending. */
/* The comparison uses the difference of the two double values, then narrows to float for the final sign test. Preserve that narrowing for exact ordering. */
s32 SBServerListCompareFloat(s32 *serverA, s32 *serverB) {
    double SBServerGetFloatValue(void *, s32, double);
    double _dsub(double, double);
    extern void *gSBServerListSorting;
    double valueA;
    double valueB;
    double diff;
    s32 server;
    s32 result;

    server = *serverB;
    valueA = SBServerGetFloatValue((void *) *serverA, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), 0.0);
    valueB = SBServerGetFloatValue((void *) server, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), 0.0);
    diff = _dsub(valueA, valueB);
    if (M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_DESC) == 0) {
        diff = _dsub(0.0, diff);
    }
    if ((float)diff > 0.0f) return 1;
    return -((float)diff < 0.0f);
}

/* Server-list sort callback for a string key: compare the two servers' values of
 * the list's sort key, negated when the list sorts ascending. */
s32 SBServerListCompareString(s32 *serverA, s32 *serverB);

/* Case-insensitive server-list sort callback for a string key: compare the two
 * servers' values of the list's sort key, negated when the list sorts ascending. */
s32 SBServerListCompareStringNoCase(s32 *serverA, s32 *serverB);

/* Sorts the server list's servers by key `field` with the comparator for
 * `sortKind`, recording the key and direction on the list so the comparator can
 * read them back, then sorting the servers vector. */
void SBServerListSortServers(void *list, s32 descending, s32 field, u32 sortKind);

/* Add `server` to the list's server vector and report it to the application
 * through the list's callback (SB_LIST_EVENT_SERVER_ADDED). */
void SBServerListAddServer(void *list, s32 server);

/* Index in `list`'s server vector of the entry holding `server`, or -1 when the
   list does not contain it. */
s32 SBServerListFindByServer(void *list, s32 server);

/* Index in `list` of the server whose address and network-order port both match,
 * or -1 when no server does. */
s32 SBServerListFindByAddress(void *list,s32 ip,s32 port);

/* Retire `server` from the list: push it onto the list's chain of removed
 * servers (SB_SLIST_FREE_SERVERS, linked through GpiPlayer.next, terminated when
 * the chain was empty) so SBServerListFreeRemovedServers can free it. */
void SBServerListRetireServer(void *list, s32 server);

/* Remove the server at `index` from the list's server vector: report the removal
 * through the list's callback, drop the entry from the vector, then chain the
 * server onto the list's removed-server list. */
void SBServerListRemoveServerAt(void *list, s32 index);

#pragma scheduling off
/* Number of servers found so far: the length of the list's server vector. */
s32 SBServerListGetServerCount(void *list);
#pragma scheduling reset
/* Return the server at `index` in the list's server vector. */
s32 SBServerListGetServerAt(void *list, s32 index);

/* Free every server the list removed earlier, then empty the list's removed-server
 * chain. */
void SBServerListFreeRemovedServers(void *list);

/* Retire each server in the list, clear the server vector, then free the removed-server chain. */
s32 SBServerListClearRemovedServers(void *serverList);

/* Create the list's server vector (4-byte entries, room for 100 servers) and
 * empty its chain of removed servers.  Called by SBServerListInit. */
void SBServerListInitVectors(void *list);

/* Intern `string` in `owner`'s string table: return the existing canonical copy,
 * bumping its reference count, or add a duplicate with one reference. */
s32 StringIntern(s32 owner,s32 string);

/* Release one reference to an interned string: look the string up in the intern
 * table, drop its reference count and, once that reaches zero, remove the entry
 * (which frees the interned duplicate).  A string that was never interned trips
 * an assert. */
void StringInternRelease(void *a, s32 string);

/* Bytes of a NUL-terminated string including the terminator, or -1 when no
 * terminator occurs within the first maxLength bytes. */
s32 BoundedStringLength(s8 *string, s32 maxLength);

/* GameSpy SBServerListInit: initialise a server-list object with its game name,
   secret key and version strings plus the callback and instance, and clear the
   query state.  Does nothing when `force` is clear and the DNS/network layer is
   not ready, so a list is only created while networking is up. */
void SBServerListInit(void *list,void *gameName,void *secretKey,void *gameVersion,s32 queryPort,s32 force,s32 callback,s32 instance);

/* Check the master server's reply sitting in the list's receive buffer: when it
 * starts with "Query Error: " the text after the prefix becomes the list's error
 * message and the query-error event is reported.  Either way the disconnect event
 * follows and the list is disconnected. */
s32 SBServerListCheckQueryError(void *list);

s32 StringHashMod(void *arg0, s32 arg1);

#pragma push
#pragma opt_propagation off
/* Open the server list's connection to the Nintendo WFC master server: build
 * the master host name from the list's game name (or use the host override),
 * resolve it, create the list's socket if needed and connect to the master
 * port.  Returns 0 on success, or 1..3 for a failed socket, host lookup or
 * connect. */
s32 SBServerListOpenConnection(void *list);
#pragma pop
/* Append the NUL-terminated `string` (or the shared empty string when it is NULL)
 * to the packet buffer at `*cursor`, then advance the cursor and the packet
 * length in `*length` by the bytes copied, the terminator included. */
void AppendString(s32 *cursor, M2C_UNK *string, s32 *length);

/* Append one byte `value` to a packet buffer at `*cursor`: store it, then advance
 * the cursor and add one to the packet length in `*length`. */
void AppendByte(s8 **cursor, s8 value, s32 *length);

/* Appends `value` to the packet buffer at `*cursor` in big-endian byte order
 * (most significant byte first), then advances the cursor and adds 4 to the
 * packet length in *length.  The variadic tail is how its callers pass the
 * remaining packet arguments. */
void AppendInt32BE(u8 **cursor, s32 value, s32 *length, ...);

/* Append `count` raw bytes from `bytes` to the packet buffer at `*cursor`, then
 * advance the cursor and the packet length in `*length` by that many bytes. */
void AppendBytes(s32 *cursor, M2C_UNK *bytes, s32 count, s32 *length);

/* Fill the 8-byte QR2 session key at +0x74 of the server list with printable
 * random characters, each shifted by one when its parity does not fit the running
 * parity of what was generated so far (the master server checks it). */
void GenerateSessionKey(void *arg0);

/* Send length bytes of data on the list's master-server socket.  When the send
 * fails, disconnect, reconnect and redo the query before one more attempt;
 * returns 3 when the send keeps failing, 0 on success. */
s32 SBServerListSendToMaster(void *list, void *data, s32 length);

#pragma push
#pragma opt_propagation off
/* Connect a server list to the QR2 master server and send the initial query packet:
   protocol header, game id, host names, session key, requested fields, filter, query
   flags and (for flag 0x80) the maximum server count; allocate the receive buffer. */
s32 SBServerListConnectAndQuery(void *slist, M2C_UNK filter, M2C_UNK fields, M2C_UNK queryFlags, s32 maxServers);
#pragma pop
/* Release every interned key name the reply parser stored in the list's
 * SB_SLIST_KEY_NAMES array, then reset the count. */
void SBServerListFreeKeyNames(void *list);

/* Free the list's key schema (SB_SLIST_KEY_LIST): release the interned name of
 * every SBServerListKey entry, free the schema vector and clear the pointer. */
void SBServerListFreeKeyList(void *list);

/* GameSpy SBServerListDisconnect: free the reply buffer and the interned key
 * names, close the master socket, return the list to its idle state and release
 * the key schema. */
s32 SBServerListDisconnect(void *list);

/* GameSpy SBServerListClear: tear the list down for reuse - disconnect it,
 * drop the servers retired from the vector, release the shared string-intern
 * table once it is empty, then free the servers vector. */
void SBServerListClear(void *list);

