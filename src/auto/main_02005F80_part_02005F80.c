/* Split from main_02005F80.c; original range 0x02005F80–0x020061A0. */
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
s32 SetThreadPriority(Thread *thread,s32 priority) {
M2C_UNK InsertReadyThread(void *); M2C_UNK RescheduleThreads(); s32 OS_DisableInterrupts(); void OS_RestoreInterrupts(s32); extern M2C_UNK gThreadManager; extern Thread gIdleThread;
Thread *cur; Thread *prev; s32 state;
cur=M2C_FIELD(&gThreadManager,Thread **,THREAD_MANAGER_READY);prev=0;state=OS_DisableInterrupts();
while(cur!=0 && cur!=thread){prev=cur;cur=cur->next;}
if(cur==0 || cur==&gIdleThread){OS_RestoreInterrupts(state);return 0;}
if(cur->priority!=priority){
if(prev==0){M2C_FIELD(&gThreadManager,Thread **,THREAD_MANAGER_READY)=thread->next;}else{prev->next=thread->next;}
thread->priority=priority;InsertReadyThread(thread);RescheduleThreads();}
OS_RestoreInterrupts(state);return 1;
}

/* Return a thread's run priority (the scheduler orders the ready list by it). */
s32 GetThreadPriority(Thread *thread) {
    return thread->priority;
}

/* Put the running thread to sleep for at least `milliseconds`: arm a one-shot
 * timer whose callback wakes the thread, then sleep until it fires. */
void SleepMilliseconds(s32 milliseconds) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void InitTimer(void *);
    void ScheduleTimer(void *, u64, void (*)(void **), void **);
    M2C_UNK OS_SleepThread(void *);
    extern M2C_UNK gThreadManager;
    extern void SleepTimerCallback(void **);
    register s32 savedMs = milliseconds;
    s32 timer[11];
    void *thread;
    s32 state;
    u64 delay;

    InitTimer(timer);
    thread = M2C_FIELD(M2C_FIELD(&gThreadManager, void **, 8), void **, 0);
    state = OS_DisableInterrupts();
    delay = ((u64)(u32)savedMs * 0x82EAULL) >> 6;
    M2C_FIELD(thread, void **, THREAD_WAKE_TIMER) = timer;
    ScheduleTimer(timer, delay, SleepTimerCallback, &thread);
    while (thread != NULL) {
        OS_SleepThread(NULL);
    }
    OS_RestoreInterrupts(state);
}

/* Wake the thread a sleep timer was armed for: clear the thread pointer the
 * timer's argument points at and the thread's wake-timer field, then wake it. */
void SleepTimerCallback(void **timerArg) {
    M2C_UNK TaskWake(void *);
    void *thread;

    thread = *timerArg;
    *timerArg = NULL;
    M2C_FIELD(thread, s32 *, THREAD_WAKE_TIMER) = 0;
    TaskWake(thread);
}

/* Atomically replace the scheduler's thread-switch callback and return the one it
 * had before; the callback runs with (from, to) just before a context switch. */
ThreadSwitchCallback SetThreadSwitchCallback(ThreadSwitchCallback callback) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gThreadManager;
    s32 state;
    ThreadSwitchCallback previous;

    state = OS_DisableInterrupts();
    previous = M2C_FIELD(&gThreadManager, ThreadSwitchCallback *, THREAD_MANAGER_SWITCH_CALLBACK);
    M2C_FIELD(&gThreadManager, ThreadSwitchCallback *, THREAD_MANAGER_SWITCH_CALLBACK) = callback;
    OS_RestoreInterrupts(state);
    return previous;
}

/* Entry point of the OS idle thread: clear the CPSR I bit to re-enable interrupts
 * (func_02007508) and then spin draining the write buffer, idling the CPU until an
 * interrupt is taken. */
void IdleThreadEntry(void)
{
  s32 func_02007508(void);
  M2C_UNK DrainWriteBuffer(void);
  func_02007508();
  for (;;)
  {
    DrainWriteBuffer();
  }
}

/* Disable the cooperative scheduler: step its thread-lock count up (unless it is
 * already at its maximum, -1) under an interrupt lock, and return the count
 * before the change (0 when the scheduler was enabled). */
s32 OS_DisableScheduler(void) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gThreadManager;
    s32 intrMode;
    s32 previous;
    s32 lock;
    s32 maxLock = -1;

    intrMode = OS_DisableInterrupts();
    lock = M2C_FIELD(&gThreadManager, s32 *, THREAD_MANAGER_LOCK);
    if ((u32)lock < (u32)maxLock) {
        previous = lock;
        M2C_FIELD(&gThreadManager, s32 *, THREAD_MANAGER_LOCK) = lock + 1;
    }
    OS_RestoreInterrupts(intrMode);
    return previous;
}

/* Let the cooperative scheduler run again: under an interrupt lock, decrement
 * its disable count and return the count before the change (0 when it was
 * already enabled). */
s32 OS_EnableScheduler(void) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gThreadManager;
    s32 state;
    s32 previous;
    s32 lock;

    state = OS_DisableInterrupts();
    previous = 0;
    lock = M2C_FIELD(&gThreadManager, s32 *, THREAD_MANAGER_LOCK);
    if (lock != 0) {
        previous = lock;
        M2C_FIELD(&gThreadManager, s32 *, THREAD_MANAGER_LOCK) = lock - 1;
    }
    OS_RestoreInterrupts(state);
    return previous;
}

/* Set the callback the scheduler runs once with this thread's exit status. */
void SetThreadExitCallback(void *thread, s32 callback) {
    M2C_FIELD(thread, s32 *, THREAD_EXIT_CALLBACK) = callback;
}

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
void InitSystemServices(void);

/* Fills the arena table once: the top and bottom address of each arena's memory
   range, as the current boot's memory map gives them (arena 2 stays empty). */
void InitArenaTable(void);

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

