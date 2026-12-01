/* Split from main_0200BDA4.c; original range 0x0200C9C8–0x0200CD68. */
#include "common.h"
#include "fs.h"
#include "md5.h"
#include "fs.h"
typedef struct { u32 first, second; } Unk0200FilePair;

#pragma opt_propagation off
/* One-time setup of the game's "rom" card archive.  It records the card device
 * (-1 for the default) and takes the card ROM lock, clears the archive and
 * registers it under the name "rom": a card boot then points its FAT and FNT at
 * the copy in the ROM header and serves reads through the card, while a Download
 * Play (multiboot) boot has no card to read and gets stub callbacks and an empty
 * layout instead.  The two file-header image overrides at +0x08..+0x14 (the
 * loader's data_0212fc04/data_0212fc0c pairs) are left empty, or marked invalid
 * in multiboot, so file headers come from the ROM overlay table. */
void InitCardArchive(s32 device);
#pragma opt_propagation reset
/* Load the card archive's FAT/FNT index tables into the given buffer of `size`
 * bytes and return the number of bytes the tables require. */
u32 LoadCardArchiveIndex(u32 memory, u32 size);

#pragma opt_strength_reduction off
/* Size in bytes of the data a file header describes: the low 24 bits of the
 * header's flags word when its inline-size bit (bit 24) is set, otherwise the
 * header's data size. */
u32 GetFileDataSize(FSFileHeader *header);
#pragma opt_strength_reduction reset
/* Clear the BSS part of a loaded resource file: invalidate the instruction and
 * data caches over the file's whole image, then zero the bssSize bytes that
 * follow its data. */
void ClearFileBss(FSFileHeader *header);

/* Fill the archive/file-id pair `range` that opens the data-pack file whose
 * header `header` is: the game's card archive and the file id the ROM overlay
 * table entry holds.  OpenFileRange then opens that file of the card archive. */
void BuildFileRange(void *range, void *header);

#pragma scheduling off
s32 func_0200bf8c(u32 *arg0, s32 arg1, u32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7);
#pragma opt_strength_reduction off
s32 LoadFileHeader(u32 *arg0,s32 arg1,u32 arg2);
#pragma opt_strength_reduction on
/* Verify that `message` carries the expected HMAC-SHA1 signature
 * (`expectedDigest`): sign it with the fixed archive key and compare the 20-byte
 * digest word by word.  Returns 1 when they match. */
s32 HmacSha1Verify(u32 expectedDigest, s32 message, s32 messageLength);

#pragma push
#pragma opt_lifetimes off
void CompleteFileLoad(void *arg0);
#pragma pop
/* Run and unregister every exit function (a static destructor registered
 * through gExitFunctionList) that belongs to the module now occupying `header`'s
 * buffer: a node is taken out when its callback address, or its nonzero
 * argument, lies in [data, data + dataSize + bssSize).  The list is walked under
 * an interrupt lock, then the functions taken out are run, and the walk repeats
 * until nothing is left to remove. */
void RunModuleExitFunctions(FSFileHeader *header);

/* Unload a file module: run the exit functions registered over the file's data
 * range, then report success. */
s32 CompleteFileUnload(FSFileHeader *header);

/* Read the header of one archive file and run the exit functions of the module
 * that file holds, unloading it; returns 1 once that module is gone. */
s32 UnloadFileModule(s32 archive, s32 fileIndex);

/* Initialize the MD5 chaining state and clear the message bit count. */
void MD5Init(MD5Context *context);

/* Append length bytes of message data to an MD5 context: fill the pending
 * block, compress every complete 64-byte block, and keep the tail buffered. */
void MD5Update(void *context, void *data, u32 length);

void MD5Final(M2C_UNK arg0, void *arg1);

void MD5Transform(void *arg0);

/* Initialize a SHA1 context: the standard five-word initial state, plus a zero
 * bit count and buffered-byte count. */
void Sha1Init(Sha1Context *ctx) {
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xEFCDAB89;
    ctx->state[2] = 0x98BADCFE;
    ctx->state[3] = 0x10325476;
    ctx->state[4] = 0xC3D2E1F0;
    ctx->bitCountLo = 0;
    ctx->bitCountHi = 0;
    ctx->bufferBytes = 0;
}

/* Feed more message bytes to a SHA1 context: advance the 64-bit bit counter,
   fill and compress any pending block, compress whole blocks straight from the
   source when it is word aligned, then buffer the remainder. */
