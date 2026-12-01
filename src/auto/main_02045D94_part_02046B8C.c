/* Split from main_02045D94.c; original range 0x02046B8C–0x02046D38. */
#include "common.h"
#include "wfc.h"

s32 FifoUploadWfcProfile(void *arg0,u8 *a);

/* Read the 32-byte save header from the ARM7 into `header`, then point the block
 * transfer at the save area: the header's first word gives its address in
 * 8-byte units, biased down by 1024 bytes. */
s32 FifoReadSaveHeader(u16 *header);

/* Read the two save slots (0x400 bytes) from the block-transfer address in the
 * ARM7's save area into saveData. */
s32 FifoReadSaveSlots(void *saveData);

/* Upload the 0x100-byte blocks of `data` selected by `blocks` (one entry per
 * block), one after the other: copy each block to the ARM7 transfer address and
 * read it back into `readback` until it verifies, then advance to the next
 * block.  Returns whether the transfer could be finished. */
s32 FifoUploadSelectedBlocks(s32 data,s32 *blocks,s32 readback);

#pragma opt_strength_reduction off
/* Upload the four 256-byte blocks of `data` over the FIFO, one after the other:
 * checksum each block into its last two bytes, copy it to the transfer address
 * and read it back until it verifies, then advance to the next block. Returns
 * whether the transfer could be finished. */
s32 FifoUploadVerifiedBlocks(u8 *data);
#pragma opt_strength_reduction reset
/* Copy the packed 14-byte WFC profile blob `blob` (a save slot's profile area)
 * into the global packed blob gWfcProfileCode. */
void func_02045ffc(M2C_UNK blob);

/* Count the set bits of the four bytes at `bytes` (a player code's bit count,
 * used as the WFC code mask's width). */
u8 CountSetBits(u8 *bytes);

#pragma opt_common_subs off
/* Build the 4-byte dotted verification code of a save slot out of the slot's
 * code bit count (SAVE_CODE_BITS): the top `bitCount` bits are set, stored most
 * significant byte first. */
void BuildSaveCodeWord(u8 bitCount, M2C_UNK *code);
#pragma opt_common_subs reset
/* Whether the SAVE_MAP_NAME_SIZE-byte map name the save slot image holds at
 * `text` has any text in it (any nonzero byte). */
s32 IsSaveMapNamePresent(void *text);

/* Whether a saved slot's 4-byte player code word is consistent with the slot's
 * stored code word: the player code's first byte must be a valid text character,
 * the pair must not be the empty sentinel 0xFFFFFFFE, and the player code must
 * have a set bit the stored word does not. */
s32 IsSavedPlayerCodeValid(M2C_UNK playerCode, M2C_UNK slotCode);

/* Whether the byte at `text` is a valid text character: 1..0xDF, excluding the
 * 0x7F erase character. */
s32 IsValidTextChar(u8 *text);

#pragma opt_propagation off
s32 FifoTransferCommand(s32 arg0,s32 arg1,s32 arg2,s32 arg3);
#pragma opt_propagation reset
s32 FifoReadBlock(s32 arg0,s32 arg1,M2C_UNK arg2);

/* Send `size` bytes of `data` from the ARM9 to the ARM7 address `address` over
 * the FIFO: wait for the channel, hand it the reply handler, clean the cache for
 * the data, then run the write transfer until the ARM7 acknowledges the block. */
void FifoWriteBlock(s32 address, s32 size, s32 data);

/* Read a block of `size` bytes back from the ARM7 address `address` into
 * `readback` and check it against the block at `data`: 0 if the read failed,
 * 1 if the read-back bytes match, else 0. */
s32 FifoVerifyBlock(s32 data, s32 address, s32 size, s32 readback);

/* Finish the save/profile block transfer: wait for the block-transfer FIFO
 * channel, install the shared reply handler, then keep sending the finish command
 * until the ARM7 acknowledges it. */
s32 FifoFinishTransfer(void);

