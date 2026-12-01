/* Split from main_02015248.c; original range 0x0201579C–0x02015A2C. */
#include "common.h"
typedef struct RomHeader_020152c8 { u8 unk_0[0x80]; u32 offset; } RomHeader_020152c8;
/* One program image while it is being loaded: where it starts in the
 * program's address space, its size, and the source/destination buffers
 * biased by -start so that (buffer + image address) is the real address. */
typedef struct MbImageRegion_02015248 { u32 start; u32 source; u32 dest; u32 size; } MbImageRegion_02015248;
#define MB_PROGRAM_ADDR 0x027ffe00      /* the ROM program area the multiboot library reads from */
#define MB_PROGRAM_HEADER_SIZE 0x60     /* program header at the start of a multiboot program image */
#define MB_MIN_PROGRAM_SIZE 0x10000     /* smallest program image the loader accepts */
static inline u32 FilePosition_020152c8(void *file) { return M2C_FIELD(file,u32 *,0x2c)-M2C_FIELD(file,u32 *,0x24); }


/* Select units by state into priority groups, then dispatch the matching network action. */

/* Size in bytes of the download-play program image: read the 0x60-byte
 * program header from the request's current file position (or from the ROM
 * program area when the caller passes no request), seek back, and add the two
 * image block sizes that follow the header to the fixed header content.  The
 * result is never below 64 KiB. */
u32 Mb_GetProgramSize(void *file);

void AutoloadCallback(void);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 Mb_LoadProgramImage(void *arg0,void *arg1,s32 arg2);
/* Fill or copy one range of a program image being loaded: clip the requested
 * [start, end) address range to the image's own range (region->start ..
 * region->start + region->size) and to the loader's 0x4000..0x8000 window,
 * then clear the destination (clear != 0) or copy the source into it. */
void Mb_FillOrCopyImageRange(void *arg0, u32 start, u32 end, s32 clear);

#pragma push
#pragma scheduling off
s32 Mb_RegisterProgram(s32 arg0, s32 arg1) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    void Mb_BuildProgramRecord(void *, void *);
    s32 Mb_BuildChunkIndex(void *, void *);
    M2C_UNK func_02015f94(void *, s32, void *);
    M2C_UNK DownloadQueueFile(void *);
    s32 MultiBoot_IsLinkStarted();
    M2C_UNK Mb_StartWorkerTask(void *, M2C_UNK);
    s32 Mb_IsTaskCreated();
    M2C_UNK MbWorker_ClearJob(void *);
    extern u8 data_02131184;
    extern void *gMbWork;
    u8 var_r4;
    u8 var_r6;
    s32 temp_r2;
    s32 temp_r5;
    s32 temp_r6;
    void *temp_r9; s32 sequence;

    var_r4 = 0xFF;
    temp_r5 = OS_DisableInterrupts();
    if (MultiBoot_IsLinkStarted() == 0) {
        OS_RestoreInterrupts(temp_r5);
        return 0;
    }
    if ((s32) (M2C_FIELD(gMbWork, u8 *, 0x1524) + 1) > 0x10) {
        OS_RestoreInterrupts(temp_r5);
        return 0;
    }
    var_r6 = 0;
loop_5:
    temp_r2 = (var_r6 * 0x5D4) + (s32) gMbWork;
    if (M2C_FIELD(temp_r2, s32 *, 0x1D40) == arg0) {
        OS_RestoreInterrupts(temp_r5);
        return 0;
    }
    if (M2C_FIELD(temp_r2, u8 *, 0x1D52) == 0) {
        var_r4 = var_r6;
        goto block_10;
    }
    var_r6 += 1;
    if ((u32) var_r6 >= 0x10U) {
block_10:
        if (var_r6 == 0x10) {
            OS_RestoreInterrupts(temp_r5);
            return 0;
        }
        temp_r6 = var_r4 * 0x5D4;
        M2C_FIELD((gMbWork + temp_r6), s32 *, 0x1D40) = arg0;
        temp_r9 = gMbWork + 0x1788 + temp_r6;
        Mb_BuildProgramRecord(temp_r9, arg1);
        MI_CpuCopy8(arg0 + 0x1C, temp_r9 + 0xC4, 0x20);
        if (Mb_BuildChunkIndex(gMbWork + 0x1D2C + temp_r6, temp_r9) == 0) {
            OS_RestoreInterrupts(temp_r5);
            return 0;
        }
        func_02015f94(gMbWork + 0x186C + temp_r6, arg0, gMbWork + 0x1300);
        M2C_FIELD((gMbWork + temp_r6), u8 *, 0x1D21) = var_r4;
        DownloadQueueFile(gMbWork + 0x186C + temp_r6);
        sequence=data_02131184;
        M2C_FIELD((gMbWork + temp_r6), u8 *, 0x1D1F) = sequence;
        M2C_FIELD((gMbWork + temp_r6), s16 *, 0x1D4E) = 1;
        M2C_FIELD((gMbWork + temp_r6), s32 *, 0x1D44) = arg1;
        M2C_FIELD((gMbWork + temp_r6), s32 *, 0x1D54) = (s32) (arg1 + 0x1E8);
        M2C_FIELD((gMbWork + temp_r6), s32 *, 0x1D58) = (s32) (arg1 + 0x258);
        data_02131184 = sequence+1;
        if ((M2C_FIELD(M2C_FIELD((gMbWork + temp_r6), void **, 0x1D54), s32 *, 0x6C) != 0) && (Mb_IsTaskCreated() == 0)) {
            MbWorker_ClearJob(gMbWork + 0x7CE0);
            Mb_StartWorkerTask(gMbWork + 0x74E0, 0x800);
        }
        M2C_FIELD((gMbWork + temp_r6), s8 *, 0x1D52) = 1;
        M2C_FIELD(gMbWork, u8 *, 0x1524) = (u8) (M2C_FIELD(gMbWork, u8 *, 0x1524) + 1);
        OS_RestoreInterrupts(temp_r5);
        return 1;
    }
    goto loop_5;
}
#pragma pop
/* Build a member's program record from a program header: copy the two header
 * offsets, describe each of the three image chunks (header, code, extra block)
 * into its descriptor, allocating the extra block from the shared download pool,
 * then copy the program's 0x88-byte chunk table. */
void Mb_BuildProgramRecord(void *record, void *header);
