/* Split from main_0201DB20.c; original range 0x0201E078–0x0201E404. */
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
u8 *BuildDhcpPacket(u8 *packet, s32 msgType, s32 xidOut) {
    extern M2C_UNK gNetStack;
    extern M2C_UNK gLocalMacAddress;
    extern M2C_UNK gDhcpHostName;
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, s32);
    void MI_CpuCopy8(s32, u8 *, s32);
    u32 xid;

    MI_CpuFill8((s32)packet, 0, DHCP_OFF_OPTIONS);
    *(u16 *)packet = 0x101;
    packet[DHCP_OFF_HLEN] = 6;
    xid = NextPacketRandom();
    if (xidOut) *(u32 *)xidOut = xid;
    *(u16 *)(packet + DHCP_OFF_XID) = PacketSwap(xid >> 16);
    *(u16 *)(packet + DHCP_OFF_XID + 2) = PacketSwap(xid);
    *(u16 *)(packet + DHCP_OFF_CIADDR) = PacketSwap(M2C_FIELD(&gNetStack, u32 *, NETSTACK_LOCAL_IP) >> 16);
    *(u16 *)(packet + DHCP_OFF_CIADDR + 2) = PacketSwap(M2C_FIELD(&gNetStack, u32 *, NETSTACK_LOCAL_IP));
    MI_CpuCopy8((s32)&gLocalMacAddress, packet + DHCP_OFF_CHADDR, DHCP_HWADDR_LEN);
    *(u16 *)(packet + DHCP_OFF_OPTIONS) = DHCP_MAGIC_W0;
    *(u16 *)(packet + DHCP_OFF_OPTIONS + 2) = DHCP_MAGIC_W1;
    *(u16 *)(packet + DHCP_OFF_OPTIONS + 4) = 0x0135;
    packet[0xf2] = msgType;
    packet[0xf3] = DHCP_OPT_CLIENT_ID;
    packet[0xf4] = 7;
    packet[0xf5] = 1;
    MI_CpuCopy8((s32)&gLocalMacAddress, packet + 0xf6, DHCP_HWADDR_LEN);
    packet[0xfc] = DHCP_OPT_HOSTNAME;
    packet[0xfd] = 10;
    MI_CpuCopy8((s32)&gDhcpHostName, packet + 0xfe, 10);
    packet[0x108] = DHCP_OPT_PARAM_REQ;
    packet[0x109] = 3;
    packet[0x10a] = DHCP_OPT_SUBNET;
    packet[0x10b] = DHCP_OPT_ROUTER;
    packet[0x10c] = DHCP_OPT_DNS;
    return packet + 0x10d;
}
#pragma opt_common_subs reset
/* Grow a packet that ends at `end` and is `length` bytes long to `minLength` bytes
 * with `padByte` fill, and return the packet's new end. */
s32 PadPacket(s32 padByte, u32 minLength, s32 end, u32 length) {
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, s32);
    s32 extra;
    s32 newEnd;

    newEnd = end;
    if (length < minLength) {
        extra = minLength - length;
        MI_CpuFill8(newEnd, padByte, extra);
        newEnd += extra;
    }
    return newEnd;
}

#pragma opt_common_subs off
/* Builds and sends a DHCPDISCOVER (message type 1) from gDhcpPacketBuffer:
 * when the client asked for an address before (NETSTACK_REQUESTED_IP), option 50
 * asks for it again; the options end with the end marker and the packet is
 * padded to DHCP_PACKET_MIN bytes before it is sent.  Returns the transaction
 * id the request was built with. */
s32 BuildDhcpDiscover(void) {
extern M2C_UNK gNetStack; extern u8 gDhcpPacketBuffer[];
u8 *BuildDhcpPacket(u8 *,s32,s32);
u8 *p; s32 result; s32 base=(s32)gDhcpPacketBuffer;
p=BuildDhcpPacket((u8 *)base,DHCP_MSG_DISCOVER,(s32)&result);
if(M2C_FIELD(&gNetStack,u32 *,NETSTACK_REQUESTED_IP)) {
p[0]=DHCP_OPT_REQUESTED_IP; p[1]=4;
p[2]=(u16)(M2C_FIELD(&gNetStack,u32 *,NETSTACK_REQUESTED_IP)>>16)>>8;
p[3]=M2C_FIELD(&gNetStack,u32 *,NETSTACK_REQUESTED_IP)>>16;
p[4]=(u16)M2C_FIELD(&gNetStack,u32 *,NETSTACK_REQUESTED_IP)>>8;
p[5]=M2C_FIELD(&gNetStack,u32 *,NETSTACK_REQUESTED_IP);
p+=6;
}
*p++=DHCP_OPTION_END;
p=(u8 *)PadPacket(0,DHCP_PACKET_MIN,(s32)p,(s32)p-base);
SendNetPacket(base,(s32)p-base);
return result;
}
#pragma opt_common_subs off
/* Build a DHCPREQUEST (message type 3) into gDhcpPacketBuffer and send it: on
 * the first attempt (mode 0) it asks for the address in gNetStack and names the
 * server that offered it; later attempts (renew/rebind) omit both options. The
 * packet is padded to DHCP_PACKET_MIN bytes before it is sent. */
s32 BuildDhcpRequest(s32 mode) {
    extern M2C_UNK gNetStack;
    extern u8 gDhcpPacketBuffer[];
    u8 *BuildDhcpPacket(u8 *, s32, s32);
    s32 PadPacket(M2C_UNK, u32, s32, u32);
    u32 SendNetPacket(s32, s32);

    u8 *p;
    u16 addressHi;
    s32 result;
    s32 base = (s32) gDhcpPacketBuffer;

    p = BuildDhcpPacket((u8 *) base, DHCP_MSG_REQUEST, (s32) &result);
    if (mode == 0) {
        p[0] = DHCP_OPT_REQUESTED_IP; p[1] = 4;
        addressHi = M2C_FIELD(&gNetStack, u32 *, NETSTACK_REQUESTED_IP) >> 16;
        p[2] = addressHi >> 8;
        p[3] = M2C_FIELD(&gNetStack, u32 *, NETSTACK_REQUESTED_IP) >> 16;
        p[4] = (u16) M2C_FIELD(&gNetStack, u32 *, NETSTACK_REQUESTED_IP) >> 8;
        p[5] = M2C_FIELD(&gNetStack, u32 *, NETSTACK_REQUESTED_IP);
        p[6] = DHCP_OPT_SERVER_ID; p[7] = 4;
        addressHi = M2C_FIELD(&gNetStack, u32 *, NETSTACK_DHCP_SERVER) >> 16;
        p[8] = addressHi >> 8;
        p[9] = M2C_FIELD(&gNetStack, u32 *, NETSTACK_DHCP_SERVER) >> 16;
        p[10] = (u16) M2C_FIELD(&gNetStack, u32 *, NETSTACK_DHCP_SERVER) >> 8;
        p[11] = M2C_FIELD(&gNetStack, u32 *, NETSTACK_DHCP_SERVER);
        p += 12;
    }
    *p++ = DHCP_OPTION_END;
    p = (u8 *) PadPacket(0, DHCP_PACKET_MIN, (s32) p, (s32) p - base);
    SendNetPacket(base, (s32) p - base);
    return result;
}
s32 func_0201e404(s32 arg0, s32 arg1);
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

