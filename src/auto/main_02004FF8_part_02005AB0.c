/* Split from main_02004FF8.c; original range 0x02005AB0–0x02005F80. */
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
M2C_UNK OS_LockByWord(M2C_UNK lockId, M2C_UNK lockAddress, M2C_UNK onLock, M2C_UNK maskFiq);

/* Take the lock word at `lockAddress` for `lockId` with FIQ left enabled: the
 * blocking OS_LockByWord take runs with maskFiq 0 (IRQ only).  `onLock` runs
 * when the lock is acquired. */
void OS_LockByWordNoFiq(s32 lockId, s32 lockAddress, s32 onLock);

/* Release a lock word owned by lockId, running the optional cleanup with interrupts masked. */
s32 OSi_DoUnlockByWord(s32 lockId, s32 lockAddress, s32 onUnlock, s32 maskFiq);

/* Release the lock word at `lockAddress` held for `lockId` with FIQ left
 * enabled: OSi_DoUnlockByWord runs with maskFiq 0 (IRQ only), and `onUnlock`
 * runs once the word is free. */
void OS_UnlockByWordNoFiq(s32 lockId, s32 lockAddress, s32 onUnlock);

/* Take the lock word at `lockAddress` for `lockId`: mask interrupts, atomically swap
 * the word, and when it was free store the owner id and run the onLock callback.
 * Returns 0 when the lock was taken, otherwise the word that was already there. */
s32 OSi_DoLockByWord(s32 lockId, s32 lockAddress, M2C_UNK onLock, s32 maskFiq);

/* Release the shared OS lock word for `lockId` with FIQ masked; OSi_EnableFIQ
 * re-enables FIQ once the word is free.  Core of OSi_UnlockWord. */
void OSi_UnlockWordCore(M2C_UNK lockId);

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
s32 OS_IsThreadAvailable(void) {
    extern s32 gThreadSystemInitialized;
    return gThreadSystemInitialized;
}

/* Initializes a managed memory-block object (obj) backed by buffer (buf) of (bufLen) bytes, with priority (priority) and callback (callback); registers it in the global block list. */
void TaskCreate(void *obj,void *callback,s32 owner,u8 *buf,u32 bufLen,s32 priority) {
s32 OS_DisableInterrupts(void); s32 OS_RestoreInterrupts(s32);
void InitThreadContext(); void SetThreadExitCallback();
void CpuFill(s32,void *,s32); void TaskExitCurrent(void);
s32 state; s32 id; u8 *base;
state=OS_DisableInterrupts();
id=NextThreadId();
M2C_FIELD(obj,s32 *,0x70)=priority;
M2C_FIELD(obj,s32 *,0x6c)=id;
M2C_FIELD(obj,s32 *,0x74)=M2C_FIELD(obj,s32 *,0x64)=0;
InsertReadyThread(obj);
M2C_FIELD(obj,u8 **,0x94)=buf;
base=buf-bufLen;
M2C_FIELD(obj,u8 **,0x90)=base;
M2C_FIELD(obj,s32 *,0x98)=0;
*(u32 *)(M2C_FIELD(obj,u8 **,0x94)-4)=0xFDDB597D;
*M2C_FIELD(obj,u32 **,0x90)=0x7BF9DD5B;
M2C_FIELD(obj,s32 *,0x9c)=M2C_FIELD(obj,s32 *,0xa0)=0;
InitThreadContext(obj,callback,buf-4);
M2C_FIELD(obj,s32 *,4)=owner;
M2C_FIELD(obj,void (**)(void),0x3c)=TaskExitCurrent;
CpuFill(0,base+4,bufLen-8);
M2C_FIELD(obj,s32 *,0x8c)=M2C_FIELD(obj,s32 *,0x88)=M2C_FIELD(obj,s32 *,0x84)=0;
SetThreadExitCallback(obj,0);
M2C_FIELD(obj,s32 *,0x78)=0;
M2C_FIELD(obj,s32 *,0x80)=0;
M2C_FIELD(obj,s32 *,0x7c)=0;
CpuFill(0,(u8 *)obj+0xa4,12);
M2C_FIELD(obj,s32 *,0xb0)=0;
OS_RestoreInterrupts(state);
}

/* End the running task with exit status 0, with interrupts masked. */
void TaskExitCurrent(void) {
    M2C_UNK TaskExit(s32, M2C_UNK);
    extern M2C_UNK gThreadManager;

    OS_DisableInterrupts();
    TaskExit(M2C_FIELD(&gThreadManager, s32 *, THREAD_MANAGER_CURRENT), 0);
}

