/* Split from main_020E34BC.c; original range 0x020E34BC–0x020E3610. */
#include "common.h"
#include "ghttp.h"

/* A list node in the online player screen: its type table, the player record
 * array, its count-out slot and the entries collected so far.  Each player record
 * is 0x310 bytes (id, name, ... data size at +0x30C). */
#define LIST_VTABLE    0x00 /* s32 *type table */
#define LIST_FIRST     0x34 /* void *first player record */
#define LIST_COUNT     0x38 /* s32 number of players collected */
#define LIST_LIMIT     0x3C /* s32 most players the list may hold */
#define LIST_CAPACITY  0x40 /* s32 *count-out: the answering request writes its count here */
#define LIST_IDS       0x44 /* s32 *player id array, LIST_CAPACITY entries */
#define LIST_UNK48     0x48
#define LIST_ID_SLOTS  0x40 /* id array size the ids are padded to */
#define PLAYER_REC_SIZE 0x310 /* one player record */
#define PLAYER_ID      0x04 /* s32 player id, -1 when free */
#define PLAYER_DATA_LEN 0x30C /* s32 bytes of name data at +0x10 */


static inline void irq_save(s32 *state) {
    *state = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
}

static inline void irq_restore(s32 *state) {
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = *state;
}

typedef struct {
    s32 ime;
} IntrState;

static inline BOOL check_val(void *arg0, s32 *sp) {
    s32 *arr;
    s32 val;
    s32 j;
    s32 count;

    count = M2C_FIELD(arg0, s32 *, 0x38);
    val = sp[1];
    for (j = 0; (u32)j < (u32)count; j++) {
        arr = M2C_FIELD(arg0, s32 **, 0x44);
        if (arr[j] == val) {
            return TRUE;
        }
    }
    return FALSE;
}


s32 func_020e352c(s32, s32);
#pragma opt_common_subs off
s32 HeapAllocBlock(s32 arg0) {
 u32 s;
 volatile u32 saved;
 u16 old;
 s32 result;
 old = *(volatile u16 *)0x04000208;
 *(volatile u16 *)0x04000208 = 0;
 saved = old;
 result = func_020e352c(arg0, 8);
 s = saved;
 (void)*(volatile u16 *)0x04000208;
 *(volatile u16 *)0x04000208 = s;
 return result;
}
#pragma opt_common_subs reset
s32 AllocGameHeap(s32, s32);
#pragma push
#pragma opt_global_reg off
s32 HeapAllocBlockTail(s32 arg0) {
 s32 AllocGameHeap(s32,s32);
 s32 s;
 volatile u32 saved;
 u32 old;
 s32 result;
 old=*(volatile u16*)0x04000208;
 *(volatile u16*)0x04000208=0;
 saved=old;
 result=AllocGameHeap(arg0,8);
 s=saved;
 (void)*(volatile u16*)0x04000208;
 *(volatile u16*)0x04000208=s;
 return result;
}
#pragma pop
s32 func_020e352c(s32 arg0, s32 arg1) {
    M2C_UNK AllocFromExpHeap(s32, s32, s32);
    extern s32 gGameHeap;
    volatile u32 saved;
    u32 temp;
    void *p;
    temp = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    p = (void *)gGameHeap;
    saved = temp;
    AllocFromExpHeap((s32)p, arg0, arg1);
    {
        u32 s = saved;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = s;
    }
}

s32 AllocGameHeap(s32 arg0, s32 arg1) {
#pragma push
#pragma opt_global_reg on
#pragma opt_common_subs off
    extern s32 gGameHeap;
    s32 result;
    volatile u32 saved;
    u32 temp = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    saved = temp;
    result = AllocFromExpHeap(gGameHeap, arg0, -arg1);
    {
        u32 s = saved;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = s;
    }
    return result;
#pragma pop
}
#pragma push
#pragma opt_propagation off
void HeapFreeBlock(s32 arg0) {
void FreeExpHeapBlock(s32,s32);
extern s32 gGameHeap;
volatile u32 saved;
u32 temp;
temp=*(volatile u16*)0x04000208;
*(volatile u16*)0x04000208=0;
saved=temp;
FreeExpHeapBlock(gGameHeap,arg0);
temp=saved; arg0=temp;
(void)*(volatile u16*)0x04000208;
*(volatile u16*)0x04000208=arg0;
}
#pragma pop
/* Wait callback of the counted online-player list: resume the list's animation once
 * the profile sync is overdue, or straight away when the network session has failed
 * or has already handled a result. */
