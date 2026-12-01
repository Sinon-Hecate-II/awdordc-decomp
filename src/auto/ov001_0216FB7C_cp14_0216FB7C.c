/* AES_KeyExpansion: independently compiled from the existing reviewed source draft. */
/* 7 functions from 0x0216FB7C to 0x02170830 (ov001), found by ds-decomp. */
#include "common.h"
#include "md5.h"
#pragma thumb on

#pragma push
#pragma opt_expr_simplify off
/* AES key schedule: expand a 128/192/256-bit key into the round-key words and
   return the number of rounds (10/12/14), or 0 for an unsupported key size. */
s32 AES_KeyExpansion(u32 *w, const u8 *key, s32 keyBits) {
extern s32 gAesRcon; extern M2C_UNK gAesSbox;
s32 round=0; u32 t; s32 *rcon;
w[0]=(key[0]<<24)^(key[1]<<16)^(key[2]<<8)^key[3];
w[1]=(key[4]<<24)^(key[5]<<16)^(key[6]<<8)^key[7];
w[2]=(key[8]<<24)^(key[9]<<16)^(key[10]<<8)^key[11];
w[3]=(key[12]<<24)^(key[13]<<16)^(key[14]<<8)^key[15];
if(keyBits==128){rcon=&gAesRcon;for(;;){t=w[3];
w[4]=w[0]^(M2C_FIELD(&gAesSbox,u32 *,((t>>16)&255)*4)&0xff000000)^(M2C_FIELD(&gAesSbox,u32 *,((t>>8)&255)*4)&0xff0000)^(M2C_FIELD(&gAesSbox,u32 *,(t&255)*4)&0xff00)^(u8)M2C_FIELD(&gAesSbox,u32 *,(t>>24)*4)^rcon[round];
w[5]=w[4]^w[1];
w[6]=w[5]^w[2];
w[7]=w[6]^w[3];
if(++round==10)return 10;
w+=4;}}
w[4]=(key[16]<<24)^(key[17]<<16)^(key[18]<<8)^key[19];
w[5]=(key[20]<<24)^(key[21]<<16)^(key[22]<<8)^key[23];
if(keyBits==192){rcon=&gAesRcon;for(;;){t=w[5];
w[6]=w[0]^(M2C_FIELD(&gAesSbox,u32 *,((t>>16)&255)*4)&0xff000000)^(M2C_FIELD(&gAesSbox,u32 *,((t>>8)&255)*4)&0xff0000)^(M2C_FIELD(&gAesSbox,u32 *,(t&255)*4)&0xff00)^(u8)M2C_FIELD(&gAesSbox,u32 *,(t>>24)*4)^rcon[round];
w[7]=w[6]^w[1];
w[8]=w[7]^w[2];
w[9]=w[8]^w[3];
if(++round==8)return 12;
w[10]=w[4]^w[9];w[11]=w[5]^w[10];
w+=6;}}
w[6]=(key[24]<<24)^(key[25]<<16)^(key[26]<<8)^key[27];
w[7]=(key[28]<<24)^(key[29]<<16)^(key[30]<<8)^key[31];
if(keyBits==256){rcon=&gAesRcon;for(;;){t=w[7];
w[8]=w[0]^(M2C_FIELD(&gAesSbox,u32 *,((t>>16)&255)*4)&0xff000000)^(M2C_FIELD(&gAesSbox,u32 *,((t>>8)&255)*4)&0xff0000)^(M2C_FIELD(&gAesSbox,u32 *,(t&255)*4)&0xff00)^(u8)M2C_FIELD(&gAesSbox,u32 *,(t>>24)*4)^rcon[round];
w[9]=w[8]^w[1];
w[10]=w[9]^w[2];
w[11]=w[10]^w[3];
if(++round==7)return 14;
t=w[11];w[12]=w[4]^(M2C_FIELD(&gAesSbox,u32 *,(t>>24)*4)&0xff000000)^(M2C_FIELD(&gAesSbox,u32 *,((t>>16)&255)*4)&0xff0000)^(M2C_FIELD(&gAesSbox,u32 *,((t>>8)&255)*4)&0xff00)^(u8)M2C_FIELD(&gAesSbox,u32 *,(t&255)*4);w[13]=w[5]^w[12];w[14]=w[6]^w[13];w[15]=w[7]^w[14];
w+=8;}}
return 0;
}
#pragma opt_common_subs off
/* Forward AES encryption of one 16-byte block (128/192/256-bit): initial
 * AddRoundKey, `rounds - 1` rounds through the four T-tables (two rounds per
 * 32-byte key-schedule chunk), then the final round with the S-box only. */
void func_ov001_0216ffc4(void *schedule, s32 rounds, void *input, void *outBlock);
#pragma opt_common_subs reset
/* Start an MD5 digest: clear the message bit count and load the four initial
 * chaining words (RFC 1321: a = 0x67452301, b = 0xEFCDAB89, c = 0x98BADCFE,
 * d = 0x10325476). */
void Ov001_MD5_Init(MD5Context *context);

#pragma thumb on
#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Add bytes to the MD5 message, transforming complete blocks and saving the remainder. */
void Ov001_MD5_Update(void *state, s32 dataAddress, u32 byteCount);

#pragma thumb on
/* Finish the ov001 MD5 digest: append the padding and the message bit count,
   write the 16-byte digest to `digest`, then clear the context. */
void Ov001_MD5_Final(u8 *digest, MD5Context *context);
#pragma thumb off

#pragma pop
#pragma thumb off

#pragma thumb off
