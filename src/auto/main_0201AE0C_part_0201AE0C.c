/* Split from main_0201AE0C.c; original range 0x0201AE0C–0x0201B338. */
#include "common.h"
#include "tcp_socket.h"
#include "net_socket.h"

/* Updates the ARP cache for `ip`: refreshes the entry if the address is already
 * cached, otherwise (when `create`) stores `mac` in a free entry, or the oldest
 * one. Local, off-subnet and multicast addresses are ignored. */
void UpdateArpCache(void *mac,u32 ip,s32 create){
u64 GetSystemTick(void);s32 IsLocalSubnetAddress(u32);s32 IsMulticastAddress(u32);
M2C_UNK MI_CpuCopy8(M2C_UNK*,void*,M2C_UNK);
extern M2C_UNK gNetStack,gArpCache,gArpCacheAge;
u16 now;u32 i,best;u8 *entry;s32 age,off;s32 delta;
if(ip==0x7f000001 || ip==M2C_FIELD(&gNetStack,u32*,NETSTACK_LOCAL_IP))return;
if(!IsLocalSubnetAddress(ip))return;
if(IsMulticastAddress(ip))return;
now=GetSystemTick()>>16;
entry=(u8*)&gArpCache;
for(i=0;i<ARP_CACHE_COUNT;i++,entry+=ARP_CACHE_STRIDE){
if(ip==M2C_FIELD(entry,u32*,ARP_CACHE_ADDR)){
off=i*ARP_CACHE_STRIDE;M2C_FIELD(&gArpCacheAge,u16*,off)=now;
MI_CpuCopy8(mac,(u8*)&gArpCache+off+ARP_CACHE_MAC,6);return;
}}
if(!create)return;
age=0;entry=(u8*)&gArpCache;best=0;i=0;
do{
if(!M2C_FIELD(entry,u32*,ARP_CACHE_ADDR)){best=i;break;}
delta=now-M2C_FIELD(entry,u16*,ARP_CACHE_AGE);entry+=ARP_CACHE_STRIDE;
if(age<(s16)delta){best=i;age=(u16)delta;}
i++;
}while(i<ARP_CACHE_COUNT);
off=best*ARP_CACHE_STRIDE;M2C_FIELD(&gArpCache,u32*,off)=ip;
MI_CpuCopy8(mac,(u8*)&gArpCache+off+ARP_CACHE_MAC,6);
M2C_FIELD(&gArpCacheAge,u16*,off)=now;
}

#pragma scheduling off
/* Build the Ethernet II header in front of the IPv4 packet `payload` and send the
 * frame on the link.  The type goes at header offset ETH_TYPE (0x0C, i.e. 2 bytes
 * before the packet).  For a unicast destination the header takes the MAC the ARP
 * cache resolves for its next hop (asking with an ARP request when it is missing:
 * no MAC means the frame is dropped); a multicast destination gets the
 * 01:00:5e:xx:xx:xx MAC built from the address.  The source is the local MAC. */
void SendEthernetFrame(void *payload, s32 payloadLen, M2C_UNK extraData, M2C_UNK extraLen, u32 dstIp, u16 ethType) {
M2C_UNK MI_CpuCopy8(M2C_UNK *,void *,M2C_UNK);
s32 GetIpNextHop(u32); s32 IsMulticastAddress(u32);
M2C_UNK SendLinkFrame(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK);
M2C_UNK *FindArpMacAddress(void); M2C_UNK *ResolveArpMacAddress(s32);
extern M2C_UNK gLocalMacAddress;
M2C_UNK *destMac; s32 nextHop;
M2C_FIELD(payload,u16 *,-2)=(ethType>>8)|(ethType<<8);
if(!IsMulticastAddress(dstIp)){
nextHop=GetIpNextHop(dstIp);if(!nextHop)return;
destMac=FindArpMacAddress();
if(!destMac)destMac=ResolveArpMacAddress(nextHop);
if(!destMac)return;
MI_CpuCopy8(destMac,(u8 *)payload-14,6);
}else{
M2C_FIELD(payload,u8 *,-14)=1;
M2C_FIELD(payload,u8 *,-13)=0;
M2C_FIELD(payload,u8 *,-12)=0x5e;
M2C_FIELD(payload,u8 *,-11)=(dstIp>>16)&127;
M2C_FIELD(payload,u8 *,-10)=dstIp>>8;
M2C_FIELD(payload,u8 *,-9)=dstIp;
}
MI_CpuCopy8(&gLocalMacAddress,(u8 *)payload-8,6);
SendLinkFrame((u8 *)payload-14,payloadLen+14,extraData,extraLen);
}
#pragma scheduling on
/* Finish the IPv4 header of one outgoing fragment (total length and
 * flags/fragment offset), checksum it, then either send it on the link or,
 * for loopback and multicast destinations, queue a copy on the local stack. */
