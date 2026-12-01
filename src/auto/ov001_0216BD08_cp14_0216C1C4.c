/* Ov001UnpackPlayerStrings: independently compiled from the existing reviewed source draft. */
/* 32 functions from 0x0216BD08 to 0x0216CCE0 (ov001), found by ds-decomp. */
#pragma ipa off
#include "common.h"
#include "ov001_room.h"
#include "wfc.h"
extern unsigned char data_ov001_0218fd40[];
extern unsigned char gBuiltinWifiKey[];
typedef struct PacketWork { signed char a; short b,c; unsigned short pad; unsigned char type,zero; short len; int value; } PacketWork;
extern unsigned char gOv001RoomPlayerData[];
extern unsigned char gOv001RoomRecords[];
typedef struct CipherState { unsigned int i, j; unsigned char *s; unsigned int n; } CipherState;
extern unsigned char gRoomState[];
extern signed char data_ov001_02191820[];
extern short gOv001CryptSeed;
extern unsigned char gOv001CryptKeyTail[118];

#pragma thumb on
/* State-1 handler of the multiplayer room protocol: accept only a room-data
 * packet addressed to this player, report the status of a failed request, else
 * unpack the room records and move on to state 2 once a requested group arrived. */
int Ov001_HandleRoomData(int state,unsigned char *packet,int *failures,unsigned char *session);

#pragma thumb on
/* State-2 handler of the room protocol: a room-request result must answer this
 * player's request, carry the error chunk kind and a non-zero chunk length; the
 * status then decides the outcome: 0 means the request succeeded (100), -2 and -3
 * map to the room error codes 20 and 21 and any other status to 24, each failing
 * with -1. */
int Ov001_HandleRoomResult(int state,unsigned char *packet,int *failures,unsigned char *session);

s32 func_ov001_0216c0e4(M2C_UNK arg0, M2C_UNK arg1);

#pragma opt_lifetimes off
s32 func_ov001_0216c1a0(s32 arg0, s32 arg1);
#pragma opt_lifetimes reset

#pragma thumb on
/* Walks the chunk list of one player's room data and copies its strings into
 * the per-player record: the message string (chunk 0x15/0x25, up to 33 bytes
 * with the last byte NUL) to +0x08, and four slots to +0x30/+0x70/+0xB0/+0xF0
 * holding either a 5-byte (chunk 0x10-0x13) or a 13-byte (0x20-0x23) string;
 * the slot length is stored at +0x04. Chunks chain through a big-endian offset
 * at +0x04 of each chunk until it is zero. */
s32 Ov001UnpackPlayerStrings(void *arg0,s32 arg1) {
s32 Ov001SwapEndian16(u16);
void Ov001MemCopy();
u8 *p=(u8 *)arg0+6;
u8 *out=(u8 *)arg1;
u8 *base,*text,*slot3,*slot2,*slot1,*slot0;
u32 n;
text=out;text=out+8;slot3=out;slot3=out+240;slot2=out;slot2=out+176;slot1=out;slot1=out+112;slot0=out+48;base=p;
do {
n=Ov001SwapEndian16(*(u16 *)(p+2));
switch(*p){
case 0x10:case 0x11:case 0x12:case 0x13:if(n>5)return -1;break;
case 0x20:case 0x21:case 0x22:case 0x23:if(n>13)return -1;break;
case 0x15:case 0x25:if(n>33)return -1;break;
}
switch(*p){
case 0x10:case 0x20:Ov001MemCopy(slot0,p+6,n);*(u32 *)(out+4)=n;break;
case 0x11:case 0x21:Ov001MemCopy(slot1,p+6,n);*(u32 *)(out+4)=n;break;
case 0x12:case 0x22:Ov001MemCopy(slot2,p+6,n);*(u32 *)(out+4)=n;break;
case 0x13:case 0x23:Ov001MemCopy(slot3,p+6,n);*(u32 *)(out+4)=n;break;
case 0x15:case 0x25:if(n && p[n+5])return -1;Ov001MemCopy(text,p+6,n);break;
default:return -1;
}
if(*(u16 *)(p+4)==0)break;
p=base+Ov001SwapEndian16(*(u16 *)(p+4));
}while(1);
return 0;
}

#pragma thumb on
/* Unpacks one player's chunk list into its 0x70-byte room record: the 33-byte
 * message chunk goes to the record's text, a 64-byte profile chunk to its
 * profile block (and its length to the record's length word).  Chunks chain
 * through the big-endian offset at +0x04 of each chunk until it is zero; any
 * other kind, or a length over the field's size, fails the unpack. */
int Ov001UnpackPlayerRecord(void *packet,int record);
/* Copies the payload of the user-data packet a room chunk embeds to `out`:
 * the chunk must carry a wrapped 0x70 packet with a non-zero payload; returns
 * -1 when it carries no such packet. */
int Ov001_UnpackUserDataPacket(unsigned char *chunk, void *out);

#pragma thumb on
s32 func_ov001_0216c400(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
/* Whether a WFC record's flag word marks a built-in connection code
 * (WFC_RECORD_FLAG_CONNECTION, bit 4 of WFC_RECORD_FLAGS). */
unsigned int Wfc_IsConnectionCode(unsigned int flags);

/* Send one of the room protocol's three request kinds: announce the kind's
 * request type and hand the state/session/context on to its request builder.
 * Returns the builder's result, or -1 for an unknown kind. */
int Ov001_DispatchRoomRequest(int mode, int state, int session, int context);
