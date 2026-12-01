/* Split from main_02010C14.c; original range 0x02011060–0x02011244. */
#include "common.h"
#include "wfc.h"

/* One-time save-chip device setup: return when the device is already up, then mark
 * it ready, clear the transfer parameters, run the device task and ARM7 interface
 * setup (func_0200fc58), install the ROM transfer routine in the transfer command
 * block and the ARM7 shutdown FIFO handler (SystemFifo_Init). */
void SaveDevice_Init(void);

/* Block until the save-chip or card transfer in progress has finished (the void
 * alias of SaveDevice_WaitForTransfer used by StartCardArchiveRead). */
void SaveDevice_WaitForTransferDone2(void);

/* Return the ROM transfer routine the save-device command block runs: a void
 * handler that takes the command block (SaveDevice_TransferRom), stored as the
 * block's handler word. */
M2C_UNK *SaveDevice_GetTransferHandler(void);

/* ARM7 backup FIFO (tag 11) handler: the ARM7 has answered the command queued
 * to it, so clear the device's queued-command flag and wake the task of the
 * request being transferred.  Other tags and unsolicited messages are ignored. */
void SaveDevice_CommandReplyHandler(s32 tag, s32 message, s32 reply);

/* Save-device worker thread: keep waiting until a transfer signals the device's
 * asynchronous flag, then run the routine installed for it with the device state. */
void SaveDevice_ThreadMain(void);

/* Sends a packet over the device, retrying while the device reports "busy/again" (status 4). */
s32 func_02010d14(void *dev, s32 *packet, s32 retries);

/* One-time setup of the ARM7 system FIFO: initialise the PXI link, install
 * SystemFifoHandler on the system tag and clear the pre-shutdown callback. */
void SystemFifo_Init(void);

/* ARM7 system-FIFO (tag 14) handler: on the ARM7's shutdown request, run the
 * registered pre-shutdown callback and, unless it vetoes the shutdown, halt the
 * console; any other message halts the console directly. */
void SystemFifoHandler(s32 tag, s32 message);

/* Nonzero once the ARM7's shutdown request has been handled; card operations
 * check it to report a "shutting down" failure instead of proceeding. */
s32 System_IsShuttingDown(void);

/* Final shutdown path: stop all four DMA channels and, while the lid is
 * closed, wait for the display to come back up.  If that succeeded, notify the
 * ARM7 over the system FIFO, then halt the CPU. */
void ShutdownSystem(void);

/* Compare the save chip id `chipId` just read from the card with the id word the
 * firmware recorded at 0x027FF800 (or 0x027FFC00, selected by the flag at
 * 0x027FFC10): if they differ, tell the ARM7 to shut the system down. */
void SaveDevice_CheckChipId(s32 chipId);

/* Post `payload` to the ARM7 system FIFO (tag SYSTEM_FIFO_TAG), retrying after
 * waiting `loopCount` cycles until the ARM7 accepts it. */
void SendFifoMessageWait(M2C_UNK payload, M2C_UNK loopCount);

/* Set up the WFC command channel on the 0xF00-byte work buffer `work` for
 * `mode`, then clear the flag saying the firmware's connection data has been
 * read, so the new channel fetches it again.  Returns the setup result, 0 on
 * success. */
s32 WFC_InitCommandChannel(s32 work, s32 mode);

#pragma push
#pragma optimization_level 2
#pragma opt_strength_reduction off
#pragma scheduling off
s32 func_02011060(s32 arg0, s32 arg1, s32 arg2) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    void PXI_Init();
    s32 IsFifoMessageReady(s32, s32);
    void DC_InvalidateRange();
    void DmaFill();
    void WFC_ClearSharedFlag(void);
    void OS_InitMessageQueue();
    void DC_CleanRange();
    s32 OS_SendMessage();
    void SetFifoMessageHandler();
    void WFC_CommandHandler(u32, void *, u32);
    extern M2C_UNK gWfcChannelState;
    extern M2C_UNK gWfcFreeBufferQueue;
    extern M2C_UNK data_02130688;
    extern M2C_UNK data_02130700;
    void *p;
    s32 i;
 s32 j;
 s32 saved;
    u8 *buf;
    saved = OS_DisableInterrupts();
    if (M2C_FIELD(&gWfcChannelState, u16 *, 0) != 0) {
        OS_RestoreInterrupts(saved);
        return 3;
    }
    if (arg0 == 0) {
        OS_RestoreInterrupts(saved);
        return 6;
    }
    if ((u32)arg1 > 3) {
        OS_RestoreInterrupts(saved);
        return 6;
    }
    if (arg0 & 0x1f) {
        OS_RestoreInterrupts(saved);
        return 6;
    }
    PXI_Init();
    if (IsFifoMessageReady(10, 1) == 0) {
        OS_RestoreInterrupts(saved);
        return 4;
    }
    DC_InvalidateRange(arg0, arg2);
    DmaFill(arg1, arg0, 0, arg2);
    p = (void *)arg0;
    M2C_FIELD(&gWfcChannelState, void **, 4) = p;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0) = arg0 + 0x200;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 4) = M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0) + 0x300;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0xc) = M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 4) + 0x800;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0x10) = M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0xc) + 0x100;
    WFC_ClearSharedFlag();
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), u16 *, 0x14) = (u16)arg1;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), s32 *, 0x14c) = 0;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, 4), u16 *, 0x150) = 0;
    for (i = 0; i < 0x10; i++) {
        ((s32 *)((u8 *)M2C_FIELD(&gWfcChannelState, void **, 4) + 0xcc))[i] = 0;
        ((s32 *)((u8 *)M2C_FIELD(&gWfcChannelState, void **, 4) + 0x10c))[i] = 0;
    }
    OS_InitMessageQueue(&gWfcFreeBufferQueue, &data_02130688, 10);
    p = &data_02130700;
    buf = (u8 *)p;
    for (j = 0; j < 10; j++) {
        *(u16 *)(buf + j * 256) = 0x8000;
        DC_CleanRange(buf + j * 256, 2);
        OS_SendMessage(&gWfcFreeBufferQueue, buf + j * 256, 1);
    }
    SetFifoMessageHandler(10, WFC_CommandHandler);
    M2C_FIELD(&gWfcChannelState, u16 *, 0) = 1;
    OS_RestoreInterrupts(saved);
    return 0;
}
#pragma pop
/* Shut down the WFC command channel: the channel must be initialized and the
 * link must be in its idle state, otherwise return the not-ready result.  Then
 * acknowledge the ARM7's shared flag, remove the FIFO handler and drop the
 * channel's info block and ready flag. */
