/* Split from main_0201DB20.c; original range 0x0201DD08–0x0201E078. */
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

void func_0201dd08(void) {
    extern M2C_UNK gNetStack;
    extern M2C_UNK gSocketManager;
    extern u8 data_02137370[];
    extern u8 data_021375b8[];
    extern u8 data_0213793c[];
    extern u8 data_021377bc[];
    extern u8 gArpCache[];
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, s32);
    u64 GetSystemTick(void);
    void SleepMilliseconds(s32);
    void AnnounceLocalAddress(void);
    s32 DhcpDiscoverOffer(void);
    s32 func_0201e7ac(u32 *, s32);
    void func_0201a134(s32);
    void SetCurrentRawConnection(void *);
    void ClearCurrentRawConnection(void);
    void SendArpRequest(s32);
    void func_020251b8(u32);
    void SendDhcpRelease(void);
    void TaskWake(void *);

    s32 state;
    u32 wait;
    register s32 flag;
    register s32 count;
    u32 tick;

    M2C_FIELD(&gNetStack, u32 *, 0x44) = 0;
    MI_CpuFill8((s32)data_02137370, 0, 0x64);
    M2C_FIELD(&gNetStack, s32 *, 0x11c) = 0x180;
    M2C_FIELD(&gNetStack, void **, 0x120) = data_0213793c;
    M2C_FIELD(&gNetStack, s32 *, 0x128) = 0x180;
    M2C_FIELD(&gNetStack, void **, 0x12c) = data_021377bc;
    SetCurrentRawConnection(data_02137370);
    count = 1;
    flag = 1;
    wait = M2C_FIELD(&gNetStack, s32 *, 0xc) = 1;
    state = 0;
    for (;;) {
        SleepMilliseconds(0x3e8);
        if (M2C_FIELD(&gNetStack, u32 *, 0x44) != 0) break;
        tick = (u32)(GetSystemTick() >> 16);
        if (M2C_FIELD(&gNetStack, s32 (**)(void), 0x48)() != 0) {
            if (--wait == 0) {
                if (M2C_FIELD(&gNetStack, u32 *, 0x10) & 1) {
                    if (state == 0) {
                        AnnounceLocalAddress();
                        state = 1;
                    }
                } else {
                    switch (state) {
                    case 0:
                        if (flag) {
                            M2C_FIELD(&gNetStack, s32 *, 0xc) = 2;
                            flag = 0;
                        }
                        if (DhcpDiscoverOffer()) {
                            if (func_0201e7ac(&wait, 0)) goto connected;
                        }
                        AnnounceLocalAddress();
                        state = 3;
                        break;
                    connected:
                        state = 1;
                        break;
                    case 1:
                        if (!func_0201e7ac(&wait, 1)) {
                            if (wait < 0x3c) state = 2;
                        }
                        break;
                    case 2:
                        if (func_0201e7ac(&wait, 2)) {
                            state = 1;
                        } else if (wait < 0x3c) {
                            func_0201a134(3);
                            count = 1;
                            wait = 1;
                            state = 0;
                        }
                        break;
                    case 3:
                        break;
                    }
                }
            }
        } else {
            func_0201a134(1);
            count = 1;
            wait = 1;
            state = 0;
        }
        {
            s32 i;
            u8 *e = gArpCache;
            for (i = 0; i < 8; i++, e += 0xc) {
                if (M2C_FIELD(e, u32 *, 0) != 0) {
                    if ((s16)(tick - M2C_FIELD(e, u16 *, 0xa)) > 0x3bd) {
                        M2C_FIELD(e, u32 *, 0) = 0;
                    }
                }
            }
        }
        { s32 address = M2C_FIELD(&gNetStack, s32 *, 0x2c);
        if (address != 0) {
            if (--count == 0) {
                SendArpRequest(address);
                count = 0x69;
            }
        }
        }
        {
            void *node = M2C_FIELD(&gSocketManager, void **, 8);
            while (node) {
                u8 *obj = M2C_FIELD(node, u8 **, 0xa4);
                if (obj && M2C_FIELD(obj, u32 *, 0)) {
                    s32 kind = M2C_FIELD(obj, u8 *, 8);
                    if (kind == 3 && (s32)(tick - M2C_FIELD(obj, u32 *, 0x10)) > 0x27) {
                            M2C_FIELD(obj, u8 *, 8) = 1;
                            M2C_FIELD(obj, u16 *, 0x18) = M2C_FIELD(obj, u16 *, 0x1a);
                            M2C_FIELD(obj, u32 *, 0x1c) = M2C_FIELD(obj, u32 *, 0x20);
                    } else if (kind == 2 && (s32)(tick - M2C_FIELD(obj, u32 *, 0x10)) > 0x27) {
                            if (M2C_FIELD(obj, u32 *, 4) == 1) {
                                M2C_FIELD(obj, u8 *, 8) = 0;
                                M2C_FIELD(obj, u32 *, 4) = 0;
                                TaskWake(M2C_FIELD(obj, void **, 0));
                            }
                    } else if (kind != 4 && M2C_FIELD(obj, u32 *, 4) == 2) {
                        M2C_FIELD(obj, u32 *, 4) = 0;
                        TaskWake(M2C_FIELD(obj, void **, 0));
                    }
                }
                node = M2C_FIELD(node, void **, 0x68);
            }
        }
        {
            u8 *e;
            s32 i;
            e = data_021375b8;
            for (i = 0; i < 8; i++, e += 0x38) {
                if (M2C_FIELD(e, u16 *, 4) != 0) {
                    if ((s32)(tick - M2C_FIELD(e, u32 *, 0x2c)) > 0xef) {
                        ((void (*)(u32))M2C_FIELD(&gNetStack, u32 *, 0x40))(M2C_FIELD(e, u32 *, 0x34));
                        M2C_FIELD(e, u16 *, 4) = 0;
                    }
                }
            }
        }
        func_020251b8(tick);
        if (M2C_FIELD(&gNetStack, u32 *, 0x3c) != 0) {
            ((void (*)(void))M2C_FIELD(&gNetStack, u32 *, 0x3c))();
        }
    }
    if (!(M2C_FIELD(&gNetStack, u32 *, 0x10) & 1) && state != 3) SendDhcpRelease();
    ClearCurrentRawConnection();
}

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

