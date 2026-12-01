/* Split from main_02047B84.c; original range 0x0204800C–0x0204837C. */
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
s32 BuildWebGetRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);

#pragma push
#pragma optimization_level 2
s32 BuildWebSyncRequest(s32 x, s32 y, s32 a, s32 b);
#pragma pop
/* Validates the web registration parameters (a's id < 32, b's id == 20, c
 * adjusted by 5 is a multiple of 8, d odd, e has exactly one bit set), copies
 * a (32 bytes) into data_020fca68, copies 10 (x,y) pairs from b into
 * data_020fca88, stores c,d,e,f into the state and marks it active. */
s32 func_0204800c(u8 *a, u8 *b, s32 c, u32 d, u32 e, s32 f) {
    s32 StringLength();
    s32 MemCopy();
    s32 i, n;
    u32 k;
    u8 *p;
    M2C_FIELD(&gWebRequestState, s32 *, 12) = 0;
    if ((u32)StringLength(a) >= 32) return 0;
    if (StringLength(b) != 20) return 0;
    if ((c - 5) & 7) return 0;
    if (!(d & 1)) return 0;
    n = 0;
    for (i = 0; i < 32; i++)
        if (((e >> i) & 1) == 1)
            n++;
    if (n != 1) return 0;
    MemCopy(&data_020fca68, a, 32);
    k = 10;
    p = data_020fca88;
    do {
        u8 x = b[0];
        u8 y = b[1];
        b += 2;
        p[0] = x;
        p[1] = y;
        p += 2;
    } while (--k != 0);
    M2C_FIELD(&gWebRequestState, s32 *, 68) = c;
    M2C_FIELD(&gWebRequestState, u32 *, 72) = d;
    M2C_FIELD(&gWebRequestState, u32 *, 76) = e;
    M2C_FIELD(&gWebRequestState, s32 *, 80) = f;
    M2C_FIELD(&gWebRequestState, s32 *, 12) = 1;
    return 1;
}

/* Fills the service-availability DNS query's socket address: family AF_INET,
 * the port byte-swapped into network order, and the IPv4 address of `hostname`
 * (parsed numerically first, else resolved through ghiResolveHostname, whose
 * hostent gives h_addr_list[0]). Returns 0 when the name does not resolve. */
s32 ResolveServiceHostAddress(char *hostname, s32 port, void *addrPtr) {
    s32 ghiInetAddr(char *);
    GhiHostEntry *ghiResolveHostname(char *);
    GhiSocketAddress *addr = addrPtr;
    u16 hostPort = port;
    GhiHostEntry *hostEntry;

    addr->family = 2;
    M2C_FIELD(addr, u16 *, 2) = ((u8)((s32)hostPort >> 8)) | ((hostPort << 8) & 0xff00);
    addr->addr = ghiInetAddr(hostname);
    if (addr->addr == -1) {
        hostEntry = ghiResolveHostname(hostname);
        if (!hostEntry) return 0;
        addr->addr = *(s32 *)*hostEntry->hostent;
    }
    return 1;
}

/* Sends the service-availability DNS query packet to the server it resolved and
 * records the send time, which the retry check times the answer out against. */
void SendServiceAvailabilityQuery(void) {
    s32 GetSystemTickMilliseconds();
    M2C_UNK ghiSendTo(s32, M2C_UNK *, s32, M2C_UNK, M2C_UNK *, s32);
    extern s32 gDnsQueryState[];
    extern M2C_UNK gDnsServerAddress;
    extern M2C_UNK gDnsQueryPacket;
    ghiSendTo(M2C_FIELD(&gDnsQueryState, s32 *, DNS_QUERY_SOCKET), &gDnsQueryPacket, M2C_FIELD(&gDnsQueryState, s32 *, DNS_QUERY_PACKET_LEN), 0, &gDnsServerAddress, 8);
    M2C_FIELD(&gDnsQueryState, s32 *, DNS_QUERY_SENT) = GetSystemTickMilliseconds();
}

/* Sets up a DNS query for service availability for the given service name. */
void InitServiceAvailabilityQuery(s8 *serviceName) {
    s32 StringCopy(); s32 GpiInitNoop(); s32 StringFormat(); s32 ghiSocket(); s32 StringLength(); s32 MemCopy();
    extern M2C_UNK gServiceNameBuffer, gOverrideDnsName, gServiceAvailabilityFormat, gDnsServerAddress, gDnsQueryNameBuffer;
    s8 hostNameBuffer[64]; s32 hasOverride, dnsNameLength;
    StringCopy(&gServiceNameBuffer, serviceName);
    M2C_FIELD(&gDnsQueryState, s32 *, 4) = -1;
    GpiInitNoop(&gDnsQueryState);
    hasOverride = M2C_FIELD(&gOverrideDnsName, s8 *, 0);
    if (!hasOverride) StringFormat(hostNameBuffer, &gServiceAvailabilityFormat, serviceName);
    if (!ResolveServiceHostAddress(hasOverride ? (s8 *)&gOverrideDnsName : hostNameBuffer, 0x6cfc, &gDnsServerAddress)) return;
    M2C_FIELD(&gDnsQueryState, s32 *, 4) = ghiSocket(2, 2, 0);
    if (M2C_FIELD(&gDnsQueryState, s32 *, 4) == -1) return;
    M2C_FIELD(&gDnsQueryState, s8 *, 0x10) = 9;
    dnsNameLength = StringLength(serviceName);
    MemCopy(&gDnsQueryNameBuffer, serviceName, dnsNameLength + 1);
    M2C_FIELD(&gDnsQueryState, s32 *, 0x50) = dnsNameLength + 6;
    SendServiceAvailabilityQuery();
    M2C_FIELD(&gDnsQueryState, s32 *, 0x58) = 0;
}

/* Checks one datagram received on the service-availability query socket: it must
 * be at least 7 bytes long, come from the address kept in data_0213db90 and from
 * the query's port, and start with sServiceReplyPrefix. The reply's status word
 * follows those 3 prefix bytes, big-endian; it goes to *status. Returns 0 when the
 * datagram is that reply, nonzero when it is something else. */
s32 ParseServiceAvailabilityReply(s8 *packet, s32 length, void *source, u32 *status) {
    s32 ByteCompareN(void *, void *, s32);

    if (length < 7) return 1;
    if (ByteCompareN((u8 *)source + 4, &data_0213db90, 4)) return 1;
    if (((SockAddr *)source)->port != M2C_FIELD(&gDnsQueryState, u16 *, 10)) return 1;
    if (ByteCompareN(packet, &sServiceReplyPrefix, 3)) return 1;
    {
        u32 b3 = (packet[3] << 24) & 0xff000000;
        u32 b4 = (packet[4] << 16) & 0xff0000;
        u32 b5 = (packet[5] << 8) & 0xff00;
        u32 b6 = (u8)packet[6];
        b3 |= b4;
        b3 |= b5;
        *status = b3 | b6;
    }
    return 0;
}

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

