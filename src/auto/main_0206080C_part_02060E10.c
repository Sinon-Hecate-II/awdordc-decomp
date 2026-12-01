/* Split from main_0206080C.c; original range 0x02060E10–0x02061040. */
#include "common.h"
#include "sb_serverlist.h"
typedef struct { u16 count; char buf[128]; } Packet60E;
typedef struct { u8 a,b; } Pair60E;
static inline void CopyPair60E(u8 *d,const u8 *s) { *(Pair60E *)d=*(const Pair60E *)s; }
static inline u16 SwapPair60E(u16 v) { return (u8)(v>>8)|((v<<8)&0xff00); }

/* Give up on the detail queries in the pending list that have waited more than
 * SB_QUERY_TIMEOUT_MS for a reply: flag each server as timed out, store the
 * timeout as its ping, drop the query's flags, report the failed query through
 * the list's query callback and take the server off the pending list. */
void Qr2Query_ExpireTimeouts(void *list);

/* Start waiting detail queries while fewer than SB_LIST_QUERY_LIMIT are in flight,
 * taking each one off the waiting queue and sending it. */
void Qr2Query_SendWaitingQueries(void *list);

/* One tick of a pending QR2 query list: read whatever replies have arrived, give
 * up on queries that have timed out, start waiting queries while there is room,
 * and once nothing is pending report the query as complete. */
void Qr2Query_Update(void *list);

/* Remember that the query asks for the field with key id `keyId`: append it to
 * the list's field array, unless SB_LIST_MAX_FIELDS are already recorded. */
void AddServerListField(void *list, u8 keyId);

/* Take a server record off the browser's query queues: drop it from the
 * in-flight list when a reply was still awaited, otherwise from the list of
 * queries that had not been sent yet. */
void Qr2Query_UnlinkServer(void *list, void *server);

/* String-intern table hash callback: the bucket of an interned entry, from the
 * hash of the case-folded key string the entry holds. */
s32 HashInternedString(s8 **entry, s32 bucketCount);

/* String-intern table comparison callback: compare the key strings of two
 * interned entries case-insensitively. */
void CompareInternedStrings(s32 *keyA, s32 *keyB);

/* Element destructor of the string-intern table: frees the entry's canonical copy
 * of the interned string. */
void FreeInternedString(InternedString *entry);

/* The QR2 parser's shared string-intern table, built on first use: 100 buckets of
 * 8-byte InternedString elements, keyed by a case-insensitive comparison of their
 * string, whose key string is freed when the element is removed. */
s32 GetStringInternTable(void);

/* Release the QR2 parser's shared string-intern table once no string is interned
 * in it any more. */
void FreeStringInternTableIfEmpty(void);

/* Free the server record that `server` points at: free its key/value table,
 * clear the field and free the record itself. */
void SBServerFree(GpiPlayer **server);

/* Store an interned key/value string pair in a gpi player record's key/value
 * table (GpiPlayer.keyValues at +0x18). */
void gpiPlayerSetString(GpiPlayer *player, const char *key, const char *value);

/* Format an integer as decimal text and store it as the string value of `key`
 * in a gpi player record's key/value table. */
void gpiPlayerSetInt(GpiPlayer *player, const char *key, s32 value);

/* GameSpy SBServerGetStringValue: look up the interned key `key` in the server's
 * key/value table and return its value, or `def` when the key is absent (0 when
 * the server itself is NULL). */
s32 SBServerGetStringValue(GpiPlayer *server, s32 key, s32 def);

s32 SBServerGetIntValue(GpiPlayer *server, s32 key, s32 defaultVal);

/* GameSpy sb_sbGetFloat: look up the server key `key`, parse its string value as a
 * floating-point number and return it, or `def` when the key is absent. */
double SBServerGetFloatValue(GpiPlayer *server, s32 key, double def);

/* GameSpy SBServerGetIp: the server's address as the record received it. */
s32 SBServerGetIp(GpiPlayer *server);

/* GameSpy SBServerGetPort: the server's query port in host byte order (the
 * GpiPlayer record keeps its ports in network order). */
u16 SBServerGetPort(GpiPlayer *server);

/* GameSpy SBServerGetPortNBO: the server's port as stored, in network byte order. */
u16 SBServerGetPortNBO(GpiPlayer *server);

/* GameSpy SBServerHasPrivateAddress: true when the server record carries its own
 * (private) address and query port, from the QR2 reply's optional id field. */
s32 SBServerHasPrivateAddress(GpiPlayer *server);

/* GameSpy SBServerGetPrivateIp: the address the server reports for its queries
 * (used when it announced a private/NAT address). */