/* End task `thread` with exit `status`: once the scheduler is up, point the
 * thread's context at TaskExitThread, mark it ready and switch to it so the exit
 * runs on its own stack; before that, run the exit path directly. */
M2C_UNK TaskExit(s32 thread,s32 status){
extern s32 gThreadManager;
void TaskExitThread(s32);
void InitThreadContext();
void SwitchThreadContext(s32);
if(M2C_FIELD(&gThreadManager,s32 *,28)){
InitThreadContext(thread,TaskExitThread);
M2C_FIELD(thread,s32 *,4)=status;
M2C_FIELD(thread,s32 *,0)|=128;
M2C_FIELD(thread,s32 *,0x64)=THREAD_STATE_READY;
SwitchThreadContext(thread);
}else TaskExitThread(status);
}

/* End the running thread with exit `status`: run and clear its exit callback, then
 * terminate the thread, keeping interrupts off from the callback until the halt. */
void TaskExitThread(s32 status) {
    extern s32 gThreadManager;
    void TerminateCurrentThread(void);
    void *thread = *M2C_FIELD(&gThreadManager, void ***, 8);
    void (*exitCallback)(s32) = M2C_FIELD(thread, void (**)(s32), THREAD_EXIT_CALLBACK);
    if (exitCallback) {
        M2C_FIELD(thread, void (**)(s32), THREAD_EXIT_CALLBACK) = NULL;
        exitCallback(status);
        OS_DisableInterrupts();
    }
    TerminateCurrentThread();
}

/* Terminate the running thread: stop the scheduler, release the mutexes it still
 * holds, unlink it from its wait and ready queues, wake every thread joining it,
 * then let the scheduler run again and halt on the next reschedule. */
void TerminateCurrentThread(void){
extern s32 gThreadManager;
void OS_DisableScheduler(void);
void ReleaseThreadMutexes(void *);
void RemoveReadyThread(void *);
void OS_WakeupThread(void *);
void OS_EnableScheduler(void);
void SystemHalt(void);
void OS_Reschedule(void);
void *thread=*M2C_FIELD(&gThreadManager,void ***,8);
OS_DisableScheduler();ReleaseThreadMutexes(thread);
if(M2C_FIELD(thread,void **,0x78)){UnlinkThreadFromQueue(M2C_FIELD(thread,void **,0x78),thread);}RemoveReadyThread(thread);
M2C_FIELD(thread,s32 *,0x64)=THREAD_STATE_FINISHED;
OS_WakeupThread(thread+THREAD_JOIN_QUEUE);OS_EnableScheduler();OS_Reschedule();SystemHalt();
}

/* Terminate `thread` from outside: if it is the thread that is running, take
 * the halt path instead.  Otherwise stop the scheduler, hand the CPU to another
 * thread, release the mutexes it holds and unlink it from the queue it was
 * sleeping on, cancel the timer that would have woken it, mark it finished and
 * wake every thread that is joining it. */
void TerminateThread(void *thread) {
    void CancelThreadWakeTimer(void *);
    void OS_Reschedule(void);
    extern s32 gThreadManager;
    s32 irqState = OS_DisableInterrupts();
    if (M2C_FIELD(&gThreadManager, void **, THREAD_MANAGER_CURRENT) == thread) TerminateCurrentThread();
    OS_DisableScheduler(); ReleaseThreadMutexes(thread); CancelThreadWakeTimer(thread);
    if (M2C_FIELD(thread, void **, 120)) { UnlinkThreadFromQueue(M2C_FIELD(thread, void **, 120), thread); } RemoveReadyThread(thread);
    M2C_FIELD(thread, s32 *, 100) = 2;
    OS_WakeupThread((u8 *)thread + THREAD_JOIN_QUEUE); OS_EnableScheduler(); OS_RestoreInterrupts(irqState); OS_Reschedule();
}

/* Cancel the wake timer a sleeping thread armed (Thread::THREAD_WAKE_TIMER), when
 * it has one, so it cannot be woken by a stale timer. */
void CancelThreadWakeTimer(void *thread) {
    void CancelTimer(void *);
    if (M2C_FIELD(thread, void **, THREAD_WAKE_TIMER) == 0) {
        return;
    }
    CancelTimer(M2C_FIELD(thread, void **, THREAD_WAKE_TIMER));
}

/* Wait until `thread` has finished: while it is still running, sleep this
 * thread on the finishing thread's join queue (Thread::THREAD_JOIN_QUEUE, woken
 * by TerminateCurrentThread). */