/* Handler for a reply on the save/profile block-transfer FIFO tag (4): latch the
 * ARM7's reply value into the transfer state and mark it done, recording the
 * failure sentinel when the ARM7 bounced the command back unhandled, then return
 * the value for the transfer loop to check. */
s32 FifoBlockReplyHandler(s32 tag, s32 payload, s32 reply);

void *EncodeWfcProfileBlob(void *a);

/* Pointer to the packed WFC profile code blob (the firmware's Wi-Fi user info for
 * this game) that GetWfcProfile unpacks and EncodeWfcProfileBlob writes. */
u8 *GetWfcProfileCode(void);

s32 VerifySaveBlock(void *arg0);

/* Validate an object's slots and resource references; returns 0 on failure. */
s32 func_02046b8c(void *obj) {
    s32 IsSaveMapNamePresent(void *);
    extern M2C_UNK data_020ea940;
    M2C_UNK sp0;
    u8 slot;
    u8 temp_r0_2;

    slot = M2C_FIELD(obj, u8 *, 0xE7);
    if (slot == 0xFF) {
        return 1;
    }
    if ((u32) slot > 2U) {
        return 0;
    }
    if (IsSaveMapNamePresent(obj + 0x40) == 0) {
        return 0;
    }
    if (ByteCompareN(obj + 0xC0, &data_020ea940, 4) != 0) {
        if (IsValidTextChar(obj + 0xC4) == 0) {
            return 0;
        }
        temp_r0_2 = M2C_FIELD(obj, u8 *, 0xD0);
        if ((u32) temp_r0_2 > 0x20U) {
            return 0;
        }
        BuildSaveCodeWord(temp_r0_2, &sp0);
        if (IsSavedPlayerCodeValid(obj + 0xC0, &sp0) == 0) {
            return 0;
        }
        goto block_13;
    }
block_13:
    if ((ByteCompareN(obj + 0xC8, &data_020ea940, 4) != 0) && (IsValidTextChar(obj + 0xC8) == 0) && (IsValidTextChar(obj + 0xCC) == 0)) {
        return 0;
    }
    return 1;
}

/* Reset the four 0x100-byte save slots at `saveData`: mark the first three
 * erased, generate a local WFC profile and store its packed code in the first
 * two slots. The caller refreshes the slot checksums. */
s32 InitSaveSlotsWithWfcProfile(s32 saveData) { void FillU16(s32,s32,s32); void BuildWfcProfile(void *); M2C_UNK MI_CpuCopy8(M2C_UNK,M2C_UNK *,M2C_UNK); u8 profile[WFC_PROFILE_SIZE];s32 i;void *code;register u8 *slot;register u32 erased=255;FillU16(0,saveData,1024);i=0;do{slot=(u8 *)(saveData+((u32)i<<8));M2C_FIELD(slot,u8 *,SAVE_SLOT_STATUS_REL)=erased;i++;}while(i<3);BuildWfcProfile(profile);code=EncodeWfcProfileBlob(profile);i=0;do{MI_CpuCopy8((s32)code,(M2C_UNK *)(saveData+SAVE_SLOT_CODE),SAVE_SLOT_PROFILE_CODE_SIZE);i++;saveData+=SAVE_SLOT_SIZE;}while(i<2);return 0;}

#pragma opt_common_subs off
/* Erase save slot `slot` of the save data block at `saveData`: clear its
 * 0x100-byte image and mark it erased (SAVE_SLOT_STATUS 0xFF), so the slot
 * verification treats the slot as empty. */
void EraseSaveSlot(s32 saveData, s32 slot) {
    void FillU16(s32, s32, s32);

    FillU16(0, saveData + slot * SAVE_SLOT_SIZE, SAVE_SLOT_SIZE);
    M2C_FIELD(saveData + slot * SAVE_SLOT_SIZE, u8 *, SAVE_SLOT_STATUS_REL) = SAVE_SLOT_STATUS_ERASED;
}
#pragma opt_common_subs reset
