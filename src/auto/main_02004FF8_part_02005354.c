/* Split from main_02004FF8.c; original range 0x02005354–0x020054C0. */
#include "common.h"
#include "gx.h"
static inline u8 *stack_end_02005968(void) {
extern M2C_UNK gOsArea;
extern char data_00000800[];
return (u8 *)&gOsArea+0x3f80-(s32)data_00000800;
}
static inline u8 *stack_start_02005968(void) {
extern char data_00000000[];
s32 size=(s32)data_00000000;
u8 *p;
if(size<=0)p=(u8 *)0x027e15e0;
else p=stack_end_02005968();
return p-size;
}

/* Install each selected IRQ handler in the OS table or its shared DMA/timer channel record. */
void OS_SetIrqHandler(u32 irqMask, s32 handler);

/* Return the handler registered for the lowest IRQ set in mask (IRQ n is bit n),
 * or 0 when the mask names no IRQ.  The timers and DMA channels keep their
 * handlers in the gDmaTimerIrqHandlers entries, every other IRQ straight in the
 * OS area's handler table. */
s32 OS_GetIrqHandler(u32 mask);

#pragma scheduling on
void OS_SetDmaHandler(s32 arg0, s32 arg1, s32 arg2);
#pragma optimization_level 2
/* Install `handler` (called with `arg`) as the IRQ handler for timer `timer`
 * (0 = TIMER0, whose IRQ bit is IRQ_NUMBER_TIMER0), enable that interrupt and
 * mark the entry as set up. */
void OS_SetTimerHandler(s32 timer, s32 handler, s32 arg);
#pragma optimization_level reset
/* Replace the interrupt enable mask (REG_IE) with `irqMask`, with the master
 * enable (REG_IME) saved and cleared for the update, then restored; returns the
 * previous REG_IE value.  Callers save and later restore the whole mask with it. */
s32 OS_SetIrqEnableMask(s32 irqMask);

/* Set the IRQ bits in `mask` in REG_IE with the master enable (REG_IME) saved and
 * cleared for the update, then restored; returns the previous REG_IE value. */
s32 OS_EnableIrqMask(s32 mask);

/* Clear the IRQ bits in `mask` in REG_IE with the master enable (REG_IME) saved
 * and cleared for the update, then restored; returns the previous REG_IE value. */
s32 OS_DisableIrqMask(s32 mask);

/* Write `mask` to REG_IF (the interrupt request flags it names are cleared) with
 * the master enable (REG_IME) saved and cleared for the update, then restored;
 * returns the previous REG_IF value. */
s32 OS_SetIrqMask(s32 mask);

#pragma opt_propagation off
void func_02005254(void);
#pragma opt_propagation reset
void func_02005288(void);

/* Block until the lock word at `lockAddress` is taken for `lockId`: retry
 * OSi_DoLockByWord, spinning on WaitByLoop while the word is already taken.
 * `onLock` runs when the lock is acquired and `maskFiq` selects the interrupt
 * mask the take runs under. */
M2C_UNK OS_LockByWord(M2C_UNK lockId, M2C_UNK lockAddress, M2C_UNK onLock, M2C_UNK maskFiq) {
    void WaitByLoop(s32);
    M2C_UNK OSi_DoLockByWord(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

    if (OSi_DoLockByWord(lockId, lockAddress, onLock, maskFiq) <= 0) return;
    do {
        WaitByLoop(0x400);
    } while (OSi_DoLockByWord(lockId, lockAddress, onLock, maskFiq) > 0);
}

/* Take the lock word at `lockAddress` for `lockId` with FIQ left enabled: the
 * blocking OS_LockByWord take runs with maskFiq 0 (IRQ only).  `onLock` runs
 * when the lock is acquired. */
void OS_LockByWordNoFiq(s32 lockId, s32 lockAddress, s32 onLock) {
    OS_LockByWord(lockId, lockAddress, onLock, 0);
}

/* Release a lock word owned by lockId, running the optional cleanup with interrupts masked. */
s32 OSi_DoUnlockByWord(s32 lockId, s32 lockAddress, s32 onUnlock, s32 maskFiq) {
    s32 OS_DisableInterrupts();
    s32 OS_DisableInterrupts_IrqAndFiq();
    s32 OS_RestoreInterrupts_IrqAndFiq(s32);
    s32 OS_RestoreInterrupts(s32);
    s32 interruptState;

    if (lockId != ((OSLockWord *)lockAddress)->ownerId) {
        return OS_UNLOCK_NOT_OWNER;
    }
    if (maskFiq != 0) {
        interruptState = OS_DisableInterrupts_IrqAndFiq();
    } else {
        interruptState = OS_DisableInterrupts();
    }
    ((OSLockWord *)lockAddress)->ownerId = 0;
    if (onUnlock != 0) {
        ((void (*)(void))onUnlock)();
    }
    ((OSLockWord *)lockAddress)->lockFlag = 0;
    if (maskFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(interruptState);
    } else {
        OS_RestoreInterrupts(interruptState);
    }
    return 0;
}

/* Release the lock word at `lockAddress` held for `lockId` with FIQ left
 * enabled: OSi_DoUnlockByWord runs with maskFiq 0 (IRQ only), and `onUnlock`
 * runs once the word is free. */
void OS_UnlockByWordNoFiq(s32 lockId, s32 lockAddress, s32 onUnlock) {
    OSi_DoUnlockByWord(lockId, lockAddress, onUnlock, 0);
}

/* Take the lock word at `lockAddress` for `lockId`: mask interrupts, atomically swap
 * the word, and when it was free store the owner id and run the onLock callback.
 * Returns 0 when the lock was taken, otherwise the word that was already there. */
s32 OSi_DoLockByWord(s32 lockId, s32 lockAddress, M2C_UNK onLock, s32 maskFiq) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_DisableInterrupts_IrqAndFiq();
    M2C_UNK OS_RestoreInterrupts_IrqAndFiq(M2C_UNK);
    M2C_UNK OS_RestoreInterrupts(M2C_UNK);
    s32 func_020081c8(M2C_UNK, M2C_UNK);
    s32 interruptState;
    s32 result;

    if (maskFiq != 0) {
        interruptState = OS_DisableInterrupts_IrqAndFiq();
    } else {
        interruptState = OS_DisableInterrupts();
    }
    result = func_020081c8(lockId, lockAddress);
    if (result == 0) {
        if (onLock != 0) ((void (*)(void))onLock)();
        ((OSLockWord *)lockAddress)->ownerId = lockId;
    }
    if (maskFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(interruptState);
    } else {
        OS_RestoreInterrupts(interruptState);
    }
    return result;
}

