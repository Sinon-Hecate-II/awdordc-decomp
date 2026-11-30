/* The game's GameSpy server-browser object (the "SBServerList" of
 * sb_serverbrowsing), used by the SBServerList* helpers in main_0206080C and
 * main_020617BC.  The game keeps its own bookkeeping first; the QR2 query record
 * the API operates on begins at SB_LIST_QUERY, and the helpers are handed a
 * pointer straight to it. */
#ifndef SB_SERVERLIST_H
#define SB_SERVERLIST_H

#define SB_LIST_PENDING     0x10  /* s32 nonzero while query replies are still awaited */
#define SB_LIST_REQUESTS    0x08  /* s32[3]: the pending-query list (head, tail, SB_LIST_PENDING) */
#define SB_LIST_QUERY_LIMIT 0x04  /* s32 most detail queries allowed in flight at once */
#define SB_LIST_WAITING     0x14  /* s32[3]: the waiting queries (head, tail, count at +0x1C) */
#define SB_LIST_WAITING_COUNT 0x1C /* s32 queued queries still waiting to be sent */
#define SB_LIST_QUERY_SOCKET 0x20 /* s32 UDP socket the QR2 queries are sent from, -1 when closed */
#define SB_LIST_MASTER_ADDRESS 0x28 /* s32 IPv4 address of the master server; a reply whose source matches it is accepted for the record it addresses */
#define SB_LIST_ON_QUERY_DONE 0x44 /* void (*)(void *list, s32 event, void *server, void *instance): a pending query got its reply */
#define SB_LIST_QUERY_DATA  0x48  /* void *instance passed to SB_LIST_ON_QUERY_DONE */
#define SB_LIST_FIELDS      0x2C  /* u8[SB_LIST_MAX_FIELDS]: key ids asked of the master */
#define SB_LIST_FIELD_COUNT 0x40  /* s32 number of used entries in SB_LIST_FIELDS */
#define SB_LIST_QUERY       0x4C  /* QR2 query record the SBServerList* API works on */
#define SB_LIST_DISCONNECT  0x620 /* s32 disconnect the list once a running query ends */
#define SB_LIST_QUERY_SERVER_IP   0x628 /* s32 address of the server a single-server query is outstanding for, 0 when none */
#define SB_LIST_QUERY_SERVER_PORT 0x62C /* u16 port of that server */
#define SB_LIST_NOTIFY      0x630 /* the application's SBServerListCallback: (list, event, server, instance) */
#define SB_LIST_NOTIFY_DATA 0x634 /* the instance passed as SB_LIST_NOTIFY's last argument */

/* SB_LIST_QUERY (the QR2 query record) starts with the SBServerList state word. */
#define SB_LIST_STATE_IDLE     SB_SLIST_STATE_IDLE
#define SB_LIST_STATE_QUERYING SB_SLIST_STATE_QUERYING

#define SB_LIST_MAX_FIELDS 20 /* key ids SB_LIST_FIELDS can hold */

/* Fields of the SBServerList object itself (the SBServerList* API's `list`,
 * which the game keeps at SB_LIST_QUERY of its server-browser object). */
#define SB_SLIST_STATE       0x00  /* s32: SB_SLIST_STATE_* */
#define SB_SLIST_SERVERS     0x04  /* Vector *servers found so far */
#define SB_SLIST_KEY_LIST    0x08  /* Vector *of SBServerListKey: the announced key schema */
#define SB_SLIST_KEY_NAMES         0x84  /* s32[]: interned key names of the reply being parsed */
#define SB_SLIST_KEY_NAME_COUNT    0x480 /* s32 entries used in SB_SLIST_KEY_NAMES */
#define SB_SLIST_PENDING_KEY_COUNT 0x484 /* s32 keys the reply being parsed announced, -1 when none */
#define SB_SLIST_GAMENAME    0x0c  /* char[] game name reported to the master */
#define SB_SLIST_SECRETKEY   0x30  /* char[] secret key sent in the connect packet */
#define SB_SLIST_GAMEVERSION 0x54  /* char[] game version reported to the master */
#define SB_SLIST_SOCKET      0x4b0 /* s32 master-server socket, -1 when none */
#define SB_SLIST_CRYPT       0x4bc /* GsCryptState of the session's GameSpy stream cipher (qr2.h) */
#define SB_SLIST_QUERY_PORT  0x4b8 /* s32 port the master is queried on */
#define SB_SLIST_DEFAULT_PORT 0x4a8 /* u16 port a server record uses when it carries none (from the connect reply) */
#define SB_SLIST_MASTER_ADDRESS 0x4a0 /* s32 IPv4 address of the master server, copied from its connect reply (reported to the app as event 6, which hands it to the QR2 query layer) */
#define SB_SLIST_CALLBACK    0x488 /* void (*)(list, event, server, instance) */
#define SB_SLIST_INSTANCE    0x494 /* void *instance passed to SB_SLIST_CALLBACK */
#define SB_SLIST_SORT_FIELD  0x498 /* char[] key the server list is sorted on */
#define SB_SLIST_SORT_DESC   0x49c /* s32 nonzero to sort descending */
#define SB_SLIST_FREE_SERVERS 0x5D0 /* GpiPlayer *servers removed from the list, chained by GpiPlayer.next */

