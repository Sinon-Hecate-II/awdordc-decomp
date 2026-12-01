/* Split from main_02045D94.c; original range 0x02045E70–0x02046158. */
#include "common.h"
#include "wfc.h"

s32 FifoUploadWfcProfile(void *arg0,u8 *a);

/* Read the 32-byte save header from the ARM7 into `header`, then point the block
 * transfer at the save area: the header's first word gives its address in
 * 8-byte units, biased down by 1024 bytes. */
s32 FifoReadSaveHeader(u16 *header) {
    extern M2C_UNK gFifoBlockTransfer;

    if (!FifoReadBlock(32, 32, (s32)header)) return 0;
    M2C_FIELD(&gFifoBlockTransfer, s32 *, FIFO_XFER_ADDRESS) = (*header << 3) - 1024;
    return 1;
}

/* Read the two save slots (0x400 bytes) from the block-transfer address in the
 * ARM7's save area into saveData. */
s32 FifoReadSaveSlots(void *saveData) {
    extern M2C_UNK gFifoBlockTransfer;

    if (FifoReadBlock(M2C_FIELD(&gFifoBlockTransfer, s32 *, FIFO_XFER_ADDRESS), 0x400, saveData) != 0) {
        return 1;
    }
    return 0;
}

/* Upload the 0x100-byte blocks of `data` selected by `blocks` (one entry per
 * block), one after the other: copy each block to the ARM7 transfer address and
 * read it back into `readback` until it verifies, then advance to the next
 * block.  Returns whether the transfer could be finished. */
s32 FifoUploadSelectedBlocks(s32 data,s32 *blocks,s32 readback) { void FifoWriteBlock(s32,s32,s32); extern M2C_UNK gFifoBlockTransfer; register s32 block=data; register s32 i=0; register s32 address=M2C_FIELD(&gFifoBlockTransfer,s32 *,FIFO_XFER_ADDRESS); do {if(blocks[i]) {do {FifoWriteBlock(address,FIFO_BLOCK_SIZE,block);}while(!FifoVerifyBlock(block,address,FIFO_BLOCK_SIZE,readback));} i++;block+=FIFO_BLOCK_SIZE;address+=FIFO_BLOCK_SIZE;}while(i<FIFO_BLOCK_COUNT);return FifoFinishTransfer()!=0; }

#pragma opt_strength_reduction off
/* Upload the four 256-byte blocks of `data` over the FIFO, one after the other:
 * checksum each block into its last two bytes, copy it to the transfer address
 * and read it back until it verifies, then advance to the next block. Returns
 * whether the transfer could be finished. */
s32 FifoUploadVerifiedBlocks(u8 *data) {
    u16 Crc16Block(void *,void *,s32); void FifoWriteBlock(s32,s32,s32); extern M2C_UNK gFifoBlockTransfer;
    register u8 *block = data;
    register s32 i = 0;
    register s32 address = M2C_FIELD(&gFifoBlockTransfer, s32 *, FIFO_XFER_ADDRESS);

    do {
        *(u16 *)(data + (i << 8) + 254) = Crc16Block(data + 0x500, block, 254);
        do {
            FifoWriteBlock(address, 256, (s32)block);
        } while (!FifoVerifyBlock((s32)block, address, 256, (s32)(data + 0x400)));
        i++;
        block += 256;
        address += 256;
    } while (i < 4);
    return FifoFinishTransfer() != 0;
}
#pragma opt_strength_reduction reset
/* Copy the packed 14-byte WFC profile blob `blob` (a save slot's profile area)
 * into the global packed blob gWfcProfileCode. */
void func_02045ffc(M2C_UNK blob) { M2C_UNK MI_CpuCopy8(M2C_UNK,M2C_UNK *,M2C_UNK); extern M2C_UNK gWfcProfileCode; MI_CpuCopy8(blob,&gWfcProfileCode,14); }

/* Count the set bits of the four bytes at `bytes` (a player code's bit count,
 * used as the WFC code mask's width). */
u8 CountSetBits(u8 *bytes) {
    s32 count, i, j, byte;

    i = 0;
    count = 0;
    do {
        byte = bytes[i];
        j = 0;
        do {
            if ((byte >> j) & 1) count++;
            j++;
        } while (j < 8);
        i++;
    } while (i < 4);
    return count;
}

#pragma opt_common_subs off
/* Build the 4-byte dotted verification code of a save slot out of the slot's
 * code bit count (SAVE_CODE_BITS): the top `bitCount` bits are set, stored most
 * significant byte first. */
void BuildSaveCodeWord(u8 bitCount, M2C_UNK *code) {
    u8 *dst = (u8 *)code;
    u32 bits;
    s32 i, shift;
    bits = ~0U ^ (~0U >> bitCount);
    for (i = 0, shift = 0; i < 4; i++, shift += 8) {
        dst[i] = (u8)(bits >> (24 - shift));
    }
}
#pragma opt_common_subs reset
/* Whether the SAVE_MAP_NAME_SIZE-byte map name the save slot image holds at
 * `text` has any text in it (any nonzero byte). */
s32 IsSaveMapNamePresent(void *text) {
    u8 *p = text;
    s32 i = 0;
    do {
        if (p[i]) return 1;
        i++;
    } while (i < SAVE_MAP_NAME_SIZE);
    return 0;
}

/* Whether a saved slot's 4-byte player code word is consistent with the slot's
 * stored code word: the player code's first byte must be a valid text character,
 * the pair must not be the empty sentinel 0xFFFFFFFE, and the player code must
 * have a set bit the stored word does not. */
s32 IsSavedPlayerCodeValid(M2C_UNK playerCode, M2C_UNK slotCode) {
    M2C_UNK MI_CpuCopy8(M2C_UNK, s32 *, M2C_UNK);
    s32 IsValidTextChar(u8 *);
    s32 playerWord;
    s32 codeWord;

    if (IsValidTextChar((u8 *)playerCode) == 0) {
        return 0;
    }
    MI_CpuCopy8(playerCode, &playerWord, 4);
    MI_CpuCopy8(slotCode, &codeWord, 4);
    if ((playerWord | codeWord) == -2) {
        return 0;
    }
    if (playerWord & ~codeWord) {
        return 1;
    }
    return 0;
}

/* Whether the byte at `text` is a valid text character: 1..0xDF, excluding the
 * 0x7F erase character. */
s32 IsValidTextChar(u8 *text) {
    u8 value;

    value = *text;
    if (value == 0x7F) {
        return 0;
    }
    if ((u32) value < 1U) {
        return 0;
    }
    if ((u32) value <= 0xDFU) {
        return 1;
    }
    return 0;
}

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
