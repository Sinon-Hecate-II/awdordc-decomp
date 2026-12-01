/* Split from main_02005F80.c; original range 0x020062B4–0x0200673C. */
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
s32 func_020062b4(void) {
    return 0;
}

/* Return this build's console type: the word is cached in gConsoleType and its
 * low two bits select the arena memory map. */
s32 OS_GetConsoleType(void) {
    extern s32 gConsoleType;
    s32 type = CONSOLE_TYPE_TWL;
    gConsoleType = type;
    return type;
}

/* Initialise a NitroSDK message queue around the caller's `msgArray` of
 * `msgCount` 32-bit message slots: empty both thread queues and the ring. */
void OS_InitMessageQueue(OSMessageQueue *queue, s32 *msgArray, s32 msgCount) {
    queue->sendQueue.tail = NULL;
    queue->sendQueue.head = NULL;
    queue->receiveQueue.tail = NULL;
    queue->receiveQueue.head = NULL;
    queue->msgArray = msgArray;
    queue->msgCount = msgCount;
    queue->firstIndex = 0;
    queue->usedCount = 0;
}

/* Send a message to a thread message queue: with OS_MESSAGE_BLOCK it sleeps on
 * the queue while it is full, then stores the message at firstIndex + usedCount
 * (wrapped over the slot count), counts it and wakes a thread waiting to
 * receive.  Returns 0 when a non-blocking call finds the queue full, 1 once the
 * message is queued. */
s32 OS_SendMessage(OSMessageQueue *queue, s32 message, s32 flags) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_SleepThread(void *);
    M2C_UNK OS_WakeupThread(void *);
    unsigned long long _s32_div_f(s32, s32);
    s32 state;

    state = OS_DisableInterrupts();
    while (queue->msgCount <= queue->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread(&queue->sendQueue);
    }
    queue->msgArray[(s32)(_s32_div_f(queue->firstIndex + queue->usedCount, queue->msgCount) >> 32)] = message;
    queue->usedCount = queue->usedCount + 1;
    OS_WakeupThread(&queue->receiveQueue);
    OS_RestoreInterrupts(state);
    return 1;
}

/* Takes one message from a thread message queue: with OS_MESSAGE_BLOCK it waits
 * for the queue to fill, then copies out the oldest message, advances firstIndex
 * modulo the slot count, drops usedCount and wakes a sender.  Returns 0 when a
 * non-blocking call finds the queue empty, 1 when a message was taken. */
s32 OS_ReceiveMessage(OSMessageQueue *queue, s32 *msg, s32 flags) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_SleepThread(void *);
    M2C_UNK OS_WakeupThread(void *);
    unsigned long long _s32_div_f(s32, s32);
    s32 state;

    state = OS_DisableInterrupts();
    while (queue->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread((u8 *)queue + 8);
    }
    if (msg != NULL) {
        *msg = queue->msgArray[queue->firstIndex];
    }
    queue->firstIndex = (s32)(_s32_div_f(queue->firstIndex + 1, queue->msgCount) >> 32);
    queue->usedCount = queue->usedCount - 1;
    OS_WakeupThread(queue);
    OS_RestoreInterrupts(state);
    return 1;
}

/* Put a message at the front of a message queue: wait for a free slot when the
 * flags allow blocking, step firstIndex one place back (wrapping), store the
 * message there, and wake a thread waiting on the receive queue. */
