/* Split from main_02074920.c; original range 0x020753F8–0x020756A4. */
#include "common.h"
#define SAVE_LIST_COUNT 128  /* records a save list holds */
#define SAVE_LIST_PAYLOAD 32 /* bytes of payload a save record carries */

typedef struct { u16 id; u8 kind; u8 active; s32 value; u8 data[SAVE_LIST_PAYLOAD]; } Entry_02074920;
typedef struct { Entry_02074920 entries[128]; u32 count; } List_02074920;

/* The save-chain table: 256 fixed 12-byte nodes plus a 2-bit rank for each
 * node (0..2 = free with a reuse count, 3 = the node is in the chain). */
#define NODE_COUNT       256
#define NODE_STRIDE      12
#define NODE_RANK_TABLE  0xC0C
#define NODE_RANK_MASK   3
#define NODE_RANK_IN_CHAIN 3
#define NODE_KIND_CHAIN  1   /* node kind of a record that is in the chain */
#define NODE_NONE        0xFFFF

/* Pick the free node the save writer should use next: the lowest rank wins,
 * then the oldest value, with kind-1 (chained) nodes avoided while free. */
u16 FindFreeNode(void *table);

/* Mark every record of the save list unused by clearing its active flag. */
void SaveList_ClearUsed(List_02074920 *list);

/* Append a record (slot id, kind, value and an optional 32-byte payload) to the
 * save list, unless the list is already full. */
void SaveList_AddRecord(List_02074920 *list, u16 id, u8 kind, s32 value, void *data);

/* Removes the save record with the given slot id from the save list, moving the
 * records after it down one place. */
void SaveList_Remove(List_02074920 *list, s32 id);

/* Sorts the entry list by kind and id using bubble sort. */
u32 SaveList_Sort(List_02074920 *list);

/* Set up the save manager's backup archive: when an archive already exists check
 * that its root header is a valid Wi-Fi save ("dsw2") and that it holds command
 * 0x1202 with status 2, then store the outcome in the manager's archive-status
 * byte (0x2050) and flag a fresh save (0x2052) when the archive is unusable. */
void SaveManager_CheckArchive(void *arg0);

/* Probe the save archive before it is written: the archive must be initialised
 * and not marked unusable, and a 4-byte read at its start must succeed. Returns
 * 1 when the archive can be accessed, 0 otherwise. */
u8 SaveManager_ProbeArchive(void *manager);

void SaveManager_ScanArchive(s32 arg0);

/* Write a ranked list of entries to a save buffer. */
void func_020753f8(void *a, void *b, void *c, s32 d, u8 e, u32 f) {
void *HeapAllocBlock(u32); void HeapFreeBlock(void *); s32 OS_GetLockID(void); void OS_ReleaseLockID(u8); void CARD_LockBackup(u16); void CARD_UnlockBackup(u8);
void MI_CpuCopy32(void *,void *,u32); void MI_CpuFill32(s32,void *,u32); void MI_CpuCopy8(void *,void *,u32);
u32 SaveArchive_ComputeChecksum(void *,void *); s32 SaveDevice_Transfer(s32,s32 *,s32,s32,s32,s32,s32,s32,s32); s32 SaveDevice_WaitForTransferDone(void);
u8 *p; s32 idx; u16 prev; s32 mask; u16 id; u8 ok; u32 n;
if(!M2C_FIELD(a,u8 *,0x2050)||M2C_FIELD(a,u8 *,0x2052)==1||!e)return;
p=HeapAllocBlock(0x400); prev=0xffff; idx=FindFreeNode(a);
SaveList_AddRecord((List_02074920 *)((u8 *)a+0xc4c),(u16)idx,e,f,c);
id=OS_GetLockID();
mask=prev-0x10000;
while(d){
M2C_FIELD((u8 *)a+(idx>>2),u8 *,0xc0c)&=(mask^(3<<((idx&3)*2)));
M2C_FIELD((u8 *)a+(idx>>2),u8 *,0xc0c)|=3<<((idx&3)*2);
M2C_FIELD(p,u32 *,0)=0x32777364;
M2C_FIELD(p,u32 *,8)=M2C_FIELD((u8 *)a+idx*12,u32 *,0)+1;
if(prev==0xffff){
n=d+0x38; if(n>0x400)n=0x400; M2C_FIELD(p,u16 *,12)=n;
d-=M2C_FIELD(p,u16 *,12)-0x38;
M2C_FIELD(p,u32 *,20)=f;
if(c)MI_CpuCopy32(c,p+24,32);else MI_CpuFill32(0,p+24,32);
MI_CpuCopy32(b,p+0x38,M2C_FIELD(p,u16 *,12)-(s32)((p+0x38)-p));
b=(u8 *)b+(M2C_FIELD(p,u16 *,12)-(s32)((p+0x38)-p));
}else{
n=d+0x14;if(n>0x400)n=0x400;M2C_FIELD(p,u16 *,12)=n;
d-=M2C_FIELD(p,u16 *,12)-0x14;
MI_CpuCopy32(b,p+0x14,M2C_FIELD(p,u16 *,12)-0x14);
b=(u8 *)b+(M2C_FIELD(p,u16 *,12)-0x14);
}
M2C_FIELD(p,u8 *,14)=e;M2C_FIELD(p,u8 *,15)=1;M2C_FIELD(p,u16 *,16)=prev;
M2C_FIELD(p,u16 *,18)=d?FindFreeNode(a):0xffff;
M2C_FIELD(p,u32 *,4)=SaveArchive_ComputeChecksum(a,p);
CARD_LockBackup(id);
SaveDevice_Transfer((s32)p,(s32 *)(idx<<10),M2C_FIELD(p,u16 *,12),0,0,1,7,10,2);
ok=SaveDevice_WaitForTransferDone()!=0;((void(*)(u32))CARD_UnlockBackup)(id);
if(!ok){M2C_FIELD((u8 *)a+0x2000,u8 *,0x52)=1;break;}
MI_CpuCopy8(p+8,(u8 *)a+idx*12,12);
prev=idx;idx=M2C_FIELD(p,u16 *,18);
}
((void(*)(u32))OS_ReleaseLockID)(id);HeapFreeBlock(p);
}

