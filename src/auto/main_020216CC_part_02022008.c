/* Split from main_020216CC.c; original range 0x02022008–0x020222D8. */
#include "common.h"
#include "net_socket.h"
#include "ghttp.h"
#include "tcp_socket.h"
extern M2C_UNK gHostName, gHostRecord, gHostAddressList, gHostEntry;

#pragma scheduling off
void GhiSocketSendTo(M2C_UNK arg0,M2C_UNK arg1,M2C_UNK arg2,s32 arg3,void *arg4);
#pragma scheduling on
/* SDK socket veneer: shut the given socket down (forwards to SocketShutdown). */
s32 SocketShutdownVeneer(void *socket);

/* SDK socket veneer: close the given socket (forwards to SocketClose). */
s32 SocketCloseVeneer(s32 socket);

/* Resolve `hostname` to an IPv4 address and fill in the shared host record:
 * copy the name into the name buffer, point the record's name at it, set the
 * address type (2 = AF_INET), address length (4) and address list (the address
 * followed by NULL), and store the address in network byte order.  Returns 0
 * when the name does not resolve. */
void *ghiResolveHostname(void *hostname);

/* Fill `addr` with the socket's local endpoint (BSD get sock name): its
 * receive port and the console's local IPv4 address, both in network byte
 * order, with the DS address length (8) and the AF_INET family.  Returns 0,
 * or -39 when the socket is NULL. */
s32 SocketGetSockName(void *socket, GhiSocketAddress *addr);

/* The console's local IPv4 address in network (big-endian) byte order: the host
 * order address from GetLocalIpAddress with its four bytes reversed. */
s32 GetLocalIpAddressNetworkOrder(void);

/* Set the two DNS server addresses from host-order IPv4 values: byte-swap each
 * one to network order and store it for DnsLookupAddress. */
void SetDnsServerAddressesFromHostOrder(u32 *server0, u32 *server1);

/* GameSpy veneer: tail-call to SocketCheckReady for `sock`. */
s32 SocketCheckReadyVeneer(void *sock);

/* Accept a connection on a listening socket: create the accepted socket and
 * report the peer's port and IPv4 address in `peer` as a GhiSocketAddress, in
 * network byte order.  Returns the new socket, or a negative socket error. */
s32 SocketAccept(void *listenSocket, GhiSocketAddress *peer);

/* fcntl-style control of a socket: F_GETFL returns its status flags (O_NONBLOCK
 * set while it is non-blocking), F_SETFL sets them from `flags`.  Returns -1
 * when there is no socket, 0 otherwise. */
s32 SocketFcntl(void *socket, s32 command, s32 flags);

/* Allocate `size` bytes with the host context's allocator, prefixing the block
 * with a 4-byte header holding the allocated size (read back by NetworkFree), and
 * return the usable part. */
s32 *NetworkMalloc(s32 size);

/* Free a block from NetworkMalloc: its 4-byte header holds the size, so hand the
 * host record's sized free callback the block before the header and that size. */
void NetworkFree(void *block);

/* Copy a (possibly network) configuration record into the shared context and
   initialise its allocator/free callbacks plus the byte-swapped endpoint fields. */
void func_02021a90(void *cfg);

/* GameSpy ghi shutdown: tail-call to the NitroSDK network shutdown. */
void ghiShutdown(void);

/* Format the IPv4 address passed in as a dotted-decimal string in a shared
 * static buffer and return that buffer, like inet_ntoa. */
M2C_UNK *IpToString(u32 address, ...);

/* GameSpy inet_addr helper: turn the address string `hostname` into a
 * network-order IPv4 address, stored in *address.  Returns 1 when it resolved,
 * 0 when it did not. */
s32 ghiResolveInetAddr(s32 hostname,u32 *address);

/* Format a network-order IPv4 address (family AF_INET, 2) as a dotted decimal
 * string into `buffer`, which must hold at least 16 bytes; returns buffer, or 0
 * when the family is not AF_INET or the buffer is too small. */
M2C_UNK FormatIpAddress(s32 family,void *address,void *buffer,s32 size);

