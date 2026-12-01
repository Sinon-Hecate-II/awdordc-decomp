/* Split from main_02006F14.c; original range 0x020073D0–0x02007508. */
#include "common.h"
#include "dma.h"
#include "gx.h"
extern u32 data_0212dfbc[2];

/* The console's user profile, filled by GetSystemUserProfile from the firmware's
 * personal data: language and favourite colour, birthday, nickname and greeting. */
typedef struct SystemUserProfile {
    u8  language;      /* +0x00 firmware settings bits 0..2 */
    u8  favoriteColor; /* +0x01 firmware byte 2, bits 0..3 */
    u8  birthdayMonth; /* +0x02 firmware byte 3 */
    u8  birthdayDay;   /* +0x03 firmware byte 4 */
    u16 name[10];      /* +0x04 nickname, nameLength characters */
    u16 unknown18;     /* +0x18 zeroed */
    u16 nameLength;    /* +0x1A nickname length in characters */
    u16 message[26];   /* +0x1C greeting message, messageLength characters */
    u16 unknown50;     /* +0x50 zeroed */
    u16 messageLength; /* +0x52 greeting length in characters */
} SystemUserProfile;

/* Starts the system tick: TIMER0 is reset and left free-running with its
 * overflow interrupt enabled, whose handler (SystemTickOverflowHandler) extends
 * the 16-bit counter to the 64-bit tick SystemTickState.overflows holds. */
void InitSystemTick(void);

/* The system tick's state word: nonzero once TIMER0 has been set up (its low bit
 * is SYSTEM_TICK_INITIALIZED). */
u16 IsSystemTickInitialized(void);

#pragma opt_propagation off
void SystemTickOverflowHandler(void);
#pragma opt_propagation reset
/* The system tick: TIMER0's free-running 16-bit counter extended to 64 bits by
 * counting its overflows.  The counter is read first, then the overflow count;
 * when TIMER0's overflow interrupt is pending and the counter had not yet
 * wrapped (its top bit is clear), one overflow is added for the wrap that just
 * happened.  Interrupts are held off around the read so the pair stays
 * consistent. */
u64 GetSystemTick(void);

/* Returns the current value of the free-running TIMER0 counter (started by
 * InitSystemTick); callers use it as a coarse tick and entropy source. */
u16 GetTimer0Counter(void);

#pragma opt_if_conversion off
void ArmTimerCountdown(void *arg0);
#pragma opt_if_conversion reset
/* Set up the OS timer queue once: mark it ready, enable the TIMER1 interrupt
 * that drives it, clear the head and tail, and leave the TIMER1 IRQ masked
 * until an armed timer re-enables it. */
void InitTimerQueue(void);

/* Nonzero once the OS timer queue has been set up (InitTimerQueue). */
u16 IsTimerQueueInitialized(void);

/* Reset a timer node to the idle state before it is scheduled: clear its callback
 * and the second word of its header (+0x08). */
void InitTimer(void *timer);

#pragma opt_if-conversion off
/* Insert an OS timer into gTimerQueue, sorted by its u64 deadline: a one-shot
 * timer is due at `due`, a repeating one is advanced from its last fire tick by
 * whole periods until it is due again.  The timer is linked before the first
 * node that is due later, or at the tail, and the hardware countdown is re-armed
 * when it becomes the earliest. */
void InsertTimer(void *timer, u64 due);
/* Arm an OS timer node and queue it: clear its repeat period (a one-shot), store
 * its callback and argument, then insert it into the deadline-sorted timer queue
 * to fire `delay` ticks from now.  Halts when the node is NULL or already armed. */
void ScheduleTimer(void *node, u64 delay, s32 callback, volatile s32 arg);
#pragma opt_common_subs reset
/* Take a timer off the OS timer queue: unlink it from the deadline-sorted list
 * (+0x14 links toward the head, +0x18 toward the tail), re-arm the hardware
 * countdown for the new head, then mark it unscheduled by clearing its callback
 * and repeat period. */
void CancelTimer(void *arg0);

#pragma interworking on
s32 TimerInterruptPreserveR0(s32 arg0);
#pragma scheduling on
/* TIMER1 interrupt body (reached through TimerInterruptPreserveR0).  It stops the
 * countdown, signals the OS timer event and walks the deadline-sorted timer
 * queue from the head: when the earliest timer is not due yet it just re-arms
 * the hardware for it, otherwise it unlinks that timer, runs its callback (a
 * one-shot is marked idle first), re-queues it when it repeats, and finally
 * re-arms the countdown for the new head. */