void ResumeOnlineListWhenProfileSyncOverdue(M2C_UNK list);

/* Wait callback of the counted online-player list: resume the list's animation once
 * the web GET request's server-time deadline passes, or straight away when the
 * network session has failed or has already handled a result. */
void ResumeOnlineListWhenWebGetTimesOut(M2C_UNK list);

/* Wait callback of the record-sync online-player list: like
 * ResumeOnlineListWhenProfileSyncOverdue, but polls the alternate profile-sync check
 * used while the player records are being synchronised. */
void ResumeOnlineListWhenProfileSyncOverdueAlt(M2C_UNK list);

/* Submit the online player-registration request and, once it is under way,
 * invalidate the cached online player count. */
void SubmitWebRegisterAndInvalidateCount(void);

/* Complete the online web register request; once it has succeeded, invalidate the
 * cached online player count so the next list refresh asks the server again. */
void FinishWebRegisterAndInvalidateCount(void);

/* Wait step of the counted online-player list: once the web transaction has
 * completed (WEB_TXN_COMPLETE), report one collected player to the list's
 * count-out slot; otherwise restart the list's waiting animation. */
void FinishCountedOnlinePlayerListRequest(void *list);

/* Online-player list upload node: clear the request's answer slot, send the
 * list's collected records in a web PUT request and, when the request cannot be
 * queued, start the list's waiting animation instead. */
void UploadOnlinePlayerRecords(void *list);

/* Creates an online-player-list node over a caller-owned array of player records:
 * the list starts with `count` entries, may hold any number of them, and stores
 * the answering request's count in *countOut.  The list keeps no id array. */
void CreateOnlinePlayerListCountedNode(void *records, s32 count, s32 *countOut, s32 owner);

/* Update step of the online-player list: once the web request has completed
 * (WEB_TXN_COMPLETE), copy the first player entry of the answer - its id fields,
 * name length and name data - into the list's first record and report one record
 * filled to the owner's count; otherwise start the list's waiting animation. */
void FillOnlinePlayerListFirstEntry(void *list);

/* Submit the player list's stored ids to the server (web request kind 3): the
   payload is {byte length 0x10C, flag 1, count + 1, 0} followed by the list's
   64-slot id array; clear the count-out slot for the answer and start the list's
   waiting animation when the request cannot be queued. */
void RequestOnlinePlayerListIds(void *list);

/* Build a list node for `capacity` online players: install its type table, keep
 * the record array and the id slot, take an id array of LIST_ID_SLOTS entries
 * from the heap, store the local player's id in it (the rest zero), and clear
 * every player record in the array.  Returns the node, or NULL on failure. */
void *CreateOnlinePlayerListNode(void *records, s32 unk34, s32 capacity);

/* Populates the list's node array from the ov010 source (mode 5 only), skipping entries whose id matches a sentinel value. */
void func_020e39d8(void *list);

/* Asks ov010 for a batch of the online players that are not collected yet,
 * bounded by the list's limit: the limit is clamped to the players that exist, the
 * batch starts at the list's count (clamped to the limit) and spans a random
 * number of the players left.  +0x40 of the list holds the count the answering
 * request fills in. */
void RequestOnlinePlayersUpToLimit(void *list);

/* Creates an online-player list node over a caller-owned array of player
 * records: the list starts with *countPtr entries and may hold at most `limit`
 * of them.  The list keeps no id array, and every record it covers is marked
 * free (id -1) with no name data. */
void CreateOnlinePlayerListUpToLimitNode(void *records, s32 limit, s32 *countPtr, s32 owner);

/* Builds the filtered list of entries from the overlay's state, skipping the excluded one. */
void func_020e3bf0(void *list);

/* Asks ov010 for a random page of online players: from the entries already
 * collected on, a random number of the ones left, with the request's flag word
 * randomly chosen; the node moves on once the request is queued.  +0x40 of the
 * list holds the count the answering request fills in. */
void RequestRandomOnlinePlayers(void *list);

/* Creates an online-player list node over a caller-owned array of player
 * records: the list starts with *countPtr entries and imposes no limit on them.
 * The list keeps no id array, and every record it covers is marked free (id -1)
 * with no name data. */
