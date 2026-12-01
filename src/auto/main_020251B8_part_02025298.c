/* Split from main_020251B8.c; original range 0x02025298–0x020258F0. */
#include "common.h"
#include "md5.h"
void StoreWordsBigEndian(void *, u32 *, u32);

void func_020251b8(s32 now);

/* Clear the TLS client's session-resumption cache so no cached session is
 * restored after the network stack is reset. */
void ClearTlsSessionCache(void) {
    void MI_CpuFill8(void *, s32, s32);
    extern M2C_UNK gTlsSessionCache;
    MI_CpuFill8(&gTlsSessionCache, 0, TLS_CACHE_SIZE);
}

/* Copy `size` bytes from `src` to `dst`; the digest code uses it to hand the
 * finished MD5/SHA-1 state to the caller. */
void CopyDigestBytes(M2C_UNK *dst, void *src, u32 size) {
    void MI_CpuCopy8(s32, void *, u32);

    MI_CpuCopy8(src, dst, size);
}

/* Copy `size` bytes of a message block into `dst`, the MD5 transform's local
 * word array (argument order reversed for MI_CpuCopy8). */
void CopyMessageBlock(M2C_UNK *dst, void *src, u32 size) {
    void MI_CpuCopy8(s32, void *, u32);

    MI_CpuCopy8(src, dst, size);
}

/* MD5 compression function: mixes one 64-byte block into the 16-byte state
 * (a,b,c,d) using the MD5 K table and the per-step message-word permutation. */
void MD5_Transform(void *state,s32 block){
extern u8 gMd5MessageIndex;extern u32 gMd5Constants;
u32 a,b,c,d,words[16];s32 offset,i;u32 tmp;
a=M2C_FIELD(state,u32*,0);b=M2C_FIELD(state,u32*,4);c=M2C_FIELD(state,u32*,8);d=M2C_FIELD(state,u32*,12);
CopyMessageBlock(words,block,64);offset=0;
for(i=0;i<4;i++){
tmp=a + (((u32*)&gMd5Constants)[offset+0]+((d ^ (b & (c ^ d)))+words[((u8*)&gMd5MessageIndex)[offset+0]]));
a=b+((tmp<<7)|(tmp>>25));
tmp=d + (((u32*)&gMd5Constants)[offset+1]+((c ^ (a & (b ^ c)))+words[((u8*)&gMd5MessageIndex)[offset+1]]));
d=a+((tmp<<12)|(tmp>>20));
tmp=c + (((u32*)&gMd5Constants)[offset+2]+((b ^ (d & (a ^ b)))+words[((u8*)&gMd5MessageIndex)[offset+2]]));
c=d+((tmp<<17)|(tmp>>15));
tmp=b + (((u32*)&gMd5Constants)[offset+3]+((a ^ (c & (d ^ a)))+words[((u8*)&gMd5MessageIndex)[offset+3]]));
b=c+((tmp<<22)|(tmp>>10));
offset+=4;
}
for(i=0;i<4;i++){
tmp=a + (((u32*)&gMd5Constants)[offset+0]+((c ^ (d & (b ^ c)))+words[((u8*)&gMd5MessageIndex)[offset+0]]));
a=b+((tmp<<5)|(tmp>>27));
tmp=d + (((u32*)&gMd5Constants)[offset+1]+((b ^ (c & (a ^ b)))+words[((u8*)&gMd5MessageIndex)[offset+1]]));
d=a+((tmp<<9)|(tmp>>23));
tmp=c + (((u32*)&gMd5Constants)[offset+2]+((a ^ (b & (d ^ a)))+words[((u8*)&gMd5MessageIndex)[offset+2]]));
c=d+((tmp<<14)|(tmp>>18));
tmp=b + (((u32*)&gMd5Constants)[offset+3]+((d ^ (a & (c ^ d)))+words[((u8*)&gMd5MessageIndex)[offset+3]]));
b=c+((tmp<<20)|(tmp>>12));
offset+=4;
}
for(i=0;i<4;i++){
tmp=a + (((u32*)&gMd5Constants)[offset+0]+((d ^ (b ^ c))+words[((u8*)&gMd5MessageIndex)[offset+0]]));
a=b+((tmp<<4)|(tmp>>28));
tmp=d + (((u32*)&gMd5Constants)[offset+1]+((c ^ (a ^ b))+words[((u8*)&gMd5MessageIndex)[offset+1]]));
d=a+((tmp<<11)|(tmp>>21));
tmp=c + (((u32*)&gMd5Constants)[offset+2]+((b ^ (d ^ a))+words[((u8*)&gMd5MessageIndex)[offset+2]]));
c=d+((tmp<<16)|(tmp>>16));
tmp=b + (((u32*)&gMd5Constants)[offset+3]+((a ^ (c ^ d))+words[((u8*)&gMd5MessageIndex)[offset+3]]));
b=c+((tmp<<23)|(tmp>>9));
offset+=4;
}
for(i=0;i<4;i++){
tmp=a + (((u32*)&gMd5Constants)[offset+0]+((c ^ (b | ~d))+words[((u8*)&gMd5MessageIndex)[offset+0]]));
a=b+((tmp<<6)|(tmp>>26));
tmp=d + (((u32*)&gMd5Constants)[offset+1]+((b ^ (a | ~c))+words[((u8*)&gMd5MessageIndex)[offset+1]]));
d=a+((tmp<<10)|(tmp>>22));
tmp=c + (((u32*)&gMd5Constants)[offset+2]+((a ^ (d | ~b))+words[((u8*)&gMd5MessageIndex)[offset+2]]));
c=d+((tmp<<15)|(tmp>>17));
tmp=b + (((u32*)&gMd5Constants)[offset+3]+((d ^ (c | ~a))+words[((u8*)&gMd5MessageIndex)[offset+3]]));
b=c+((tmp<<21)|(tmp>>11));
offset+=4;
}
M2C_FIELD(state,u32*,0)+=a;M2C_FIELD(state,u32*,4)+=b;M2C_FIELD(state,u32*,8)+=c;M2C_FIELD(state,u32*,12)+=d;
}

