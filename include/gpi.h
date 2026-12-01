/* GameSpy GPI connection state (gpi.c).  gpiInitialize allocates one of these;
 * the gpi request, message and peer code all work on it.  Include after
 * common.h, which defines GPIBuffer, HashTable and GpiBuddyStatus. */
#ifndef GPI_CONNECTION_H
#define GPI_CONNECTION_H

/* One (callback, parameter) pair, used for the connection's six peer callbacks. */
typedef struct InitPair4E { s32 first; /* callback function */ s32 second; /* its parameter */ } InitPair4E;

typedef struct GpiConnection {
    u8  unk00;            /* +0x00 */
    u8  pad01[0xFF];
    s32 unk100;           /* +0x100 */
    s32 unk104;           /* +0x104 */
    s32 unk108;           /* +0x108 */
    s32 unk10c;           /* +0x10C */
    u8  unk110;           /* +0x110 */
    u8  pad111[0x1E];
    u8  unk12f;           /* +0x12F */
    u8  pad130[0x14];
    u8  unk144;           /* +0x144 */
    u8  pad145[0x53];
    s32 unk198;           /* +0x198 */
    s32 unk19c;           /* +0x19C */
    s32 unk1a0;           /* +0x1A0 */
    InitPair4E pairs[6];  /* +0x1A4 the six peer callbacks */
    s32 socket;           /* +0x1D4 peer socket, -1 when not connected */
    s32 state;            /* +0x1D8 connection state (0..4) */
    GPIBuffer recvBuffer; /* +0x1DC messages received from the server */
    void *msgBuffer;      /* +0x1EC parsed message */
    s32 msgCapacity;      /* +0x1F0 its allocated size */
    GPIBuffer sendBuffer; /* +0x1F4 queued outgoing request data */
    s32 unk204;           /* +0x204 */
    s32 pad208;           /* +0x208 */
    s32 unk20c;           /* +0x20C */
    s32 unk210;           /* +0x210 */
    s32 cachedStatus;     /* +0x214 last status sent, -1 when none */
    s8  statusString[0x100];   /* +0x218 */
    s8  locationString[0x100]; /* +0x318 */
    s32 timerSet;         /* +0x418 */
    s32 unk41c;           /* +0x41C */
    s32 unk420;           /* +0x420 */
    s32 unk424;           /* +0x424 pending operation list */
    HashTable *buddyTable; /* +0x428 buddy-status records keyed by profile id */
    s32 unk42c;           /* +0x42C */
    s32 unk430;           /* +0x430 buddies handed out, the index bound in gpiGetBuddyStatusByIndex */
    s32 unk434;           /* +0x434 */
    u8  pad438[8];
    GPIBuffer unk440;     /* +0x440 */
    GPIBuffer unk450;     /* +0x450 */
    void *ownedBlock;     /* +0x460 owned block, freed with the connection */
    u8  pad464[8];
    s32 peerCallback;     /* +0x46C callback run when a peer connects */
    s32 peerCallbackData; /* +0x470 its data */
} GpiConnection;

typedef GpiConnection InitState4E;

#endif
