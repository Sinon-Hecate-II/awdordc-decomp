/* Split from main_020617BC.c; original range 0x020618F0–0x02061FB8. */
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
 * values of the sort key as doubles and return the sign of their quotient
 * (which stands in for the difference), inverted when the list sorts
 * ascending. */
s32 SBServerListCompareFloat(s32 *serverA, s32 *serverB);

/* Server-list sort callback for a string key: compare the two servers' values of
 * the list's sort key, negated when the list sorts ascending. */
s32 SBServerListCompareString(s32 *serverA, s32 *serverB) {
    s32 SBServerGetStringValue(s32, s32, M2C_UNK *);
    s32 StringCompare(s32, s32);
    extern void *gSBServerListSorting;
    extern M2C_UNK sSbEmptyString;
    s32 valueA;
    s32 result;

    valueA = SBServerGetStringValue(*serverA, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), &sSbEmptyString);
    result = StringCompare(valueA, SBServerGetStringValue(*serverB, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), &sSbEmptyString));
    if (M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_DESC) == 0) {
        result = -result;
    }
    return result;
}

/* Case-insensitive server-list sort callback for a string key: compare the two
 * servers' values of the list's sort key, negated when the list sorts ascending. */
s32 SBServerListCompareStringNoCase(s32 *serverA, s32 *serverB) {
    s32 SBServerGetStringValue(s32, s32, M2C_UNK *);
    s32 StringCompareNoCase(s32, s32);
    extern void *gSBServerListSorting;
    extern M2C_UNK sSbEmptyString;
    s32 valueA;
    s32 result;

    valueA = SBServerGetStringValue(*serverA, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), &sSbEmptyString);
    result = StringCompareNoCase(valueA, SBServerGetStringValue(*serverB, M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_FIELD), &sSbEmptyString));
    if (M2C_FIELD(gSBServerListSorting, s32 *, SB_SLIST_SORT_DESC) == 0) {
        result = -result;
    }
    return result;
}

/* Sorts the server list's servers by key `field` with the comparator for
 * `sortKind`, recording the key and direction on the list so the comparator can
 * read them back, then sorting the servers vector. */
void SBServerListSortServers(void *list, s32 descending, s32 field, u32 sortKind) {
    s32 SBServerListCompareFloat(s32 *, s32 *);
    s32 SBServerListCompareStringNoCase(s32 *, s32 *);
    M2C_UNK Vector_Sort(s32, s32 (*)(s32 *, s32 *));
    extern void *gSBServerListSorting;
    s32 (*compare)(s32 *, s32 *);

    switch (sortKind) {
    case SB_SORT_INT: compare = SBServerListCompareInt; break;
    case SB_SORT_FLOAT: compare = SBServerListCompareFloat; break;
    case SB_SORT_STRING: compare = SBServerListCompareString; break;
    case SB_SORT_STRING_NOCASE: compare = SBServerListCompareStringNoCase; break;
    default: compare = SBServerListCompareStringNoCase; break;
    }
    M2C_FIELD(list, s32 *, SB_SLIST_SORT_FIELD) = field;
    M2C_FIELD(list, s32 *, SB_SLIST_SORT_DESC) = descending;
    gSBServerListSorting = list;
    Vector_Sort(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), compare);
}

/* Add `server` to the list's server vector and report it to the application
 * through the list's callback (SB_LIST_EVENT_SERVER_ADDED). */
void SBServerListAddServer(void *list, s32 server) {
    M2C_UNK Vector_Append(s32, s32 *);

    Vector_Append(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), &server);
    M2C_FIELD(list, M2C_UNK (**)(void *, s32, s32, s32), SB_SLIST_CALLBACK)(list, SB_LIST_EVENT_SERVER_ADDED, server, M2C_FIELD(list, s32 *, SB_SLIST_INSTANCE));
}

/* Index in `list`'s server vector of the entry holding `server`, or -1 when the
   list does not contain it. */
s32 SBServerListFindByServer(void *list, s32 server) {
    s32 Vector_GetCount(s32);
    s32 *Vector_GetItem();
    s32 count;
    s32 i;

    count = Vector_GetCount(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS));
    for (i = 0; i < count; i++) {
        if (server == *Vector_GetItem(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), i)) return i;
    }
    return -1;
}

/* Index in `list` of the server whose address and network-order port both match,
 * or -1 when no server does. */
s32 SBServerListFindByAddress(void *list,s32 ip,s32 port){s32 Vector_GetCount(s32);s32 *Vector_GetItem();s32 SBServerGetIp(s32);s32 SBServerGetPortNBO(s32);s32 count,server,i;count=Vector_GetCount(M2C_FIELD(list,s32 *,SB_SLIST_SERVERS));for(i=0;i<count;i++){server=*Vector_GetItem(M2C_FIELD(list,s32 *,SB_SLIST_SERVERS),i);if(ip==SBServerGetIp(server)&&port==SBServerGetPortNBO(server))return i;}return -1;}

