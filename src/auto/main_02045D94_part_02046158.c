/* Split from main_02045D94.c; original range 0x02046158–0x02046654. */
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
s32 FifoTransferCommand(s32 arg0,s32 arg1,s32 arg2,s32 arg3){
M2C_UNK DC_InvalidateRange(M2C_UNK,...);
u64 GetSystemTick(void);
u64 _ll_udiv(u64,u64);
s32 SendFifoMessage(s32,u32,s32);
extern M2C_UNK gFifoBlockTransfer;
extern u8 data_0213db60[];
volatile u32 a6;
u32 c2,c1,c0,b3,b2,b1,b0,a5,a4,a3,a2,a1,a0;
u64 start;
u32 elapsedLo,elapsedHi;
s32 state;
u64 elapsed,scale;
u32 shared = (u32)data_0213db60;
u32 top1 = (u32)arg1 >> 16;
u32 shifted = shared << 8;
u32 top3 = (u32)arg3 >> 16;
u32 statusBase = 0x1020000;
u32 packetBase = 0x2002200;
u32 endBase = 0x3002100;
c2=(shifted&0xff00)|0x20000;
a1=0x10000|(u16)arg1;
a5=(statusBase+0x30000)|(u16)arg3;
b3=0x1040000|(u16)arg3;
c0=packetBase|(shared>>24);
c2|=0x1000000;
a0=(packetBase+0x100)|(top1&255);
b1=0x20000|arg2;
b2=0x30000|top3;
a4=0x40000|top3;
state=0;
a6=endBase-0x100;
a2=0x20000|((u32)arg2>>16);
c1=0x10000|(shifted>>16);
b0=(packetBase+0x300)|(top1&255);
a3=0x30000|(u16)arg2;
for(;;){
if(state==0){
M2C_FIELD(&gFifoBlockTransfer,s32*,4)=0;
switch(arg0){
case 1:
if(SendFifoMessage(4,a0,0)<0){state=0;break;}
if(SendFifoMessage(4,a1,0)<0){state=0;break;}
if(SendFifoMessage(4,a2,0)<0){state=0;break;}
if(SendFifoMessage(4,a3,0)<0){state=0;break;}
if(SendFifoMessage(4,a4,0)<0){state=0;break;}
if(SendFifoMessage(4,a5,0)<0)state=0;else state=1;break;
case 2:if(SendFifoMessage(4,a6,0)<0)state=0;else state=1;break;
case 3:
if(SendFifoMessage(4,b0,0)<0){state=0;goto timer;}
if(SendFifoMessage(4,a1,0)<0){state=0;goto timer;}
if(SendFifoMessage(4,b1,0)<0){state=0;goto timer;}
if(SendFifoMessage(4,b2,0)<0){state=0;goto timer;}
if(SendFifoMessage(4,b3,0)<0)state=0;else state=1;
timer:start=GetSystemTick();break;
case 4:case 5:
if(SendFifoMessage(4,c0,0)<0){state=0;break;}
if(SendFifoMessage(4,c1,0)<0){state=0;break;}
if(SendFifoMessage(4,c2,0)<0)state=0;else state=1;break;
case 6:if(SendFifoMessage(4,endBase+0xc00,0)<0)state=0;else state=1;break;
case 7:if(SendFifoMessage(4,endBase,0)<0)state=0;else state=1;break;
}
}else if(M2C_FIELD(&gFifoBlockTransfer,s32*,4)==1){
state=0;
if(M2C_FIELD(&gFifoBlockTransfer,u16*,0))goto fail;
switch(arg0){
case 1:return 1;
case 2:arg0=4;break;
case 3:arg0=5;break;
case 4:case 5:
DC_InvalidateRange((s32)data_0213db60,1);
if(arg0==4){
if(data_0213db60[0]&2)arg0=3;else return state;
}else{
if(!(data_0213db60[0]&1))return 1;
if(data_0213db60[0]&32)goto delay;
elapsed=GetSystemTick()-start;
scale=(u64)(u32)64;
if(_ll_udiv(elapsed*scale,0x82ea)>4000) arg0=6;
continue;
delay:WaitByLoop(0x4000);
}
break;
case 6:return state;
case 7:return 1;
}
}
}
fail:return state;
}
#pragma opt_propagation reset
s32 FifoReadBlock(s32 arg0,s32 arg1,M2C_UNK arg2) {
M2C_UNK DC_InvalidateRange(M2C_UNK,...); s32 IsFifoMessageReady(s32,s32); M2C_UNK SetFifoMessageHandler(s32,M2C_UNK *); s32 FifoTransferCommand(s32,s32,s32,s32); M2C_UNK WaitByLoop(s32); extern M2C_UNK FifoBlockReplyHandler;
register u16 len;
DC_InvalidateRange(arg2); do {}while(!IsFifoMessageReady(4,1));SetFifoMessageHandler(4,&FifoBlockReplyHandler);
len=(u16)arg1;
loop: if(FifoTransferCommand(1,arg0,len,arg2)!=1) {WaitByLoop(0x40000);goto loop;}DC_InvalidateRange(arg2,arg1);return 1; }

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
