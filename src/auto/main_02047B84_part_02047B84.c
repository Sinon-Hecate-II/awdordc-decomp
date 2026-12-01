/* Split from main_02047B84.c; original range 0x02047B84–0x0204800C. */
#include "common.h"
#include "ghttp.h"
#include "net_socket.h"
typedef struct { u8 len, family; u16 port; s32 address; } SockAddr;
extern M2C_UNK sWebGetPath;
extern M2C_UNK gWebRequestState, data_020fca68;
extern M2C_UNK gWebRequestState, data_020fca68;
extern M2C_UNK sWebParamData, sWebHashPlaceholder, sWebParamHash, sWebParamPid, data_020fcba0, sWebEmptySuffix, sWebRequestFormat;
extern u8 data_020fca88[56];
extern M2C_UNK sDarrayAssertFn, sArrayMapBackwardsName, sArrayMapBackwardName;
extern M2C_UNK sArrayReplaceAtName,sArrayInsertSortedComparator,sArrayInsertSortedName,sArrayRemoveAtName;
extern M2C_UNK sVectorIndexCheck, sArrayDeleteAtName, sAssertArray, sArrayFreeName, sArrayNthName, sArrayInsertAtArgCheck, sArrayInsertAtName;
extern M2C_UNK data_0213db90, sServiceReplyPrefix;
extern s32 gDnsQueryState[];
extern M2C_UNK data_020fcc98, sDarrayFileName, data_020fcc04;

/* Builds the Nintendo WFC get.asp request into gWebRequestState: formats the
 * base URL with the player id and a hash placeholder, then base64-encodes the
 * 20-byte header plus the payload. Returns 0 on success, 2 when the buffer
 * cannot be allocated, and 3 when the request builder is not ready. */
s32 BuildWebGetRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    extern M2C_UNK gWebRequestState;
    extern M2C_UNK sWebParamData;
    extern M2C_UNK sWebHashPlaceholder;
    extern M2C_UNK sWebParamHash;
    extern M2C_UNK sWebParamPid;
    extern M2C_UNK sWebGetPath;
    extern M2C_UNK data_020fca68;
    extern M2C_UNK sWebEmptySuffix;
    extern M2C_UNK sWebRequestFormat;
    M2C_UNK StringFormat();
s32 Base64EncodedLength(void *);
void HeapFree(s32,s32,s32);
void *HeapAlloc(s32,s32);
s32 EncodeWfcRequestBody(void *,void *,s32,void *,s32);
s32 StringLength(M2C_UNK);
void *func_0206f8b8(void *,void *,s32);

    s32 r5;
 s32 lengths[5];
    void *ptr;
    u32 arr[5];
    char tmp[16];
    
    s32 len_cb1c;
    s32 len_data0, len_cb88;
    s32 accum;
    s32 len_ptr;
    s32 len_cb1c2, len_cb242;
    s32 res;
    s32 len_cac0b;

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x0c) != 1) {
        return 3;
    }

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x54) != 0) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
    }
    r5 = Base64EncodedLength((u8 *)*(void **)arg4+0x18);
    len_cb1c = StringLength(&sWebParamData);
    lengths[0] = StringLength(&sWebHashPlaceholder);
    lengths[1] = StringLength(&sWebParamHash);
    lengths[2] = StringLength(func_0206f8b8((void *)arg2,tmp,10));
    lengths[3] = StringLength(&sWebParamPid);
    lengths[4] = StringLength(&sWebGetPath);
    len_data0 = StringLength(M2C_FIELD(&gWebRequestState,void **,0));
    len_cb88 = StringLength(&data_020fca68);
    accum = r5 + (len_cb1c + (lengths[0] + (lengths[1] + (lengths[2] + (lengths[3] + (lengths[4] + (len_data0 + len_cb88)))))));
    ptr = HeapAlloc(0, accum + 1);
    M2C_FIELD(&gWebRequestState, void **, 0x54) = ptr;
    if (ptr == 0) {
        return 2;
    }

    StringFormat(ptr, &sWebRequestFormat,
                    M2C_FIELD(&gWebRequestState, s32 *, 0x00),
                    &data_020fca68,
                    &sWebGetPath, arg2, &sWebHashPlaceholder, &sWebEmptySuffix);

    ptr=M2C_FIELD(&gWebRequestState,void **,0x54);
    len_ptr = StringLength(ptr);
    M2C_FIELD(&gWebRequestState, void **, 0x5c) = (void *)((u8 *)ptr + len_ptr);

    len_cb1c2 = StringLength(&sWebParamData);
    len_cb242 = StringLength(&sWebHashPlaceholder);
    M2C_FIELD(&gWebRequestState, s32 *, 0x58) =
        (s32)M2C_FIELD(&gWebRequestState, void **, 0x5c) - len_cb1c2 - len_cb242;

    arr[0] = (u32)arg2;
    arr[1] = (u32)arg3;
    arr[2] = (u32)arg1;
    arr[3] = (u32)arg0;
    arr[4] = (u32)*(u32 *)arg4;
    res = EncodeWfcRequestBody(M2C_FIELD(&gWebRequestState, void **, 0x5c), arr, 0x14, (u8 *)arg4+4, *(s32 *)arg4);
    if (res == 2) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
        return 2;
    } else {
        len_cac0b = StringLength(&sWebParamHash);
        *(u8 *)((u8 *)M2C_FIELD(&gWebRequestState, void **, 0x58) - len_cac0b) = 0;
        M2C_FIELD(&gWebRequestState, s32 *, 0x04) = 4;
        return 0;
    }
}

