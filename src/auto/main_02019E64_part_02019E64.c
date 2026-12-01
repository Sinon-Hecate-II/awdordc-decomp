/* Split from main_02019E64.c; original range 0x02019E64–0x0201A09C. */
#include "common.h"
#include "tcp_socket.h"
static inline void seed_network_random(unsigned long long seed) { extern s32 gNetStack; M2C_FIELD(&gNetStack,unsigned long long *,0x68)=seed; M2C_FIELD(&gNetStack,unsigned long long *,0x70)=0x5d588b656c078965ULL; M2C_FIELD(&gNetStack,unsigned long long *,0x78)=0x269ec3; }
typedef struct { u8 dest[6],src[6];u16 type;u8 pad14,hw;u8 proto,pad17;u16 sizes;u8 pad20,op;u8 sender[6];u16 shi,slo;u8 target[6];u16 thi,tlo; } Packet0201ACA0;

/* Layout of the 0xC0-byte connection-data block Download Play peers exchange:
 * a 16-bit word count heads it, its payload carries an 8-byte header at +0x50,
 * and it may only be handed on once its status word is clear. */
#define LINK_DATA_LENGTH  0x3C /* u16: amount of transfer data in the block, 0 = nothing */
#define LINK_DATA_STATUS  0x44 /* s32: nonzero while the block is not ready to be used */
#define LINK_DATA_HEADER  0x50 /* the header of the carried data */
#define LINK_DATA_ID_A    0x2348
#define LINK_DATA_ID_B    0xBD8A
#define LINK_DATA_VERSION 4    /* format version the receiver accepts */
typedef struct {
    u16 tag;     /* LINK_DATA_ID_A or LINK_DATA_ID_B */
    u8 pad[4];
    u16 extra;   /* LINK_DATA_VERSION */
} Func0201A09CBuf;

s32 func_02019e64(void *out, s32 *outCount, s8 *input, s32 *inCount, s32 (*callback)(u16 *,s32 *,const char *,s32 *)) {
extern u16 data_020f5574[];
u16 units[4];
s32 produced, consumed;
s32 outPos,outLimit,inPos,inLimit;
s32 i;
s32 result=0;
if(!input) return 2;
inPos=0;outPos=0;
if(inCount && *inCount>=0) inLimit=*inCount; else inLimit=0x7fffffff;
if(out && outCount && *outCount>=0) outLimit=*outCount; else outLimit=0x7fffffff;
while(outPos<outLimit && inPos<inLimit){
u32 ch;
s8 *cur=(s8 *)input+inPos;
produced=0;
ch=(u8)*cur;
if(ch==0)break;
if(ch<=0x7e){units[0]=ch;produced=consumed=1;}
else if(ch>=0xa1 && ch<=0xdf){units[0]=ch+0x3ec0+0xc000;produced=consumed=1;}
else {
s32 valid=0;
if((u32)(((u8)*cur^0x20)-0xa1)<0x3c){
s32 next=cur[1];
if(next!=0x7f && (u8)(next-0x40)<=0xbc)valid=1;
}
if(valid){
consumed=2;
if(inPos+2<=inLimit){
s32 lead=ch-((ch>=0xe0?0x40:0)+0x81);
units[0]=data_020f5574[lead*0xc0+(u8)cur[1]-0x40];
produced=units[0]!=0;
}
}
}
if(!produced){
if(!callback){result=3;break;}
consumed=inLimit-inPos;
produced=4;
result=callback(units,&produced,(char *)input+inPos,&consumed);
if(result)break;
}
if(inPos+consumed>inLimit || outPos+produced>outLimit)break;
if(out){
for(i=0;i<produced;i++){
u16 value=units[i];
u8 *dst=(u8 *)out+(outPos+i)*2;
dst[0]=value;
dst[1]=value>>8;
}
}
outPos+=produced;
inPos+=consumed;
}
if(inCount)*inCount=inPos;
if(outCount)*outCount=outPos;
return result;
}

/* Tells whether a Download Play connection-data block holds a usable transfer:
 * it must carry data, not be marked busy, and its 8-byte header at +0x50 must
 * have a known id and the supported format version. */
s32 IsConnectionDataValid(u8 *connData);

void func_0201a134(s32 arg0);

/* Wait between network-stack polls: sleep for the stack's configured poll
 * interval (NETSTACK_WAIT_INTERVAL), or just yield the thread when it is 0. */
void NetStackWaitIdle(void);

/* Default no-op callback for the network stack's optional slots: the packet
 * allocator (NETSTACK_ALLOC), the packet free (NETSTACK_FREE) and the upkeep
 * callback (NETSTACK_UPDATE) are pointed here when the caller supplies none. */
void NetStackNoOpCallback(void);

/* Default NETSTACK_POLL callback: report the link as always up. */
s32 NetStackPollAlwaysUp(void);

void func_0201a26c(void *arg0);

#pragma opt_common_subs off
/* Checks whether the network worker has finished; if it is still running, queues its wakeup once. */
void *IsNetworkTaskFinished(void);
#pragma opt_common_subs on

/* Install the callback used by the network stack to reap closed sockets. */
void NetStackSetClosedSocketReaper(s32 reaperCallback);

