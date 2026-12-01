/* Split from main_02010C14.c; original range 0x02010C14–0x02011060. */
#include "common.h"
#include "wfc.h"

/* One-time save-chip device setup: return when the device is already up, then mark
 * it ready, clear the transfer parameters, run the device task and ARM7 interface
 * setup (func_0200fc58), install the ROM transfer routine in the transfer command
 * block and the ARM7 shutdown FIFO handler (SystemFifo_Init). */
void SaveDevice_Init(void) {
    extern u8 gSaveDeviceState[], data_02130400[];
    M2C_UNK *SaveDevice_GetTransferHandler(void);
    void func_0200fc58();
    void SystemFifo_Init();
    u8 *p = gSaveDeviceState;
    u8 *q;
    s32 zero, minus, one;
    if (M2C_FIELD(p, s32 *, SAVE_DEVICE_FLAGS)) return;
    q = data_02130400;
    zero = 0;
    minus = zero - 1;
    one = 1;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_FLAGS) = one;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_LENGTH) = zero;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_DEST) = zero;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_ADDRESS) = zero;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_DMA_CHANNEL) = minus;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_CALLBACK) = zero;
    M2C_FIELD(p, s32 *, SAVE_DEVICE_CALLBACK_ARG) = zero;
    M2C_FIELD(q, s32 *, 0) = zero;
    func_0200fc58();
    M2C_FIELD(data_02130400, s32 *, 0x20) = (s32)SaveDevice_GetTransferHandler(); /* the transfer command block's handler */
    SystemFifo_Init();
}

/* Block until the save-chip or card transfer in progress has finished (the void
 * alias of SaveDevice_WaitForTransfer used by StartCardArchiveRead). */
void SaveDevice_WaitForTransferDone2(void) {
    s32 SaveDevice_WaitForTransfer(void);
    SaveDevice_WaitForTransfer();
}

/* Return the ROM transfer routine the save-device command block runs: a void
 * handler that takes the command block (SaveDevice_TransferRom), stored as the
 * block's handler word. */
M2C_UNK *SaveDevice_GetTransferHandler(void) {
    extern void SaveDevice_TransferRom(void *);
    return (M2C_UNK *)SaveDevice_TransferRom;
}

/* ARM7 backup FIFO (tag 11) handler: the ARM7 has answered the command queued
 * to it, so clear the device's queued-command flag and wake the task of the
 * request being transferred.  Other tags and unsolicited messages are ignored. */
void SaveDevice_CommandReplyHandler(s32 tag, s32 message, s32 reply) {
    extern u8 gSaveDeviceState[];
    void TaskWake(s32);
    s32 task;

    if (tag != 11) return;
    if (!reply) return;
    task = M2C_FIELD(gSaveDeviceState, s32 *, SAVE_DEVICE_REQUEST_TASK);
    M2C_FIELD(gSaveDeviceState, s32 *, SAVE_DEVICE_FLAGS) &= ~SAVE_DEVICE_FLAG_COMMAND;
    TaskWake(task);
}

/* Save-device worker thread: keep waiting until a transfer signals the device's
 * asynchronous flag, then run the routine installed for it with the device state. */
void SaveDevice_ThreadMain(void) {
    extern u8 gSaveDeviceState[];
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    void OS_SleepThread(s32);
    s32 zero = 0;
    u8 *device = gSaveDeviceState;
    s32 saved;
    for (;;) {
        saved = OS_DisableInterrupts();
        while (!(M2C_FIELD(device, s32 *, SAVE_DEVICE_FLAGS) & SAVE_DEVICE_FLAG_ASYNC)) OS_SleepThread(zero);
        OS_RestoreInterrupts(saved);
        M2C_FIELD(device, void (**)(void *), SAVE_DEVICE_TASK_ROUTINE)(device);
    }
}

/* Sends a packet over the device, retrying while the device reports "busy/again" (status 4). */
s32 func_02010d14(void *dev, s32 *packet, s32 retries) {
void OS_SleepThread(s32);
void DC_FlushRange(s32 *, s32);
void DC_InvalidateRange(s32 *, s32);
void DC_Sync(void);
void WaitCycles(s32);
s32 IsFifoMessageReady(s32, s32);
s32 SendFifoMessage(s32, s32, s32);
s32 OS_DisableInterrupts(void);
M2C_UNK OS_RestoreInterrupts(s32);
s32 count;
s32 *pkt;
s32 status;
s32 savedIrq;
count = retries;
if (!(M2C_FIELD(dev, volatile s32 *, 0x114) & 2)) {
M2C_FIELD(dev, volatile s32 *, 0x114) = M2C_FIELD(dev, volatile s32 *, 0x114) | 2;
if (IsFifoMessageReady(11, 1) == 0) {
do { WaitCycles(100); } while (IsFifoMessageReady(11, 1) == 0);
}
func_02010d14(dev, 0, 1);
}
DC_FlushRange(M2C_FIELD(dev, s32 **, 0), 96);
DC_Sync();
again:
M2C_FIELD(dev, s32 **, 4) = packet;
M2C_FIELD(dev, volatile s32 *, 0x114) = M2C_FIELD(dev, volatile s32 *, 0x114) | 32;
do { } while (SendFifoMessage(11, (s32)packet, 1) < 0);
if (!packet) {
pkt = M2C_FIELD(dev, s32 **, 0);
do { } while (SendFifoMessage(11, (s32)pkt, 1) < 0);
}
savedIrq = OS_DisableInterrupts();
while (M2C_FIELD(dev, volatile s32 *, 0x114) & 32) OS_SleepThread(0);
OS_RestoreInterrupts(savedIrq);
DC_InvalidateRange(M2C_FIELD(dev, s32 **, 0), 96);
status = *M2C_FIELD(dev, s32 **, 0);
if (status == 4 && --count > 0) goto again;
if (status == 0) return 1;
return 0;
}

