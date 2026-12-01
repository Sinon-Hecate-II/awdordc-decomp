/* Split from main_02028EF4.c; original range 0x02029C30–0x02029E98. */
#include "common.h"
#include "wfc.h"
#include "exp_heap.h"


extern u8 gWfcSignalSampleCount;
extern u8 gWfcSignalSamples[16];

#pragma push
#pragma optimization_level 3
void func_02028ef4(void *arg0);
#pragma pop
/* Zero the WFC session's player-record list buffer (its capacity bytes) with
 * interrupts disabled; does nothing when there is no session or no buffer. */
void WFC_ClearPlayerList(void);

/* Number of player records in the session's player list, read with interrupts
 * disabled: the list's insert count (its header's first word), or 0 when there
 * is no session or no list buffer big enough to hold a node. */
s32 WFC_GetPlayerListCount(void);

#pragma push
#pragma opt_common_subs off
/* Set the WFC session's data lock (WFC_SESSION_DATA_LOCK), which makes incoming
 * player records be discarded, and return whether it was already set; 0 when there
 * is no session. */
s32 WFC_SetDataLock(s32 locked);
#pragma pop
/* Return the connection-data record for a player-list index while interrupts are disabled. */
s32 WFC_GetPlayerRecordByIndex(u16 playerIndex);

/* Store the connection-data record `record` received for WFC player slot `slot`
 * in the session's player list: overwrite the node that already holds the
 * record's player id, else take a free node, else the least recently updated
 * one. The record is copied into the node and the node is moved to the tail so
 * it counts as the most recently updated. Nothing is stored while the session
 * discards player records or the record is already marked as gone. */
void WFC_StorePlayerRecord(void *record, u16 slot);

#pragma opt_strength_reduction off
/* Allocate a free node of the session's player-record list: take the first node
 * whose in-use byte is clear, give it the next index, append it at the tail as
 * the newest node and bump the list's insert count.  Returns NULL when the list
 * is missing, its buffer holds no node, or every node has already been used. */
void *WFC_AllocPlayerNode(void);
#pragma opt_strength_reduction on
/* Return the session's least recently updated player-list node, the head of the
 * list, which WFC_StorePlayerRecord reuses when the list is full; 0 when the
 * list buffer is missing or too small to hold a node. */
s32 WFC_GetOldestPlayerNode(void);

/* Find the session player-list node whose record carries the 6-byte id `playerId`,
 * or NULL when the list is empty or no node matches. */
void *WFC_FindPlayerById(s32 playerId);

/* Find the session's player-list node whose node index is `index`, or NULL when
 * the list is empty or no node matches. */
void *WFC_FindPlayerNodeByIndex(void *index);

/* Move a player-record node to the tail (most recently updated end) of the
 * session's player list: unlink it if it is already in the list, then re-link
 * it at the tail. A node that was not in the list is new, so it also gets the
 * next node index and bumps the list's insert count. */
void WFC_TouchPlayerNode(void *node);

/* Set up the asynchronous WFC send path once: mark it initialized, clear the
 * state left by the last send and create the mutex that serialises sends. */
void WFC_InitSendState(void);

/* Hand a received WFC link data block to the IP stack: if a send callback is
 * installed, queue the block's frame (with its link addresses) for the network
 * sender. */
void WFC_QueueReceivedFrame(void *block);

#pragma opt_common_subs off
/* State-timer tick while the session is linking: send the local player's
 * connection data to the peer through the send lock. A send already in flight
 * leaves the lock to its completion callback. */
void WFC_SendConnDataRequest(void);
#pragma opt_common_subs reset
/* Pointer to the local connection record's alternate code inside the session
 * (WFC_RECORD_CODE_ALT), usable only while the session is linking and has not
 * failed; NULL otherwise. */
void *WFC_GetConnectionAltCode(void);

/* When the session is linking a friend and has not aborted, return the friend
 * code (WFC_RECORD_CODE) of the connection record and store its length in
 * *codeLength; otherwise return NULL and a length of 0. */
void *Wfc_GetConnectionCode(u16 *codeLength);

/* Install the callback the WFC send path calls to queue a received link block
 * (NULL clears it), with interrupts disabled. */
void WFC_SetSendCallback(s32 callback);

#pragma opt_if-conversion off
/* Sends a packet through the WFC layer: copies the first data block and the
 * optional second block into the session's send buffer, starts the transfer and
 * sleeps until the completion callback reports the result. Returns the packet
 * length, or a negative error code. */
s32 WFC_SendPacket(void *destAddr, void *data, s32 dataLen, s32 extra, s32 extraLen);
#pragma opt_if-conversion reset
/* Completion callback of a WFC send: store the transfer's result in the send
 * state, rearm the state timer on success and wake the thread waiting for the
 * send.  Records of any other command are ignored. */
void WFC_OnSendComplete(void *event);

