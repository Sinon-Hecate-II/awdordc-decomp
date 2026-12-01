/* Split from main_STRINGTOLOWER_GHISETNONBLOCKING.c; original range 0x02049610–0x02049824. */
#include "common.h"
#include "net_socket.h"

typedef struct { u8 bytes[8]; } UnkSocketAddress;

/* GameSpy hashtable.c TableNew2: allocates a table of nBuckets bucket vectors
   (each an empty vector of elemSize-byte elements) and stores the caller's hash
   and comparison callbacks.  Table layout: +0x00 buckets, +0x04 count,
   +0x08 userData, +0x0C hashFn, +0x10 compFn. */

#pragma push
#pragma optimization_level 2
#pragma opt_if_conversion off

#pragma pop

/* Polls a single fd for readability/priority/error; sets output flags accordingly. */

/* ghi: switch a socket between blocking and non-blocking I/O; a nonzero
 * `blocking` clears O_NONBLOCK, zero sets it, and 1 is returned when the new
 * flags were applied. */
s32 ghiSetNonBlocking(s32 socket, s32 blocking);

/* GameSpy ghi: set `socket`'s receive-buffer size to `size` (SO_RCVBUF) through
 * the DS set-socket-option entry; returns 1 when that call does not fail. */
s32 ghiSetRecvBufferSize(s32 socket,s32 size,...);

/* GameSpy ghi: set `socket`'s send-buffer size to `size` (SO_SNDBUF) through
 * the DS set-socket-option entry; returns 1 when that call does not fail. */
s32 ghiSetSendBufferSize(s32 socket,s32 size,...);

/* GameSpy ghi: reads socket `socket`'s receive-buffer size and returns it, or -1
 * when the option lookup fails. */
s32 ghiGetRecvBufferSize(int socket);

/* GameSpy ghi: reads socket `socket`'s send-buffer size and returns it, or -1
 * when the option lookup fails. */
s32 ghiGetSendBufferSize(int socket);

s32 PollOneFd(s32 fd, s32 *readable, s32 pri, s32 err);

/* GameSpy ghi: report whether socket `socket` has data waiting to be received. */
s32 ghiSocketCanRecv(s32 socket);

/* GameSpy ghi: report whether socket `socket` can be written to (poll's
 * write-ready event); 0 when it cannot. */
s32 ghiSocketCanSend(s32 socket);

void *GetLocalHostAddresses(void);

/* Check whether an IPv4 address (stored in network byte order at *addr) is a
 * private LAN address: 10/8, 172.16/12 or 192.168/16. */
s32 IsPrivateIpAddress(u32 *addr) {
    u32 x = *addr;
    u32 y = ((x << 24) & 0xff000000) | (((x << 8) & 0xff0000) | (((x >> 24) & 0xff) | ((x >> 8) & 0xff00)));
    int first = (y >> 24) & 255;
    int second = (y >> 16) & 255;
    if (first == 10) return 1;
    if (first == 172 && second >= 16 && second <= 31) return 1;
    if (first == 192 && second == 168) return 1;
    return 0;
}

/* GameSpy ghi: store the failed socket result `result` as the stack's last socket
 * error (ghiGetLastSocketError reports it) and return the fallback `error`; a
 * non-negative result is returned unchanged. */
s32 ghiRecordSocketError(s32 result, s32 error) {
    extern M2C_UNK gGhiSocketState;

    if (result < 0) {
        M2C_FIELD(&gGhiSocketState, s32 *, GHI_STATE_LAST_ERROR) = result;
        result = error;
    }
    return result;
}

/* GameSpy ghi socket(): create a socket for `domain` (AF_INET), `type`
 * (SOCK_STREAM/SOCK_DGRAM) and `protocol` through the DS socket layer, record a
 * failure as the last socket error and return the socket (or -1). */
void ghiSocket(s32 domain, s32 type, s32 protocol) {
    s32 SocketCreate(s32, s32, s32);
    ghiRecordSocketError(SocketCreate(domain, type, protocol), -1);
}

/* GameSpy ghi close(): close socket `socket` through the NitroSDK wrapper,
 * record a failure as the stack's last socket error and return the result, or
 * -1 when the close failed. */
s32 ghiCloseSocket(s32 socket) {
    s32 SocketCloseVeneer(s32);

    return ghiRecordSocketError(SocketCloseVeneer(socket), -1);
}

/* GameSpy ghi socket shutdown: shut `socket` down for `how` (SHUT_RD, SHUT_WR or
 * SHUT_RDWR) through the SDK's SocketShutdown veneer, recording a failure as the
 * last socket error and returning its result (or -1). */
void ghiSocketShutdown(s32 socket, s32 how) {
    s32 SocketShutdownVeneer(s32, s32);
    ghiRecordSocketError(SocketShutdownVeneer(socket, how), -1);
}

/* ghiBind: binds `socket` to `address`, whose length byte is replaced with the
 * caller's `length`; a zero port binds nothing and returns 0.  A failed bind
 * returns -1 after recording the socket error. */
s32 ghiBind(int socket,UnkSocketAddress *address,u8 length){
s32 SocketBindAddress(int,UnkSocketAddress *);
UnkSocketAddress addr;
if(*(u16 *)(address->bytes+2)==0)return 0;
addr=*address;
addr.bytes[0]=length;
return ghiRecordSocketError(SocketBindAddress(socket,&addr),-1);
}

/* ghiConnect: connects `socket` to `address`, whose length byte is replaced with
 * the caller's `length`.  A failed connect returns -1 after recording the socket
 * error. */