s32 SBServerGetPrivateIp(GpiPlayer *server);

/* Return the query port of server record `server` (GpiPlayer.queryPort, kept in
 * network byte order) in host byte order. */
u16 SBServerGetQueryPort(GpiPlayer *server);

/* Set the record's queue link: the next server in a query queue or on the
 * browser's chain of removed servers. */
void SBServerSetNext(GpiPlayer *server, GpiPlayer *next);

/* GameSpy SBServerGetNext: the next server on the record's queue link (the
 * browser's removed-server chain or a query queue). */
GpiPlayer *SBServerGetNext(GpiPlayer *server);

/* True when a key from a QR2 reply is an ordinary server field: the reply's
 * meta keys ("queryid" and "final", gQr2MetaFields) are not stored in the
 * server record. */
s32 Qr2_IsServerField(M2C_UNK *key);

/* QR2 reply field tokenizer: `input`, when nonzero, restarts the shared parse
 * cursor at that text. Scans to `delimiter`, replacing it with a NUL and moving
 * the cursor past it. Returns the field's text, NULL for an empty field and NULL
 * at the end of the text. */
M2C_UNK *Qr2_NextField(s32 input, s32 delimiter);

/* Splits a QR2 reply's text into backslash-separated key/value pairs and stores
 * every ordinary server field in the server record; a key without a value gets
 * the empty string.  The 'queryid' and 'final' meta fields are skipped. */
void Qr2Query_ParseTextFields(M2C_UNK server, s32 reply);

#pragma peephole off
void func_02060e10(M2C_UNK a,s8 *p,s32 n){
s32 BoundedStringLength(s8 *,s32);
s32 StringFormat(void *,void *,...);
s32 StringLength(const char *);
extern M2C_UNK data_02100084;
volatile Packet60E packet;s8 *start; s32 pass,len,fields,row,col; s8 *key,*value;
while(*p){len=BoundedStringLength(p,n);if(len<0)return;key=p;n-=len;p+=len;
len=BoundedStringLength(p,n);if(len<0)return;value=p;p+=len;n-=len;gpiPlayerSetString(a,key,value);}
p++;n--;
for(pass=0;pass<2;pass++){
if(n<2)return;
{ volatile u8 *dst=(volatile u8 *)&packet.count;
const u8 *src=(const u8 *)p;
u8 first=src[0],second=src[1];
p+=2;dst[0]=first;dst[1]=second; }
start=p;n-=2;
packet.count=(u8)(packet.count>>8)|((packet.count<<8)&0xff00);
fields=0;while(*p){len=BoundedStringLength(p,n);if(len<0)return;if(len>100)return;p+=len;fields++;n-=len;}
p++;n--;
for(row=0;row<packet.count;row++){key=start;for(col=0;col<fields;col++){
len=BoundedStringLength(p,n);if(len<0)return;
StringFormat(packet.buf,&data_02100084,key,row);gpiPlayerSetString(a,(M2C_UNK *)packet.buf,p);
p+=len;n-=len;key+=StringLength(key)+1;
}}
}
}
#pragma peephole on
s32 HashStringBuckets(s8 *arg0,s32 arg1) {
extern u8 gAsciiLower[];s64 _u32_div_f(s32,s32);
s32 hash=0; s32 c=*arg0;
if(c){do{if(c>=0 && c<128){c=(u32)gAsciiLower[c];}else{c=(s32)c;}hash=hash*0x9CCF9319+c;c=*++arg0;}while(c);}
return _u32_div_f(hash,arg1)>>32;
}
/* Free one key/value entry of a server record's table (the TableNew2 free
 * callback): release its interned key and value strings. */
void FreeServerKeyValue(s32 *pair);

/* Key/value table hash callback: the bucket of a server key/value entry, from
 * the hash of the interned key string the entry holds. */
s32 HashServerKey(s8 **entry, s32 bucketCount);

/* Key/value table comparison callback: compare the key strings of two server
 * key/value entries case-insensitively. */
void CompareServerKeys(s32 *keyA, s32 *keyB);

/* GameSpy SBServerGetPing: the server's round-trip time in milliseconds (while
 * its detail query is still queued, the time the query was sent). */
s32 SBServerGetPing(GpiPlayer *server);

/* Allocates a server record for the address the browser saw it at, with an empty
   key/value table and all its state, address, value and ping cleared. */
void *SBServerNew(s32 unused,s32 ip,s32 port);

/* Set a gpi player record's flags byte (GpiPlayer.flags at +0x15). */
void gpiPlayerSetFlags(GpiPlayer *player, u8 flags);