/* IP-stack completion callback of an asynchronous WFC send: release the send
 * lock so the next queued connection-data frame can go out. */
void WFC_OnSendRequestComplete(void);

/* Non-blocking recursive lock of the WFC send mutex: take it when free, count a
 * nested lock when the same fixed holder already owns it, and report failure
 * when someone else holds it. */
s32 WFC_TryLockSend(void *lock);

/* Release the recursive WFC send lock: only its fixed holder may unlock it, and
 * the last nested unlock clears the owner and wakes the threads queued on it. */
s32 WFC_UnlockSend(M2C_UNK *lock);

/* Whether two WFC player ids (the consoles' 6-byte MAC addresses) are equal. */
s32 WFC_PlayerIdEqual(s32 a, s32 b);

/* The link's signal grade (0..3) while the session is establishing its link, or 0
 * otherwise: read with interrupts disabled and only reported in
 * WFC_SESSION_STATE_LINKING. */
s32 WFC_GetLinkSignalLevel(void);

/* Average the signal samples taken so far: 0 before the first sample, the
 * mean of the whole ring once it has wrapped. */
u8 WFC_GetAverageSignal(void);

/* Bucket the averaged link signal into a 0..3 connection grade: 0 below
 * WFC_SIGNAL_GRADE_1_MIN, one level per threshold passed. */
s32 WFC_GetSignalGrade(void);

#pragma opt_propagation off
void func_02029bd0(s32 arg0);
#pragma opt_propagation reset
/* Initialise an empty doubly-linked list whose nodes keep their link pair at
 * byte offset `nodeOffset` inside the node. */
void ListInit(void *list, s16 nodeOffset) {
    M2C_FIELD(list, s32 *, DLIST_HEAD) = 0;
    M2C_FIELD(list, s32 *, DLIST_TAIL) = 0;
    M2C_FIELD(list, u16 *, DLIST_COUNT) = 0;
    M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET) = nodeOffset;
}

/* Make `node` the only node of the doubly-linked list `list`: clear its link
 * pair, point the list's head and tail at it and count it.  The DLIST_* macros
 * name the header and link fields. */
void ListAddFirst(void *list, void *node) {
    u16 nodeOffset = M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET);
    void *link = (void *)((s8 *)node + nodeOffset);

    M2C_FIELD(link, s32 *, DLIST_LINK_NEXT) = 0;
    M2C_FIELD(link, s32 *, DLIST_LINK_PREV) = 0;
    M2C_FIELD(list, void **, DLIST_HEAD) = node;
    M2C_FIELD(list, void **, DLIST_TAIL) = node;
    M2C_FIELD(list, u16 *, DLIST_COUNT) += 1;
}

/* Append `node` at the tail of the doubly-linked list `list`: an empty list goes
   through ListAddFirst, otherwise the node is linked after the current tail and
   becomes the new tail.  The DLIST_* macros name the header and link fields. */
void ListAppend(void *list, void *node) {
    void ListAddFirst(void *, void *);
    u16 nodeOffset;

    if (M2C_FIELD(list, void **, DLIST_HEAD) == (void *)0) {
        ListAddFirst(list, node);
        return;
    }
    nodeOffset = M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET);
    M2C_FIELD(node, s32 *, nodeOffset) = M2C_FIELD(list, s32 *, DLIST_TAIL);
    M2C_FIELD((void *)((char *)node + nodeOffset), s32 *, DLIST_LINK_NEXT) = 0;
    M2C_FIELD((void *)(M2C_FIELD(list, void **, DLIST_TAIL) + M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET)), s32 *, DLIST_LINK_NEXT) = (s32)node;
    M2C_FIELD(list, void **, DLIST_TAIL) = node;
    M2C_FIELD(list, u16 *, DLIST_COUNT) = (u16)(M2C_FIELD(list, u16 *, DLIST_COUNT) + 1);
}

/* Prepend `node` at the head of the doubly-linked list `list`: an empty list goes
   through ListAddFirst, otherwise the node's previous link is cleared and it is
   chained in front of the current head.  The DLIST_* macros name the header and
   link fields. */
void ListPrepend(void *list, void *node) {
    void ListAddFirst(void *, void *);
    u16 nodeOffset;

    if (M2C_FIELD(list, void **, DLIST_HEAD) == (void *)0) {
        ListAddFirst(list, node);
        return;
    }
    nodeOffset = M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET);
    M2C_FIELD(node, s32 *, nodeOffset) = 0;
    M2C_FIELD((void *)((char *)node + nodeOffset), s32 *, DLIST_LINK_NEXT) = M2C_FIELD(list, s32 *, DLIST_HEAD);
    M2C_FIELD(M2C_FIELD(list, void **, DLIST_HEAD), s32 *, M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET)) = (s32)node;
    M2C_FIELD(list, void **, DLIST_HEAD) = node;
    M2C_FIELD(list, u16 *, DLIST_COUNT) = (u16)(M2C_FIELD(list, u16 *, DLIST_COUNT) + 1);
}

