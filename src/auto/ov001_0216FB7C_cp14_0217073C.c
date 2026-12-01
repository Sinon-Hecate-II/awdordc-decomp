/* Ov001_MD5_Init: independently compiled from the existing reviewed source draft. */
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
void Ov001_MD5_Init(MD5Context *context) {
    context->count[1] = 0;
    context->count[0] = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
}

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