/* Write the four bytes of the network-order IPv4 `address` into `buffer`, most
 * significant byte first. */
void IpToBytes(u32 address, void *buffer);

/* Waits until one of the `count` sockets in `fds` is ready or `timeout` timer
 * ticks pass (-1 waits forever).  Each round polls every socket, always asking
 * for the error, writable and invalid events as well, and stores the events
 * that fired in its revents field; between rounds it sleeps for a millisecond.
 * Returns the number of sockets that were ready. */
s32 PollSockets(PollFd *fds, u32 count, s64 timeout);

/* Restore a cached TLS session for a peer that named it by id (the session id it
 * echoed in its ClientHello): the first cache entry that is valid, was stored
 * without a peer address and carries the same id hands over its master secret,
 * and the channel is marked as resumable.  The cache is read with interrupts
 * disabled. */
void TlsRestoreSessionById(void *channel);

/* Look the peer (address, port) up in the four-entry TLS session-resumption
 * cache with interrupts disabled: on a hit copy the entry's session id and
 * master secret into the channel, restamp it and mark the channel resumable. */
void TlsRestoreSession(void *channel,s32 address,s32 port);

void TlsStoreSession(u8 *arg0, s32 arg1, u16 arg2);

/* Invalidate the TLS session-resumption cache entry whose session id matches the
 * channel's, so a session from an aborted handshake is not restored later.  Runs
 * with interrupts disabled. */
void TlsSessionCacheDiscard(void *channel) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    s32 ByteCompareN(void *, void *, s32);
    extern M2C_UNK gTlsSessionCache;
    s32 i;
    s32 old;
    void *entry;
    old = OS_DisableInterrupts();
    entry = &gTlsSessionCache;
    i = 0;
    do {
        if (M2C_FIELD(entry, u8 *, TLS_CACHE_VALID) && !ByteCompareN(entry, (u8 *)channel + TLS_SESSION_ID, TLS_RANDOM_SIZE)) {
            M2C_FIELD(entry, u8 *, TLS_CACHE_VALID) = 0;
            break;
        }
        i++;
        entry = (u8 *)entry + TLS_CACHE_ENTRY_SIZE;
    } while (i < TLS_CACHE_ENTRIES);
    OS_RestoreInterrupts(old);
}

/* Return the current time as seconds since the Unix epoch: read the RTC's date
 * and time and add the offset from 1970/01/01 to the RTC's 2000/01/01. */
s32 GetUnixTime(void) {
    void GetRtcDate(void *);
    void GetRtcTime(void *);
    s32 MakeTime(void *, void *);
    RtcDate date;
    RtcTime time;

    GetRtcDate(&date);
    GetRtcTime(&time);
    return MakeTime(&date, &time) + RTC_EPOCH_OFFSET;
}

/* Set the run priority the RSA/TLS work raises the running thread to: the
 * gTlsCipherSuites block's TLS_BOOST_PRIORITY word, right after the cipher-suites
 * array. */
void SetTlsBoostPriority(s32 priority) {
    extern M2C_UNK gTlsCipherSuites;
    M2C_FIELD(&gTlsCipherSuites, s32 *, TLS_BOOST_PRIORITY) = priority;
}

/* Raise the running thread's run priority to the configured TLS boost priority
 * while the RSA/TLS work runs; return the priority to restore it to, or -1 when
 * no boost priority is set (THREAD_PRIORITY_MAX or more, as at boot). */
s32 BoostThreadPriority(void) {
    s32 GetThreadPriority(void *); void SetThreadPriority(s32,u32);
    extern M2C_UNK gTlsCipherSuites, gSocketManager;
    void *thread; s32 oldPriority;
    if(M2C_FIELD(&gTlsCipherSuites,u32 *,TLS_BOOST_PRIORITY)>=THREAD_PRIORITY_MAX)return -1;
    thread=M2C_FIELD(&gSocketManager,void **,SOCKMGR_RUNNING_THREAD);
    oldPriority=GetThreadPriority(thread);
    SetThreadPriority((s32)thread,M2C_FIELD(&gTlsCipherSuites,u32 *,TLS_BOOST_PRIORITY));
    return oldPriority;
}

