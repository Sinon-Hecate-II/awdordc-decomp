/* Split from main_0200BDA4.c; original range 0x0200BDA4–0x0200BF8C. */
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
void InitCardArchive(s32 device) {
    s32 OS_GetLockID(void);
    void SaveDevice_Init(void);
    void InitArchive(void *);
    s32 RegisterArchiveName(void *, M2C_UNK, M2C_UNK);
    void SetArchiveCallback(void *, s32, s32);
    s32 ConfigureArchiveLayout(void *, s32, s32, s32, s32, s32, void *, void *);
    s32 MultibootArchiveCommand(void);
    s32 ReadCardArchiveUnavailable(void);
    s32 WriteCardArchiveBlock(void);
    s32 CardArchiveCommand(s32, s32);
    s32 ReadCardArchiveBlock(void *, void *, s32, s32);
    extern FSCardArchiveWork gCardArchiveWork;
    extern M2C_UNK gCardArchive;
    extern u32 gCardArchiveName;
    u32 *base;

    gCardArchiveWork.device = device;
    gCardArchiveWork.lockId = OS_GetLockID();
    M2C_FIELD(&gCardArchiveWork, s32 *, 8) = 0;
    M2C_FIELD(&gCardArchiveWork, s32 *, 0xc) = 0;
    M2C_FIELD(&gCardArchiveWork, s32 *, 0x10) = 0;
    M2C_FIELD(&gCardArchiveWork, s32 *, 0x14) = 0;
    SaveDevice_Init();
    InitArchive(&gCardArchive);
    RegisterArchiveName(&gCardArchive, (M2C_UNK)&gCardArchiveName, 3);

    base = (u32 *)0x27ffc40; /* boot flag word; the ROM header follows at +0x200 */
    if (M2C_FIELD(base, u16 *, 0) == 2) { /* Download Play boot: no card archive */
        M2C_FIELD(&gCardArchiveWork, s32 *, 8) = -1;
        M2C_FIELD(&gCardArchiveWork, s32 *, 0xc) = 0;
        M2C_FIELD(&gCardArchiveWork, s32 *, 0x10) = -1;
        M2C_FIELD(&gCardArchiveWork, s32 *, 0x14) = 0;
        SetArchiveCallback(&gCardArchive, (s32)MultibootArchiveCommand, -1);
        ConfigureArchiveLayout(&gCardArchive, 0, 0, 0, 0, 0,
                      (void *)ReadCardArchiveUnavailable, (void *)WriteCardArchiveBlock);
        return;
    }

    SetArchiveCallback(&gCardArchive, (s32)CardArchiveCommand, 0x602);

    {
        u32 fnt = base[0x80]; /* ROM header FNT offset */
        if (fnt != (u32)-1 && fnt != 0) {
            u32 fat = base[0x82]; /* ROM header FAT offset */
            if (fat != (u32)-1 && fat != 0) {
                ConfigureArchiveLayout(&gCardArchive, 0, (s32)fat, (s32)base[0x83], (s32)fnt, (s32)base[0x81],
                              (void *)ReadCardArchiveBlock, (void *)WriteCardArchiveBlock);
            }
        }
    }
}
#pragma opt_propagation reset
/* Load the card archive's FAT/FNT index tables into the given buffer of `size`
 * bytes and return the number of bytes the tables require. */
u32 LoadCardArchiveIndex(u32 memory, u32 size) {
    u32 LoadArchiveIndex(FSArchive *, u32, u32);
    extern M2C_UNK gCardArchive;
    return LoadArchiveIndex((FSArchive *)&gCardArchive, memory, size);
}

#pragma opt_strength_reduction off
/* Size in bytes of the data a file header describes: the low 24 bits of the
 * header's flags word when its inline-size bit (bit 24) is set, otherwise the
 * header's data size. */
u32 GetFileDataSize(FSFileHeader *header) {
    typedef union {
        struct { u32 value : 24; u32 enabled : 1; u32 rest : 7; } f;
        u32 w;
    } Bits;
    Bits *b = (Bits *)&header->flags;
    if ((b->w >> 24) & 1) return b->f.value;
    return header->dataSize;
}
#pragma opt_strength_reduction reset
/* Clear the BSS part of a loaded resource file: invalidate the instruction and
 * data caches over the file's whole image, then zero the bssSize bytes that
 * follow its data. */
void ClearFileBss(FSFileHeader *header) {
    M2C_UNK DC_InvalidateRange(s32, s32);
    M2C_UNK IC_InvalidateRange(s32, s32);
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, s32);
    s32 data;
    s32 dataSize;
    s32 imageSize;

    data = (s32) header->data;
    dataSize = (s32) header->dataSize;
    imageSize = dataSize + (s32) header->bssSize;
    IC_InvalidateRange(data, imageSize);
    DC_InvalidateRange(data, imageSize);
    MI_CpuFill8(data + dataSize, 0, imageSize - dataSize);
}

/* Fill the archive/file-id pair `range` that opens the data-pack file whose
 * header `header` is: the game's card archive and the file id the ROM overlay
 * table entry holds.  OpenFileRange then opens that file of the card archive. */
void BuildFileRange(void *range, void *header) {
    extern M2C_UNK gCardArchive;
    volatile u32 tmp[2];
    u32 archive = (u32)&gCardArchive;
    u32 fileId = M2C_FIELD(header, u32 *, FS_FILE_HEADER_ID);

    tmp[1] = fileId;
    M2C_FIELD(range, u32 *, 0) = archive;
    tmp[0] = archive;
    M2C_FIELD(range, u32 *, 4) = fileId;
}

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
