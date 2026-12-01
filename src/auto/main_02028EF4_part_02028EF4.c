/* Split from main_02028EF4.c; original range 0x02028EF4–0x02029220. */
#include "common.h"
#include "wfc.h"
#include "exp_heap.h"


extern u8 gWfcSignalSampleCount;
extern u8 gWfcSignalSamples[16];

#pragma push
#pragma optimization_level 3
void func_02028ef4(void *arg0) {
    s32 WFC_StartWireless(M2C_UNK *);
    s32 WFC_SendConnectionData(M2C_UNK *, void *, M2C_UNK, M2C_UNK, s32);
    void WFC_DispatchEvent(M2C_UNK, void *, u32, s32);
    M2C_UNK WFC_SetState(M2C_UNK);
    extern void *gWfcSession;
    extern M2C_UNK WFC_OperationCallback;
    extern M2C_UNK func_0202899c;
    M2C_UNK var_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r2;
    u16 temp_r3;
    u16 temp_r4;
    u32 var_r0;
    u32 temp_r1;
    void *session;
    u8 *flags;

    if (M2C_FIELD(arg0, u16 *, 2) == 0) {
        var_r0 = 0;
        M2C_FIELD(gWfcSession, s8 *, 0x226B) = 0;
        M2C_FIELD(gWfcSession, s16 *, 0x2282) = 0;
        session = gWfcSession;
        temp_r1 = M2C_FIELD(session, u32 *, 0x2260);
        switch (temp_r1) {
        case 5:
        case 6:
            WFC_SetState(3);
            WFC_DispatchEvent(1, NULL, 0U, 0x8F5);
            return;
        case 7:
            WFC_SetState(3);
            WFC_DispatchEvent(0, NULL, 0U, 0x8FB);
            return;
        case 8:
            temp_r4 = M2C_FIELD(session, u16 *, 0x22F8);
            M2C_FIELD(gWfcSession, u16 *, 0x22F8) = 0U;
            if ((temp_r4 == 0x12) && (flags = (u8 *)gWfcSession, flags += 0x2100, temp_r3 = M2C_FIELD(flags, u16 *, 0x70), (temp_r3 & 0x24) != 0x24)) {
                M2C_FIELD(flags, u16 *, 0x70) = (u16) (temp_r3 | 0x24);
                session = gWfcSession;
                temp_r2 = M2C_FIELD(session, s32 *, 0x2264);
                if ((temp_r2 & 0xC0000) == 0xC0000) {
                    var_r0 = 1;
                }
                if ((temp_r2 & 0x30000) != 0x30000) {
                    var_r3 = 1;
                } else {
                    var_r3 = 0;
                }
                temp_r0 = WFC_SendConnectionData(&func_0202899c, (u8 *)session + 0x2140, 0, var_r3, (u16) var_r0);
                switch (temp_r0) {
                case 2:
                    return;
                case 8:
                    WFC_SetState(0xC);
                    WFC_DispatchEvent(1, gWfcSession + 0x2140, temp_r4, 0x91C);
                    return;
                default:
                case 3:
                    WFC_SetState(0xB);
                    WFC_DispatchEvent(7, gWfcSession + 0x2140, temp_r4, 0x925);
                    return;
                }
            } else {
                WFC_SetState(3);
                WFC_DispatchEvent(1, gWfcSession + 0x2140, temp_r4, 0x92D);
                return;
            }
            break;
        case 9:
        case 12:
            WFC_SetState(3);
            WFC_DispatchEvent(0, gWfcSession + 0x2140, 1U, 0x935);
            return;
        case 10:
            WFC_SetState(3);
            WFC_DispatchEvent(0, gWfcSession + 0x2140, 0U, 0x93C);
            return;
        case 13:
            temp_r0_2 = WFC_StartWireless(&WFC_OperationCallback);
            switch (temp_r0_2) {
            case 2:
                return;
            case 8:
                WFC_SetState(0xC);
                WFC_DispatchEvent(1, NULL, 0U, 0x94A);
                return;
            default:
            case 3:
                WFC_SetState(0xB);
                WFC_DispatchEvent(7, NULL, 0U, 0x953);
                return;
            }
            break;
        default:
            WFC_SetState(0xB);
            WFC_DispatchEvent(7, NULL, M2C_FIELD(gWfcSession, u32 *, 0x2260), 0x959);
            return;
        }
    } else {
        WFC_SetState(0xB);
        WFC_DispatchEvent(7, NULL, 0U, 0x960);
    }
}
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
void ListInit(void *list, s16 nodeOffset);

/* Make `node` the only node of the doubly-linked list `list`: clear its link
 * pair, point the list's head and tail at it and count it.  The DLIST_* macros
 * name the header and link fields. */
void ListAddFirst(void *list, void *node);

/* Append `node` at the tail of the doubly-linked list `list`: an empty list goes
   through ListAddFirst, otherwise the node is linked after the current tail and
   becomes the new tail.  The DLIST_* macros name the header and link fields. */
void ListAppend(void *list, void *node);

/* Prepend `node` at the head of the doubly-linked list `list`: an empty list goes
   through ListAddFirst, otherwise the node's previous link is cleared and it is
   chained in front of the current head.  The DLIST_* macros name the header and
   link fields. */
void ListPrepend(void *list, void *node);

/* Inserts `node` into the doubly-linked list `list` before the node `before`: a
 * NULL `before` appends at the tail and the current head prepends.  The list keeps
 * its head at +0, its tail at +4, its node count at +8 and the byte offset of each
 * node's links at +0xA (first word the previous node, second the next). */
void ListInsertBefore(void *list, void *before, void *node);

/* Unlink an entry from the doubly-linked list: fix the head (DLIST_HEAD) or the
 * previous entry's next link, then the tail (DLIST_TAIL) or the next entry's
 * previous link, clear the entry's own link pair and decrement DLIST_COUNT. */
void ListRemove(void *list, void *entry);

/* Return the node after `node` in `list`, or the list's head when `node` is NULL. */
s32 ListNext(void *list, s32 node);

/* Return the node before `node` in `list`, or the list's tail when `node` is NULL. */
s32 ListPrev(void *list, s32 node);

/* Find the heap whose memory area covers `address`, walking the heap list `list`
 * and descending into the child list (HEAP_CHILD_LIST) of any heap that covers
 * the address.  Returns the containing heap header, or NULL when none covers it. */
M2C_UNK FindHeapForAddress(M2C_UNK *list, M2C_UNK address);

/* Return the list a heap at `address` belongs in: the child-list header
 * (HEAP_CHILD_LIST) of the heap whose memory area contains the address, or the
 * global heap list when no heap contains it. */
M2C_UNK *GetHeapParentList(M2C_UNK address);