/* Put a saved run priority back on the socket manager's running thread.  A value
 * at or above THREAD_PRIORITY_MAX is the -1 BoostThreadPriority returns when it
 * boosted nothing, so there is nothing to restore. */
void RestoreThreadPriority(u32 priority) {
    void SetThreadPriority(s32, u32);
    extern M2C_UNK gSocketManager;
    if (priority >= THREAD_PRIORITY_MAX) return;
    SetThreadPriority(M2C_FIELD(&gSocketManager, s32 *, SOCKMGR_RUNNING_THREAD), priority);
}

/* Give the current connection's TLS context the list of known RSA public keys:
 * `keys` (an array of NamedRsaKey pointers) and `count` entries.  The
 * certificate check then finds the key named by the peer's issuer. */
void SetTlsKeyList(s32 keys, s32 count) {
    extern M2C_UNK gSocketManager;
    void *connection;
    void *tls;

    connection = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);
    if (connection != NULL) {
        tls = M2C_FIELD(connection, void **, SOCK_TLS_CONTEXT);
        if (tls != NULL) {
            M2C_FIELD(tls, s32 *, TLS_KEY_LIST) = keys;
            M2C_FIELD(tls, s32 *, TLS_KEY_COUNT) = count;
        }
    }
}

/* Return the key in the TLS context's key list whose name is `issuer`, or NULL
 * when no entry has that name. */
NamedRsaKey *FindNamedRsaKey(void *ctx, const char *issuer) {
    s32 StringCompare(void *, void *);
    s32 i;
    NamedRsaKey **keys;
    s32 count;
    NamedRsaKey *key;

    count = M2C_FIELD(ctx, s32 *, TLS_KEY_COUNT);
    i = 0;
    if (count > 0) {
        keys = M2C_FIELD(ctx, NamedRsaKey ***, TLS_KEY_LIST);
        do {
            key = keys[i];
            if (!StringCompare(key->name, (void *)issuer)) return key;
            i++;
        } while (i < count);
    }
    return 0;
}

/* Parse the DER length that follows an ASN.1 tag: the first byte is the length
 * when its high bit is clear, otherwise its low 7 bits are the number of
 * following bytes of a big-endian length.  Advances *p past the length and
 * returns it, or -1 when the length would not fit in 32 bits. */
u32 ParseAsn1Length(u8 **p){
u8 *q=*p;u32 v=*q++;s32 n;
if(v&ASN1_LENGTH_LONG_FORM){n=v&ASN1_LENGTH_VALUE_MASK;v=0;while(n--){if(v&0xff000000)return -1;v=*q+++(v<<8);}}
*p=q;return v;
}

/* Append `length` bytes of `name` to the comma-separated name list in `list`
 * (adding ", " first when the list is not empty), truncating the list to 255
 * bytes and terminating it with NUL. */
void AppendCommaSeparatedName(s8 *list,s8 *name,s32 length){
s8 *start=list;
if(*list){while(*++list){}if(list-start>=255)return;list[0]=',';list[1]=' ';list+=2;}
while(length-- && list-start<255)*list++=*name++;
*list=0;
}

/* Parses an ASN.1 time ("YYMMDD..." for UTCTime, "YYYYMMDD..." for
 * GeneralizedTime) into year<<16 | month<<8 | day. */
s32 ParseAsn1Time(u8 *time, s32 type) {
    s32 year;
    u32 first;
    u8 digit;
    digit = time[1];
    first = time[0] * 10 + digit - ASN1_DIGITS_ZERO;
    time += 2;
    if (type == ASN1_TIME_UTC) {
        if (first < 50) year = first + 2000;
        else year = first + 1900;
    } else {
        digit = time[1];
        year = first * 100 + (time[0] * 10 + digit - ASN1_DIGITS_ZERO);
        time += 2;
    }
    return ((time[0] * 10 + time[1] - ASN1_DIGITS_ZERO) << 8) + (year << 16) + (time[2] * 10 + time[3] - ASN1_DIGITS_ZERO);
}