/* One-time setup of the ARM7 system FIFO: initialise the PXI link, install
 * SystemFifoHandler on the system tag and clear the pre-shutdown callback. */
void SystemFifo_Init(void) {
    void PXI_Init(void);
    void SetFifoMessageHandler(s32, void (*)(s32, s32));
    void SystemFifoHandler(s32, s32);
    extern M2C_UNK gSystemShutdownState;

    PXI_Init();
    SetFifoMessageHandler(SYSTEM_FIFO_TAG, SystemFifoHandler);
    M2C_FIELD(&gSystemShutdownState, s32 *, SYSTEM_SHUTDOWN_CALLBACK) = 0;
}

/* ARM7 system-FIFO (tag 14) handler: on the ARM7's shutdown request, run the
 * registered pre-shutdown callback and, unless it vetoes the shutdown, halt the
 * console; any other message halts the console directly. */
void SystemFifoHandler(s32 tag, s32 message) { void ShutdownSystem(void); void SystemHalt(void); extern M2C_UNK gSystemShutdownState; s32 proceed;
if((message&63)==SYSTEM_CMD_SHUTDOWN) {if(M2C_FIELD(&gSystemShutdownState,s32 *,SYSTEM_SHUTDOWN_STARTED))return;proceed=1;M2C_FIELD(&gSystemShutdownState,s32 *,SYSTEM_SHUTDOWN_STARTED)=proceed;
if(M2C_FIELD(&gSystemShutdownState,s32 (**)(),SYSTEM_SHUTDOWN_CALLBACK))proceed=M2C_FIELD(&gSystemShutdownState,s32 (**)(),SYSTEM_SHUTDOWN_CALLBACK)();
if(!proceed)return;
ShutdownSystem();return;}SystemHalt();
}

/* Nonzero once the ARM7's shutdown request has been handled; card operations
 * check it to report a "shutting down" failure instead of proceeding. */
s32 System_IsShuttingDown(void) {
    extern s32 gSystemShutdownState;
    return gSystemShutdownState;
}

/* Final shutdown path: stop all four DMA channels and, while the lid is
 * closed, wait for the display to come back up.  If that succeeded, notify the
 * ARM7 over the system FIFO, then halt the CPU. */
void ShutdownSystem(void) {
void DmaStopChannel(s32); s32 WakeDisplayWait(void); void WaitCycles(s32); void SendFifoMessageWait(M2C_UNK,M2C_UNK); void SystemHalt(void);
s32 canNotify=1; s32 result;
DmaStopChannel(0);DmaStopChannel(1);DmaStopChannel(2);DmaStopChannel(3);
if((*(u16 *)SHARED_LID_WORD & SHARED_LID_CLOSED)>>15) {
result=WakeDisplayWait();while(result==4){WaitCycles(DISPLAY_WAKE_RETRY_CYCLES);result=WakeDisplayWait();}
if(result==0)canNotify=0;
}
if(canNotify)SendFifoMessageWait(1,1);
SystemHalt();
}

/* Compare the save chip id `chipId` just read from the card with the id word the
 * firmware recorded at 0x027FF800 (or 0x027FFC00, selected by the flag at
 * 0x027FFC10): if they differ, tell the ARM7 to shut the system down. */
void SaveDevice_CheckChipId(s32 chipId) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    volatile s32 recorded;
    s32 *record;
    s32 saved;
    if (*(u16 *)0x027FFC10 == 0) record = (s32 *)0x027FF800; else record = (s32 *)0x027FFC00;
    recorded = *record;
    if (chipId == recorded) return;
    saved = OS_DisableInterrupts();
    ((void (*)(s32, s32, s32))SystemFifoHandler)(14, 17, 0);
    OS_RestoreInterrupts(saved);
}

/* Post `payload` to the ARM7 system FIFO (tag SYSTEM_FIFO_TAG), retrying after
 * waiting `loopCount` cycles until the ARM7 accepts it. */
void SendFifoMessageWait(M2C_UNK payload, M2C_UNK loopCount) {
    M2C_UNK WaitByLoop(M2C_UNK);
    s32 SendFifoMessage(M2C_UNK, M2C_UNK, M2C_UNK);
    if (SendFifoMessage(SYSTEM_FIFO_TAG, payload, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(loopCount);
    } while (SendFifoMessage(SYSTEM_FIFO_TAG, payload, 0) != 0);
}

/* Set up the WFC command channel on the 0xF00-byte work buffer `work` for
 * `mode`, then clear the flag saying the firmware's connection data has been
 * read, so the new channel fetches it again.  Returns the setup result, 0 on
 * success. */
s32 WFC_InitCommandChannel(s32 work, s32 mode) {
    s32 func_02011060(s32, s32, s32);
    extern M2C_UNK gWfcChannelState;
    s32 result = func_02011060(work, mode, 0xF00);

    if (result != 0) return result;
    M2C_FIELD(M2C_FIELD(&gWfcChannelState, void **, WFC_CMD_STATE_INFO), u16 *, WFC_CMD_INFO_DATA_CACHED) = 0;
    return result;
}

#pragma push
#pragma optimization_level 2
#pragma opt_strength_reduction off
#pragma scheduling off
s32 func_02011060(s32 arg0, s32 arg1, s32 arg2);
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