void OS_JoinThread(Thread *thread) {
    M2C_UNK OS_SleepThread(void *);
    s32 irqState;

    irqState = OS_DisableInterrupts();
    if (thread->state != THREAD_STATE_FINISHED) {
        OS_SleepThread((u8 *)thread + THREAD_JOIN_QUEUE);
    }
    OS_RestoreInterrupts(irqState);
}

/* True when task (thread) `thread` has finished: its state is
 * THREAD_STATE_FINISHED.  Callers use it to wait for a worker task. */
s32 TaskIsFinished(Thread *thread) {
    if (thread->state == THREAD_STATE_FINISHED) {
        return 1;
    }
    return 0;
}

/* Put the running thread to sleep: with interrupts masked, enqueue it on `queue`
 * (or on no queue when it is NULL), mark it waiting and reschedule. */
M2C_UNK OS_SleepThread(void *queue) {
    extern M2C_UNK gThreadManager;
    s32 irq = OS_DisableInterrupts();
    Thread *current = M2C_FIELD(M2C_FIELD(&gThreadManager, void **, THREAD_MANAGER_RUNNING), Thread **, 0);
    if (queue) {
        current->waitQueue = queue;
        OS_EnqueueThread(queue, current);
    }
    current->state = THREAD_STATE_WAITING;
    RescheduleThreads();
    OS_RestoreInterrupts(irq);
}

/* Wake every thread asleep on the queue with interrupts disabled: pop each one,
 * mark it ready and clear its queue links, then reschedule. */
M2C_UNK OS_WakeupThread(void *a) {
    s32 OS_DisableInterrupts(void);
    s32 OS_RestoreInterrupts(s32);
    void *DequeueThread(void *);
    OSThreadQueue *queue = (OSThreadQueue *)a;
    s32 irq = OS_DisableInterrupts();
    if (queue->head != NULL) {
        while (queue->head != NULL) {
            Thread *thread = (Thread *)DequeueThread(a);
            thread->state = THREAD_STATE_READY;
            thread->waitQueue = NULL;
            thread->queueNext = NULL;
            thread->queuePrev = NULL;
        }
        queue->tail = NULL;
        queue->head = NULL;
        RescheduleThreads();
    }
    OS_RestoreInterrupts(irq);
}

/* Mark the task (a scheduler thread) ready to run: with interrupts masked, put it
 * in the ready state so the reschedule can switch to it. */
void TaskWake(Thread *task) {
    s32 irqState;

    irqState = OS_DisableInterrupts();
    task->state = THREAD_STATE_READY;
    RescheduleThreads();
    OS_RestoreInterrupts(irqState);
}

/* Return the first thread on the ready list whose state is ready, or NULL when
 * none of them is. */
void *FindNextReadyThread(void) {
    extern M2C_UNK gThreadManager;
    Thread *thread = M2C_FIELD(&gThreadManager, Thread **, THREAD_MANAGER_READY);
    while (thread && thread->state != THREAD_STATE_READY) thread = thread->next;
    return thread;
}

/* Yield the CPU at a scheduler switch point: mask interrupts, pick the next
 * runnable thread and switch to it, then restore the interrupt state. */
void OS_Reschedule(void) {

    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 irqState;

    irqState = OS_DisableInterrupts();
    RescheduleThreads();
    OS_RestoreInterrupts(irqState);
}

/* Round-robin between the ready threads of the running thread's priority: the
 * running thread is moved behind the last thread of that priority in the ready
 * list and the scheduler is run again.  Does nothing when it is the only thread
 * at its priority. */
void TaskYield(void) {
    extern M2C_UNK gThreadManager;
    Thread *previous = 0, *lastPeer = 0; s32 peerCount = 0;
    s32 irq;
    Thread *current = M2C_FIELD(&gThreadManager, Thread **, THREAD_MANAGER_CURRENT);
    Thread *thread, *before;
    irq = OS_DisableInterrupts();
    thread = M2C_FIELD(&gThreadManager, Thread **, THREAD_MANAGER_READY); before = 0;
    while (thread) {
        if (thread == current) previous = before;
        if (current->priority == thread->priority) { lastPeer = thread; peerCount++; }
        before = thread; thread = thread->next;
    }
    if (peerCount <= 1 || lastPeer == current) { OS_RestoreInterrupts(irq); return; }
    if (!previous) M2C_FIELD(&gThreadManager, Thread **, THREAD_MANAGER_READY) = current->next;
    else previous->next = current->next;
    current->next = lastPeer->next; lastPeer->next = current;
    RescheduleThreads(); OS_RestoreInterrupts(irq);
}

