/* InitBuiltinWifiAp: independently compiled from the existing reviewed source draft. */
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
s32 InitBuiltinWifiAp(void *ap) {
extern M2C_UNK gBuiltinWifiSsid;
extern M2C_UNK gBuiltinWifiKey;
s32 Ov001StringLength(M2C_UNK *);
M2C_UNK Ov001MemCopy(void *,M2C_UNK *,s32);
u32 keyLength;
M2C_FIELD(ap,u32 *,WIFI_AP_SSID_LENGTH)=Ov001StringLength(&gBuiltinWifiSsid);
Ov001MemCopy((u8 *)ap+WIFI_AP_SSID,&gBuiltinWifiSsid,M2C_FIELD(ap,u32 *,WIFI_AP_SSID_LENGTH));
M2C_FIELD(ap,u32 *,WIFI_AP_SECURITY)=1;
keyLength=M2C_FIELD(ap,u32 *,WIFI_AP_KEY_LENGTH)=Ov001StringLength(&gBuiltinWifiKey);
if(keyLength>WIFI_AP_KEY_MAX)return -1;
Ov001MemCopy((u8 *)ap+WIFI_AP_KEY,&gBuiltinWifiKey,keyLength);
return 0;
}
/* Write `count` consecutive 8-byte records: the same 6-byte prefix followed by
 * a fresh random 16-bit tag, stored big-endian. */
void Ov001_CopyTaggedRecords(s32 count, void *records, M2C_UNK *prefix);

/* Top-level dispatcher of the ov001 room protocol's packets: a packet must carry a
 * non-zero header marker, be a room-protocol packet (kind 17) and pass the room
 * request check; its command then picks the handler for the session's state
 * (0x1010 the room setup, 0x2010 the room data, 0x3010 a room request's result).
 * A rejected packet counts as a failure and the state is left alone. */
s32 Ov001_DispatchRoomPacket(s32 state,void *packet,s32 *failures,s32 session);
#pragma thumb off

#pragma thumb off

