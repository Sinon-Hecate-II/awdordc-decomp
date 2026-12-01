/* Split from main_02045D94.c; original range 0x02046884–0x02046B8C. */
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

s32 VerifySaveBlock(void *arg0) {
    void EraseSaveSlot(s32, s32);
    void FillU16(s32, s32, s32);
    s32 MI_CpuCopy8(M2C_UNK, M2C_UNK *, M2C_UNK);

    s32 stk[4];
    void *r8 = arg0;
    u8 *r6;
    u8 *r7;
    s32 r5;
    s32 r4 = 0;
    s32 r10 = 1;
    s32 tmp;

    MI_CpuFill8(r8, 0, 0x700);
    if (FifoReadSaveHeader(r8) == 0) {
        return 0xffffd8ef;
    }
    BuildCrc16Table((u8 *)r8 + 0x500, 0xA001);
    if (FifoReadSaveSlots(r8) == 0) {
        return 0xffffd8ef;
    }

    MI_CpuFill8(stk, 0, 16);

    r6 = (u8 *)r8;
    r7 = (u8 *)r8;
    r5 = 0;
    while (r5 < 3) {
        tmp = Crc16Block((u8 *)r8 + 0x500, r6, 0xFE);
        {
            s32 v = *(u16 *)((u8 *)r8 + (r5 << 8) + 0xFE);
            if (tmp == v) {
                if (func_02046b8c(r7) != 0) {
                    stk[r5] = r10;
                }
            }
        }
        r5++;
        r6 += 0x100;
        r7 += 0x100;
    }

    tmp = Crc16Block((u8 *)r8 + 0x500, (u8 *)r8 + 0x300, 0xFE);
    {
        s32 v = *(u16 *)((u8 *)r8 + 0x300 + 0xFE);
        if (tmp == v) {
            stk[3] = 1;
        }
    }

    if (stk[0] && stk[1] && stk[2] && stk[3]) {
        func_02045ffc((u8 *)r8 + 0xF0);
        return 0;
    }

    if (stk[0] == 0 && stk[1] == 0 && stk[2] == 0 && stk[3] == 0) {
        InitSaveSlotsWithWfcProfile((s32)r8);
        if (FifoUploadVerifiedBlocks((u8 *)r8) == 0) {
            return 0xffffd8f0;
        }
        return 0;
    }

    if (!(stk[0] == 0 && stk[1] == 0)) {
        goto Lc98;
    }
    if (stk[2] == 0 && stk[3] == 0) {
        InitSaveSlotsWithWfcProfile((s32)r8);
        if (FifoUploadVerifiedBlocks((u8 *)r8) == 0) {
            return 0xffffd8f0;
        }
        return 0;
    }

 Lc98:
    if (stk[0] == 0 && stk[1] == 0) {
        InitSaveSlotsWithWfcProfile((s32)r8);
        if (FifoUploadVerifiedBlocks((u8 *)r8) != 0) {
            return 0xffffd8ed;
        }
        return 0xffffd8f0;
    }

    if (stk[0] == 0) {
        EraseSaveSlot((s32)r8, 0);
        MI_CpuCopy8((u8 *)r8 + 0x1F0, (u8 *)r8 + 0xF0, 0xE);
        {
            u8 b = *((u8 *)r8 + 0x1EF);
            *((u8 *)r8 + 0xEF) = b;
        }
    } else {
        if (stk[1] == 0) {
            EraseSaveSlot((s32)r8, 1);
            MI_CpuCopy8((u8 *)r8 + 0xF0, (u8 *)r8 + 0x1F0, 0xE);
            {
                u8 b = *((u8 *)r8 + 0xEF);
                *((u8 *)r8 + 0x1EF) = b;
            }
        }
    }
    func_02045ffc((u8 *)r8 + 0xF0);
    if (stk[2] == 0) {
        EraseSaveSlot((s32)r8, 2);
    }
    if (stk[3] == 0) {
        FillU16((s32)((u8 *)r8 + 0x300), 0, 0x100);
    }

    {
        s32 r5b = 0;
        while (r5b < 3) {
            if (stk[r5b] == 0) {
                u8 b = *((u8 *)r8 + 0xEF);
                if ((b & (1 << r5b)) != 0) {
                    u8 nb = (u8)(b & ~(1 << r5b));
                    *((u8 *)r8 + 0xEF) = nb;
                    *((u8 *)r8 + 0x1EF) = (u8)(nb & 0xFF);
                    r4 = 1;
                }
            }
            r5b++;
        }
    }

    if (FifoUploadVerifiedBlocks((u8 *)r8) == 0) {
        return 0xffffd8f0;
    }
    if (r4 != 0) {
        return 0xffffd8ee;
    }
    return 0;
}

/* Validate an object's slots and resource references; returns 0 on failure. */
s32 func_02046b8c(void *obj);

/* Reset the four 0x100-byte save slots at `saveData`: mark the first three
 * erased, generate a local WFC profile and store its packed code in the first
 * two slots. The caller refreshes the slot checksums. */
s32 InitSaveSlotsWithWfcProfile(s32 saveData);

#pragma opt_common_subs off
/* Erase save slot `slot` of the save data block at `saveData`: clear its
 * 0x100-byte image and mark it erased (SAVE_SLOT_STATUS 0xFF), so the slot
 * verification treats the slot as empty. */
void EraseSaveSlot(s32 saveData, s32 slot);
#pragma opt_common_subs reset
