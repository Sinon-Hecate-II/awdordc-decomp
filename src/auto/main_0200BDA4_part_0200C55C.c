/* Split from main_0200BDA4.c; original range 0x0200C55C–0x0200C9C8. */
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

void MD5Final(M2C_UNK arg0, void *arg1) {
    void MI_CpuCopy8(void *, void *, u32);
    void MD5Update(void *, void *, u32);
    void MD5Transform(void *);
    extern u8 gMD5PaddingStart; /* 0x80, the first byte of MD5 padding. */
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r3;
    u32 temp_r3;
    u32 var_r2;

    temp_r3 = M2C_FIELD(arg1, u32 *, 0x10);
    temp_r6 = (M2C_FIELD(arg1, s32 *, 0x14) * 8) | (temp_r3 >> 0x1D);
    temp_r7 = temp_r3 * 8;
    MD5Update(arg1, &gMD5PaddingStart, 1);
    var_r3 = M2C_FIELD(arg1, u32 *, 0x10) & 0x3F;
    var_r2 = 0x40 - var_r3;
    if (var_r2 < 8U) {
        MI_CpuFill8(arg1 + 0x18 + var_r3);
        MD5Transform(arg1);
        var_r3 = 0;
        var_r2 = 0x40;
    }
    if (var_r2 > 8U) {
        MI_CpuFill8(arg1 + 0x18 + var_r3, 0, var_r2 - 8);
    }
    M2C_FIELD(arg1, s32 *, 0x50) = temp_r7;
    M2C_FIELD(arg1, s32 *, 0x54) = temp_r6;
    MD5Transform(arg1);
    MI_CpuCopy8(arg1, (void *)arg0, 0x10);
    MI_CpuFill8(arg1, 0, 0x58);
}

void MD5Transform(void *arg0) {
    extern u32 data_020f52f0[64];
    extern u32 data_020f5230[48];
    MD5Context *ctx = arg0;
    u32 a = ctx->state[0];
    u32 b = ctx->state[1];
    u32 c = ctx->state[2];
    u32 d = ctx->state[3];
    const u32 *words = (const u32 *)ctx->buffer;
    const u32 *word = (const u32 *)ctx->buffer;
    const u32 *constant = data_020f52f0;
    const u32 *index;
    u32 t;
    s32 i;
#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((z) ^ ((x) ^ (y)))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))
#define STEP(f, a, b, c, d, word, k, shift) \
    t = (k) + ((word) + ((a) + f((b), (c), (d)))); \
    (a) = (b) + ((t << (shift)) | (t >> (32 - (shift))))

    for (i = 0; i < 4; i++) {
        STEP(F, a, b, c, d, word[0], constant[0], 7);
        STEP(F, d, a, b, c, word[1], constant[1], 12);
        STEP(F, c, d, a, b, word[2], constant[2], 17);
        {
            u32 lastWord = word[3];
            u32 lastConstant = constant[3];
            constant += 4;
            word += 4;
            STEP(F, b, c, d, a, lastWord, lastConstant, 22);
        }
    }
    index = data_020f5230;
    for (i = 0; i < 4; i++) {
        STEP(G, a, b, c, d, words[index[0]], constant[0], 5);
        STEP(G, d, a, b, c, words[index[1]], constant[1], 9);
        STEP(G, c, d, a, b, words[index[2]], constant[2], 14);
        {
            u32 lastWord = words[index[3]];
            u32 lastConstant = constant[3];
            constant += 4;
            index += 4;
            STEP(G, b, c, d, a, lastWord, lastConstant, 20);
        }
    }
    for (i = 0; i < 4; i++) {
        STEP(H, a, b, c, d, words[index[0]], constant[0], 4);
        STEP(H, d, a, b, c, words[index[1]], constant[1], 11);
        STEP(H, c, d, a, b, words[index[2]], constant[2], 16);
        {
            u32 lastWord = words[index[3]];
            u32 lastConstant = constant[3];
            constant += 4;
            index += 4;
            STEP(H, b, c, d, a, lastWord, lastConstant, 23);
        }
    }
    for (i = 0; i < 4; i++) {
        STEP(I, a, b, c, d, words[index[0]], constant[0], 6);
        STEP(I, d, a, b, c, words[index[1]], constant[1], 10);
        STEP(I, c, d, a, b, words[index[2]], constant[2], 15);
        {
            u32 lastWord = words[index[3]];
            u32 lastConstant = constant[3];
            constant += 4;
            index += 4;
            STEP(I, b, c, d, a, lastWord, lastConstant, 21);
        }
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
#undef STEP
#undef I
#undef H
#undef G
#undef F
}

/* Initialize a SHA1 context: the standard five-word initial state, plus a zero
 * bit count and buffered-byte count. */
void Sha1Init(Sha1Context *ctx);

/* Feed more message bytes to a SHA1 context: advance the 64-bit bit counter,
   fill and compress any pending block, compress whole blocks straight from the
   source when it is word aligned, then buffer the remainder. */
void Sha1Update(void *ctx, void *data, u32 length);

#pragma opt_propagation off
#pragma opt_common_subs off
/* Finalizes a SHA1 context of the game's hash module: the context holds the
 * five-word state (+0x00), the low and high words of the bit count (+0x14,
 * +0x18), the buffered byte count (+0x1c) and the 64-byte block (+0x20).
 * Pads the message, compresses the final block and writes the 20-byte
 * big-endian digest to digest. */
void SHA1_Finalize(void *ctx, void *digest);
#pragma opt_common_subs reset
#pragma opt_propagation reset