void CreateOnlinePlayerListNoLimitNode(void *records, s32 *countPtr, s32 owner);

void func_020e3e04(void *arg0);

/* Submit the online-player list's collected ids to the server (web request kind 3):
 * the payload is {byte length 0x10C, flag 1, count + 1, 0} followed by the list's
 * 64-slot id array; the count-out slot is cleared for the answer, and a request that
 * could not be queued starts the list's waiting animation. */
void RequestOnlinePlayersByIds(void *list);

/* Builds an online-player list node over a caller-owned array of `*countPtr`
 * player records: installs its type table, keeps the record array and the count
 * pointer, copies the caller's ids into a fresh 64-entry id array (unused entries
 * zero) and marks every record free (id -1) with no name data.  Returns the node,
 * or NULL when the sprite cannot be created. */
void *CreateOnlinePlayerListWithIdsNode(s32 ids, void *records, s32 *countPtr, s32 owner);

/* Wait step of an online-player id-list request: once the web transaction has
 * completed (WEB_TXN_COMPLETE), report one collected player id to the list's
 * count-out slot; otherwise restart the list's waiting animation. */
void FinishOnlinePlayerIdListRequest(void *list);

/* Online-player list sync node: clear the request's answer slot, sync the list's
 * player record (web sync kind 8) with the server and, when the request cannot
 * be queued, start the list's waiting animation instead. */
void SyncOnlinePlayerRecord(void *list);

/* Twin of CreateOnlinePlayerIdListNode over the other id-list sprite bank (the one
 * whose nodes also carry the extra slot handlers): allocate the sprite node,
 * install the player-list vtable, keep one id (a copy of `id`) in a fresh
 * 0x100-byte id array whose rest is cleared, keep `flags` at +0x48 and the
 * caller's result slot at +0x40, and leave the list with no player records.
 * The caller uses it for the last id it requests.  Returns the node, or NULL when
 * the sprite cannot be created. */
void *func_020e40e0(s32 id, s32 flags, s32 result, s32 owner);

/* Create an online-player id-list node: allocate the sprite node, install the
 * player-list vtable, keep one id (a copy of `id`) in a fresh 0x100-byte id array
 * whose rest is cleared, keep `flags` at +0x48 and the caller's result slot at
 * +0x40, and leave the list with no player records.  Returns the node, or NULL
 * when the sprite cannot be created. */
void *CreateOnlinePlayerIdListNode(s32 id, s32 flags, s32 result, s32 owner);

/* Update step of the online-player-count list: once the count request has
 * completed (WEB_TXN_COMPLETE), store the server's online player total;
 * otherwise keep the list's waiting animation running. */
void FinishOnlinePlayerCountRequest(void *list);

/* Online player list refresh handler: when the server already told us how many
 * players are online (gOnlinePlayerCount >= 0) there is nothing to ask for, so the
 * list just keeps animating; otherwise ask the server for that total (web request
 * kind 1, payload {byte length 12, flag 1, count 1, 0}) and animate the list when
 * the request cannot be queued.  A queued request leaves the list waiting. */
void RequestOnlinePlayerCount(void *list);

/* Create an online-player list node with no player records yet: install the
 * player-list vtable and clear every list field, leaving the entries to be
 * fetched by the node's class (count, by-ids or upload request). */
void CreateOnlinePlayerListEmptyNode(s32 owner);

/* Drops the cached online player count (a negative value means "not known"), so the
 * next refresh asks the server for it again. */
void InvalidateOnlinePlayerCount(void);

/* Destructor of an online-player list node: reset its vtable, free the player-id
 * array it collected, then release the node itself. */
void *OnlinePlayerList_DestroyAndFree(void *node);

/* Destroy a counted online-player list node: reset its type table to the plain
 * list vtable and free the player id array it collected. */
void *OnlinePlayerList_Destroy(void *list);

/* Initialize graphics: clear VRAM, OAM and palettes, then enable the caches. */
#pragma opt_propagation off
void func_020e4378(void);
#pragma opt_propagation reset
/* Install the game's VBlank interrupt: route IRQ 1 (VBlank) to VBlankHandler,
 * unmask it, then enable the display's VBlank interrupt with the interrupt
 * master (IME) turned on. */
void InstallVBlankHandler(void);