/* Inserts `node` into the doubly-linked list `list` before the node `before`: a
 * NULL `before` appends at the tail and the current head prepends.  The list keeps
 * its head at +0, its tail at +4, its node count at +8 and the byte offset of each
 * node's links at +0xA (first word the previous node, second the next). */
void ListInsertBefore(void *list, void *before, void *node) {
void ListAppend(void *,void *); void ListPrepend(void *,void *);
void *link; void *oldPrev; u16 off;
if(!before) {ListAppend(list,node);return;}
if(before==M2C_FIELD(list,void **,0)) {ListPrepend(list,node);return;}
off=M2C_FIELD(list,u16 *,10);
link=(char *)node+off;
oldPrev=M2C_FIELD(before,void**,off);
M2C_FIELD(link,void **,0)=oldPrev;
M2C_FIELD(link,void **,4)=before;
M2C_FIELD((char *)oldPrev+off,void **,4)=node;
M2C_FIELD(before,s32*,M2C_FIELD(list,u16*,10))=(s32)node;
M2C_FIELD(list,u16 *,8)++;
}

/* Unlink an entry from the doubly-linked list: fix the head (DLIST_HEAD) or the
 * previous entry's next link, then the tail (DLIST_TAIL) or the next entry's
 * previous link, clear the entry's own link pair and decrement DLIST_COUNT. */
void ListRemove(void *list, void *entry) {
    u16 off;
    u32 *link;
    u32 *prev;
    u32 next;

    off = *(u16 *)((u8 *)list + DLIST_NODE_OFFSET);
    link = (u32 *)((u8 *)entry + off);
    if (*link == 0) {
        *(u32 *)((u8 *)list + DLIST_HEAD) = link[1];
    } else {
        prev = (u32 *)((u8 *)(*link) + off);
        prev[1] = link[1];
    }
    next = link[1];
    if (next == 0) {
        *(u32 *)((u8 *)list + DLIST_TAIL) = link[0];
    } else {
        *(u32 *)((u8 *)next + *(u16 *)((u8 *)list + DLIST_NODE_OFFSET)) = link[0];
    }
    link[0] = 0;
    link[1] = 0;
    off = *(u16 *)((u8 *)list + DLIST_COUNT);
    off = off - 1;
    *(u16 *)((u8 *)list + DLIST_COUNT) = off;
}

/* Return the node after `node` in `list`, or the list's head when `node` is NULL. */
s32 ListNext(void *list, s32 node) {
    if (node == 0) {
        return M2C_FIELD(list, s32 *, DLIST_HEAD);
    }
    return M2C_FIELD((node + M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET)), s32 *, DLIST_LINK_NEXT);
}

/* Return the node before `node` in `list`, or the list's tail when `node` is NULL. */
s32 ListPrev(void *list, s32 node) {
    if (node == 0) {
        return M2C_FIELD(list, s32 *, DLIST_TAIL);
    }
    return M2C_FIELD((node + M2C_FIELD(list, u16 *, DLIST_NODE_OFFSET)), s32 *, DLIST_LINK_PREV);
}

/* Find the heap whose memory area covers `address`, walking the heap list `list`
 * and descending into the child list (HEAP_CHILD_LIST) of any heap that covers
 * the address.  Returns the containing heap header, or NULL when none covers it. */
M2C_UNK FindHeapForAddress(M2C_UNK *list, M2C_UNK address) {
    s32 ListNext(void *, s32);
    M2C_UNK listStart = (M2C_UNK)list;
    M2C_UNK key = address;
    M2C_UNK node;
    M2C_UNK found;

    node = ListNext((void *)list, 0);
    while (node != 0) {
        if (M2C_FIELD((void *)node, u32 *, HEAP_AREA_START) > (u32)key) {
            goto advance;
        }
        if ((u32)key >= M2C_FIELD((void *)node, u32 *, HEAP_AREA_END)) {
            goto advance;
        }
        found = FindHeapForAddress((M2C_UNK *)((s8 *)(void *)node + HEAP_CHILD_LIST), key);
        if (found != 0) {
            return found;
        }
        return node;
    advance:
        node = ListNext((void *)listStart, node);
    }
    return 0;
}

/* Return the list a heap at `address` belongs in: the child-list header
 * (HEAP_CHILD_LIST) of the heap whose memory area contains the address, or the
 * global heap list when no heap contains it. */
M2C_UNK *GetHeapParentList(M2C_UNK address) {
    s32 FindHeapForAddress(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gHeapList;
    M2C_UNK *parentList;
    s32 heap;

    parentList = &gHeapList;
    heap = FindHeapForAddress(&gHeapList, address);
    if (heap != 0) {
        parentList = (M2C_UNK *)(heap + HEAP_CHILD_LIST);
    }
    return parentList;
}