/* Stops the network workers: waits for the network task to finish and joins its
 * thread, terminates the receive thread, then clears the packet ring's reader
 * thread, buffer pointer and size so the stack is back to a stopped state. */
void NetworkStopWorkers(void);

/* Set both network worker threads (the receive thread and the network task) to
 * `priority`, and remember it as the priority new workers are created with. */
void SetNetworkThreadPriority(s32 priority);

/* Adds the 16-bit words of a buffer to a running one's-complement checksum and
 * folds the carries, so the caller can sum several buffers in a row before
 * ChecksumFinalize complements the total. Words are summed big-endian: a buffer
 * that starts at an odd address is summed byte by byte, an even one has its
 * host-order words byte-swapped around the sum, and a trailing odd byte counts as
 * the high half of a last word. */
u32 ChecksumAccumulate(u8 *data,u32 length,u32 sum);

/* Complement a running one's-complement checksum sum: returns ~sum, mapping a
 * zero result to 0xFFFF so a correct message still sums to CHECKSUM_VALID. */
s32 ChecksumFinalize(s32 sum);

/* Compute the 16-bit one's-complement internet checksum of the `length` bytes at
 * `data` (RFC 1071): accumulate the words, then complement the sum, as a message
 * header's checksum field expects it. */
s32 Checksum(u8 *data, s32 length);

/* True when the one's-complement checksum of a TCP/UDP segment plus its IPv4
 * pseudo header (source and destination addresses, protocol and length) does not
 * come out to 0xFFFF, i.e. the received segment is corrupt. */
s32 IsTransportChecksumBad(u8 *segment,s32 length,u8 *ipHeader,u32 protocol);

/* True when an IPv4 address is the limited broadcast or loopback address, or is
 * in this host's own subnet (same network bits under NETSTACK_SUBNET_MASK). */
s32 IsLocalSubnetAddress(s32 address);

/* The IPv4 address to send to in order to reach `destination`: the destination
 * itself when it is on this host's subnet, otherwise the default gateway. */
s32 GetIpNextHop(s32 destination);

/* True when `address` is this subnet's directed broadcast address: a local-subnet
   address whose host bits (those outside NETSTACK_SUBNET_MASK) are all set. */
s32 IsBroadcastAddress(s32 address);

/* True when `address` (host order) is an IPv4 multicast address (224.0.0.0/4). */
s32 IsMulticastAddress(u32 address);

/* True when an IPv4 destination address is one this host accepts: its own
 * address, loopback, a broadcast on its subnet, or a multicast group. */
s32 IsLocalDestinationAddress(s32 addr);

/* Compare two six-byte MAC addresses a 16-bit word at a time: returns nonzero
 * when they differ, 0 when they are the same. */
s32 MacAddressesDiffer(u16 *macA, u16 *macB);

/* Send one link-layer frame: rebuild its SNAP header from the shared template and
 * hand the frame to the WFC session, recording in the network stack whether the
 * send failed (a negative WFC result). */
void SendLinkFrame(u8 *frame, s32 frameLen, s32 extraData, s32 extraLen);

/* Append a link-layer frame to the network stack's transmit ring.  The record
 * is [u16 length][6-byte destination][6-byte source][frame+6 ..], where the
 * first six frame bytes (the SNAP header) are dropped and rebuilt from the link
 * addresses; an optional second buffer is appended as a trailer.  The frame must
 * carry the SNAP prefix and an IPv4 (0x0800) or ARP (0x0806) ethertype, and the
 * ring must have room for the whole record without wrapping it. */
void NetStackQueuePacket(s32 srcLink, s32 dstLink, s32 frame, s32 frameLen, s32 extraData, s32 extraLen);

/* Queue a network packet and wake the waiting sender task if it is still active. */
void NetStackQueueAndWakeSender(s32 sourceLink, s32 destinationLink, s32 frame, s32 frameLength);

/* Wait until a frame record is queued in the network stack's transmit ring,
   then return a pointer to its Ethernet frame (past the u16 record length) and
   store the frame length.  The record is left for the reader to consume. */
u8 *NetStackPeekFrame(s32 *out);

#pragma opt_strength_reduction off
/* Release the record at the network stack ring's read position: advance the read
 * offset by the record's leading u16 length and wrap it to the start once it
 * reaches the end of the ring, with interrupts disabled against the producer. */
void NetStackConsumeFrame(void);
#pragma opt_strength_reduction reset
/* Find the MAC address to send a frame to IPv4 address `ip`: our own for the
 * loopback or local address, the broadcast address for the broadcast and
 * multicast ones, else the ARP cache entry for the peer (whose age is
 * refreshed).  Returns 0 when the address has no cache entry. */
s32 FindArpMacAddress(s32 ip);

/* Build and send a 42-byte ARP-style announcement packet for `nodeId`, swapping byte order in the id fields. */
void SendArpRequest(s32 nodeId);

/* Find the MAC address of the peer at `ip`: announce ourselves up to
 * ARP_RESOLVE_ATTEMPTS times and, after each one, poll the ARP cache every
 * ARP_RETRY_MS for ARP_RESOLVE_WAITS rounds.  Gives up (0) if the local
 * address is torn down meanwhile or the peer never answers. */
s32 ResolveArpMacAddress(s32 ip);