void TimerInterruptHandler(void) {
    M2C_UNK OS_DisableIrqMask(M2C_UNK);
    u64 GetSystemTick(void);
    void ArmTimerCountdown(void *);
    void InsertTimer(void *, u64);
    extern u16 gTimerQueue;
    extern M2C_UNK gOsArea;

    void *timer;
    void *next;
    u64 now;
    u64 deadline;
    u64 period;
    u32 callback;
    u32 arg;

    *(volatile u16 *)REG_TM1CNT = 0;
    OS_DisableIrqMask(IRQ_TIMER1);
    M2C_FIELD(&gOsArea, u32 *, OS_AREA_EVENT_FLAGS) |= OS_EVENT_TIMER1;

    now = GetSystemTick();

    timer = M2C_FIELD(&gTimerQueue, void **, TIMER_QUEUE_HEAD);
    if (timer == 0) return;

    deadline = M2C_FIELD(timer, u64 *, TIMER_NODE_DEADLINE);
    if (now < deadline) {
        ArmTimerCountdown(timer);
        return;
    }

    next = M2C_FIELD(timer, void **, TIMER_NODE_NEXT);
    M2C_FIELD(&gTimerQueue, void **, TIMER_QUEUE_HEAD) = next;
    if (next == 0) {
        M2C_FIELD(&gTimerQueue, u32 *, TIMER_QUEUE_TAIL) = 0;
    } else {
        M2C_FIELD(next, u32 *, TIMER_NODE_PREV) = 0;
    }

    period = M2C_FIELD(timer, u64 *, TIMER_NODE_PERIOD);
    callback = M2C_FIELD(timer, u32 *, TIMER_NODE_CALLBACK);
    if (period == 0) {
        M2C_FIELD(timer, u32 *, TIMER_NODE_CALLBACK) = 0;
    }

    if (callback != 0) {
        arg = M2C_FIELD(timer, u32 *, TIMER_NODE_ARG);
        ((void (*)(u32))callback)(arg);
    }

    period = M2C_FIELD(timer, u64 *, TIMER_NODE_PERIOD);
    if (period != 0) {
        M2C_FIELD(timer, u32 *, TIMER_NODE_CALLBACK) = callback;
        InsertTimer(timer, 0);
    }

    timer = M2C_FIELD(&gTimerQueue, void **, TIMER_QUEUE_HEAD);
    if (timer != 0) {
        ArmTimerCountdown(timer);
    }
}
#pragma scheduling reset

/* One-time setup of the VCount (scanline match) interrupt module: mark it
 * initialised, clear its state block and leave the VCount interrupt masked. */
void InitVCountIrqModule(void) {
    M2C_UNK OS_DisableIrqMask(M2C_UNK);
    extern VCountIrqState gVCountIrqState;
    if (gVCountIrqState.initialized != 0) {
        return;
    }
    gVCountIrqState.initialized = 1;
    gVCountIrqState.unknown0C = 0;
    gVCountIrqState.unknown10 = 0;
    OS_DisableIrqMask(IRQ_VCOUNT);
    gVCountIrqState.unknown08 = 0;
    gVCountIrqState.unknown04 = 0;
}

s32 func_02007508(void);

extern void func_00000678(unsigned int);
void WaitCycles(unsigned int value);

/* Busy-wait one iteration, then block until the next VBlank interrupt. */
void WaitForVBlank(void);

/* Install the ARM7 boot handshake once: initialise PXI, wait for FIFO channel 12
 * to be free and register Arm7BootAckHandler on it.  The ARM7's boot-ready reply
 * then sets ARM7_BOOT_SYNC_READY, which the console-reboot path waits on. */
void InitArm7BootSync(void);

/* FIFO channel-12 handler: the ARM7's boot-ready reply (command ARM7_BOOT_SYNC_REPLY)
 * sets ARM7_BOOT_SYNC_READY; any other message halts the console. */
void Arm7BootAckHandler(s32 tag,s32 message);

/* Post `command` to the ARM7 boot-sync FIFO, its command bits 8..14, retrying
 * until the IPC queue accepts the message; the console reboot path sends one. */
