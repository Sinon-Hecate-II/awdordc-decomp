/* Split from main_02005F80.c; original range 0x02006858–0x020069A4. */
#include "common.h"

typedef struct QueueFields {
    u32 wait[4];
    void **buffer;
    s32 capacity;
    s32 first;
    s32 count;
} QueueFields;

/* Change a ready thread's run priority: unlink it, store the new priority and
 * re-insert it into the priority-ordered ready list, then reschedule.  Returns
 * 0 when the thread is not in the ready list or is the idle thread, 1 otherwise. */
s32 SetThreadPriority(Thread *thread,s32 priority);

/* Return a thread's run priority (the scheduler orders the ready list by it). */
s32 GetThreadPriority(Thread *thread);

/* Put the running thread to sleep for at least `milliseconds`: arm a one-shot
 * timer whose callback wakes the thread, then sleep until it fires. */
void SleepMilliseconds(s32 milliseconds);

/* Wake the thread a sleep timer was armed for: clear the thread pointer the
 * timer's argument points at and the thread's wake-timer field, then wake it. */
void SleepTimerCallback(void **timerArg);

/* Atomically replace the scheduler's thread-switch callback and return the one it
 * had before; the callback runs with (from, to) just before a context switch. */
ThreadSwitchCallback SetThreadSwitchCallback(ThreadSwitchCallback callback);

/* Entry point of the OS idle thread: clear the CPSR I bit to re-enable interrupts
 * (func_02007508) and then spin draining the write buffer, idling the CPU until an
 * interrupt is taken. */
void IdleThreadEntry(void);

/* Disable the cooperative scheduler: step its thread-lock count up (unless it is
 * already at its maximum, -1) under an interrupt lock, and return the count
 * before the change (0 when the scheduler was enabled). */
s32 OS_DisableScheduler(void);

/* Let the cooperative scheduler run again: under an interrupt lock, decrement
 * its disable count and return the count before the change (0 when it was
 * already enabled). */
s32 OS_EnableScheduler(void);

/* Set the callback the scheduler runs once with this thread's exit status. */
void SetThreadExitCallback(void *thread, s32 callback);

#pragma optimization_level 1
void InitThreadContext(void *arg0, s32 arg1, s32 arg2);
#pragma optimization_level reset
/* Build capability flag: this build reports 0, which makes
 * Sound_IsCommandChannelReady skip the hardware probe and treat the sound
 * command channel as ready. */
s32 func_020062b4(void);

/* Return this build's console type: the word is cached in gConsoleType and its
 * low two bits select the arena memory map. */
s32 OS_GetConsoleType(void);

/* Initialise a NitroSDK message queue around the caller's `msgArray` of
 * `msgCount` 32-bit message slots: empty both thread queues and the ring. */
void OS_InitMessageQueue(OSMessageQueue *queue, s32 *msgArray, s32 msgCount);

/* Send a message to a thread message queue: with OS_MESSAGE_BLOCK it sleeps on
 * the queue while it is full, then stores the message at firstIndex + usedCount
 * (wrapped over the slot count), counts it and wakes a thread waiting to
 * receive.  Returns 0 when a non-blocking call finds the queue full, 1 once the
 * message is queued. */
s32 OS_SendMessage(OSMessageQueue *queue, s32 message, s32 flags);

/* Takes one message from a thread message queue: with OS_MESSAGE_BLOCK it waits
 * for the queue to fill, then copies out the oldest message, advances firstIndex
 * modulo the slot count, drops usedCount and wakes a sender.  Returns 0 when a
 * non-blocking call finds the queue empty, 1 when a message was taken. */
s32 OS_ReceiveMessage(OSMessageQueue *queue, s32 *msg, s32 flags);

/* Put a message at the front of a message queue: wait for a free slot when the
 * flags allow blocking, step firstIndex one place back (wrapping), store the
 * message there, and wake a thread waiting on the receive queue. */
s32 OS_JamMessage(void *queue, s32 message, s32 flags);

/* Read the message at the head of a thread message queue without removing it:
 * with OS_MESSAGE_BLOCK it sleeps on the queue's receive list until one arrives.
 * Returns 0 when a non-blocking call finds the queue empty, 1 otherwise. */
s32 OS_ReadMessage(OSMessageQueue *queue, s32 *msg, s32 flags);

/* Initialise an OS mutex: empty its waiting-thread queue and clear its owner
 * and lock count. */
void OS_InitMutex(OSMutex *mutex);

/* Lock an OSMutex for the running thread: claim a free mutex, count the lock when
 * the running thread already holds it (re-entrant), or sleep on it until the
 * holder releases it. */
void LockMutex(void *mutex);

/* Release an OS mutex held by the running thread: count its nested locks down and,
 * on the last one, unlink the mutex from the thread and wake the threads sleeping
 * on it. */
void UnlockMutex(void *mutex);

/* Release every mutex a terminating thread still holds: take each one off the
 * thread's locked-mutex list, clear its owner and lock count, and wake the
 * threads waiting on it. */
void ReleaseThreadMutexes(Thread *thread);

/* Try to take an OS mutex for the running thread without blocking: take it when
 * free, count another lock when the running thread already holds it, and return
 * 0 when someone else owns it. */