/* Sort kinds SBServerListSortServers accepts as its last argument: which
 * comparator the key named in SB_SLIST_SORT_FIELD is sorted with. */
enum {
    SB_SORT_INT           = 0, /* numeric value (SBServerListCompareInt) */
    SB_SORT_FLOAT         = 1, /* floating-point value (SBServerListCompareFloat) */
    SB_SORT_STRING        = 2, /* string value, case sensitive (SBServerListCompareString) */
    SB_SORT_STRING_NOCASE = 3  /* string value, case insensitive (SBServerListCompareStringNoCase) */
};
#define SB_SLIST_START_TICK  0x4b4 /* u32 GetSystemTickMilliseconds() the 2 s collection window starts at */
#define SB_SLIST_CRYPT_KEY  0x74  /* u8[8] GameSpy cipher key derived from the session challenge */
#define SB_SLIST_RECV_BUFFER 0x7c  /* char *reply buffer (SBServerListConnectAndQuery allocates it) */
#define SB_SLIST_RECV_LENGTH 0x80  /* s32 bytes held in SB_SLIST_RECV_BUFFER */
#define SB_SLIST_RECV_BUFFER_SIZE 0x1000 /* bytes SB_SLIST_RECV_BUFFER holds */
#define SB_SLIST_CRYPT_STAGE 0x5c8 /* s32 crypt/connect handshake stage: 0 none, 1..4 in progress, 5 done */
#define SB_SLIST_ERROR      0x4ac /* char *error message, NULL while none (SBServerListSetErrorString) */

/* The server-browser master server: SBServerListOpenConnection builds the host
 * name "%s.ms%d.gs.nintendowifi.net" from the list's game name and an index in
 * 0..SB_MASTER_COUNT-1 (a hash of the game name), then connects to
 * SB_MASTER_PORT.  The word after gSBServerListSorting, when nonzero, is a host
 * name used instead of the computed one. */
#define SB_MASTER_COUNT         20    /* master-server host-name indexes */
#define SB_MASTER_PORT          28910 /* TCP port of the master server */
#define SB_MASTER_PORT_NBO      0xEE70 /* SB_MASTER_PORT in network byte order */
#define SB_SLIST_HOST_OVERRIDE  0x04  /* &gSBServerListSorting + this: char *host-name override */

/* One entry of the list's key schema (SB_SLIST_KEY_LIST): a key the master or
 * game server announces, interned, together with the type of the values
 * recorded for it.  Record parsing walks the schema in order and decodes each
 * field's value according to the entry's type. */
#define SB_SLIST_KEY_SIZE 8 /* bytes per key-schema entry */
typedef struct SBServerListKey {
    char *name; /* +0x00 interned key name (StringIntern) */
    s32   type; /* +0x04 GPI_FIELD_* (common.h): how the value is encoded */
} SBServerListKey;

/* One server found by the browser: a gpi player record (0x24 bytes), allocated
 * and filled by SBServerNew, read through the SBServerGet* and gpiPlayer*
 * accessors.  The gpi layer keeps the key/value table at +0x18; the browser
 * keeps the ping and its list of removed servers in the words after it. */