void Sha1Update(void *ctx, void *data, u32 length) {
    void MI_CpuCopy8(void *, void *, u32);
    extern void (*gSha1Transform)(void *, void *, u32);
    u8 *block;
    u32 size;
    void *src;
    u32 pending;
    u32 full;
    s32 remaining;

    size = length;
    src = data;
    block = ((Sha1Context *)ctx)->block;
    if (size == 0) {
        return;
    }
    {
        u32 lo = ((Sha1Context *)ctx)->bitCountLo;
        u32 newlo = lo + (size << 3);
        if (newlo < lo) {
            ((Sha1Context *)ctx)->bitCountHi = ((Sha1Context *)ctx)->bitCountHi + 1;
        }
        ((Sha1Context *)ctx)->bitCountHi = ((Sha1Context *)ctx)->bitCountHi + (size >> 29);
        ((Sha1Context *)ctx)->bitCountLo = newlo;
    }
    pending = ((Sha1Context *)ctx)->bufferBytes;
    if (pending != 0) {
        if (pending + size >= 0x40U) {
            u32 take = 0x40U - pending;
            MI_CpuCopy8(src, block + pending, take);
            size = size - take;
            src = (u8 *)src + take;
            gSha1Transform(ctx, block, 0x40);
            ((Sha1Context *)ctx)->bufferBytes = 0;
        } else {
            MI_CpuCopy8(src, block + pending, size);
            ((Sha1Context *)ctx)->bufferBytes = ((Sha1Context *)ctx)->bufferBytes + size;
            return;
        }
    }
    if (size >= 0x40U) {
        full = size & ~0x3fU;
        size = size - full;
        if (((u32)src & 3U) == 0U) {
            gSha1Transform(ctx, src, full);
            src = (u8 *)src + full;
        } else {
            remaining = full;
            do {
                MI_CpuCopy8(src, block, 0x40);
                src = (u8 *)src + 0x40;
                gSha1Transform(ctx, block, 0x40);
                remaining = remaining - 0x40;
            } while (remaining > 0);
        }
    }
    ((Sha1Context *)ctx)->bufferBytes = size;
    if (size == 0) {
        return;
    }
    MI_CpuCopy8(src, block, size);
}

#pragma opt_propagation off
#pragma opt_common_subs off
/* Finalizes a SHA1 context of the game's hash module: the context holds the
 * five-word state (+0x00), the low and high words of the bit count (+0x14,
 * +0x18), the buffered byte count (+0x1c) and the 64-byte block (+0x20).
 * Pads the message, compresses the final block and writes the 20-byte
 * big-endian digest to digest. */
void SHA1_Finalize(void *ctx, void *digest) {
    extern void (*gSha1Transform)(void *, void *, u32);
    void CpuFill(u32, void *, s32);
    register u32 *words;
    register u8 *block;
    u8 *digestOut;
    register s32 wordIndex;
    s32 used;
    u32 lengthLo;
    u32 lengthHi;
    u32 state0;
    u32 state1;
    u32 state2;
    u32 state3;
    u32 state4;

    words = (u32 *)((u8 *)ctx + 0x20);
        digestOut = (u8 *)digest;
    used = *(s32 *)((u8 *)ctx + 0x1c);
    wordIndex = used >> 2;

    if ((used & 3) == 0) {
        words[wordIndex] = 0;
    }
    block = (u8 *)ctx + 0x20;
    
    block[used] = 0x80;
    used = used + 1;
    while (used & 3) {
        block[used] = 0;
        used = used + 1;
    }
    wordIndex++;
    if (*(s32 *)((u8 *)ctx + 0x1c) >= 0x38) {
        while (wordIndex < 16) {
            words[wordIndex] = 0;
            wordIndex = wordIndex + 1;
        }
        gSha1Transform(ctx, words, 0x40);
        wordIndex = 0;
    }
    while (wordIndex < 14) {
        words[wordIndex] = 0;
        wordIndex++;
    }
    lengthLo = *(u32 *)((u8 *)ctx + 0x14);
    block[0x3f] = (u8)lengthLo;
    block[0x3e] = (u8)(lengthLo >> 8);
    block[0x3d] = (u8)(lengthLo >> 16);
    block[0x3c] = (u8)(lengthLo >> 24);
    lengthHi = *(u32 *)((u8 *)ctx + 0x18);
    block[0x3b] = (u8)lengthHi;
    block[0x3a] = (u8)(lengthHi >> 8);
    block[0x39] = (u8)(lengthHi >> 16);
    block[0x38] = (u8)(lengthHi >> 24);
    gSha1Transform(ctx, words, 0x40);

    state0 = *(u32 *)((u8 *)ctx + 0x00);

    digestOut[0] = (u8)(state0 >> 24);
    digestOut[1] = (u8)(state0 >> 16);
    digestOut[2] = (u8)(state0 >> 8);
    digestOut[3] = (u8)state0;
    state1 = *(u32 *)((u8 *)ctx + 0x04);
    digestOut[4] = (u8)(state1 >> 24);
    digestOut[5] = (u8)(state1 >> 16);
    digestOut[6] = (u8)(state1 >> 8);
    digestOut[7] = (u8)state1;
    state2 = *(u32 *)((u8 *)ctx + 0x08);
    digestOut[8] = (u8)(state2 >> 24);
    digestOut[9] = (u8)(state2 >> 16);
    digestOut[10] = (u8)(state2 >> 8);
    digestOut[11] = (u8)state2;
    state3 = *(u32 *)((u8 *)ctx + 0x0c);
    digestOut[12] = (u8)(state3 >> 24);
    digestOut[13] = (u8)(state3 >> 16);
    digestOut[14] = (u8)(state3 >> 8);
    digestOut[15] = (u8)state3;
    state4 = *(u32 *)((u8 *)ctx + 0x10);
    digestOut[16] = (u8)(state4 >> 24);
    digestOut[17] = (u8)(state4 >> 16);
    digestOut[18] = (u8)(state4 >> 8);
    digestOut[19] = (u8)state4;

    *(u32 *)((u8 *)ctx + 0x1c) = 0;
    CpuFill(0, (void *)&ctx, 4);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