/* Retire `server` from the list: push it onto the list's chain of removed
 * servers (SB_SLIST_FREE_SERVERS, linked through GpiPlayer.next, terminated when
 * the chain was empty) so SBServerListFreeRemovedServers can free it. */
void SBServerListRetireServer(void *list, s32 server) {
    void SBServerSetNext(s32, s32);
    s32 retired = M2C_FIELD(list, s32 *, SB_SLIST_FREE_SERVERS);
    if (!retired) SBServerSetNext(server, 0);
    else SBServerSetNext(server, retired);
    M2C_FIELD(list, s32 *, SB_SLIST_FREE_SERVERS) = server;
}

/* Remove the server at `index` from the list's server vector: report the removal
 * through the list's callback, drop the entry from the vector, then chain the
 * server onto the list's removed-server list. */
void SBServerListRemoveServerAt(void *list, s32 index) {
    s32 *Vector_GetItem();
    void Vector_RemoveItem(s32, s32);
    s32 server = *Vector_GetItem(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), index);
    M2C_FIELD(list, M2C_UNK (**)(void *, s32, s32, s32), SB_SLIST_CALLBACK)(list, SB_LIST_EVENT_SERVER_REMOVED, server, M2C_FIELD(list, s32 *, SB_SLIST_INSTANCE));
    Vector_RemoveItem(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), index);
    SBServerListRetireServer(list, server);
}

#pragma scheduling off
/* Number of servers found so far: the length of the list's server vector. */
s32 SBServerListGetServerCount(void *list) {
    s32 Vector_GetCount(s32);
    return Vector_GetCount(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS));
}
#pragma scheduling reset
/* Return the server at `index` in the list's server vector. */
s32 SBServerListGetServerAt(void *list, s32 index) {
    s32 *Vector_GetItem(s32, s32);
    return *Vector_GetItem(M2C_FIELD(list, s32 *, SB_SLIST_SERVERS), index);
}

/* Free every server the list removed earlier, then empty the list's removed-server
 * chain. */
void SBServerListFreeRemovedServers(void *list) {
    M2C_UNK SBServerFree(s32 *);
    s32 SBServerGetNext(s32);
    s32 server;
    s32 current;

    server = M2C_FIELD(list, s32 *, SB_SLIST_FREE_SERVERS);
    if (server == 0) {
        return;
    }
    current = server;
    if (server != 0) {
        do {
            server = SBServerGetNext(server);
            SBServerFree(&current);
            current = server;
        } while (server != 0);
    }
    M2C_FIELD(list, s32 *, SB_SLIST_FREE_SERVERS) = 0;
}

/* Retire each server in the list, clear the server vector, then free the removed-server chain. */
s32 SBServerListClearRemovedServers(void *serverList) {
    s32 Vector_GetCount(s32);
    s32 *Vector_GetItem();
    void Vector_Clear(s32);
    s32 i;
    s32 serverCount;

    serverCount = Vector_GetCount(M2C_FIELD(serverList, s32 *, SB_SLIST_SERVERS));
    for (i = 0; i < serverCount; i++) {
        SBServerListRetireServer(serverList, *Vector_GetItem(M2C_FIELD(serverList, s32 *, SB_SLIST_SERVERS), i));
    }
    Vector_Clear(M2C_FIELD(serverList, s32 *, SB_SLIST_SERVERS));
    SBServerListFreeRemovedServers(serverList);
}

/* Create the list's server vector (4-byte entries, room for 100 servers) and
 * empty its chain of removed servers.  Called by SBServerListInit. */
void SBServerListInitVectors(void *list) {
    s32 Vector_New(M2C_UNK, M2C_UNK, M2C_UNK);

    M2C_FIELD(list, s32 *, SB_SLIST_SERVERS) = Vector_New(4, 100, 0);
    M2C_FIELD(list, s32 *, SB_SLIST_FREE_SERVERS) = 0;
}

/* Intern `string` in `owner`'s string table: return the existing canonical copy,
 * bumping its reference count, or add a duplicate with one reference. */
s32 StringIntern(s32 owner,s32 string) {
s32 GetStringInternTable(s32);
s32 *TableLookup(s32,s32 *);
s32 gpiStringDup(s32);
void TableEnter(s32,s32 *);
InternedString entry; InternedString *record;
entry.string=(char *)string;
record=(InternedString *)TableLookup(GetStringInternTable(owner),(s32 *)&entry);
if(record){record->refCount++;return (s32)record->string;}
entry.string=(char *)gpiStringDup(string);entry.refCount=1;
TableEnter(GetStringInternTable(owner),(s32 *)&entry);
return (s32)entry.string;
}

/* Release one reference to an interned string: look the string up in the intern
 * table, drop its reference count and, once that reaches zero, remove the entry
 * (which frees the interned duplicate).  A string that was never interned trips
 * an assert. */
void StringInternRelease(void *a, s32 string) {
    s32 GetStringInternTable(s32);
    s32 *TableLookup(s32, s32 *);
    void TableRemove(s32, s32 *);
    void AssertFailed(void *, void *, void *, s32);
    s32 key[2];
    s32 *record;

    key[0] = string;
    record = TableLookup(GetStringInternTable((s32)a), key);
    if (!record) AssertFailed(sSbAssertInterned, sSbFileName, sSbReleaseStrName, 0xf4);
    if (!record) return;
    if (--record[1]) return;
    TableRemove(GetStringInternTable((s32)a), key);
}

