/* Split from main_02015248.c; original range 0x020152C8–0x02015724. */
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
s32 Mb_LoadProgramImage(void *arg0,void *arg1,s32 arg2){
 s32 FileRead(void *,s32,s32);void FileSeek(void *,s32,s32);void InitFileRequest();s32 FindArchive();void OpenFileDirect();M2C_UNK MI_CpuCopy8(s32,s32,s32);void Mb_InitLoadQueue();void Mb_AddImageBlock();void CloseFileRequest();void Mb_FillOrCopyImageRange(void *,u32,u32,s32);void DC_FlushRange();
 extern u8 data_020f554c[];extern u32 *data_020f5548;
 u8 file[0x48];u32 info[4];s32 result,owned;u32 size;u32 left;void *p,*header,*table;u32 base,readBase,origin,n; s32 i;u32 *ranges;
 size=arg2;result=0;
 if(size>=0x164){
 left=size;p=arg1;owned=0;header=0;table=0;p+=0x160;left-=0x160;
 if(arg0){
 origin=M2C_FIELD(arg0,u32 *,0x2c)-M2C_FIELD(arg0,u32 *,0x24);
 if(FileRead(arg0,(s32)arg1,0x160)<0x160)left=0;
 base=M2C_FIELD(arg1,u32 *,0x80);if(!base)base=0x1000000;
 }else{
 base=((RomHeader_020152c8 *)0x027ffe00)->offset;if(!base)base=0x1000000;owned=1;
 InitFileRequest(file);
 n=FindArchive(data_020f554c,3);
 OpenFileDirect(file,n,0,base+0x88,-1);
 arg0=file;origin=M2C_FIELD(arg0,u32 *,0x2c)-M2C_FIELD(arg0,u32 *,0x24);
 MI_CpuCopy8(0x027ffe00,(s32)arg1,0x160);
 M2C_FIELD(arg1,u32 *,0x60)|=0x406000;
 }
 if(left<0x88)left=0;
 else{FileSeek(arg0,origin+base,0);FileRead(arg0,(s32)p,0x88);p+=0x88;left-=0x88;}
 if(left>=0x70){
 header=p;Mb_InitLoadQueue(p);
 p+=0x70;left-=0x70;Mb_AddImageBlock(header,0,0x160,arg1,3);
 n=M2C_FIELD(arg0,u32 *,8);
 for(i=0;i<3&&M2C_FIELD(n,s8 *,i)!=0;i++);
 MI_CpuCopy8(n,(s32)header+0x10,i);M2C_FIELD(header,u32 *,0x14)=i;
 }else left=0;
 if(left<0x10)left=0;
 else{
 M2C_FIELD(p,u32 *,0)=0;
 M2C_FIELD(p,u32 *,4)=M2C_FIELD(arg1,u32 *,0x20)+(origin+M2C_FIELD(arg0,u32 *,0x24));
 M2C_FIELD(p,u32 *,8)=M2C_FIELD(arg1,u32 *,0x30)+(origin+M2C_FIELD(arg0,u32 *,0x24));
 table=p;p+=0x10;left-=0x10;
 }
 if(left>=M2C_FIELD(arg1,u32 *,0x2c)+M2C_FIELD(arg1,u32 *,0x3c)){
 readBase=M2C_FIELD(arg0,u32 *,0x24);
 FileSeek(arg0,M2C_FIELD(table,u32 *,4)-readBase,0);
 FileRead(arg0,(s32)p,M2C_FIELD(arg1,u32 *,0x2c));
 Mb_AddImageBlock(header,M2C_FIELD(table,u32 *,4),M2C_FIELD(arg1,u32 *,0x2c),p,3);
 left=M2C_FIELD(arg1,u32 *,0x2c);
 FileSeek(arg0,M2C_FIELD(table,u32 *,8)-readBase,0);
 FileRead(arg0,(s32)p+left,M2C_FIELD(arg1,u32 *,0x3c));
 Mb_AddImageBlock(header,M2C_FIELD(table,u32 *,8),M2C_FIELD(arg1,u32 *,0x3c),p+left,3);
 result=1;
 }else if(left>=0xcc00){
 left=M2C_FIELD(arg0,u32 *,0x24);base=M2C_FIELD(table,u32 *,4);
 FileSeek(arg0,base-left,0);FileRead(arg0,(s32)p,0x4400);
 Mb_AddImageBlock(header,base,0x4400,p,3);
 FileSeek(arg0,base+0x4400-left,0);FileRead(arg0,(s32)p+0x4400,0x4400);
 Mb_AddImageBlock(header,base+0x4400,0x4400,p+0x4400,2);
 FileSeek(arg0,base+0x8800-left,0);FileRead(arg0,(s32)p+0x8800,0x4400);
 Mb_AddImageBlock(header,base+0x8800,0x4400,p+0x8800,2);result=1;
 }
 FileSeek(arg0,origin,0);
 if(owned){
 CloseFileRequest(file);
 if(result){
 info[0]=M2C_FIELD(arg1,u32 *,0x20);info[1]=M2C_FIELD(arg1,u32 *,0x28)-M2C_FIELD(arg1,u32 *,0x20);info[2]=M2C_FIELD(header,u32 *,0x48)-M2C_FIELD(arg1,u32 *,0x20);info[3]=size;
 ranges=data_020f5548;
 Mb_FillOrCopyImageRange(info,0x4000,0x8000,1);
 while(ranges[1]){Mb_FillOrCopyImageRange(info,ranges[0],ranges[0]+ranges[1],0);ranges+=2;}
 n=(u32)AutoloadCallback-M2C_FIELD(arg1,u32 *,0x28);M2C_FIELD(M2C_FIELD(header,void **,0x48),u32 *,n)=0xe12fff1e;
 }
 }
 if(result)DC_FlushRange(arg1,size);
 }
 return result;
}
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
void Mb_BuildProgramRecord(void *record, void *header);
