/* Split from main_0201AE0C.c; original range 0x0201B338–0x0201B3E8. */
#include "common.h"
#include "tcp_socket.h"
#include "net_socket.h"

/* Updates the ARP cache for `ip`: refreshes the entry if the address is already
 * cached, otherwise (when `create`) stores `mac` in a free entry, or the oldest
 * one. Local, off-subnet and multicast addresses are ignored. */
void UpdateArpCache(void *mac,u32 ip,s32 create);

#pragma scheduling off
/* Build the Ethernet II header in front of the IPv4 packet `payload` and send the
 * frame on the link.  The type goes at header offset ETH_TYPE (0x0C, i.e. 2 bytes
 * before the packet).  For a unicast destination the header takes the MAC the ARP
 * cache resolves for its next hop (asking with an ARP request when it is missing:
 * no MAC means the frame is dropped); a multicast destination gets the
 * 01:00:5e:xx:xx:xx MAC built from the address.  The source is the local MAC. */
void SendEthernetFrame(void *payload, s32 payloadLen, M2C_UNK extraData, M2C_UNK extraLen, u32 dstIp, u16 ethType);
#pragma scheduling on
/* Finish the IPv4 header of one outgoing fragment (total length and
 * flags/fragment offset), checksum it, then either send it on the link or,
 * for loopback and multicast destinations, queue a copy on the local stack. */
void SendIpFragment(void *payload,s32 payloadLen,void *extraData,s32 extraLen,u32 dstIp,s32 fragmentField);

/* Sends an IPv4 packet whose 20-byte header sits just before `payload`: fills
 * the header from the network stack (protocol, local source address, a fresh
 * identification) and fragments both data buffers into chunks of at most 1480
 * payload bytes addressed to dstIp. */
void SendIpPacket(void *payload,u32 dataLen,void *data,u32 dataLen2,u32 dstIp,u8 protocol);

#pragma opt_common_subs off
void func_0201b338(void *a,u32 b,void *c) {
u32 ChecksumAccumulate(void *,u32,u32); s32 ChecksumFinalize(s32); void SendIpPacket(void *,u32,void *,u32,u32,u8); extern M2C_UNK gSocketManager,gNetStack;
void *p=(void *)M2C_FIELD(c,u32 *,0x4c); u16 id; s32 sum;
M2C_FIELD(p,u16 *,0x22)=8;
M2C_FIELD(p,u16 *,0x26)=M2C_FIELD(&gSocketManager,u32 *,4);
id=M2C_FIELD(&gNetStack,u16 *,4);
M2C_FIELD(p,u16 *,0x24)=0;
M2C_FIELD(c,u16 *,10)=id;
M2C_FIELD(&gNetStack,u16 *,4)++;
M2C_FIELD(p,u16 *,0x28)=id;
sum=ChecksumAccumulate((u8 *)p+0x22,8,0); sum=ChecksumAccumulate(a,b,sum); sum=ChecksumFinalize((u16)sum);
M2C_FIELD(p,u16 *,0x24)=(sum>>8)|(sum<<8);
SendIpPacket((u8 *)p+0x22,8,a,b,M2C_FIELD(c,u32 *,0x1c),1);
}
#pragma opt_common_subs reset
/* Builds and sends one UDP datagram on `conn`: writes the 12-byte IPv4
 * pseudo-header followed by the 8-byte UDP header (local and remote port,
 * length and checksum), checksums the header together with the payload and
 * hands both to SendIpPacket with protocol 17. */
void UdpSendSegment(void *payload,s32 dataLen,void *conn);

/* Build and send one TCP segment for a connection: fill in the TCP header (adding the MSS
   option on SYN), checksum the header together with its IP pseudo-header and the payload,
   then advance the connection's sequence number past the segment. */
void TcpSendSegment(void *payload,u32 dataLen,void *conn,u32 flags);

/* Turn the received ARP request `frame` into a reply in place and send it: the
 * request's sender becomes the reply's target, this host's MAC and IPv4 address
 * go in the sender fields, and the frame is sent back to the requester's MAC. */
void SendArpReply(void *frame);

#pragma optimization_level 2
#pragma opt_common_subs off
/* Handle a received ARP packet `frame` of `len` bytes that is not our own: if
 * it is a well-formed IPv4 ARP packet, learn the sender in the ARP cache,
 * answer a request addressed to our local address with a reply, and mark the
 * link ARP-resolved when the reply announcing our address arrives. */
void HandleArpPacket(void *frame, u32 len);
#pragma opt_common_subs reset
#pragma optimization_level 4
/* Answers an ICMP echo request: `ipHeader` is the received IPv4 header and
 * `icmp`/`len` the request message.  Resolve the sender's link address (asking
 * for it over ARP when the cache has no entry), then turn the message into an
 * echo reply with a fresh checksum and send it back. */
M2C_UNK SendIcmpEchoReply(void *ipHeader,u8 *icmp,s32 len);
#pragma optimization_level 4
/* Hand a received ICMP echo reply's payload to the socket waiting for it: the
 * first ICMP socket with the reply's id and remote address that holds no
 * pending datagram gets it (up to its capacity), and its task is woken. */
M2C_UNK IcmpSocketReceive(void *packet,u8 *ip,M2C_UNK ipLen);

/* Whether both IPv4 addresses are usable: neither the unspecified address
 * (0.0.0.0) nor the limited broadcast address (255.255.255.255). */
s32 IsValidIpAddressPair(s32 srcAddress, s32 dstAddress);

/* Handle a received ICMP message: `ipHeader` is the IPv4 header in front of the
 * `icmp` message of `len` bytes.  Drop the message unless its checksum is valid
 * and both of the header's addresses are usable; then give an echo reply to the
 * ICMP socket waiting for it, or answer an echo request. */
void HandleIcmpPacket(void *ipHeader, u8 *icmp, M2C_UNK len);

/* Return the raw connection of the listening TCP socket a received SYN is for:
 * walk the socket manager's list and take the first listening socket whose local
 * port is the segment's destination port and, when the socket is bound to a
 * peer, whose remote port and address are the segment's source. */
void *TcpFindListeningSocket(void *ipHeader, void *tcpHeader);

/* Whether the received TCP segment `segment` of the IP packet `ipHeader` belongs
 * to the connection `conn`: the segment's destination port must be the
 * connection's local port, and its source port and address the connection's
 * remote ones.  A UDP or ICMP socket never matches. */
s32 TcpConnectionMatchesSegment(void *ipHeader, void *segment, void *conn);