/* Bytes of a NUL-terminated string including the terminator, or -1 when no
 * terminator occurs within the first maxLength bytes. */
s32 BoundedStringLength(s8 *string, s32 maxLength) {
    s32 i;

    for (i = 0; i < maxLength; i++) {
        if (!string[i]) return i + 1;
    }
    return -1;
}

/* GameSpy SBServerListInit: initialise a server-list object with its game name,
   secret key and version strings plus the callback and instance, and clear the
   query state.  Does nothing when `force` is clear and the DNS/network layer is
   not ready, so a list is only created while networking is up. */
void SBServerListInit(void *list,void *gameName,void *secretKey,void *gameVersion,s32 queryPort,s32 force,s32 callback,s32 instance){
extern u8 sSbAssertSlistNotNull[],sSbServerListInitName[],sSbAssertCallbackNotNull[];extern s32 gDnsQueryState[];extern M2C_UNK sSbEmptyString;
void AssertFailed(void*,void*,void*,s32);s32 GetStringInternTable(s32);void StringCopy(void*,void*);void SBServerListSetError(void*,void*);s32 GetSystemTickMilliseconds(void);void SetRandSeed(s32);void GpiInitNoop(void);
if(!list)AssertFailed(sSbAssertSlistNotNull,sSbFileName,sSbServerListInitName,0x11c);
if(!force && gDnsQueryState[0]!=1)return;
M2C_FIELD(list,s32*,SB_SLIST_STATE)=SB_SLIST_STATE_IDLE;SBServerListInitVectors(list);GetStringInternTable((s32)list);
StringCopy((u8*)list+SB_SLIST_GAMENAME,gameName);StringCopy((u8*)list+SB_SLIST_SECRETKEY,secretKey);StringCopy((u8*)list+SB_SLIST_GAMEVERSION,gameVersion);
M2C_FIELD(list,s32*,SB_SLIST_CALLBACK)=callback;M2C_FIELD(list,s32*,0x48c)=0;
if(!callback)AssertFailed(sSbAssertCallbackNotNull,sSbFileName,sSbServerListInitName,0x132);
M2C_FIELD(list,s32*,SB_SLIST_INSTANCE)=instance;M2C_FIELD(list,void**,SB_SLIST_SORT_FIELD)=&sSbEmptyString;
M2C_FIELD(list,s32*,0x4a0)=0;M2C_FIELD(list,s32*,SB_SLIST_SOCKET)=-1;
M2C_FIELD(list,s32*,0x7c)=0;M2C_FIELD(list,s32*,0x80)=0;M2C_FIELD(list,s32*,8)=0;
M2C_FIELD(list,s32*,0x484)=-1;M2C_FIELD(list,s32*,0x480)=0;
M2C_FIELD(list,s32*,0x4a4)=0;M2C_FIELD(list,s32*,SB_SLIST_QUERY_PORT)=queryPort;
SBServerListSetError(list,&sSbEmptyString);M2C_FIELD(list,s32*,0x5cc)=0;
SetRandSeed(GetSystemTickMilliseconds());GpiInitNoop();
}

/* Check the master server's reply sitting in the list's receive buffer: when it
 * starts with "Query Error: " the text after the prefix becomes the list's error
 * message and the query-error event is reported.  Either way the disconnect event
 * follows and the list is disconnected. */
s32 SBServerListCheckQueryError(void *list) {
    s32 StringLength(M2C_UNK *);
    s32 StringCompareN(void *, void *, u32);
    void SBServerListSetError(void *, void *);
    s32 SBServerListDisconnect(void *);
    s32 length;
    void *prefix;
    void *buffer;
    void *start;

    length = M2C_FIELD(list, s32 *, SB_SLIST_RECV_LENGTH);
    if (length > 0) {
        prefix = sSbQueryErrorPrefix;
        if ((u32)length > (u32)StringLength(prefix)) {
            buffer = M2C_FIELD(list, void **, SB_SLIST_RECV_BUFFER);
            start = sSbQueryErrorPrefix;
            if (!StringCompareN(buffer, start, StringLength(start))) {
                SBServerListSetError(list, (u8 *)buffer + StringLength(prefix));
                M2C_FIELD(list, M2C_UNK (**)(void *, s32, s32, s32), SB_SLIST_CALLBACK)(list, SB_LIST_EVENT_QUERY_ERROR, sSbNoServer[0], M2C_FIELD(list, s32 *, SB_SLIST_INSTANCE));
            }
        }
    }
    M2C_FIELD(list, M2C_UNK (**)(void *, s32, s32, s32), SB_SLIST_CALLBACK)(list, SB_LIST_EVENT_DISCONNECTED, sSbNoServer[0], M2C_FIELD(list, s32 *, SB_SLIST_INSTANCE));
    SBServerListDisconnect(list);
}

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

