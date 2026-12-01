/* Split from main_02015248.c; original range 0x02015A2C–0x02015AA0. */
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
s32 Mb_RegisterProgram(s32 arg0, s32 arg1);
#pragma pop
/* Build a member's program record from a program header: copy the two header
 * offsets, describe each of the three image chunks (header, code, extra block)
 * into its descriptor, allocating the extra block from the shared download pool,
 * then copy the program's 0x88-byte chunk table. */
void Mb_BuildProgramRecord(void *record, void *header) {
    M2C_UNK MI_CpuCopy8(s32, s32, s32);
    void Mb_DescribeChunk(void *, void *, void *, s32 *);
    extern u8 sMbChunkKinds[];
    s32 pool;
    u8 *kind;
    MbMemoryDescriptor *out;
    s32 i;

    pool = 0x022C0000;
    kind = sMbChunkKinds;
    M2C_FIELD(record, s32 *, 0) = M2C_FIELD(header, s32 *, 0x24);
    out = (MbMemoryDescriptor *)((u8 *)record + 12);
    M2C_FIELD(record, s32 *, 4) = M2C_FIELD(header, s32 *, 0x34);
    i = 0;
    do {
        Mb_DescribeChunk(header, kind, out, &pool);
        i++;
        out++;
        kind += 4;
    } while (i < 3);
    MI_CpuCopy8((s32)header + 0x160, (s32)record + 0x3C, 0x88);
}
