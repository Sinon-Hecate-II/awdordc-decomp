/* Split from main_0200BDA4.c; original range 0x0200C308–0x0200C55C. */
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
void RunModuleExitFunctions(FSFileHeader *header) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern void *gExitFunctionList;
    s32 irq;
    u32 dataSize;
    u32 bssSize;
    u32 data;
    u32 base;
    u32 end;
    void *prev_kept;
    void *head;
    void *cur;
    void *next;
    void *removed_head;
    void *removed_tail;
    u32 exitArg;
    void (*cb)(u32);

    for (;;) {
        dataSize = header->dataSize;
        bssSize = header->bssSize;
        data = (u32)header->data;
        base = data;
        removed_head = (void *)0;
        removed_tail = (void *)0;
        end = base + (dataSize + bssSize);
        irq = OS_DisableInterrupts();
        head = gExitFunctionList;
        cur = head;
        prev_kept = (void *)0;
        if (head != (void *)0) {
            do {
                next = M2C_FIELD(cur, void **, EXIT_FUNC_NEXT);
                exitArg = M2C_FIELD(cur, u32 *, EXIT_FUNC_ARG);
                cb = M2C_FIELD(cur, void (**)(u32), EXIT_FUNC_CALLBACK);
                if ((exitArg == 0 && (u32)cb >= base && (u32)cb < end) ||
                    (exitArg >= base && exitArg < end)) {
                    if (removed_tail != (void *)0) {
                        M2C_FIELD(removed_tail, void **, EXIT_FUNC_NEXT) = cur;
                    } else {
                        removed_head = cur;
                    }
                    if (head == cur) {
                        gExitFunctionList = next;
                        head = next;
                    }
                    M2C_FIELD(cur, void **, EXIT_FUNC_NEXT) = (void *)0;
                    removed_tail = cur;
                    if (prev_kept != (void *)0) {
                        M2C_FIELD(prev_kept, void **, EXIT_FUNC_NEXT) = next;
                    }
                } else {
                    prev_kept = cur;
                }
                cur = next;
            } while (cur != (void *)0);
        }
        OS_RestoreInterrupts(irq);
        if (removed_head == NULL) break;
        do {
            cb = M2C_FIELD(removed_head, void (**)(u32), EXIT_FUNC_CALLBACK);
            removed_tail = M2C_FIELD(removed_head, void **, EXIT_FUNC_NEXT);
            if (cb != NULL) {
                cb(M2C_FIELD(removed_head, u32 *, EXIT_FUNC_ARG));
            }
            removed_head = removed_tail;
        } while (removed_tail != NULL);
    }
}

/* Unload a file module: run the exit functions registered over the file's data
 * range, then report success. */
s32 CompleteFileUnload(FSFileHeader *header) {
    RunModuleExitFunctions(header);
    return 1;
}

/* Read the header of one archive file and run the exit functions of the module
 * that file holds, unloading it; returns 1 once that module is gone. */
s32 UnloadFileModule(s32 archive, s32 fileIndex) {
    s32 LoadFileHeader();
    FSFileHeader header;

    if (!LoadFileHeader(&header, archive, fileIndex) || !CompleteFileUnload(&header)) return 0;
    return 1;
}

/* Initialize the MD5 chaining state and clear the message bit count. */
void MD5Init(MD5Context *context) {
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->count[0] = 0;
    context->count[1] = 0;
}

/* Append length bytes of message data to an MD5 context: fill the pending
 * block, compress every complete 64-byte block, and keep the tail buffered. */
void MD5Update(void *context, void *data, u32 length) {
    void MI_CpuCopy8(void *, void *, u32);
    void MD5Transform(void *);
    MD5Context *ctx = context;
    u32 rem = ctx->count[0] & 0x3f;
    u32 space = MD5_BLOCK_SIZE - rem;
    const u8 *cursor;
    s32 blocks;

    *(u64 *)ctx->count += length;
    if (space > length) {
        if (length == 0) return;
        MI_CpuCopy8(data, ctx->buffer + rem, length);
        return;
    }
    MI_CpuCopy8(data, ctx->buffer + rem, space);
    MD5Transform(ctx);
    length -= space;
    blocks = length >> 6;
    cursor = (const u8 *)data + space;
    if (blocks > 0) do {
        MI_CpuCopy8((void *)cursor, ctx->buffer, MD5_BLOCK_SIZE);
        cursor += MD5_BLOCK_SIZE;
        MD5Transform(ctx);
    } while (--blocks > 0);
    if (length & 0x3f)
        MI_CpuCopy8((void *)cursor, ctx->buffer, 0x3f & length);
}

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