/* Store the address a gpi player record reports for queries (GpiPlayer.address)
 * and the port those queries are sent to (GpiPlayer.queryPort). */
void gpiPlayerSetAddress(GpiPlayer *player, s32 address, s16 port);

/* Set a gpi player record's optional value field (GpiPlayer.value at +0x10). */
void gpiPlayerSetValue(GpiPlayer *player, s32 value);

/* Set a gpi player record's state byte (GpiPlayer.state, GPI_PLAYER_STATE_* bits). */
void gpiPlayerSetState(GpiPlayer *player, u8 state);

/* Read a gpi player record's state byte (GpiPlayer.state, GPI_PLAYER_STATE_* bits). */
u8 gpiPlayerGetState(GpiPlayer *player);

/* Whether `server` is the server pointer the QR2 reply parser keeps at offset 4
 * of its shared state. */
s32 func_02061168(s32 server);

/* QR2 server-list event callback: receives the Qr2 engine's per-server events
 * (0..6) and forwards the matching notification to the application's server-list
 * callback at self+0x630.  For a newly found server (event 0) it also starts the
 * detail query; once a pending server finishes it clears the pending query. */
void Qr2ServerEventCallback(void *serverList,u32 event,void *server,void *self);

/* Callback the QR2 query engine calls for the single server a detail query is
 * outstanding for: forwards each query stage to the application's server-list
 * callback (1 = updated, 2 = update failed, 4 = query complete) and, once that
 * server reports, clears the outstanding-query address. */
void Qr2ServerQueryCallback(s32 unused,s32 stage,void *server,void *self);

void *func_020613dc(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);

void DestroyServerBrowser(void *browser);

/* Start a QR2 server-list query: build the filter string from the given key ids
 * (each key's name prefixed by a backslash), remember which fields were asked for,
 * then connect and send the query.  Unless `async` is set, wait out the query by
 * sleeping and stepping the list until it finishes or fails. */
s32 SBServerListQuery(s32 serverList,s32 async,s32 disconnect,s32 fieldIds,s32 fieldCount,s32 fields,s32 queryFlags,s32 maxServers);

/* Start a QR2 server-list query through SBServerListQuery with the max-servers
 * limit flag set, so the query packet carries `maxServers`. */
void SendToPlayerList(s32 serverList, s32 async, s32 disconnect, s32 fieldIds, s32 fieldCount, s32 fields, s32 maxServers);

/* Resolve `host` to a numeric address and send `length` bytes of `packet` to that
 * host and `port` through the server browser's transport, swapping the port to
 * network byte order first.  Returns the transport's result. */
s32 SBServerListSendToAddress(s32 browser, char *host, s32 port, void *packet, s32 length);

/* Send the NAT-negotiation request carrying `cookie` to `host` and `port` through
 * the server browser's QR2 query socket, the port in network byte order. */
void SBServerListSendNATNegotiation(s32 browser, char *host, s32 port, s32 cookie);

/* Remove a server from a server-browser list: find it in the QR2 query's server
 * vector and drop it there, which reports the removal to the application. */
void SBServerListRemoveServer(s32 list, s32 server);

/* One per-frame step of the server browser: tick the QR2 detail-query list, then
 * run the server-list state machine. */
s32 SBServerListThink(s32 browser);

/* Reset a server-browser object: disconnect the QR2 session it holds at
 * SB_LIST_QUERY and drop the queries still queued in its query queues. */
M2C_UNK SBServerListReset(void *browser);

/* Reset the connection's server browser: reset the SBServerList state and drop the
 * servers the application already removed. */
void ResetServerBrowser(s32 browser);

/* The server browser's activity code, from its count of pending detail queries and
 * the list state machine's state at SB_LIST_QUERY. */
s32 SBServerListGetStatus(void *browser);

/* Return the server record at `index` in the server browser's list, which lives
 * at SB_LIST_QUERY of the game's browser object. */
s32 SBServerListGetServer(s32 browser, s32 index);

/* Server-browser accessor: the number of servers held by the list's QR2 query
 * record, which starts SB_LIST_QUERY bytes into the browser object. */
void SBServerListGetCount(s32 list);

/* Sort the server browser's list by the key in `field` (see
 * SBServerListSortServers); the SBServerList record starts at SB_LIST_QUERY. */
void SBServerListSort(s32 browser, s32 descending, s32 field, s32 sortKind);

/* Server-browser accessor: the master server's IPv4 address
 * (SB_SLIST_MASTER_ADDRESS of the list record, which starts SB_LIST_QUERY bytes
 * into the browser object). */
s32 SBServerListGetMasterAddress(s32 browser);

