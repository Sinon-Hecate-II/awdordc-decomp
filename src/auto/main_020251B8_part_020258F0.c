/* Split from main_020251B8.c; original range 0x020258F0–0x02025938. */
#include "common.h"
#include "md5.h"
void StoreWordsBigEndian(void *, u32 *, u32);

void func_020251b8(s32 now);

/* Clear the TLS client's session-resumption cache so no cached session is
 * restored after the network stack is reset. */
void ClearTlsSessionCache(void);

/* Copy `size` bytes from `src` to `dst`; the digest code uses it to hand the
 * finished MD5/SHA-1 state to the caller. */
void CopyDigestBytes(M2C_UNK *dst, void *src, u32 size);

/* Copy `size` bytes of a message block into `dst`, the MD5 transform's local
 * word array (argument order reversed for MI_CpuCopy8). */
void CopyMessageBlock(M2C_UNK *dst, void *src, u32 size);

/* MD5 compression function: mixes one 64-byte block into the 16-byte state
 * (a,b,c,d) using the MD5 K table and the per-step message-word permutation. */
void MD5_Transform(void *state,s32 block);

/* Initialise an MD5 context for a new digest: clear it and load the four
 * chaining words of the standard initial state. */
void MD5_Init(MD5Context *context);

/* Feed `length` bytes at `input` into the running MD5 digest: advance the bit
 * count, then mix in every complete MD5_BLOCK_SIZE-byte block with
 * MD5_Transform - first the buffered remainder at the context's buffer, then
 * whole blocks straight from `input` - and leave the tail in the buffer.
 * `input` stays an integer because the block loop walks it by hand. */
void MD5_Update(void *context, s32 input, u32 length);


/* Finish an MD5 digest: write the 64-bit message length into the digest output,
 * append the 0x80 padding and that length to the message, then copy the 16-byte
 * chaining state to the output as the digest. */
void MD5_Final(void *context, M2C_UNK *out);

/* SHA-1 message-schedule expansion: fold three earlier words into slot `index`
 * of the 16-word circular schedule, rotate the result left one bit, and store
 * and return it. */
s32 SHA1_ExpandWord(s32 index, u32 *schedule);

/* Write `count` bytes' worth of 32-bit words from `words` to `dest`, most
 * significant byte first. */
void StoreWordsBigEndian(void *dest, u32 *words, u32 count);

#pragma opt_peephole off
#pragma opt_propagation off
/* Pack input bytes into 32-bit big-endian words. */
void LoadWordsBigEndian(u32 *dest, const u8 *src, u32 byteCount) {
    u32 offset = 0, word;
    if (offset >= byteCount) return;
    do {
        word = ((u32)src[offset] << 24) | ((u32)src[offset + 1] << 16)
             | ((u32)src[offset + 2] << 8) | (u32)src[offset + 3];
        offset += 4;
        *dest++ = word;
    } while (offset < byteCount);
}
#pragma opt_propagation reset
#pragma opt_peephole reset
/* SHA-1 block compression: load one 64-byte message block as sixteen
 * big-endian words, run the four 20-step rounds over the five working words
 * (each round with its own choice function and round constant), then add the
 * result back into the chaining state. */
void SHA1_Transform(void *state, s32 block);

/* Initialise a compact SHA1 context to the standard SHA1 initial state. */
void SHA1_Init(void *context);

#pragma opt_strength_reduction off
/* Feed length bytes of data into a SHA1 context: advance the bit count, fill
 * the pending 64-byte block and compress it, compress further whole blocks
 * straight from the source, then buffer the tail. */
void SHA1_Update(TlsSha1Context *ctx, void *data, u32 length);
#pragma opt_strength_reduction reset
/* Finish a SHA1 hash: write the 64-bit message bit count into the output buffer
 * big-endian, feed the 0x80 padding block and then that count into the hash, and
 * finally store the 20-byte digest over the output buffer. */
void SHA1_Final(void *ctx, M2C_UNK *digest);

/* Finalise a SHA-1 digest of the fixed 20-byte message the caller fed in: append
 * 44 zero bytes to fill the rest of the 64-byte block, compress it, and store the
 * 20-byte digest big-endian into `digest`. */
void SHA1_FinalZeroPadded(TlsSha1Context *ctx, u8 *digest);

