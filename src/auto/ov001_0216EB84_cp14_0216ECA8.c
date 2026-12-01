/* WhPacket_BuildSingleField: independently compiled from the existing reviewed source draft. */
/* 16 functions from 0x0216EB84 to 0x0216FB7C (ov001), found by ds-decomp. */
#include "common.h"
#include "ov001_wh.h"
extern u8 data_ov001_0218ca48[8];
extern u8 *gWhPacketInfo;
extern u32 gWhState[21];
extern u8 gWhMacAddress[8], gWhPacket[8];

#pragma thumb on
s32 WhPacket_Wrap(void *a,s32 b,void *c,s32 d,s32 e);
/* Append one tagged field to the user-data packet at `field`: a big-endian u16
 * `tag` and byte `length`, then the `length` bytes of `data`, zero-padded to a
 * multiple of 8 bytes.  Returns where the next field starts. */
void *WhPacket_AddField(u8 *field, s32 tag, void *data, s32 length);

/* Build a WH user-data block at `block` holding one tagged field: clear the 8-byte
 * prefix, append the field (`tag`, `data`, `length`) after it and store the field
 * bytes' count in the prefix's leading u16.  Returns the block's total size. */
s32 WhPacket_BuildSingleField(void *block, s32 tag, void *data, s32 length) {
    s32 size;

    M2C_FIELD(block, u8 *, 0) = 0;
    M2C_FIELD(block, u8 *, 1) = 0;
    M2C_FIELD(block, u8 *, 2) = 0;
    M2C_FIELD(block, u8 *, 3) = 0;
    M2C_FIELD(block, u8 *, 4) = 0;
    M2C_FIELD(block, u8 *, 5) = 0;
    M2C_FIELD(block, u8 *, 6) = 0;
    M2C_FIELD(block, u8 *, 7) = 0;
    size = (u8 *)WhPacket_AddField(block + WH_PACKET_FIELDS, tag, data, length) - (u8 *)block;
    M2C_FIELD(block, u16 *, 0) = size - WH_PACKET_FIELDS;
    return size;
}

s32 func_ov001_0216ecd0(void *a,s32 *out);

/* Copy the payload of the packet `packet` to `out` once its type is `type`:
 * decrypt the payload with `key` and drop its trailing 8-byte tag when a key is
 * given, otherwise copy it as is.  Returns the payload length, 0 on failure. */
s32 WhPacket_ExtractPayload(void *packet, s32 type, void *out, void *key);

/* Build the WH user-data packet into out: put a u16 1 followed by the 7-byte
 * constant block into a value buffer, write the tagged fields into gWhPacket -
 * fields 1 and 2 with that value, field 5 when the session flag is set, field 3
 * with the constant block, field 4 with the console MAC address when the flag
 * is set - then wrap the packet as type 2. */
void WhBuildUserPacket(void *out);

/* Read the console's six-byte MAC address into `mac`; returns 1 (success). */
s32 WhReadMacAddress(u8 *mac);

/* Decode `length` hex digits from `hex` into bytes in `out`, two digits per byte
 * (high nibble first).  Returns 0 on the first character that is not a hex digit. */
s32 HexToBytes(u8 *out,s8 *hex,s32 length);

/* XOR two 8-byte blocks, `left` ^ `right`, byte for byte into `out`. */
void WhXor8Bytes(u8 *left,u8 *right,u8 *out);