/* Release the shared OS lock word for `lockId` with FIQ masked; OSi_EnableFIQ
 * re-enables FIQ once the word is free.  Core of OSi_UnlockWord. */
void OSi_UnlockWordCore(M2C_UNK lockId) {
    M2C_UNK OSi_DoUnlockByWord(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void OSi_EnableFIQ(void);
    OSi_DoUnlockByWord(lockId, OS_LOCK_WORD_ADDR, (M2C_UNK)OSi_EnableFIQ, 1);
}

void OSi_UnlockWord(M2C_UNK arg0);

/* Try to take the shared OS lock word for `lockId` without blocking; FIQ stays
 * masked through OSi_DisableFIQ until the word is released. */
void OSi_TryLockWord(M2C_UNK lockId);

/* Disable the ARM9 FIQ interrupt source in REG_EXMEMCNT (bit 7). */
void OSi_DisableFIQ(void);

/* Re-enable the ARM9 FIQ interrupt source in REG_EXMEMCNT (bit 7). */
void OSi_EnableFIQ(void);

/* Take the game card's shared OS lock word for `lockId`; OSi_DisableCardInterrupt
 * masks the card interrupt until OSi_UnlockCard frees the word again. */
void OSi_LockCard(M2C_UNK lockId);

/* Release the game card's shared OS lock word for `lockId`; OSi_EnableCardInterrupt
 * re-enables the CARD interrupt once the word is free.  Core of OS_UnlockCard. */
void OSi_UnlockCard(M2C_UNK lockId);

/* Mask the game card interrupt in REG_EXMEMCNT (bit 11). */
void OSi_DisableCardInterrupt(void);

/* Re-enable the game card interrupt in REG_EXMEMCNT (bit 11). */
void OSi_EnableCardInterrupt(void);

/* Return the lock id owning `lock`, or 0 when the lock word is free. */
u16 OSi_GetLockOwnerId(OSLockWord *lock);

int __clz(unsigned int);
#pragma intrinsic(__clz)
s32 OS_GetLockID(void);
void OS_ReleaseLockID(s32 a);
#pragma optimization_level reset
/* Format the printf-style `format` and its arguments into `buffer`, writing as
 * much as the result needs: the va_list formatter gets INT_MAX as its capacity,
 * so this is the unbounded counterpart of StringFormatN. */
void StringFormatUnbounded(char *buffer, char *format, ...);

/* Format the printf-style `format` and its `args` va_list into `buffer` with no
 * length bound (INT_MAX capacity); the unbounded counterpart of StringFormatN. */
void StringFormatUnboundedVa(char *buffer, char *format, char *args);

/* Format the printf-style `format` and its arguments into `buffer`, which holds
 * at most `capacity` bytes including the terminator (the bounded narrow string
 * formatter does the work). */
void StringFormatN(char *buffer, s32 capacity, s32 format, ...);

/* Entry point of the bounded printf-style string formatter: its arguments arrive
 * in the registers already, so it just tail-calls the formatter core. */
void VStringFormat();

/* Return the next thread creation id (TaskCreate stores it in Thread::id). */
s32 NextThreadId(void);

/* Insert `thread` into `queue` in run-priority order, keeping the queue's head
 * and tail and the thread's queue links consistent; a thread that is already in
 * the queue is left where it is. */
void OS_EnqueueThread(OSThreadQueue *queue,Thread *thread);

/* Remove and return the first thread waiting on a queue, fixing the queue's head
 * and, when it empties, the dequeued thread's wait queue. */
void *DequeueThread(void *queueArg);

/* Remove `thread` from the wait queue `queue`, fixing the queue's head and tail
 * and its neighbours' links. Returns the thread, or NULL when it was not in the
 * queue. */
void *UnlinkThreadFromQueue(OSThreadQueue *queue, Thread *thread);

/* Remove the first mutex from a thread's list of locked mutexes (the head/tail
 * pair at THREAD_MUTEX_LIST_HEAD) and return it; 0 when the list is empty. */
void *PopThreadMutex(void *listArg);

/* Insert `thread` into the ready list (THREAD_MANAGER_READY), keeping it ordered by
 * Thread::priority and chaining through Thread::next. */
void InsertReadyThread(Thread *thread);

/* Unlink `thread` from the ready list (THREAD_MANAGER_READY): find its
 * predecessor and chain that thread's Thread::next past it, or move the list head
 * to its successor when it heads the list. */
void RemoveReadyThread(void *thread);

/* RescheduleThreads: the scheduler's switch point — pick the next runnable thread
   and switch to it after running the two thread-switch callbacks, unless the
   current thread must keep running.  Switching is deferred (gSocketManager+0 set)
   when scheduling is disabled or the CPU is in an interrupt mode (0x12 = IRQ). */
void RescheduleThreads(void);

#pragma scheduling off
void func_02005968(void);
#pragma scheduling reset
/* Whether the OS thread system has been brought up (its init sets the flag);
 * code that creates tasks checks for 1 first. */
s32 OS_IsThreadAvailable(void);

/* Initializes a managed memory-block object (obj) backed by buffer (buf) of (bufLen) bytes, with priority (priority) and callback (callback); registers it in the global block list. */
void TaskCreate(void *obj,void *callback,s32 owner,u8 *buf,u32 bufLen,s32 priority);

/* End the running task with exit status 0, with interrupts masked. */
void TaskExitCurrent(void);

/* End task `thread` with exit `status`: once the scheduler is up, point the
 * thread's context at TaskExitThread, mark it ready and switch to it so the exit
 * runs on its own stack; before that, run the exit path directly. */
M2C_UNK TaskExit(s32 thread,s32 status);

/* End the running thread with exit `status`: run and clear its exit callback, then
 * terminate the thread, keeping interrupts off from the callback until the halt. */
void TaskExitThread(s32 status);

/* Terminate the running thread: stop the scheduler, release the mutexes it still
 * holds, unlink it from its wait and ready queues, wake every thread joining it,
 * then let the scheduler run again and halt on the next reschedule. */
void TerminateCurrentThread(void);

/* Terminate `thread` from outside: if it is the thread that is running, take
 * the halt path instead.  Otherwise stop the scheduler, hand the CPU to another
 * thread, release the mutexes it holds and unlink it from the queue it was
 * sleeping on, cancel the timer that would have woken it, mark it finished and
 * wake every thread that is joining it. */
void TerminateThread(void *thread);

/* Cancel the wake timer a sleeping thread armed (Thread::THREAD_WAKE_TIMER), when
 * it has one, so it cannot be woken by a stale timer. */
void CancelThreadWakeTimer(void *thread);

/* Wait until `thread` has finished: while it is still running, sleep this
 * thread on the finishing thread's join queue (Thread::THREAD_JOIN_QUEUE, woken
 * by TerminateCurrentThread). */
void OS_JoinThread(Thread *thread);

/* True when task (thread) `thread` has finished: its state is
 * THREAD_STATE_FINISHED.  Callers use it to wait for a worker task. */
s32 TaskIsFinished(Thread *thread);

/* Put the running thread to sleep: with interrupts masked, enqueue it on `queue`
 * (or on no queue when it is NULL), mark it waiting and reschedule. */
M2C_UNK OS_SleepThread(void *queue);

/* Wake every thread asleep on the queue with interrupts disabled: pop each one,
 * mark it ready and clear its queue links, then reschedule. */
M2C_UNK OS_WakeupThread(void *a);

/* Mark the task (a scheduler thread) ready to run: with interrupts masked, put it
 * in the ready state so the reschedule can switch to it. */
void TaskWake(Thread *task);

/* Return the first thread on the ready list whose state is ready, or NULL when
 * none of them is. */
void *FindNextReadyThread(void);

/* Yield the CPU at a scheduler switch point: mask interrupts, pick the next
 * runnable thread and switch to it, then restore the interrupt state. */
void OS_Reschedule(void);

/* Round-robin between the ready threads of the running thread's priority: the
 * running thread is moved behind the last thread of that priority in the ready
 * list and the scheduler is run again.  Does nothing when it is the only thread
 * at its priority. */
void TaskYield(void);

