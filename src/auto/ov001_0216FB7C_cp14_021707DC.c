/* Ov001_MD5_Final: independently compiled from the existing reviewed source draft. */
/* 7 functions from 0x0216FB7C to 0x02170830 (ov001), found by ds-decomp. */
#include "common.h"
#include "md5.h"
#pragma thumb on

#pragma push
#pragma opt_expr_simplify off
/* AES key schedule: expand a 128/192/256-bit key into the round-key words and
   return the number of rounds (10/12/14), or 0 for an unsupported key size. */
s32 AES_KeyExpansion(u32 *w, const u8 *key, s32 keyBits);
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
void Ov001_MD5_Final(u8 *digest, MD5Context *context) {
    void Ov001_MD5_Update(void *, s32, u32);
    void Ov001_StoreWordsBigEndian(u8 *, volatile u32 *, u32);
    void Ov001_MemSet(s8 *, s32, u32);
    extern u8 gOv001Md5Padding;
    u8 bitCount[8];
    u32 index;

    Ov001_StoreWordsBigEndian(bitCount, (volatile u32 *)context->count, 8);
    index = (context->count[0] >> 3) & 0x3F;
    {
        s32 padLength;
        if (index < MD5_PAD_LIMIT) {
            padLength = MD5_PAD_LIMIT - index;
        } else {
            padLength = MD5_BLOCK_SIZE + MD5_PAD_LIMIT - index;
        }
        Ov001_MD5_Update(context, (s32)&gOv001Md5Padding, (u32)padLength);
    }
    Ov001_MD5_Update(context, (s32)bitCount, 8);
    Ov001_StoreWordsBigEndian(digest, (volatile u32 *)context->state, 0x10);
    Ov001_MemSet((s8 *)context, 0, 0x58);
}
#pragma thumb off

#pragma pop
#pragma thumb off

#pragma thumb off
