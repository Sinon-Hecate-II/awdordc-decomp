/* Split from ov001_0218C228.c; original range 0x0218C884–0x0218C9B4. */
#include "common.h"
#include "gx.h"
typedef struct RuntimeRangeNode { struct RuntimeRangeNode *prev, *next; u16 start, size; } RuntimeRangeNode;
typedef struct { u8 pad[0x180]; RuntimeRangeNode head, tail; s32 unk198, heap; } RuntimeRangePool;
typedef struct { s32 a; u8 pad[4]; s32 b; u8 rest[52]; } RuntimePair64;

#pragma scheduling off
RuntimeRangeNode *func_ov001_0218c228(s32 n,s32 size,s32 forward,s32 *out);
#pragma scheduling reset
/* Return tile-range node `range` to the free-node queue of the screen pool it
 * came from (the second pool when it lies past the first 0x1A0-byte pool),
 * after unlinking it from that pool's in-use list. */
void Ov001_ReturnTileRangeNode(u32 range);

/* Length of the NUL-terminated string `text` without its terminator, capped at
 * `maxLength` bytes (returns maxLength when the buffer is not terminated). */
s32 StringLengthUpTo(u8 *text, s32 maxLength);

/* VRAM init pass 1: release the bank grant every VRAM allocator is holding and
 * remember the banks each one gave back in gVramBankGrants, which the second
 * init pass hands to the matching allocator again.  Then assign the main
 * background banks and clear VRAM for the new display setup. */
void GxReleaseAllBankGrants(void);

/* System init pass 2: invoke NitroSDK startup hooks from gVramBankGrants,
   plus a timing/sync hook, then clear VCOUNT/IRQ mask regs before enabling
   something via SetLcdEnabled(1). */
#pragma opt_global_reg_alloc off
void func_ov001_0218c4c0(void);
#pragma opt_global_reg_alloc reset
/* Clear the display memory: release the background, extended-palette and OAM
 * VRAM banks, clear the main-engine background character/map VRAM and its
 * extended palettes, fill both engines' OAM areas with disabled entries and both
 * palettes with zero, then hand the released banks back to the allocator. */
void GxClearDisplayMemory(void);

/* Front-end per-frame: read the ARM7's system value and, when the read succeeds and
 * the value is not already the front-end's, put the ARM7 back into front-end mode. */
void Ov001_UpdateArm7Value(void);

/* Put the ARM7's system value back to its default (1) while overlay 001 shuts
 * down, undoing the front-end value Ov001_UpdateArm7Value keeps it at. */
void Ov001_RestoreArm7SystemValue(void);

/* Task-group array behind the untyped gOv001Tasks slot; each access reloads
 * the global, as the helpers may replace it. */
#define OV001_TASKS ((Ov001Task *)gOv001Tasks)

void Ov001_InitTasks(void);

/* Tear down the cooperative task system: free every task group's pending-callback
 * list and free-node queue, then the group array itself. */
void Ov001_FreeTasks(void);

void Ov001_UpdateTaskGroup(s32 n);

/* Schedule `callback(arg)` as a task in `group` at `priority`, without an owned
 * argument buffer (see Ov001_AddTaskNode). */
void Ov001_AddTask(s32 group, s32 callback, s32 arg, s32 priority) {
    void *Ov001_AddTaskNode(s32, s32, s32, s32, u8);
    Ov001_AddTaskNode(group, callback, arg, priority, 0);
}

/* Take a free node from task group `group`, fill in the callback, its argument,
 * priority and ownership flag, and link it into the group's pending-callback
 * list just before the first node with a lower priority (lower runs first).
 * Interrupts are masked only while the list is walked and relinked. */
void *Ov001_AddTaskNode(s32 group, s32 callback, s32 arg, s32 priority, u8 ownsArg) {
    s32 Ov001_QueuePop(s32);
    s32 OS_DisableIrqMask(s32);
    void OS_EnableIrqMask(s32);
    void Ov001_ListInsertBefore(void *, void *);
    extern s32 gOv001Tasks;
    Ov001TaskNode *node;
    Ov001TaskNode *cur;
    s32 saved;

    node = (Ov001TaskNode *)Ov001_QueuePop(OV001_TASKS[group].freeNodes);
    node->callback = (void (*)(void *, s32))callback;
    node->arg = arg;
    node->priority = priority;
    node->ownsArg = ownsArg;
    saved = OS_DisableIrqMask(1);
    cur = OV001_TASKS[group].head.next;
    for (;;) {
        if ((u32)priority < cur->priority) {
            Ov001_ListInsertBefore(cur, node);
            break;
        }
        cur = cur->next;
    }
    OS_EnableIrqMask(saved);
    return node;
}

/* Set task node `task`'s callback (Ov001TaskNode.callback) to `step`, so the node
 * runs `step` as its next step; the slide animations chain themselves this way. */
void Ov001_SetSlideStep(Ov001TaskNode *task, void (*step)(void)) {
    task->callback = (void (*)(void *, s32))step;
}

/* Queue `message` in task group `group`'s pending-message queue, for the group's
 * next update (see Ov001_UpdateTaskGroup). */
void Ov001_PostTaskMessage(s32 group, u32 message) {
    M2C_UNK Ov001_QueuePush(s32, u32);
    extern s32 gOv001Tasks;
    Ov001_QueuePush(OV001_TASKS[group].pendingNodes, message);
}

/* Tail-call veneer for Ov001_ReturnTaskNode: forward the task group (r0) and node
 * (r1) to recycle the node. */
M2C_UNK Ov001_ReturnTaskNodeVeneer(s32 group, Ov001TaskNode *node) {
    M2C_UNK Ov001_ReturnTaskNode(s32, Ov001TaskNode *);
    return Ov001_ReturnTaskNode(group, node);
}

/* Recycle task node `node` of task group `group`: free the argument buffer it
 * owns, unlink it from the pending-callback list and push it back onto the
 * group's free-node queue. */
M2C_UNK Ov001_ReturnTaskNode(s32 group, Ov001TaskNode *node) {
    void Ov001_FreeAlloc(void *);
    M2C_UNK Ov001_ListRemove();
    M2C_UNK Ov001_QueuePush(s32, u32);
    extern s32 gOv001Tasks;
    if (node->ownsArg) Ov001_FreeAlloc((u8 *)node + 12);
    Ov001_ListRemove(node);
    Ov001_QueuePush(OV001_TASKS[group].freeNodes, (u32)node);
}

/* Enable (nonzero) or disable (0) the dispatch of task group `group`. */
void Ov001_SetTaskGroupEnabled(s32 group, s8 enabled) {
    extern s32 gOv001Tasks;
    OV001_TASKS[group].enabled = enabled;
}

