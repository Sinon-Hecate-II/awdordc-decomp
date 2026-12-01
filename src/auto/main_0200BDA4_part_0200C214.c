/* Split from main_0200BDA4.c; original range 0x0200C214–0x0200C308. */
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
void CompleteFileLoad(void *arg0) {
    s32 HmacSha1Verify(u32, s32, s32);
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, s32);
    void SystemHalt(void);
    void Boot_DecompressBackward(s32);
    M2C_UNK DC_FlushRange(M2C_UNK, M2C_UNK);
    extern u8 data_0212dbac[];
    extern s16 gGxDisplayStatus;
    void *r5;
    u32 r4;
    u32 top = 0;
    u32 idx = 0;
    u8 *end;
    u8 *start;
    s32 count = 0;
    void *p;
    s32 verified;
    u32 fn;

    r5 = arg0;
    r4 = GetFileDataSize(r5);

    if (*(u16 *)0x27ffc40 == 2) {
        top = (u32)M2C_FIELD(r5, u32 *, 0x1c) >> 24;
        verified = 0;
        if (top & 2) {
            end = (u8 *)&gGxDisplayStatus;
            start = data_0212dbac;
            idx = M2C_FIELD(r5, u32 *, 0x0);
            count = (s32)(end - start) / 20;
            if (idx < (u32)count) {
                p = start + idx * 20;
                verified = HmacSha1Verify((u32)p, M2C_FIELD(r5, s32 *, 4), r4);
            }
        }
        if (verified == 0) {
            MI_CpuFill8(M2C_FIELD(r5, s32 *, 4), 0, r4);
            SystemHalt();
            return;
        }
    }

    top = (u32)M2C_FIELD(r5, u32 *, 0x1c) >> 24;
    if (top & 1) {
        Boot_DecompressBackward(M2C_FIELD(r5, s32 *, 4) + (s32)r4);
    }
    DC_FlushRange(M2C_FIELD(r5, M2C_UNK *, 4), M2C_FIELD(r5, M2C_UNK *, 8));
    r4 = M2C_FIELD(r5, u32 *, 0x10);
    r5 = M2C_FIELD(r5, void **, 0x14);
    if (r4 < (u32)r5) do {
        fn = *(u32 *)r4;
        if (fn) ((void (*)(void))fn)();
        r4 += 4;
    } while (r4 < (u32)r5);
}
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
