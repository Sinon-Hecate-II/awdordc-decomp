/* Split from main_02074920.c; original range 0x02074DEC–0x020753F8. */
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

void SaveManager_ScanArchive(s32 arg0){
void *HeapAllocBlock(u32);void HeapFreeBlock(void *);s32 OS_GetLockID(void);void OS_ReleaseLockID(u8);void CARD_LockBackup(u16);void CARD_UnlockBackup(u8);
s32 SaveDevice_Transfer(s32,s32 *,s32,s32,s32,s32,s32,s32,s32);s32 IsSaveArchiveBlockValid(void *,void *);s32 SaveArchive_IsChecksumValid(void *,void *);s32 IsNodeChainValid(void *,u16);
void MI_CpuCopy32(void *,void *,u32);void MI_CpuFill32(s32,void *,u32);void MI_CpuFill8(void *,s32,u32);void MI_CpuCopy8(void *,void *,u32);
u8 *a=(u8 *)arg0;s32 selected;u8 *p;u8 *buf;u8 low;u32 stamp;s32 page;s32 i;u16 id;u8 ok0,ok1,ok2,ok;s32 off,off20,off256;u32 value,old; s32 newer;u8 rank; s32 shift;u32 *count;u16 invalid=65535;s32 mask;
buf=HeapAllocBlock(1024);selected=-1;stamp=0;page=0;if(!a[0x2050]||a[0x2052]==1)return;
id=OS_GetLockID();low=id;i=0;p=a;off=0;off20=20;off256=256;
for(;i<256;p+=12,off+=1024,off256+=1024,off20+=1024,i++){
CARD_LockBackup(low);ok0=SaveDevice_Transfer(off,(s32 *)buf,20,0,0,0,6,1,0)!=0;CARD_UnlockBackup(low);
if(!ok0){a[0x2052]=1;goto empty;}
if(!IsSaveArchiveBlockValid(a,buf))goto empty;
CARD_LockBackup(low);ok1=SaveDevice_Transfer(off20,(s32 *)(buf+20),M2C_FIELD(buf,u16*,12)-20,0,0,0,6,1,0)!=0;CARD_UnlockBackup(low);
if(ok1 == 0){a[0x2052]=1;goto empty;}
if(!SaveArchive_IsChecksumValid(a,buf))goto empty;
MI_CpuCopy32(buf+8,p,12);
if(buf[14]==1){
value=M2C_FIELD(buf,u16*,16)|(M2C_FIELD(buf,u16*,18)<<16);
if(selected!=-1){
old=M2C_FIELD(a+selected*12,u16*,8)|(M2C_FIELD(a+selected*12,u16*,10)<<16);
if((value&0xffff0000)==0xffff0000 && !(old&0xffff0000) && old!=0)newer=0;
else if(!(value&0xffff0000) && (old&0xffff0000)==0xffff0000 && value!=0)newer=1;
else newer=value>old;
if(!newer)continue;
}
stamp=value;page=0;selected=i;
CARD_LockBackup(low);ok2=SaveDevice_Transfer(off256,(s32 *)(buf+256),768,0,0,0,6,1,0)!=0;CARD_UnlockBackup(low);
if(!ok2)a[0x2052]=1;
}continue;
empty:MI_CpuFill32(0,p,12);
}
if(selected==-1){a[0x2051]=1;M2C_FIELD((unsigned short)a,s32*,0xc00)=-1;M2C_FIELD(a,s32*,0xc04)=-1;M2C_FIELD(a,s32*,0xc08)=0;MI_CpuFill8(a+0xc0c,0,64);goto fail;}
goto found;
fail:OS_ReleaseLockID(low);HeapFreeBlock(buf);return;
found:a[0x2051]=0;CARD_LockBackup(low);ok=SaveDevice_Transfer((selected<<10)+(page<<8),(s32 *)buf,256,0,0,0,6,1,0)!=0;CARD_UnlockBackup(low);
if(ok==1){M2C_FIELD(a,s32*,0xc00)=selected;M2C_FIELD(a,s32*,0xc04)=page;M2C_FIELD(a,u32*,0xc08)=stamp;MI_CpuCopy8(buf+20,a+0xc0c,64);}else{a[0x2052]=1;goto fail;}
OS_ReleaseLockID(low);HeapFreeBlock(buf);
mask=invalid-65536;for(i=0,p=a;i<256;i++,p+=12){rank=(a[0xc0c+(i>>2)]>>((i&3)*2))&3;if(rank==3&&p[6]==0){a[0xc0c+(i>>2)]&=(mask^(3<<((i&3)*2)));a[0x2053]=1;}}
count=(u32 *)(a+0x204c);M2C_FIELD(a,u32*,0x204c)=0;mask=invalid-65536;
for(i=0,p=a,off20=20;i<256;off20+=1024,i++,p+=12){
shift=(i&3)*2;if(((a[0xc0c+(i>>2)]>>shift)&3)!=3||p[6]==1)continue;
if(!IsNodeChainValid((unsigned)a,(u16)i)){a[0xc0c+(i>>2)]&=(mask^(3<<shift));a[0x2053]=1;continue;}
if(M2C_FIELD(p,u16*,8)!=65535)continue;
M2C_FIELD(a+M2C_FIELD(a,u32*,0x204c)*40,u16*,0xc4c)=i;
M2C_FIELD(a+M2C_FIELD(a,u32*,0x204c)*40,u8*,0xc4e)=p[6];
M2C_FIELD(a+M2C_FIELD(a,u32*,0x204c)*40,u8*,0xc4f)=0;
CARD_LockBackup(low);ok=SaveDevice_Transfer(off20,(s32 *)(((u8 *)((List_02074920 *)(a+0xc4c))->entries+M2C_FIELD(a,u32*,0x204c)*40)+4),36,0,0,0,6,1,0)!=0;CARD_UnlockBackup(low);
if(ok == 0){a[0x2052]=1;MI_CpuFill32(0,((u8 *)((List_02074920 *)(a+0xc4c))->entries+M2C_FIELD(a,u32*,0x204c)*40)+4,36);}
*count=*count+1;
}SaveList_Sort((List_02074920 *)(a+0xc4c));return;
}

/* Write a ranked list of entries to a save buffer. */
void func_020753f8(void *a, void *b, void *c, s32 d, u8 e, u32 f);