s32 WFC_ShutdownCommandChannel(void);

/* Store `value` as command `command`'s parameter in the WFC channel's info block. */
void WFC_SetChannelParam(s32 command, s32 value);

/* Take a free 0x100-byte command block from the channel's free queue: invalidate
 * its cached free bit and hand it out once the firmware has released it.  A block
 * the firmware is still using goes back to the queue and the caller gets NULL. */
u16 *WFC_AllocBuffer(void);

/* Posts a command and its `count` 32-bit arguments to the ARM7 firmware in one of
 * the channel's command blocks; the arguments follow `count` in the varargs list.
 * The block goes back to the free pool once the FIFO has taken it. */
s32 WFC_SendCommand(u16 command, u16 argCount, ...);

/* Send a raw command packet of `length` bytes through the command channel: take a
 * free command block, copy the packet into it, clean its cache range, post it to
 * the firmware over the command FIFO and give the block back to the free queue.
 * Returns WFC_CMD_OK once posted, WFC_CMD_NO_BUFFER if no block was free or the
 * FIFO refused the message. */
s32 WFC_SendCommandPacket(void *packet,s32 length);

/* The WFC command channel's info block: the work-area buffer pointers, the
 * link state object and the per-channel callbacks (WFC_CMD_INFO_*). */
void *WFC_GetInfoBlock(void);

/* Whether the WFC command channel can take commands: returns 0 once the channel
 * is initialized, or WFC_CMD_NOT_READY while it is not. */
s32 WFC_CheckReady(void);

/* Whether the WFC command channel is open: 0 once the link has left its initial
 * states, otherwise the not-ready result (3).  Flushes the firmware-written link
 * state out of the data cache before reading it. */
s32 WFC_CheckChannelOpen(void);

/* Verify the WFC command channel is ready and that the link's current state is
 * one of the `expectedCount` states passed as variable arguments.  Returns 0
 * when one matches, otherwise the channel-not-ready result (3). */
s32 WFC_CheckChannelState(s32 expectedCount, ...);

/* WFC command-channel FIFO handler: the ARM7 firmware posts a command packet,
 * and this dispatches it to the general event callback, the per-channel
 * callbacks and the connection-status path, rebuilding the connection event
 * packet (gWfcChannelState + WFC_CMD_STATE_EVENT) those callbacks read. */
void WFC_CommandHandler(u32 fifoTag, void *packet, u32 error);

/* Clear the WFC command channel's handshake flag in the ARM7 shared work area once
 * the ARM9 has handled a packet. */
void WFC_ClearSharedFlag(void);

/* The WFC command channel's link state object (the channel info block's
 * WFC_INFO_LINK pointer, whose first u16 is the link state), or 0 while the
 * channel is not initialized. */
s32 WFC_GetLinkObject(void);

/* The local player's aid in the WFC command channel's info block, 0 when the
 * channel is not open.  Read under a critical section. */
s32 WFC_GetLocalPlayerIndex(void);

/* The aid mask of the players currently connected to the WFC command channel,
 * low 16 bits only (the packet format stores it as a u16); 0 when the channel
 * is not open.  Read under a critical section. */
u16 WFC_GetConnectedAidMask(void);

/* The bitmask of the WFC peers currently connected (one bit per player aid),
 * read from the firmware's connection-data block; 0 when the channel is down. */
s32 WFC_GetConnectedPeerMask(void);

/* Install `handler` as the WFC command channel's general event callback, with
 * interrupts disabled: when the channel is not initialised return its not-ready
 * code without installing anything, otherwise store the callback and return 0. */
s32 WFC_SetGeneralHandler(s32 handler);

/* Registers a callback and passes it some data under critical section. */
s32 WFC_SetChannelHandler(s32 arg0, void (*callback)(void *), s32 arg2);

/* Copy the firmware's filled connection-data block (WFC_CMD_INFO_DATA) into the
 * caller's reply buffer.  Returns the channel's not-ready result (3), the
 * bad-parameter result (6) when the buffer is NULL, or 0 once it has been copied. */
s32 WFC_GetConnectionData(s32 reply);

/* Smallest multiboot packet tag the link accepts right now: 0 while the channel
 * is not in state 7 or 8 or the link is being torn down, otherwise the link's
 * send sequence (link + 0x3C) rounded up to a multiple of 32. */
s32 MultiBoot_GetMinSendTag(void);

