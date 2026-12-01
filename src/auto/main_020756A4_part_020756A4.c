/* Split from main_020756A4.c; original range 0x020756A4–0x020759E8. */
#include "common.h"
static inline void SetState756(void *a,s32 index,s32 value) { u8 *p=(u8 *)a+0xc0c; s32 shift=(index&3)*2; p[index>>2]=(u8)(p[index>>2]&(-1^(3<<shift)))|(value<<shift); }

typedef struct { u8 pad[0x2050]; u8 active, unk2051, state, unk2053; u8 queue[0x500]; u32 count; } Queue02075;

#pragma push
#pragma opt_common_subs off
void func_020756a4(void *a) {
void *HeapAllocBlock(s32);void HeapFreeBlock(void *);s32 FindFreeNode(void *);void MI_CpuCopy32(void *,void *,s32);s32 SaveArchive_ComputeChecksum(void *,void *);s32 OS_GetLockID(void);void MI_CpuCopy8(void *,void *);
s32 i,state;u8 *p; s32 shift;u8 byte;u32 mask;u8 *out;u16 id;u8 ok;u32 seq;
if(!M2C_FIELD(a,u8 *,0x2050)||M2C_FIELD(a,u8 *,0x2052)==1)return;
for(i=0;i<256;i++){
p=(u8 *)a+(i>>2);shift=(i&3)*2;byte=M2C_FIELD(p,u8 *,0xc0c);state=(byte>>shift)&3;
switch(state){case 2:mask=-1^(3<<shift);byte&=mask;state=(u8)byte;M2C_FIELD(p,u8 *,0xc0c)=(1<<shift)|state;break;case 1:M2C_FIELD(p,u8 *,0xc0c)=byte&(-1^(3<<shift));break;}
}
out=HeapAllocBlock(256);i=M2C_FIELD(a,s32 *,0xc00);
if(i!=-1){p=(u8 *)a+0xc0c;shift=(i&3)*2;p[i>>2]=(u8)(p[i>>2]&(-1^(3<<shift)))|(1<<shift);}
seq=++M2C_FIELD(a,u32 *,0xc08);if(seq==0)++M2C_FIELD(a,u32 *,0xc08);
M2C_FIELD(a,s32 *,0xc00)=FindFreeNode(a);M2C_FIELD(a,s32 *,0xc04)=0;
i=M2C_FIELD(a,s32 *,0xc00);p=(u8 *)a+0xc0c;shift=(i&3)*2;p[i>>2]=(u8)(p[i>>2]&(-1^(3<<shift)))|(3<<shift);
M2C_FIELD(out,u32 *,0)=0x32777364;
if(M2C_FIELD(a,s32 *,0xc04)==0)M2C_FIELD(out,u32 *,8)=M2C_FIELD((u8 *)a+M2C_FIELD(a,s32 *,0xc00)*12,u32 *,0)+1;
M2C_FIELD(out,u16 *,12)=0x54;MI_CpuCopy32((u8 *)a+0xc0c,out+20,64);
out[14]=1;out[15]=1;seq=M2C_FIELD(a,u32 *,0xc08);M2C_FIELD(out,u16 *,16)=seq;M2C_FIELD(out,u16 *,18)=seq>>16;
M2C_FIELD(out,s32 *,4)=SaveArchive_ComputeChecksum(a,out);
id=OS_GetLockID();CARD_LockBackup(id);
SaveDevice_Transfer(out,(M2C_FIELD(a,s32 *,0xc00)<<10)+(M2C_FIELD(a,s32 *,0xc04)<<8),M2C_FIELD(out,u16 *,12),0,0,1,7,10,2);
ok=SaveDevice_WaitForTransferDone()!=0;CARD_UnlockBackup(id);OS_ReleaseLockID(id);
if(!ok){M2C_FIELD(a,u8 *,0x2052)=1;HeapFreeBlock(out);return;}
if(M2C_FIELD(a,s32 *,0xc04)==0)MI_CpuCopy8(out+8,(u8 *)a+M2C_FIELD(a,s32 *,0xc00)*12);
HeapFreeBlock(out);M2C_FIELD(a,u8 *,0x2051)=0;
}
#pragma pop
void func_02075938(void *arg0,s32 arg1) {
M2C_UNK SaveList_Remove(void *);
s32 var_r4,var_r5; u32 temp_r8; void *temp_r7; u8 *byte;
var_r5=arg1;
if(M2C_FIELD(arg0,volatile u8 *,0x2050)==0 || M2C_FIELD(arg0,volatile u8 *,0x2052)==1)return;
if((((s32)M2C_FIELD(arg0+(var_r5>>2),u8 *,0xc0c)>>((u32)(var_r5<<30)>>29))&3)!=3)return;
var_r4=var_r5*12+(s32)arg0;
if(M2C_FIELD(var_r4,u8 *,6)==1)return;
SaveList_Remove(arg0+0xc4c);
loop:
temp_r8=(u32)(var_r5<<30)>>29;
temp_r7=arg0+(var_r5>>2);
byte=(u8 *)temp_r7+0xc0c;
*byte &= -1 ^ (3<<temp_r8);
*byte |= 2<<temp_r8;
var_r5=M2C_FIELD(var_r4,u16 *,10);
if(var_r5!=0xffff){var_r4=var_r5*12+(s32)arg0;goto loop;}
}