#pragma push
#pragma optimization_level 2
s32 BuildWebSyncRequest(s32 x, s32 y, s32 a, s32 b) {
    s32 Base64EncodedLength(void *);
    void HeapFree(s32, s32, s32);
    void *HeapAlloc(s32, s32);
    s32 EncodeWfcRequestBody(void *, void *, s32, void *, s32);
    s32 StringLength(M2C_UNK);
    void *func_0206f8b8(void *, void *, s32);
    M2C_UNK StringFormat();

    extern M2C_UNK gWebRequestState, data_020fca68, sWebEmptySuffix, sWebParamData, sWebHashPlaceholder, sWebParamHash, sWebParamPid, data_020fcba0, sWebRequestFormat;

    void *g = &gWebRequestState;
    u32 arr[4];
    char tmp[16];
    s32 r6;
    register s32 len_data0;
    s32 len_cb1c,len_cb24,len_cac0,len_after,len_cb50,len_cba0,len_cb88,accum;
    void *ptr;
    s32 len_ptr, len_cb1c2, len_cb242;
    s32 res, len_cac0b;

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x0c) != 1) {
        return 3;
    }

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x54) != 0) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
    }
    r6 = Base64EncodedLength((void *)0x14);

    len_cb1c = StringLength((M2C_UNK)&sWebParamData);
    len_cb24 = StringLength((M2C_UNK)&sWebHashPlaceholder);
    len_cac0 = StringLength((M2C_UNK)&sWebParamHash);
    len_after = StringLength(func_0206f8b8((void *)a, tmp, 10));
    len_cb50 = StringLength((M2C_UNK)&sWebParamPid);
    len_cba0 = StringLength((M2C_UNK)&data_020fcba0);
    len_data0 = StringLength(M2C_FIELD(&gWebRequestState, M2C_UNK *, 0x00));
    len_cb88 = StringLength((M2C_UNK)&data_020fca68);

    accum = r6 + (len_cb1c + (len_cb24 + (len_cac0 + (len_after + (len_cb50 + (len_cba0 + (len_data0 + len_cb88)))))));

    ptr = HeapAlloc(0, accum + 1);
    M2C_FIELD(&gWebRequestState, void **, 0x54) = ptr;
    if (ptr == 0) {
        return 2;
    }

    StringFormat(ptr, &sWebRequestFormat,
                   M2C_FIELD(&gWebRequestState, s32 *, 0x00),
                   &data_020fca68,
                   &data_020fcba0, a, &sWebHashPlaceholder, &sWebEmptySuffix);

    ptr = M2C_FIELD(&gWebRequestState,void **,0x54);
    len_ptr = StringLength(ptr);
    M2C_FIELD(&gWebRequestState, void **, 0x5c) = (void *)((u8 *)ptr + len_ptr);

    len_cb1c2 = StringLength((M2C_UNK)&sWebParamData);
    len_cb242 = StringLength((M2C_UNK)&sWebHashPlaceholder);
    M2C_FIELD(&gWebRequestState, s32 *, 0x58) =
        (s32)M2C_FIELD(&gWebRequestState, void **, 0x5c) - len_cb1c2 - len_cb242;

    arr[0] = (u32)a;
    arr[1] = (u32)y;
    arr[2] = (u32)x;
    arr[3] = (u32)b;

    res = EncodeWfcRequestBody(M2C_FIELD(&gWebRequestState, void **, 0x5c), arr, 0x10, 0, 0);
    if (res == 2) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
        return 2;
    } else {
        len_cac0b = StringLength((M2C_UNK)&sWebParamHash);
        *(u8 *)((u8 *)M2C_FIELD(&gWebRequestState, void **, 0x58) - len_cac0b) = 0;
        M2C_FIELD(&gWebRequestState, s32 *, 0x04) = 4;
        return 0;
    }
}
#pragma pop
/* Validates the web registration parameters (a's id < 32, b's id == 20, c
 * adjusted by 5 is a multiple of 8, d odd, e has exactly one bit set), copies
 * a (32 bytes) into data_020fca68, copies 10 (x,y) pairs from b into
 * data_020fca88, stores c,d,e,f into the state and marks it active. */
s32 func_0204800c(u8 *a, u8 *b, s32 c, u32 d, u32 e, s32 f);

