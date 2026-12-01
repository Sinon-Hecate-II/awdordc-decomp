/* Split from main_0201DB20.c; original range 0x0201E404–0x0201E754. */
#include "common.h"
#include "dhcp.h"
#include "tcp_socket.h"
#include "net_socket.h"
static inline u32 NextPacketRandom(void) {
 extern M2C_UNK gNetStack;
 M2C_FIELD(&gNetStack,u64*,0x68)=M2C_FIELD(&gNetStack,u64*,0x70)*M2C_FIELD(&gNetStack,u64*,0x68)+M2C_FIELD(&gNetStack,u64*,0x78);
 return M2C_FIELD(&gNetStack,u64*,0x68)>>32;
}
static inline u16 PacketSwap(u16 x) { return (x>>8)|(x<<8); }
static inline u32 PacketRead32(const u8 *p) {
    u16 hi = (p[0] << 8) | p[1];
    u16 lo = (p[2] << 8) | p[3];
    return ((u32)hi << 16) | lo;
}
static inline s32 PacketTransactionMatches(const u16 *p, const u32 *expected) {
    u16 lo = p[1];
    u16 hi = p[0];
    u32 actual = ((u32)PacketSwap(hi) << 16) | PacketSwap(lo);
    return actual == *expected;
}
static inline void PacketPut32(u8 *p,u32 x) { *(u16*)p=PacketSwap(x>>16); *(u16*)(p+2)=PacketSwap(x); }
static inline void PacketAddress(u8 *p) { extern M2C_UNK gLocalMacAddress; void MI_CpuCopy8(s32,u8*,s32); MI_CpuCopy8((s32)&gLocalMacAddress,p,6); }

/* Send `packet` over the current socket, together with the connection's queued
 * send data when it has any: the queued bytes go first, so this call returns 0
 * while they still only partly drain (the rest is moved to the front of the
 * queue), otherwise the packet's own bytes are sent and their count returned. */
u32 SendNetPacket(s32 packet, s32 length);

/* Bytes waiting to be read on the current socket: for a TLS socket the TLS
 * layer's own count, otherwise the bytes in the receive buffer.  Returns 0 when
 * nothing is queued, -1 while a TCP socket is not established (a datagram socket
 * is always readable, its byte being SOCK_KIND_UDP or SOCK_KIND_ICMP). */
s32 GetSocketReceivedDataSize(void);

/* Flush the current raw connection's pending send queue: if it still holds
 * queued bytes, send them on their own and clear the queue. */
void FlushPendingSendData(void);

/* Claim the stack's local address: run the stack's upkeep callback, send two
 * gratuitous ARP announcements for NETSTACK_LOCAL_IP, then poll the link every
 * ARP_RETRY_MS until an ARP reply announcing the address arrives (which ends the
 * step with status 4) or NETSTACK_ARP_TIMEOUT ticks pass without the link
 * coming up. */
void AnnounceLocalAddress(void);

void func_0201dd08(void);

#pragma opt_common_subs off
/* Builds a BOOTP/DHCP request packet at `packet`: a fixed header carrying a
 * fresh transaction id (also returned through `xidOut`), the local MAC address
 * as the client hardware address, and the options that follow the magic cookie
 * (message type `msgType`, client identifier, host name and the parameter
 * request list).  Returns the address just past the options. */
u8 *BuildDhcpPacket(u8 *packet, s32 msgType, s32 xidOut);
#pragma opt_common_subs reset
/* Grow a packet that ends at `end` and is `length` bytes long to `minLength` bytes
 * with `padByte` fill, and return the packet's new end. */
s32 PadPacket(s32 padByte, u32 minLength, s32 end, u32 length);

#pragma opt_common_subs off
/* Builds and sends a DHCPDISCOVER (message type 1) from gDhcpPacketBuffer:
 * when the client asked for an address before (NETSTACK_REQUESTED_IP), option 50
 * asks for it again; the options end with the end marker and the packet is
 * padded to DHCP_PACKET_MIN bytes before it is sent.  Returns the transaction
 * id the request was built with. */
s32 BuildDhcpDiscover(void);
#pragma opt_common_subs off
/* Build a DHCPREQUEST (message type 3) into gDhcpPacketBuffer and send it: on
 * the first attempt (mode 0) it asks for the address in gNetStack and names the
 * server that offered it; later attempts (renew/rebind) omit both options. The
 * packet is padded to DHCP_PACKET_MIN bytes before it is sent. */
