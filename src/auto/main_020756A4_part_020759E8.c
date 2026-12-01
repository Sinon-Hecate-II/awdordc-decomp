/* Split from main_020756A4.c; original range 0x020759E8–0x02075CBC. */
#include "common.h"
static inline void SetState756(void *a,s32 index,s32 value) { u8 *p=(u8 *)a+0xc0c; s32 shift=(index&3)*2; p[index>>2]=(u8)(p[index>>2]&(-1^(3<<shift)))|(value<<shift); }

typedef struct { u8 pad[0x2050]; u8 active, unk2051, state, unk2053; u8 queue[0x500]; u32 count; } Queue02075;

#pragma push
#pragma opt_common_subs off
void func_020756a4(void *a);
#pragma pop
void func_02075938(void *arg0,s32 arg1);

#pragma opt_common_subs off
/* Reads the save-block chain whose head is table entry `head` into `dest`: each
   12-byte table entry names one 1KB archive block, whose payload (everything
   past the 0x14- or 0x38-byte block header) is copied out before following the
   entry's next index.  Returns the bytes copied, or 0 when a read failed. */
s32 ReadSaveBlockChain(M2C_UNK *manager,s32 head,s32 dest) {
s32 OS_GetLockID(void);
void *entry; s32 start=dest; u8 ok=1; u16 handle;
if(M2C_FIELD(manager,u8*,0x2050)==0)return 0;
if(M2C_FIELD(manager,u8*,0x2052)==1)return 0;
handle=OS_GetLockID();
while(head!=0xffff){
entry=(void*)manager+head*12;
CARD_LockBackup(handle);
if(M2C_FIELD(entry,u16*,8)==0xffff)
SaveDevice_Transfer((head<<10)+0x38,dest,M2C_FIELD(entry,u16*,4)-0x38,0,0,1,6,1,0);
else
SaveDevice_Transfer((head<<10)+0x14,dest,M2C_FIELD(entry,u16*,4)-0x14,0,0,1,6,1,0);
ok=SaveDevice_WaitForTransferDone()!=0;
CARD_UnlockBackup(handle);
if(!ok){M2C_FIELD(manager,u8*,0x2052)=1;break;}
head=M2C_FIELD(entry,u16*,10);
if(M2C_FIELD(entry,u16*,8)==0xffff)dest+=M2C_FIELD(entry,u16*,4)-0x38;
else dest+=M2C_FIELD(entry,u16*,4)-0x14;
}
OS_ReleaseLockID(handle);
return ok?dest-start:0;
}
#pragma opt_common_subs reset
/* Total payload bytes of the saved-block chain whose head table entry is
 * `index`: walk the index table's next links, adding each block's length minus
 * its SAVE_ARCHIVE_HEADER_SIZE header (SAVE_ARCHIVE_ROOT_SIZE for a chain root).
 * Returns 0 while the save manager is not usable. */
s32 GetSaveBlockChainSize(M2C_UNK *manager, s32 index) {
    void *entry;
    s32 total;

    total = 0;
    if (M2C_FIELD(manager, u8 *, SAVE_MANAGER_ACTIVE) == 0) return 0;
    if (M2C_FIELD(manager, u8 *, SAVE_MANAGER_STATE) == 1) return 0;
    while (index != SAVE_ARCHIVE_LINK_NONE) {
        entry = (void *)manager + index * SAVE_BLOCK_ENTRY_STRIDE;
        if (M2C_FIELD(entry, u16 *, SAVE_BLOCK_ENTRY_PREV) == SAVE_ARCHIVE_LINK_NONE) {
            index = M2C_FIELD(entry, u16 *, SAVE_BLOCK_ENTRY_LENGTH) - SAVE_ARCHIVE_ROOT_SIZE;
        } else {
            index = M2C_FIELD(entry, u16 *, SAVE_BLOCK_ENTRY_LENGTH) - SAVE_ARCHIVE_HEADER_SIZE;
        }
        total += index;
        index = M2C_FIELD(entry, u16 *, SAVE_BLOCK_ENTRY_NEXT);
    }
    return total;
}

/* Applies the queued save-record requests to the (initialised) save list: runs
 * each update, then each delete, then writes the merged list back.  When the
 * save hardware is not ready the list is marked failed and left untouched. */
void SaveList_Flush(M2C_UNK *p) {
u8 *req;u32 i;
if(((Queue02075*)p)->active!=0 && ((Queue02075*)p)->state!=1){
if(!SaveManager_ProbeArchive(p)){((Queue02075*)p)->state=1;return;}
SaveList_ClearUsed((void*)p+0xc4c);
req=(void*)p+0x2054;i=0;
if(((Queue02075*)p)->count>i){
if(i<((Queue02075*)p)->count){
do {
switch(req[15]){
case 1:func_020753f8(p,*(s32*)req,*(s32*)(req+4),*(s32*)(req+8),req[14],*(s32*)(req+16));break;
case 2:func_02075938(p,*(u16*)(req+12));break;
}
i++;req+=20;
}while(i<((Queue02075*)p)->count);
}
}
func_020756a4(p);
((Queue02075*)p)->count=0;
SaveList_Sort((void*)p+0xc4c);
}
}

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

