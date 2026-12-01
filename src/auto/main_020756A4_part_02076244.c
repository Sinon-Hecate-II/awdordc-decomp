/* Split from main_020756A4.c; original range 0x02076244–0x02076614. */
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
void HaltWithMessage(M2C_UNK arg0) {
    M2C_UNK Apply3DSpriteBanks();
    M2C_UNK Update3DSpriteVram();
    M2C_UNK GX_TurnOnDisplay();
    M2C_UNK Sound_StopAllSound(M2C_UNK);
    M2C_UNK Sound_FlushCommands(M2C_UNK);
    M2C_UNK IncrementInputLockFrames2();
    M2C_UNK Apply3DSpriteDisplayConfig();
    M2C_UNK Set3DSpriteVramBanks();
    M2C_UNK FadeOutMusic(M2C_UNK);
    M2C_UNK LoadScenePanelPalette(M2C_UNK);
    M2C_UNK DrawTextLine(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    s32 MeasureMessageLinesWidth(M2C_UNK, M2C_UNK);
    s32 MeasureMessageHeight(M2C_UNK);
    extern void *g3DSpriteBankMain;
    extern void *g3DSpriteEngineSub;
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    u16 *volatile sp3C;
    u16 *volatile sp38;
    u16 *volatile sp34;
    u16 *volatile sp30;
    u16 *volatile sp2C;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1C;
    u16 *volatile sp18;
    u16 *volatile sp14;
    u16 *volatile sp10;
    u16 *volatile spC;
    u16 *volatile sp8;
    s32 temp_r1_2;
    s32 temp_r4;
    void *temp_r5;
    s32 var_r6;
    s32 temp_r0_15;
    s32 temp_r1;
    void *var_r0;

    FadeOutMusic(0);
    Sound_StopAllSound(0);
    Sound_FlushCommands(0);
    IncrementInputLockFrames2();
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, 4) & ~1);
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, 4) & ~2);
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, 4) & ~4);
    Apply3DSpriteBanks();
    Set3DSpriteVramBanks();
    *(volatile u16 *)0x04000304 &= ~0x8000;
    GX_TurnOnDisplay();
    var_r6 = 0;
    *(volatile s32 *)0x04001000 |= 0x10000;
    temp_r5 = gCur3DSpriteEngine;
    do {
        if (var_r6 == 0) {
            var_r0 = g3DSpriteEngineMain;
        } else {
            var_r0 = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = var_r0;
        Apply3DSpriteDisplayConfig();
        sp3C = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp3C = *sp3C & ~0x10;
        sp38 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp38 = *sp38 & ~0x20;
        sp34 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp34 = *sp34 & ~0x40;
        sp30 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp30 = *sp30 & ~0x80;
        sp2C = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp2C = *sp2C & ~0x100;
        sp28 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp28 = *sp28 & ~0x200;
        sp24 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp24 = *sp24 & ~0x400;
        sp20 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp20 = *sp20 & ~0x800;
        sp1C = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0) + 9;
        *sp1C = (s16) (*sp1C & ~0xC0);
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x51) = 0;
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x52) = 0;
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x53) = 0;
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x50) = 0;
        M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x44) = 0;
        M2C_FIELD(gCur3DSpriteEngine, s8 *, 0x47) = 0;
        var_r6 += 1;
        sp18 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp18 = *sp18 & ~0x10;
        sp14 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp14 = *sp14 | 0x20;
        sp10 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp10 = *sp10 & ~0x40;
        spC = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *spC = *spC & ~0x80;
        sp8 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        *sp8 = *sp8 & ~0x100;
    } while (var_r6 < 2);
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    temp_r4 = MeasureMessageLinesWidth(arg0, 1);
    temp_r1 = 0xC0 - MeasureMessageHeight(arg0);
    temp_r0_15 = 0x100 - temp_r4;
    temp_r1_2 = temp_r1 / 2;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3A) = (s16) (0 - (temp_r0_15 / 2));
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x42) = (s16) (0 - temp_r1_2);
    LoadScenePanelPalette(0);
    DrawTextLine(0, 0, 1, arg0, 0, 1);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
    gCur3DSpriteEngine = temp_r5;
    M2C_FIELD(g3DSpriteEngineMain, u8 *, 0x46) = (u8) (M2C_FIELD(g3DSpriteEngineMain, u8 *, 0x46) | 1);
    M2C_FIELD(g3DSpriteEngineSub, u8 *, 0x46) = (u8) (M2C_FIELD(g3DSpriteEngineSub, u8 *, 0x46) | 1);
    Apply3DSpriteBanks();
    Update3DSpriteVram();
loop_6:
    if ((s32) *(volatile u16 *)0x04000006 < 0xC0) {
        goto loop_6;
    }
    do {

    } while ((s32) *(volatile u16 *)0x04000006 >= 0xC0);
    goto loop_6;
}
#pragma pop
/* Counts the set bits of `value` with the classic SWAR popcount: fold the 2-bit
 * pairs into 2-bit sums, then the 4-, 8- and 16-bit groups, and return the byte. */
u8 CountBits(u32 value);

/* Compute the SHA-1 digest of `length` message bytes and write the 20-byte
 * digest to `digest`. */
void Sha1Digest(u8 *digest, const u8 *message, s32 length);