typedef struct GpiPlayer {
    u32 ip;         /* +0x00 address the record was received from */
    u16 port;       /* +0x04 its port, network order */
    u16 pad06;
    u32 address;    /* +0x08 address the server reports for queries */
    u16 queryPort;  /* +0x0C its port, network order */
    u16 pad0E;
    s32 value;      /* +0x10 the record's optional value field */
    u8  state;      /* +0x14 gpi state bits (GPI_PLAYER_STATE_*) and browser state */
    u8  flags;      /* +0x15 gpi record flags (GPI_REC_FLAG_*) */
    u16 pad16;
    s32 keyValues;  /* +0x18 table of the record's interned key/value strings */
    s32 ping;       /* +0x1C while queued the time the query was sent, then the round-trip time in ms */
    struct GpiPlayer *next; /* +0x20 query-queue link, or next removed server on the browser's free list */
} GpiPlayer; /* 0x24 bytes */

/* A queue of GpiPlayer records chained through GpiPlayer.next: the browser's
 * lists of in-flight (SB_LIST_REQUESTS) and waiting (SB_LIST_WAITING) queries. */
typedef struct QueryQueue {
    GpiPlayer *head; /* +0x00 first queued record */
    GpiPlayer *tail; /* +0x04 last queued record */
    s32 count;       /* +0x08 records queued */
} QueryQueue;

/* The in-flight detail queries are kept in the SB_LIST_REQUESTS queue (a
 * GpiPlayer chain through GpiPlayer.next) while their reply is awaited.  A query
 * still unanswered after SB_QUERY_TIMEOUT_MS is given up on: its record is flagged
 * as timed out and reports that timeout as its ping. */
#define SB_QUERY_TIMEOUT_MS        2500 /* how long a detail query may stay unanswered */
#define SB_SERVER_FLAG_TIMED_OUT   0x10 /* GpiPlayer.flags: the query ran into the timeout */
#define SB_SERVER_FLAG_QUERY_MASK  0xD3 /* GpiPlayer.flags bits left once the query ends */
#define SB_QUERY_STAGE_FAILED      1    /* SB_LIST_ON_QUERY_DONE stage of a query that got no reply */
#define SB_QUERY_STAGE_COMPLETE    2    /* SB_LIST_ON_QUERY_DONE stage once every pending query has finished */

/* SBServerListConnectAndQuery's queryFlags: with SB_QUERY_FLAG_MAX_SERVERS set the
 * connect/query packet appends the caller's maxServers value, limiting the reply. */
#define SB_QUERY_FLAG_MAX_SERVERS  0x80

/* Events the list reports through SB_SLIST_CALLBACK:
 * (list, event, server, SB_SLIST_INSTANCE). */
#define SB_LIST_EVENT_SERVER_ADDED   0 /* a server was added to the list */
#define SB_LIST_EVENT_SERVER_REMOVED 2 /* a server left the list (reported before it is dropped) */
#define SB_LIST_EVENT_QUERY_COMPLETE 3 /* the running query finished */
#define SB_LIST_EVENT_DISCONNECTED   4 /* the list is being disconnected from the master */
#define SB_LIST_EVENT_QUERY_ERROR    5 /* the master reported an error, see SB_SLIST_ERROR */

/* SB_SLIST_STATE values. */
#define SB_SLIST_STATE_AD_HOC    0 /* collecting the servers that announce themselves (SBServerListProcessAdHocServers) */
#define SB_SLIST_STATE_IDLE      1 /* disconnected, ready for a new query */
#define SB_SLIST_STATE_CONNECTED 2 /* connected: master replies are decrypted and parsed */
#define SB_SLIST_STATE_QUERYING  3 /* a query/connect handshake is in flight */

/* The activity code the server browser's status query (main_0206080C) reports,
 * derived from SB_LIST_PENDING and the list's SB_SLIST_STATE. */
enum {
    SB_BROWSER_STATUS_IDLE      = 0, /* disconnected, ready for a new query */
    SB_BROWSER_STATUS_SEARCHING = 1, /* collecting ad-hoc servers or a master query in flight */
    SB_BROWSER_STATUS_QUERIES   = 2, /* server records still waiting on detail-query replies */
    SB_BROWSER_STATUS_CONNECTED = 3  /* connected to the master with no query running */
};

/* The QR2 reply parser's shared state (gQr2ParseState): wherever a reply is
 * split into backslash-separated fields, the tokenizer keeps its position here. */
#define SB_QR2_PARSE_CURSOR 0x00 /* char *next character the field tokenizer reads */
#define SB_QR2_PARSE_INTERN_TABLE 0x08 /* HashTable *the string intern table (GetStringInternTable) */

#endif