s32 OS_JamMessage(void *queue, s32 message, s32 flags) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_SleepThread(void *);
    M2C_UNK OS_WakeupThread(void *);
    unsigned long long _s32_div_f(s32, s32);
    s32 state;

    state = OS_DisableInterrupts();
    while (M2C_FIELD(queue, s32 *, 0x14) <= M2C_FIELD(queue, s32 *, 0x1C)) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread(queue);
    }
    ((s32 *)M2C_FIELD(queue, void **, 0x10))[
        M2C_FIELD(queue, s32 *, 0x18) =
            (s32)(_s32_div_f(M2C_FIELD(queue, s32 *, 0x18) + M2C_FIELD(queue, s32 *, 0x14) - 1, M2C_FIELD(queue, s32 *, 0x14)) >> 32)
    ] = message;
    M2C_FIELD(queue, s32 *, 0x1C) = M2C_FIELD(queue, s32 *, 0x1C) + 1;
    OS_WakeupThread((u8 *)queue + 8);
    OS_RestoreInterrupts(state);
    return 1;
}

/* Read the message at the head of a thread message queue without removing it:
 * with OS_MESSAGE_BLOCK it sleeps on the queue's receive list until one arrives.
 * Returns 0 when a non-blocking call finds the queue empty, 1 otherwise. */
s32 OS_ReadMessage(OSMessageQueue *queue, s32 *msg, s32 flags) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_SleepThread(void *);
    s32 state;

    state = OS_DisableInterrupts();
    while (queue->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread(&queue->receiveQueue);
    }
    if (msg != NULL) {
        u32 idx = queue->firstIndex;
        s32 *base = queue->msgArray;
        *msg = base[idx];
    }
    OS_RestoreInterrupts(state);
    return 1;
}

/* Initialise an OS mutex: empty its waiting-thread queue and clear its owner
 * and lock count. */
void OS_InitMutex(OSMutex *mutex) {
    mutex->queue.tail = NULL;
    mutex->queue.head = NULL;
    mutex->owner = NULL;
    mutex->count = 0;
}

/* Lock an OSMutex for the running thread: claim a free mutex, count the lock when
 * the running thread already holds it (re-entrant), or sleep on it until the
 * holder releases it. */
void LockMutex(void *mutex) {
    s32 OS_DisableInterrupts();
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_SleepThread(void *);
    void AppendThreadMutex(void *, void *);
    extern M2C_UNK gSocketManager;
    s32 irq;
    void *thread;
    u32 count;

    irq = OS_DisableInterrupts();
    thread = M2C_FIELD(&gSocketManager, void **, 0x4); /* the running thread */
    while (1) {
        void *holder = M2C_FIELD(mutex, void **, OSMUTEX_OWNER);
        if (holder == NULL) {
            M2C_FIELD(mutex, void **, OSMUTEX_OWNER) = thread;
            count = M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) + 1;
            M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) = count;
            AppendThreadMutex(thread, mutex);
            break;
        }
        if (holder == thread) {
            count = M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) + 1;
            M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) = count;
            break;
        }
        M2C_FIELD(thread, void **, THREAD_WAIT_MUTEX) = mutex;
        OS_SleepThread(mutex);
        M2C_FIELD(thread, void **, THREAD_WAIT_MUTEX) = NULL;
    }
    OS_RestoreInterrupts(irq);
}

/* Release an OS mutex held by the running thread: count its nested locks down and,
 * on the last one, unlink the mutex from the thread and wake the threads sleeping
 * on it. */
void UnlockMutex(void *mutex) {
    s32 OS_DisableInterrupts();
    void OS_RestoreInterrupts(s32);
    M2C_UNK OS_WakeupThread(void *);
    void RemoveThreadMutex(void *, void *);
    extern M2C_UNK gSocketManager;
    s32 irq;
    void *thread;
    u32 count;

    irq = OS_DisableInterrupts();
    thread = M2C_FIELD(&gSocketManager, void **, 0x4); /* the running thread */
    if (M2C_FIELD(mutex, void **, OSMUTEX_OWNER) == thread) {
        count = M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT);
        count = count - 1;
        M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) = count;
        if (count == 0) {
            RemoveThreadMutex(thread, mutex);
            M2C_FIELD(mutex, void **, OSMUTEX_OWNER) = NULL;
            OS_WakeupThread(mutex);
        }
    }
    OS_RestoreInterrupts(irq);
}