s32 ghiConnect(int socket, UnkSocketAddress *address, u8 length) {
    s32 SocketConnectAddress(int, UnkSocketAddress *);
    UnkSocketAddress addr = *address;
    addr.bytes[0] = length;
    return ghiRecordSocketError(SocketConnectAddress(socket, &addr), -1);
}

/* GameSpy ghi listen(): check listening socket `socket` for an incoming
 * connection through the NitroSDK wrapper, record a failure as the stack's last
 * socket error and return the result, or -1 when the check failed. */
s32 ghiListen(s32 socket) {
    s32 SocketCheckReadyVeneer(s32);

    return ghiRecordSocketError(SocketCheckReadyVeneer(socket), -1);
}

/* GameSpy ghi accept: accept a connection on `socket` and report the peer in
 * `address`; the caller's address length (in `*addressLength`) is copied into the
 * address's length byte before the call and read back into it afterwards, as the
 * SDK's accept does.  A failed accept is recorded as the socket error. */
void ghiAccept(M2C_UNK socket, u8 *address, s32 *addressLength) {
    s32 SocketAccept(M2C_UNK);
    M2C_UNK ghiRecordSocketError(s32, M2C_UNK);
    s32 acceptedSocket;

    *address = (u8) *addressLength;
    acceptedSocket = SocketAccept(socket);
    *addressLength = (s32) *address;
    ghiRecordSocketError(acceptedSocket, -1);
}

/* ghi recv: receive up to `length` bytes from `socket` into `data` with `flags`
 * through the DS socket layer, record a failure as the stack's last socket error
 * and return the number of bytes received, or -1 when the receive failed. */
s32 ghiRecv(s32 socket, void *data, s32 length, s32 flags) {
    s32 SocketRecvFlags(s32, void *, s32, s32);
    M2C_UNK ghiRecordSocketError(s32, M2C_UNK);

    return ghiRecordSocketError(SocketRecvFlags(socket, data, length, flags), -1);
}

/* ghi recvfrom: receive up to `len` bytes from `socket` into `buf` with `flags`
 * and report the sender in `address`.  As the SDK does, the caller's address
 * length (in `*addressLength`) is copied into the address's length byte before
 * the call and read back into it afterwards. */
void ghiRecvFrom(s32 socket, void *buf, s32 len, s32 flags, UnkSocketAddress *address, s32 *addressLength) {
    s32 SocketRecvFromAddress(s32, void *, s32, s32, UnkSocketAddress *);
    s32 result;

    address->bytes[0] = (u8) *addressLength;
    result = SocketRecvFromAddress(socket, buf, len, flags, address);
    *addressLength = (s32) address->bytes[0];
    ghiRecordSocketError(result, -1);
}

/* ghi send: send up to `length` bytes of `data` on `socket` with `flags`
 * through the DS socket layer, record a failure as the stack's last socket error
 * and return the number of bytes sent, or -1 when the send failed. */
s32 ghiSend(s32 socket, const void *data, s32 length, s32 flags) {
    s32 SocketSendFlags(s32, const void *, s32, s32);
    M2C_UNK ghiRecordSocketError(s32, M2C_UNK);

    return ghiRecordSocketError(SocketSendFlags(socket, data, length, flags), -1);
}

s32 ghiSendTo(int a,int b,int c,int d,UnkSocketAddress *e,int f);

/* GameSpy ghi getsockopt: the DS socket layer has no option lookup, so clear
 * the caller's `length`-byte value buffer and report success (0). */
s32 ghiGetSockOpt(s32 socket, s32 level, s32 option, s32 value, s32 *length);

/* GameSpy ghi setsockopt stub: the DS socket layer cannot set socket options, so
 * this always reports success (0), whatever the caller's socket and option are. */
void ghiSetSockOpt(void);

/* ghi getsockname: fill `address` with `socket`'s local address. As the SDK
 * does, the caller's address length is copied into the address's length byte
 * before the call and read back into `*addressLength` afterwards. */
void ghiGetSockName(s32 socket, UnkSocketAddress *address, s32 *addressLength);

/* ghi inet_addr: resolve host name `hostname` to a network-order IPv4
 * address (the order the rest of the stack uses), or -1 when it does not
 * resolve at all. */
s32 ghiInetAddr(s32 hostname);

/* GameSpy ghi: return the last socket result that failed (<0), or 0 when none. */
s32 ghiGetLastSocketError(void);

/* GameSpy nonport.c time(): assert the system tick is available, then return the
 * tick count scaled to the millisecond time base the peer protocol deadlines use. */
void gpiGetTime(int *out);

s32 AdvanceRandomState(s32 x);

/* Advance the game's random state and return its new value. */
s32 NextRandom(void);

/* Seed the game's random state (gRandomState, which NextRandom advances) with
 * `seed`; 0 falls back to 1, and the sign bit is dropped because the state is
 * kept as 31 bits. */
void SeedRandom(s32 seed);

/* Random number in [min, max): advance the game's random state and fold the new
 * value into the range, or return `min` for an empty range. */
s32 RandomRange(s32 min, s32 max);

/* Pack up to `count` bytes of `src` into the four base64 digit values of
 * `dst`: the group's bytes are read into a 3-byte buffer (padded with zeros
 * when fewer are given) and split into 6-bit groups, most significant first.
 * Base64Encode turns the digits into the alphabet's characters. */
void Base64PackGroup(signed char *src, unsigned char *dst, int count);