/* Initialise an MD5 context for a new digest: clear it and load the four
 * chaining words of the standard initial state. */
void MD5_Init(MD5Context *context) {
    MI_CpuFill8(context, 0, sizeof(MD5Context));
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
}

/* Feed `length` bytes at `input` into the running MD5 digest: advance the bit
 * count, then mix in every complete MD5_BLOCK_SIZE-byte block with
 * MD5_Transform - first the buffered remainder at the context's buffer, then
 * whole blocks straight from `input` - and leave the tail in the buffer.
 * `input` stays an integer because the block loop walks it by hand. */
void MD5_Update(void *context, s32 input, u32 length) {
    void MI_CpuCopy8(s32, void *, u32);
    void MD5_Transform(void *, s32);
    u32 index, low, old, count;
    old = ((MD5Context *)context)->count[0];
    index = (old >> 3) & 0x3f;
    low = old + (length << 3);
    ((MD5Context *)context)->count[0] = low;
    if (low < (length << 3)) ((MD5Context *)context)->count[1]++;
    count = MD5_BLOCK_SIZE - index;
    ((MD5Context *)context)->count[1] += length >> 29;
    if (length >= count) {
        MI_CpuCopy8(input, &((MD5Context *)context)->buffer[index], count);
        index = 0;
        MD5_Transform(((MD5Context *)context)->state, (s32)&((MD5Context *)context)->buffer);
        while (count + 63 < length) {
            MD5_Transform(((MD5Context *)context)->state, input + (s32)count);
            count += MD5_BLOCK_SIZE;
        }
    } else {
        count = 0;
    }
    MI_CpuCopy8(input + count, &((MD5Context *)context)->buffer[index], length - count);
}


/* Finish an MD5 digest: write the 64-bit message length into the digest output,
 * append the 0x80 padding and that length to the message, then copy the 16-byte
 * chaining state to the output as the digest. */
void MD5_Final(void *context, M2C_UNK *out) {
    void CopyDigestBytes(M2C_UNK *, void *, u32);
    void MD5_Update(void *, s32, u32);
    extern M2C_UNK gMd5Padding;
    s32 index;
    s32 padLength;

    CopyDigestBytes(out, ((MD5Context *)context)->count, MD5_LENGTH_BYTES);
    index = ((u32)((MD5Context *)context)->count[0] >> 3) & 0x3F;
    if (index < MD5_PAD_LIMIT) {
        padLength = MD5_PAD_LIMIT - index;
    } else {
        padLength = MD5_BLOCK_SIZE + MD5_PAD_LIMIT - index;
    }
    MD5_Update(context, &gMd5Padding, padLength);
    MD5_Update(context, out, MD5_LENGTH_BYTES);
    CopyDigestBytes(out, context, MD5_DIGEST_SIZE);
}

/* SHA-1 message-schedule expansion: fold three earlier words into slot `index`
 * of the 16-word circular schedule, rotate the result left one bit, and store
 * and return it. */
s32 SHA1_ExpandWord(s32 index, u32 *schedule) {
    u32 expanded;
    u32 word;
    expanded = schedule[index] ^ (schedule[(index + 2) & 15] ^ (schedule[(index + 13) & 15] ^ schedule[index ^ 8]));
    word = (expanded << 1) | (expanded >> 31);
    schedule[index] = word;
    return word;
}

/* Write `count` bytes' worth of 32-bit words from `words` to `dest`, most
 * significant byte first. */
void StoreWordsBigEndian(void *dest, u32 *words, u32 count) {
    u8 *out = dest;
    
    u32 i = 0;
    u32 value;
    count >>= 2;
    if (count == 0) return;
    do {
        value = *words++;
        i++;
        out[0] = value >> 24;
        out[1] = value >> 16;
        out[2] = value >> 8;
        out[3] = value;
        out += 4;
    } while (i < count);
}

#pragma opt_peephole off
void LoadWordsBigEndian(u32 *arg0,u8 *arg1,u32 arg2);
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

