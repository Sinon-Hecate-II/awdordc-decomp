/* Ov001_DispatchRoomPacket: independently compiled from the existing reviewed source draft. */
/* 14 functions from 0x0216AD74 to 0x0216BD08 (ov001), found by ds-decomp. */
#include "common.h"
#include "ov001_room.h"

#pragma thumb on
/* Bit helper: advances the positions of `value` that `mask` leaves clear
 * ((value & ~mask) + 1) while keeping the positions shared with `mask`, and
 * falls back to 1 | (value & mask) once the increment reaches the masked limit. */
u32 func_ov001_0216b87c(u32 value, u32 mask);

/* Release the two heap buffers the room session keeps in gRoomState (the one at
 * +0x0C first, then the one at +0x04) and forget them. */
void Ov001_FreeRoomBuffers(void);

#pragma thumb on
/* Builds the room-setup packet at session+0x117 from the decoded player
 * records: four 5-char and four 13-char player names, the two team texts and
 * two single extra records, each block only if its bit is set in
 * gRoomState's request/received mask (+0x2C & +0x30).  On an invalid string
 * the packet is cleared and -1 is returned.
 * Packet layout (0x154 bytes): teamANames[4][6], teamAText[33],
 * teamBNames[4][14], teamBText[33], record5Name[64], record5Text[33],
 * record6Name[64], record6Text[33]. */
s32 BuildRoomSetupPacket(void *session);
/* Return 0 when the first `length` bytes at `text` are all printable ASCII
 * (TEXT_PRINTABLE_MIN..TEXT_PRINTABLE_MAX), or -1 as soon as a byte is outside
 * that range. */
s32 IsPrintableString(u8 *text, s32 length);

#pragma scheduling off
s32 func_ov001_0216bb4c(u32 *arg0);
#pragma scheduling reset
/* Fill `ap` with the built-in access point: the SSID gBuiltinWifiSsid and its WEP
 * key gBuiltinWifiKey, failing when the key is longer than WIFI_AP_KEY_MAX bytes. */
s32 InitBuiltinWifiAp(void *ap);
/* Write `count` consecutive 8-byte records: the same 6-byte prefix followed by
 * a fresh random 16-bit tag, stored big-endian. */
void Ov001_CopyTaggedRecords(s32 count, void *records, M2C_UNK *prefix);

/* Top-level dispatcher of the ov001 room protocol's packets: a packet must carry a
 * non-zero header marker, be a room-protocol packet (kind 17) and pass the room
 * request check; its command then picks the handler for the session's state
 * (0x1010 the room setup, 0x2010 the room data, 0x3010 a room request's result).
 * A rejected packet counts as a failure and the state is left alone. */
s32 Ov001_DispatchRoomPacket(s32 state,void *packet,s32 *failures,s32 session) {
s32 Ov001_HandleRoomSetup(s32,void *,s32 *,s32);
s32 Ov001_HandleRoomData(s32,void *,s32 *,s32);
s32 Ov001_HandleRoomResult(s32,void *,s32 *,s32);
s32 Ov001_HandleRoomRequest(void *);
u32 Ov001SwapEndian16(u16);
void *header=(u8 *)packet+OV001_PKT_PREFIX;
if(Ov001SwapEndian16(M2C_FIELD(packet,u16 *,OV001_PKT_PREFIX))<1U){++*failures;return state;}
if(M2C_FIELD(header,u8 *,OV001_PKT_KIND)!=OV001_PKT_KIND_ROOM){++*failures;return state;}
if(Ov001_HandleRoomRequest((u8 *)packet+OV001_PKT_PREFIX)>0){++*failures;return state;}
switch(Ov001SwapEndian16(M2C_FIELD(header,u16 *,OV001_PKT_COMMAND))) {
case 0x1010:state=Ov001_HandleRoomSetup(state,packet,failures,session);break;
case 0x2010:state=Ov001_HandleRoomData(state,packet,failures,session);break;
case 0x3010:state=Ov001_HandleRoomResult(state,packet,failures,session);break;
}
return state;
}
#pragma thumb off

#pragma thumb off