s32 TryLockMutex(void *mutex);

/* Append `mutex` to the tail of `thread`'s list of held mutexes (the list linked
 * through the mutex's OSMUTEX_LINK_* fields). */
void AppendThreadMutex(void *thread, void *mutex);

/* Unlink `mutex` from `thread`'s list of held mutexes (the doubly-linked list
 * whose head and tail are THREAD_MUTEX_LIST_HEAD/TAIL). */
void RemoveThreadMutex(void *thread, void *mutex);

#pragma opt_propagation off
void WaitForVBlankStart(void);
#pragma opt_propagation reset
/* Bring up the system services and drivers the game runs on: the memory arenas,
 * the ARM7/IPC links, the exception handler, sound and DMA, the OS timer and
 * thread manager, the VRAM bank table, the save device, multiboot and the ARM7
 * command channel, finishing with a VBlank-synchronised interrupt restore. */
void InitSystemServices(void) {
    M2C_UNK OS_InitIrqThreadQueue();
    M2C_UNK func_02005254();
    M2C_UNK func_02005288();
    M2C_UNK func_02005968();
    void WaitForVBlankStart(void);
    void InitArenaTable(void);
    void InstallExceptionHandler();
    M2C_UNK InitVCountIrqModule();
    M2C_UNK InitArm7BootSync();
    M2C_UNK GX_ResetBankOwners();
    M2C_UNK InitWramAndDma0();
    M2C_UNK PXI_Init();
    M2C_UNK Arm7CommandInit();
    M2C_UNK SaveDevice_Init();
    M2C_UNK Mb_BootInit();
    InitArenaTable();
    PXI_Init();
    func_02005288();
    func_020069a4();
    OS_InitIrqThreadQueue();
    func_02005254();
    InstallExceptionHandler();
    InitWramAndDma0();
    InitVCountIrqModule();
    GX_ResetBankOwners();
    func_02005968();
    InitArm7BootSync();
    Mb_BootInit();
    SaveDevice_Init();
    Arm7CommandInit();
    WaitForVBlankStart();
}

/* Fills the arena table once: the top and bottom address of each arena's memory
   range, as the current boot's memory map gives them (arena 2 stays empty). */
void InitArenaTable(void) {
    s32 func_02006a38(s32);
    void SetArenaHi(s32, s32);
    s32 GetArenaBottom(s32);
    void SetArenaLo(s32, s32);
    extern M2C_UNK gArenaTableState;

    if (M2C_FIELD(&gArenaTableState, s32 *, 0) != 0) {
        return;
    }
    M2C_FIELD(&gArenaTableState, s32 *, 0) = 1;
    SetArenaHi(0, func_02006a38(0));
    SetArenaLo(0, GetArenaBottom(0));
    SetArenaLo(2, 0);
    SetArenaHi(2, 0);
    SetArenaHi(3, func_02006a38(3));
    SetArenaLo(3, GetArenaBottom(3));
    SetArenaHi(4, func_02006a38(4));
    SetArenaLo(4, GetArenaBottom(4));
    SetArenaHi(5, func_02006a38(5));
    SetArenaLo(5, GetArenaBottom(5));
    SetArenaHi(6, func_02006a38(6));
    SetArenaLo(6, GetArenaBottom(6));
}

/* Return arena `arena`'s high bound from the OS arena table. */
s32 GetArenaHi(s32 arena);

/* Return the low bound of heap arena `arena` from the OS arena table (the two
 * words at 0x027FFDA0 and 0x027FFDC4, indexed by arena id); 0 means unused. */
s32 GetArenaLo(s32 arena);

s32 func_02006a38(s32 arg0);

/* Return the bottom address of a heap arena's memory range; arena 1 has none,
 * and arena 2's range depends on the boot's extended-memory flag and on the
 * console type. */
s32 GetArenaBottom(s32 arena);

/* Set arena `arena`'s high bound (one past its top) in the arena table. */
void SetArenaHi(s32 arena, s32 high);

/* Set the low bound of heap arena `arena` in the OS arena table. */
void SetArenaLo(s32 arena, s32 low);

/* Allocate size bytes with the given alignment from an arena: align the arena's
 * low bound up, align the end of the block up too, and fail when that end would
 * pass the arena's high bound.  Returns the aligned block address. */
s32 AllocFromArena(s32 arena, s32 size, s32 alignment);

/* Clear the arena table's extended-memory flag, so the arena sizing sees the
 * console's base memory map. */
void ClearArenaExtendedMemoryFlag(void);

/* Install the module's exception handler at start-up: remember any handler the
 * loader left in the main-RAM exception vector so the new handler can chain to
 * it, and when the vector holds none, write this module's exception entry there
 * and into the OS work area's vector.  The handler state's third word is then
 * cleared. */
void InstallExceptionHandler(void);

#pragma optimization_level 4
void func_02006dd8(void);
/* Set bit `flag` of the system tick module's 16-bit flag word (data_0212dfb0,
 * which sits just before gSystemTickState); InitSystemTick marks bit 0. */
void SetSystemTickFlag(s32 flag);