/* Fills the service-availability DNS query's socket address: family AF_INET,
 * the port byte-swapped into network order, and the IPv4 address of `hostname`
 * (parsed numerically first, else resolved through ghiResolveHostname, whose
 * hostent gives h_addr_list[0]). Returns 0 when the name does not resolve. */
s32 ResolveServiceHostAddress(char *hostname, s32 port, void *addrPtr);

/* Sends the service-availability DNS query packet to the server it resolved and
 * records the send time, which the retry check times the answer out against. */
void SendServiceAvailabilityQuery(void);

/* Sets up a DNS query for service availability for the given service name. */
void InitServiceAvailabilityQuery(s8 *serviceName);

/* Checks one datagram received on the service-availability query socket: it must
 * be at least 7 bytes long, come from the address kept in data_0213db90 and from
 * the query's port, and start with sServiceReplyPrefix. The reply's status word
 * follows those 3 prefix bytes, big-endian; it goes to *status. Returns 0 when the
 * datagram is that reply, nonzero when it is something else. */
s32 ParseServiceAvailabilityReply(s8 *packet, s32 length, void *source, u32 *status);

#pragma schedule off
s32 func_0204837c(void);
#pragma schedule reset
/* GameSpy darray ArrayReleaseItem: hand the item at `index` to the array's
 * per-item release callback, when the array has one. */
void Vector_ReleaseItem(void *array, s32 index);

/* GameSpy darray ArrayGrow: enlarge the array by its growth step, then
 * reallocate the item slots to the new capacity times the item size, asserting
 * that the reallocation succeeded. */
void Vector_GrowCapacity(void *array);

/* GameSpy darray ArraySetItem: copy item into the array's slot index (the caller
 * has already range-checked the index through Vector_GetItem). */
void Vector_SetItem(void *array, M2C_UNK item, M2C_UNK index);

/* GameSpy gpi ArrayNew: allocates an array of `capacity` items of `elemSize` bytes
 * each. Layout: +0x00 count, +0x04 capacity, +0x08 item size, +0x0C capacity added
 * when it grows, +0x10 user data (the per-item release callback), +0x14 items. */
s32 *Vector_New(s32 elemSize, s32 capacity, s32 userData);

/* GameSpy darray ArrayFree: release every item through the array's per-item
 * release callback, then free the item slots and the array itself. */
void Vector_Free(s32 *a);

/* GameSpy darray ArrayLength: the number of items in the Vector. */
s32 Vector_GetCount(Vector *vector);

/* GameSpy darray ArrayNth: the address of item `index` in the Vector, asserting
   that the index is in range (and returning 0 when assertions are disabled). */
s32 Vector_GetItem(void *array,s32 index);

/* Append `item` at the end of the dynamic array `array` (Vector_InsertAt at the
 * current count), asserting the array is not NULL. */
void Vector_Append(s32 *array, M2C_UNK item);

/* GameSpy darray.c ArrayInsertAt: inserts `item` at `index`, growing the array
 * when it is full and shifting the items after `index` up by one slot. */
s32 Vector_InsertAt(s32 *array, s32 item, s32 index);

/* GameSpy darray ArrayInsertSorted: find the item's place with a binary search
 * using the comparison function, then insert it there. */
void Vector_InsertSorted(s32 *array, s32 item, s32 compare);

/* GameSpy darray ArrayRemoveAt: drop the item at `index` by moving the items
 * after it down one slot, then return the array's new count. */
s32 Vector_RemoveAt(s32 *array, s32 index);

/* GameSpy darray ArrayDeleteAt: release the item at `index` through the array's
   release callback, then remove it by shifting the later items down a slot. */
void Vector_RemoveItem(s32 *array, s32 index);

/* GameSpy darray ArrayReplaceAt: replace the item at `index` with `item`,
   asserting that the index is in range and releasing the old item first. */
void Vector_ReplaceItem(s32 *array, s32 item, s32 index);

/* GameSpy darray ArraySort: sort the array's items in place with the caller's
 * comparison function. */
void Vector_Sort(Vector *array, s32 compare);

/* GameSpy darray ArraySearch: returns the index of `item` in `array`, searching
 * from item `startIndex` on - a binary search when `isSorted` is set (then only an
 * exact hit counts), a linear scan otherwise - or -1 when it is not there. */
s32 Vector_Search(void *array, s32 item, s32 compare, s32 startIndex, s32 isSorted);

/* GameSpy darray ArrayMapBackwards: calls fn(item, context) for every item of
 * the array, from the last item down to the first. */
void Vector_MapBackwards(s32 *array, void (*fn)(s32,s32), s32 context);

/* GameSpy darray ArrayFind: walk the items from the last one down, returning
 * the first item for which the test callback returns 0, or 0 when none does. */
s32 Vector_Find(s32 *array,s32 (*test)(s32,s32),s32 context);