/* Release every mutex a terminating thread still holds: take each one off the
 * thread's locked-mutex list, clear its owner and lock count, and wake the
 * threads waiting on it. */
void ReleaseThreadMutexes(Thread *thread) {
    void *PopThreadMutex(void *);
    M2C_UNK OS_WakeupThread();
    void *mutex;

    if (M2C_FIELD(thread, s32 *, THREAD_MUTEX_LIST_HEAD) == 0) {
        return;
    }
    do {
        mutex = PopThreadMutex((u8 *)thread + THREAD_MUTEX_LIST_HEAD);
        M2C_FIELD(mutex, s32 *, OSMUTEX_COUNT) = 0;
        M2C_FIELD(mutex, void **, OSMUTEX_OWNER) = 0;
        OS_WakeupThread(mutex);
    } while (M2C_FIELD(thread, s32 *, THREAD_MUTEX_LIST_HEAD) != 0);
}

/* Try to take an OS mutex for the running thread without blocking: take it when
 * free, count another lock when the running thread already holds it, and return
 * 0 when someone else owns it. */
s32 TryLockMutex(void *mutex) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void AppendThreadMutex(void *, void *);
    extern M2C_UNK gSocketManager;
    void *thread;
    void *owner;
    s32 irq;
    s32 locked;

    irq = OS_DisableInterrupts();
    thread = M2C_FIELD(&gSocketManager, void **, 0x4); /* the running thread */
    owner = M2C_FIELD(mutex, void **, OSMUTEX_OWNER);
    if (owner == NULL) {
        u32 count;
        M2C_FIELD(mutex, void **, OSMUTEX_OWNER) = thread;
        count = M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) + 1;
        M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) = count;
        AppendThreadMutex(thread, mutex);
        locked = 1;
    } else if (owner == thread) {
        M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) = M2C_FIELD(mutex, u32 *, OSMUTEX_COUNT) + 1;
        locked = 1;
    } else {
        locked = 0;
    }
    OS_RestoreInterrupts(irq);
    return locked;
}

/* Append `mutex` to the tail of `thread`'s list of held mutexes (the list linked
 * through the mutex's OSMUTEX_LINK_* fields). */
void AppendThreadMutex(void *thread, void *mutex) {
    void *tail;

    tail = M2C_FIELD(thread, void **, THREAD_MUTEX_LIST_TAIL);
    if (tail == NULL) {
        M2C_FIELD(thread, void **, THREAD_MUTEX_LIST_HEAD) = mutex;
    } else {
        M2C_FIELD(tail, void **, OSMUTEX_LINK_NEXT) = mutex;
    }
    M2C_FIELD(mutex, void **, OSMUTEX_LINK_PREV) = tail;
    M2C_FIELD(mutex, s32 *, OSMUTEX_LINK_NEXT) = 0;
    M2C_FIELD(thread, void **, THREAD_MUTEX_LIST_TAIL) = mutex;
}

/* Unlink `mutex` from `thread`'s list of held mutexes (the doubly-linked list
 * whose head and tail are THREAD_MUTEX_LIST_HEAD/TAIL). */
void RemoveThreadMutex(void *thread, void *mutex) {
    void *next;
    void *prev;

    next = M2C_FIELD(mutex, void **, OSMUTEX_LINK_NEXT);
    prev = M2C_FIELD(mutex, void **, OSMUTEX_LINK_PREV);
    if (next == NULL) {
        M2C_FIELD(thread, void **, THREAD_MUTEX_LIST_TAIL) = prev;
    } else {
        M2C_FIELD(next, void **, OSMUTEX_LINK_PREV) = prev;
    }
    if (prev == NULL) {
        M2C_FIELD(thread, void **, THREAD_MUTEX_LIST_HEAD) = next;
        return;
    }
    M2C_FIELD(prev, void **, OSMUTEX_LINK_NEXT) = next;
}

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