void Arm7BootSync_SendCommand(s32 command);

void ResetSystem(s32 arg0);

/* Copy the console's six-byte MAC address from the shared work area to `mac`. */
void GetMacAddress(u8 *mac);

/* Copy the DS firmware's user settings into the game's user profile record:
 * language, favourite colour and birthday, then the nickname and personal
 * message texts with their lengths. */
void GetSystemUserProfile(UserProfile *profile);

#pragma intrinsic on
s32 CountLeadingZeroBits(u32 arg0);
/* Forget the owner of every VRAM bank and clear the owned-bank mask, so all
 * nine banks count as free again. */
void GX_ResetBankOwners(void);

/* Give back the banks selected in `banks` that are owned by `owner`: each one
 * loses its owner and drops out of the owned-bank mask.  The owner tables are
 * shared with the interrupt handlers, so they change with interrupts off. */
void GX_ReleaseBanksByOwner(s32 banks,s32 owner);

void GetConsoleEntropy(void *out_arg);

/* Halt the CPU: lock out interrupts and drain the write buffer forever.  Reached
 * by the panic/reset path; it never returns. */
s32 SystemHalt(void);

/* Write the WRAM bank control byte: how the 32 KiB WRAM is split between the
 * ARM7 and ARM9. */
void SetWramControl(s8 value);

/* Fills `size` bytes at `dst` with the 32-bit `value` on DMA channel `channel`,
 * waiting for the channel before and after the transfer. */
void DmaFill(s32 channel, s32 dst, u32 value, u32 size);

/* 32-bit DMA copy of `size` bytes from `src` to `dst` on `channel`: validate the
 * range, wait for the channel, start the transfer, then wait for it to finish. */
void DmaCopy(s32 channel, s32 src, s32 dst, u32 size);

/* 16-bit DMA copy of `size` bytes from `src` to `dst` on `channel`: validate the
 * range, wait for the channel, start the transfer, then wait for it to finish. */
void DmaCopy16(s32 channel, s32 src, s32 dst, u32 size);

/* Starts a fill of `size` bytes at `dst` with the 32-bit value `fillValue` on DMA
 * channel `channel`.  With a completion handler the fill runs asynchronously: the
 * handler is installed for the channel's interrupt and called with `handlerArg`
 * when the transfer ends (immediately, if there is nothing to fill). */
void DmaFillAsync(s32 channel, M2C_UNK dst, s32 fillValue, u32 size, void (*handler)(s32), s32 handlerArg);

/* Start an async 32-bit DMA copy of `size` bytes from `src` to `dst` on DMA
 * channel `channel`: with a completion handler the copy runs with the channel's
 * end-of-transfer interrupt enabled and the handler is called with `handlerArg`
 * when it finishes (right away when there is nothing to copy); without one the
 * copy runs without an interrupt.  The counterpart of DmaFillAsync. */
void DmaCopyAsync(s32 channel, s32 src, s32 dst, u32 size, void (*handler)(s32), s32 handlerArg);

/* Waits for DMA channel `channel` to finish (its control word's enable bit to
 * clear), then, for channel 0, resets its source, destination and control
 * registers to the idle one-word transfer.  Interrupts are held off throughout. */
void DmaWaitChannel(s32 channel);

/* Stops DMA channel `channel`: with interrupts held off, clears the transfer-mode
 * and enable bits of the channel's control word (reading it back twice to let the
 * writes settle) and, for channel 0, resets its source, destination and control
 * registers to a one-word 32-bit transfer. */
void DmaStopChannel(s32 channel);

/* Halt the console unless the other enabled DMA channels can share the transfer
 * mode `mode` being set on `channel`.  The two bit-27/bit-28 modes 0x08000000 and
 * 0x10000000 may be paired with each other; an enabled channel in any of the other
 * known modes (0x18000000 up to 0x38000000) is a conflict. */
void DmaCheckChannelConflict(s32 channel, s32 mode);

/* Debug check for a channel-0 DMA: the source range [src, src +/= size] must lie
 * in the ARM9's DMA space (not the IO block and below DMA_REGION_LIMIT); halt the
 * console otherwise.  `srcControl` is the channel's source-address control bit. */
void DmaValidateTransfer(s32 channel, s32 src, s32 size, s32 srcControl);

void CpuFill(u32 value, s32 dest, s32 size);

