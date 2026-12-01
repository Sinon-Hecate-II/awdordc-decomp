/* BuildRoomSetupPacket: independently compiled from the existing reviewed source draft. */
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
s32 BuildRoomSetupPacket(void *session) {
  M2C_UNK Ov001MemCopy(void *,M2C_UNK *,s32);
  M2C_UNK Ov001MemClear(void *,s32,s32);
  s32 Ov001StringLength(M2C_UNK *);
  s32 IsPrintableString(u8 *,s32);
  extern u32 gRoomState[];
  extern Ov001PlayerRecord gRoomTeamA,gRoomTeamB,gRoomRecord5,gRoomRecord6;
  Ov001PlayerRecord *record5=&gRoomRecord5;
  u8 *dst=(u8 *)session+0x117;
  Ov001PlayerRecord *record6;
  Ov001PlayerRecord *teamA=&gRoomTeamA;
  Ov001PlayerRecord *teamB=&gRoomTeamB;
  record6=&gRoomRecord6;
  if(dst==0)return -1;
  M2C_FIELD(session,u16 *,0)=gRoomState[11]&gRoomState[12];
  Ov001MemClear(dst,0,0x154);
 if(M2C_FIELD(session,u16 *,0)&1) {
  Ov001MemCopy(dst+0,(M2C_UNK *)teamA->name[0],teamA->length);
  Ov001MemCopy(dst+6,(M2C_UNK *)teamA->name[1],teamA->length);
  Ov001MemCopy(dst+12,(M2C_UNK *)teamA->name[2],teamA->length);
  Ov001MemCopy(dst+18,(M2C_UNK *)teamA->name[3],teamA->length);
  if(IsPrintableString((u8 *)teamA->text,Ov001StringLength(teamA->text)))goto fail;
  Ov001MemCopy(dst+24,(M2C_UNK *)teamA->text,Ov001StringLength(teamA->text));
 }
 if(M2C_FIELD(session,u16 *,0)&2) {
  Ov001MemCopy(dst+57,(M2C_UNK *)teamB->name[0],teamB->length);
  Ov001MemCopy(dst+71,(M2C_UNK *)teamB->name[1],teamB->length);
  Ov001MemCopy(dst+85,(M2C_UNK *)teamB->name[2],teamB->length);
  Ov001MemCopy(dst+99,(M2C_UNK *)teamB->name[3],teamB->length);
  if(IsPrintableString((u8 *)teamB->text,Ov001StringLength(teamB->text)))goto fail;
  Ov001MemCopy(dst+113,(M2C_UNK *)teamB->text,Ov001StringLength(teamB->text));
 }
 if(M2C_FIELD(session,u16 *,0)&4) {
  if(IsPrintableString((u8 *)record5->name[0],record5->length-1))goto fail;
  Ov001MemCopy(dst+146,(M2C_UNK *)record5->name[0],record5->length);
  if(IsPrintableString((u8 *)record5->text,Ov001StringLength(record5->text)))goto fail;
  Ov001MemCopy(dst+210,(M2C_UNK *)record5->text,Ov001StringLength(record5->text));
 }
 if(M2C_FIELD(session,u16 *,0)&8) {
  if(IsPrintableString((u8 *)record6->name[0],record6->length-1))goto fail;
  Ov001MemCopy(dst+243,(M2C_UNK *)record6->name[0],record6->length);
  if(IsPrintableString((u8 *)record6->text,Ov001StringLength(record6->text)))goto fail;
  Ov001MemCopy(dst+307,(M2C_UNK *)record6->text,Ov001StringLength(record6->text));
 }
 M2C_FIELD(session,u8 *,0x116)=0;return 0;
 fail:Ov001MemClear(dst,0,0x154);return -1;
}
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
s32 Ov001_DispatchRoomPacket(s32 state,void *packet,s32 *failures,s32 session);
#pragma thumb off

#pragma thumb off