#pragma opt_common_subs off
/* Reads the save-block chain whose head is table entry `head` into `dest`: each
   12-byte table entry names one 1KB archive block, whose payload (everything
   past the 0x14- or 0x38-byte block header) is copied out before following the
   entry's next index.  Returns the bytes copied, or 0 when a read failed. */
s32 ReadSaveBlockChain(M2C_UNK *manager,s32 head,s32 dest);
#pragma opt_common_subs reset
/* Total payload bytes of the saved-block chain whose head table entry is
 * `index`: walk the index table's next links, adding each block's length minus
 * its SAVE_ARCHIVE_HEADER_SIZE header (SAVE_ARCHIVE_ROOT_SIZE for a chain root).
 * Returns 0 while the save manager is not usable. */
s32 GetSaveBlockChainSize(M2C_UNK *manager, s32 index);

/* Applies the queued save-record requests to the (initialised) save list: runs
 * each update, then each delete, then writes the merged list back.  When the
 * save hardware is not ready the list is marked failed and left untouched. */
void SaveList_Flush(M2C_UNK *p);

M2C_UNK SaveList_EnqueueUpdate(M2C_UNK *p,M2C_UNK a,M2C_UNK b,M2C_UNK c,s32 type);

/* Queue a save-record delete request (kind SAVE_REQUEST_DELETE) for record id `id`
 * in the save manager's request queue; ignored once the archive is unusable. */
void SaveList_QueueDelete(M2C_UNK *manager, s32 id);

/* Boot task that opens the battle-save archive: check that the save device's
 * archive is usable, then scan its blocks and index the newest save records. */
void SaveManager_InitTask(void);

/* Task-sprite callback (queued by SaveList_StartFlush): flush the global save
 * manager's queued save-record changes. */
void SaveList_FlushTask(void);

/* Boot-time save setup: when the save device is up, ask it for the save-chip
 * configuration the game uses (state 2 = ready) and read its root header, then
 * queue the task that opens and scans the save archive. */
void SaveManager_Start(void);

/* Queue a save-record write on the global save manager: hand the save data
 * block, its record name, the byte size and the save type (SAVE_TYPE_*) to the
 * queue writer. */
void SaveList_QueueUpdate(void *block, const char *name, s32 size, s32 type);

/* Deletes the oldest save-directory records of `type` so that at most `maxKeep`
   of them remain: the records of that type are collected, and whenever one more
   arrives than fits, the oldest (by timestamp, with the wraparound rule the save
   manager uses elsewhere) is deleted and dropped from the array. */
void PruneSaveRecords(s32 type,s32 maxKeep);

/* Queue the deletion of save-directory record `recordId` on the global save manager. */
void DeleteSaveRecord(s32 recordId);

/* Start the save-flush task sprite (depth 1, 0x400-byte stack, priority 0x11)
 * that drains the global save manager's queued record changes. */
void SaveList_StartFlush(void);

/* Load save-directory record `recordId` into `dest` by walking its saved-block
 * chain; returns the bytes loaded, or 0 when the archive is unusable or a block
 * could not be read. */
s32 LoadSaveRecord(u16 recordId, void *dest);

/* Return the total payload size of save-directory record `recordId`'s block chain. */
s32 GetSaveRecordSize(s32 recordId);

/* True while a save task (the depth-1 save sprite) is running. */
s32 IsSaveTaskRunning(void);

/* True once the save archive has failed and been marked unusable
 * (SAVE_MANAGER_STATE on the save manager). */
u8 IsSaveArchiveUnusable(void);

/* True when the save list has changes waiting to be written back: the dirty flag
 * set by SaveManager_ScanArchive and the queued save operations. */
u8 IsSaveListDirty(void);

/* Return the loaded save-directory record array (SAVE_RECORD_STRIDE-byte
 * records). */
M2C_UNK *GetSaveRecordList(void);

/* Number of records in the loaded save-record directory (the save list's entry
 * count). */
s32 GetSaveRecordCount(void);

#pragma push
#pragma opt_common_subs off
void HaltWithMessage(M2C_UNK arg0);
#pragma pop
/* Counts the set bits of `value` with the classic SWAR popcount: fold the 2-bit
 * pairs into 2-bit sums, then the 4-, 8- and 16-bit groups, and return the byte. */
u8 CountBits(u32 value);

/* Compute the SHA-1 digest of `length` message bytes and write the 20-byte
 * digest to `digest`. */
void Sha1Digest(u8 *digest, const u8 *message, s32 length);