void SendIpFragment(void *payload,s32 payloadLen,void *extraData,s32 extraLen,u32 dstIp,s32 fragmentField){
s32 OS_DisableInterrupts(void);void OS_RestoreInterrupts(s32);
M2C_UNK MI_CpuCopy8(M2C_UNK*,void*,M2C_UNK);
s32 Checksum(u8*,s32);s32 IsMulticastAddress(u32);
M2C_UNK NetStackQueuePacket(void*,void*,void*,s32,s32,s32);
extern M2C_UNK gNetStack,gLinkHeaderTemplate,gLocalMacAddress;
u16 totalLen,fragField;s32 sum,interrupts;
totalLen=payloadLen+IP_HEADER_SIZE+extraLen;fragField=fragmentField;
M2C_FIELD(payload,u16*,-IP_HEADER_SIZE+2)=((s32)totalLen>>8)|(totalLen<<8);
M2C_FIELD(payload,u16*,-IP_HEADER_SIZE+6)=((s32)fragField>>8)|(fragField<<8);
M2C_FIELD(payload,u16*,-IP_HEADER_SIZE+10)=0;
sum=Checksum(payload-IP_HEADER_SIZE,IP_HEADER_SIZE);
M2C_FIELD(payload,u16*,-IP_HEADER_SIZE+10)=(sum>>8)|(sum<<8);
if(dstIp!=IP_LOOPBACK && dstIp!=M2C_FIELD(&gNetStack,u32*,NETSTACK_LOCAL_IP))SendEthernetFrame(payload-IP_HEADER_SIZE,payloadLen+IP_HEADER_SIZE,extraData,extraLen,dstIp,ETH_TYPE_IPV4);
if(dstIp!=IP_LOOPBACK && dstIp!=M2C_FIELD(&gNetStack,u32*,NETSTACK_LOCAL_IP)){if(!IsMulticastAddress(dstIp))return;}
MI_CpuCopy8(&gLinkHeaderTemplate,payload-(IP_HEADER_SIZE+LINK_HEADER_SIZE),LINK_HEADER_SIZE);
interrupts=OS_DisableInterrupts();
NetStackQueuePacket(&gLocalMacAddress,&gLocalMacAddress,payload-(IP_HEADER_SIZE+LINK_HEADER_SIZE),payloadLen+IP_HEADER_SIZE+LINK_HEADER_SIZE,extraData,extraLen);
OS_RestoreInterrupts(interrupts);
}

/* Sends an IPv4 packet whose 20-byte header sits just before `payload`: fills
 * the header from the network stack (protocol, local source address, a fresh
 * identification) and fragments both data buffers into chunks of at most 1480
 * payload bytes addressed to dstIp. */
void SendIpPacket(void *payload,u32 dataLen,void *data,u32 dataLen2,u32 dstIp,u8 protocol){
extern M2C_UNK gNetStack;
u32 chunk;u16 dstIpLo,srcIpLo,srcIpHi,dstIpHi,fragOffset;s32 unused;u32 remaining2,remaining1;void *dataPtr,*firstData;
M2C_FIELD(payload,s8 *,-20)=0x45;
fragOffset=0;M2C_FIELD(payload,s8 *,-19)=0;
M2C_FIELD(&gNetStack,u16 *,NETSTACK_IP_ID)=(u16)(M2C_FIELD(&gNetStack,u16 *,NETSTACK_IP_ID)+1);
M2C_FIELD(payload,s16 *,-16)=(s16)(((s32)M2C_FIELD(&gNetStack,u16 *,NETSTACK_IP_ID)>>8)|(M2C_FIELD(&gNetStack,u16 *,NETSTACK_IP_ID)<<8));
M2C_FIELD(payload,u8 *,-12)=0x80;M2C_FIELD(payload,u8 *,-11)=protocol;
dstIpHi=(u16)(dstIp>>16);srcIpHi=(u16)(M2C_FIELD(&gNetStack,u32 *,NETSTACK_LOCAL_IP)>>16);
M2C_FIELD(payload,s16 *,-8)=(s16)(((s32)srcIpHi>>8)|(srcIpHi<<8));
srcIpLo=(u16)M2C_FIELD(&gNetStack,u32 *,NETSTACK_LOCAL_IP);dstIpLo=(u16)dstIp;
M2C_FIELD(payload,s16 *,-6)=(s16)(((s32)srcIpLo>>8)|(srcIpLo<<8));
remaining1=dataLen;M2C_FIELD(payload,s16 *,-4)=(s16)(((s32)dstIpHi>>8)|(dstIpHi<<8));
firstData=data;remaining2=dataLen2;
M2C_FIELD(payload,s16 *,-2)=(s16)(((s32)dstIpLo>>8)|(dstIpLo<<8));
if(remaining1>IP_MAX_FRAGMENT_PAYLOAD){
dataPtr=payload;
if(remaining1>IP_MAX_FRAGMENT_PAYLOAD){do{SendIpFragment(payload,0,dataPtr,IP_MAX_FRAGMENT_PAYLOAD,dstIp,fragOffset|IP_FLAG_MOREFRAGMENTS);dataPtr+=IP_MAX_FRAGMENT_PAYLOAD;remaining1-=IP_MAX_FRAGMENT_PAYLOAD;fragOffset+=IP_MAX_FRAGMENT_PAYLOAD/IP_FRAGMENT_UNIT;}while(remaining1>IP_MAX_FRAGMENT_PAYLOAD);}
if(remaining1){if(remaining2)SendIpFragment(payload,0,dataPtr,remaining1,dstIp,fragOffset|IP_FLAG_MOREFRAGMENTS);else SendIpFragment(payload,0,dataPtr,remaining1,dstIp,fragOffset);
fragOffset+=remaining1>>3;remaining1=0;}}
if(remaining1+remaining2>IP_MAX_FRAGMENT_PAYLOAD){do{chunk=IP_MAX_FRAGMENT_PAYLOAD-remaining1;SendIpFragment(payload,remaining1,firstData,chunk,dstIp,fragOffset|IP_FLAG_MOREFRAGMENTS);remaining2-=chunk;remaining1=0;firstData+=chunk;fragOffset+=IP_MAX_FRAGMENT_PAYLOAD/IP_FRAGMENT_UNIT;}while(remaining2>IP_MAX_FRAGMENT_PAYLOAD);}
if(remaining1+remaining2==0)return;
SendIpFragment(payload,remaining1,firstData,remaining2,dstIp,fragOffset);
}

#pragma opt_common_subs off
void func_0201b338(void *a,u32 b,void *c);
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