s32 BuildDhcpRequest(s32 mode);
s32 func_0201e404(s32 arg0, s32 arg1) {
    u64 GetSystemTick(void);
    s32 GetSocketReceivedDataSize(void);
    void NetStackWaitIdle(void);
    s32 PeekSocketReceivedData(s32 *);
    s32 MacAddressesDiffer(u16 *, u16 *);
    void ConsumeConnectionReceivedData(s32);
    extern M2C_UNK gNetStack;
    extern M2C_UNK gLocalMacAddress;

    s32 slots[2];
    u32 timer;
    s32 result;
    s32 limit;
    s32 len;
    u8 *endb;
    u8 *cur;
    u8 *q;
    u8 tag;
    u32 combo;
    u32 now;
    u8 flen;
    u16 t0, t1;
    u32 xid;

    slots[0] = arg0;
    limit = (arg1 + 1) * 15;
    timer = (u32)(GetSystemTick() >> 16);
    result = 0;
    goto timer_check;

top_loop:
    if (GetSocketReceivedDataSize() == 0) {
        NetStackWaitIdle();
    } else {
        q = (u8 *)PeekSocketReceivedData(&slots[1]);
        if ((u32)slots[1] <= 0xF0) goto fail;
        if (q[0] != 2) goto fail;
        if (!PacketTransactionMatches((u16 *)(q+4), (u32 *)slots)) goto fail;
        if (MacAddressesDiffer((u16 *)(q + 0x1C), (u16 *)&gLocalMacAddress) != 0) goto fail;

        combo = PacketRead32(q+0x10);
        result = 3;

        cur = q + 0xF0;
        endb = q + slots[1];
        if (q[0xEC] != 0x63 || q[0xED] != 0x82 || q[0xEE] != 0x53) goto fail;
        cur = q + 0xF0;
        if (q[0xEF] != 0x63) goto fail;


        goto option_check;
        while (1) {
            if (tag == 0) goto option_check;
            switch (tag) {
            case 0x01:
                M2C_FIELD(&gNetStack, u32 *, 0x1C) =
                    PacketRead32(cur+1);
                break;
            case 0x03:
                M2C_FIELD(&gNetStack, u32 *, 0x2C) =
                    PacketRead32(cur+1);
                break;
            case 0x06:
                if (cur[0] < 8) {
                    M2C_FIELD(&gNetStack, u32 *, 0x64) = 0;
                } else {
                    M2C_FIELD(&gNetStack, u32 *, 0x64) =
                        PacketRead32(cur+5);
                }
                M2C_FIELD(&gNetStack, u32 *, 0x60) =
                    PacketRead32(cur+1);
                break;
            case 0x33:
                M2C_FIELD(&gNetStack, u32 *, 0x4c) = PacketRead32(cur+1);
                break;
            case 0x35:
                switch (cur[1]) {
                case 2:
                    result = 1;
                    M2C_FIELD(&gNetStack, u32 *, 0x34) = combo;
                    break;
                case 5:
                    result = 2;
                    M2C_FIELD(&gNetStack, u32 *, 0x50) = combo;
                    break;
                }
                break;
            case 0x36:
                M2C_FIELD(&gNetStack, u32 *, 0x20) =
                    PacketRead32(cur+1);
                break;
            default:
                break;
            }

            flen = cur[0];
            cur += flen + 1;
        option_check:
            if (cur >= endb) goto fail;
            tag = *cur++;
            if (tag == 0xFF) goto fail;
        }
        fail:
        ConsumeConnectionReceivedData(slots[1]);
    }

timer_check:
    if (M2C_FIELD(&gNetStack, s32 (**)(void), 0x48)() == 0) goto final;
    if (result != 0) goto final;
    now = (u32)(GetSystemTick() >> 16);
    if ((s32)(now - timer) < limit) goto top_loop;

final:
    return result;
}
#pragma opt_common_subs reset
/* Fetch an address offer: open a raw connection to the DHCP server, send
 * DHCPDISCOVER up to four times (each with a fresh transaction id) and return 1
 * once an OFFER arrives, otherwise 0.  The raw connection is closed either way. */
s32 DhcpDiscoverOffer(void);

/* Attempt up to four times to exchange a data packet with a peer.
 * On a peer-data match (result 2) record the peer's size info and return
 * success; otherwise halve the stored timeout and apply a mode-specific floor. */
s32 func_0201e7ac(u32 *out_size, s32 mode);

/* Send a DHCP RELEASE to the server this host took its address from: open a raw
 * connection to the DHCP server, build the release packet, end its options, pad
 * it to the minimum packet size and send it, then close the connection. */
void SendDhcpRelease(void);

/* Skip over a DNS name in a response: walk its length-prefixed labels and stop
 * after the two bytes of a compression pointer (top bits 11) or at the
 * terminating zero label; returns the pointer just past the name. */
u8 *DnsSkipName(u8 *p);

