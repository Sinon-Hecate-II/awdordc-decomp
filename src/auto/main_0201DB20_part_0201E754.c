/* Split from main_0201DB20.c; original range 0x0201E754–0x0201E944. */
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
s32 func_0201e404(s32 arg0, s32 arg1);
#pragma opt_common_subs reset
/* Fetch an address offer: open a raw connection to the DHCP server, send
 * DHCPDISCOVER up to four times (each with a fresh transaction id) and return 1
 * once an OFFER arrives, otherwise 0.  The raw connection is closed either way. */
s32 DhcpDiscoverOffer(void) {
    M2C_UNK OpenRawConnection();
    M2C_UNK SetConnectionEndpoint(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK ResetCurrentConnection();
    M2C_UNK CloseRawConnection();
    s32 BuildDhcpDiscover();
    s32 func_0201e404(s32, s32);
    s32 result;
    s32 attempt;

    ResetCurrentConnection();
    OpenRawConnection();
    SetConnectionEndpoint(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, -1);
    attempt = 0;
loop_1:
    result = func_0201e404(BuildDhcpDiscover(), attempt);
    if (result != 1) {
        attempt += 1;
        if (attempt < 4) {
            goto loop_1;
        }
    }
    CloseRawConnection();
    if (result == 1) {
        return 1;
    }
    return 0;
}

/* Attempt up to four times to exchange a data packet with a peer.
 * On a peer-data match (result 2) record the peer's size info and return
 * success; otherwise halve the stored timeout and apply a mode-specific floor. */
s32 func_0201e7ac(u32 *out_size, s32 mode) {
    s32 BuildDhcpRequest(s32);
    extern M2C_UNK gNetStack;
    s32 result;
    s32 attempt;
    u32 timeout;

    ResetCurrentConnection();
    OpenRawConnection();
    if (mode == 1) {
        SetConnectionEndpoint(0x44, 0x43, M2C_FIELD(&gNetStack, s32 *, 0x20));
    } else {
        SetConnectionEndpoint(0x44, 0x43, -1);
    }
    attempt = 0;
loop_4:
    result = func_0201e404(BuildDhcpRequest(mode), attempt);
    if (result == 0) {
        attempt += 1;
        if (attempt < 4) {
            goto loop_4;
        }
    }
    CloseRawConnection();
    if (result == 2) {
        *out_size = (u32) M2C_FIELD(&gNetStack, u32 *, 0x4C) >> 1;
        M2C_FIELD(&gNetStack, u32 *, 0x38) = (u32) ((u32) (M2C_FIELD(&gNetStack, u32 *, 0x4C) * 3) >> 3);
        return 1;
    }
    timeout = (u32) M2C_FIELD(&gNetStack, u32 *, 0x38) >> 1;
    M2C_FIELD(&gNetStack, u32 *, 0x38) = timeout;
    *out_size = timeout;
    switch (mode) {                                 /* irregular */
    case 1:
        if (timeout < 0x3CU) {
            *out_size = 1;
            M2C_FIELD(&gNetStack, u32 *, 0x38) = (u32) ((u32) M2C_FIELD(&gNetStack, u32 *, 0x4C) >> 3);
        }
        break;
    case 2:
        if (timeout < 0x3CU) {
            *out_size = 1;
        }
        break;
    }
    return 0;
}

/* Send a DHCP RELEASE to the server this host took its address from: open a raw
 * connection to the DHCP server, build the release packet, end its options, pad
 * it to the minimum packet size and send it, then close the connection. */
void SendDhcpRelease(void) {
    extern M2C_UNK gNetStack;
    extern u8 gDhcpPacketBuffer[];
    u8 *BuildDhcpPacket(u8 *, s32, s32);
    s32 p;
    s32 base;

    ResetCurrentConnection();
    OpenRawConnection();
    SetConnectionEndpoint(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, M2C_FIELD(&gNetStack, s32 *, NETSTACK_DHCP_SERVER));
    base = (s32)gDhcpPacketBuffer;
    p = (s32)BuildDhcpPacket((u8 *)base, DHCP_MSG_RELEASE, 0);
    M2C_FIELD(p, u8 *, 0) = DHCP_OPTION_END;
    p++;
    p = PadPacket(0, DHCP_PACKET_MIN, (s32)p, p - base);
    SendNetPacket((s32)base, p - base);
    CloseRawConnection();
}

/* Skip over a DNS name in a response: walk its length-prefixed labels and stop
 * after the two bytes of a compression pointer (top bits 11) or at the
 * terminating zero label; returns the pointer just past the name. */
u8 *DnsSkipName(u8 *p) {
    u32 len = *p++;
    while (len) {
        if ((len & 0xC0) == 0xC0) return p + 1;
        p += len;
        len = *p++;
    }
    return p;
}

