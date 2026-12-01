/* Split from main_0201CB4C.c; original range 0x0201CB4C–0x0201CE18. */
#include "common.h"
#include "net_socket.h"
#include "tcp_socket.h"

#pragma scheduling off
void *IpReassemblePacket(void *packet,s32 *done){
extern u8 data_021375b8[];extern s32 gNetStack;u64 GetSystemTick(void);void MI_CpuCopy8(void *,void *,u32);
u16 id;u32 head;u8 *freeSlot=0,*slot;u32 covered;u32 offset,end,ip,finalEnd;u32 flags,len,i,count;u16 a,b,t;u32 first;
*done=0;t=M2C_FIELD(packet,u16 *,6);flags=(u16)(((s32)t>>8)|(t<<8));
if(!(flags&0x3fff))return packet;
a=M2C_FIELD(packet,u16 *,14);b=M2C_FIELD(packet,u16 *,12);first=M2C_FIELD(packet,u8 *,0);
b=(u16)(((s32)b>>8)|(b<<8));a=(u16)(((s32)a>>8)|(a<<8));head=(first<<28)>>26;ip=(b<<16)|a;
id=M2C_FIELD(packet,u16 *,4);
slot=data_021375b8;
for(i=0;i<8;i++,slot+=0x38){
count=M2C_FIELD(slot,u16 *,4);
if(count&&M2C_FIELD(slot,u32 *,0)==ip&&M2C_FIELD(slot,u16 *,6)==id)break;
if(!count&&!freeSlot)freeSlot=slot;
}
t=M2C_FIELD(packet,u16 *,2);len=(u16)(((s32)t>>8)|(t<<8))-head;
offset=flags&0x1fff;end=len+offset*8;
if(i==8){
if(!freeSlot||end>4096)return 0;
slot=freeSlot;
M2C_FIELD(freeSlot,void **,0x34)=M2C_FIELD(&gNetStack,void *(**)(u32),0x14)(head+0x100e);
if(!M2C_FIELD(freeSlot,void **,0x34))return 0;
M2C_FIELD(freeSlot,u32 *,0)=ip;M2C_FIELD(freeSlot,u16 *,6)=id;M2C_FIELD(freeSlot,u16 *,8)=0;
M2C_FIELD(freeSlot,u32 *,0x2c)=(u32)(GetSystemTick()>>16);
M2C_FIELD(freeSlot,void **,0x30)=(u8 *)M2C_FIELD(freeSlot,void **,0x34)+14+head;
MI_CpuCopy8(packet,(u8 *)M2C_FIELD(freeSlot,void **,0x34)+14,head);
}
if(M2C_FIELD(slot,u16 *,4)==8||end>4096){
void (*release)(void *)=M2C_FIELD(&gNetStack,void (**)(void *),0x40);M2C_FIELD(slot,u16 *,4)=0;release(M2C_FIELD(slot,void **,0x34));return 0;
}
count=offset+((len+7)>>3);
if(!(flags&0x2000)){M2C_FIELD(slot,u16 *,10)=end;M2C_FIELD(slot,u16 *,8)=count;}
M2C_FIELD(slot+M2C_FIELD(slot,u16 *,4)*2,u16 *,12)=offset;
M2C_FIELD(slot+M2C_FIELD(slot,u16 *,4)*2,u16 *,28)=count;
M2C_FIELD(slot,u16 *,4)++;
MI_CpuCopy8((u8 *)packet+head,(u8 *)M2C_FIELD(slot,void **,0x30)+offset*8,len);
id=M2C_FIELD(slot,u16 *,8);if(!id)return 0;
count=M2C_FIELD(slot,u16 *,4);i=covered=0;
while(i<count){u8 *p=slot+i*2;if(M2C_FIELD(p,u16 *,12)<=covered&&covered<M2C_FIELD(p,u16 *,28)){covered=M2C_FIELD(p,u16 *,28);i=0;}else i++;}
if(covered<id)return 0;
freeSlot=M2C_FIELD(slot,u8 **,0x34);
t=M2C_FIELD(slot,u16 *,10)+(M2C_FIELD(freeSlot,u8 *,14)&15)*4;
M2C_FIELD(freeSlot,u16 *,16)=((s32)t>>8)|(t<<8);
M2C_FIELD(slot,u16 *,4)=0;*done=1;return freeSlot+14;
}
#pragma scheduling on
/* Receives one IPv4 packet (ipHeader, packetLength bytes) from the link layer:
 * drops a packet whose destination is not this host, whose length or header
 * checksum is wrong, refreshes the ARP cache for the sender, reassembles the
 * fragments and hands the payload to the UDP, ICMP or TCP receive path. */
void IpReceivePacket(u8 *ipHeader, s32 packetLength);

/* The network receive thread's body: take the next Ethernet frame from the
 * stack's receive ring, hand an IPv4 or ARP frame to its handler, consume the
 * record, forever. */
void NetReceiveThreadMain(void);

u16 AllocateLocalPort(void);

/* Advance the network stack's 64-bit LCG and return the high 32 bits of the new state. */
s32 NetStackRandom(void);

/* Point the scheduler's running socket object at `connection`, the raw socket the
 * network stack sends and receives on. */
void SetCurrentRawConnection(s32 connection);

/* Clear the raw connection the scheduler's running socket object works on, so
 * the stack stops sending and receiving on it. */
void ClearCurrentRawConnection(void);

/* Open the current socket as a raw, connectionless one for a plain
 * request/response exchange (DHCP, DNS): mark it listening for a reply and drop
 * any received data still buffered. */
void OpenRawConnection(void);

/* Point the current socket's connection at the given peer: stage the peer port
 * and address and commit them (a loopback peer takes the link's own address),
 * then set the local port, allocating a free one when the caller passes none. */
void SetConnectionEndpoint(s32 localPort, s32 peerPort, s32 peerAddr);

/* Reset the current socket's connection so it can be reused: give it back its
 * owning socket object and clear its state, receive length, pending send data and
 * data callback. */
void ResetCurrentConnection(void);

/* Detach the current raw connection from its owning socket object by clearing the
 * connection's owner field. */
void CloseRawConnection(void);

/* Attach the raw socket the network stack is running on to `thread` (a send
 * connection's thread), so both directions work on the same socket. */
void SetThreadRawConnection(void *thread);

/* Prepare a socket connection to wait for its peer: hand it a fresh random initial
 * sequence number (used as the send position too), mark it listening, then wake
 * its socket task and block until the task has taken the connection. */
void SocketStartListen(void *conn);

/* Set the receive callback on the connection the running socket object works on. */
void SocketSetReceiveCallback(s32 callback);

/* Start listening on the running socket object's connection: run the TLS server
 * handshake when its payload is TLS-wrapped, a plain TCP listen otherwise. */
void ListenTransport(void);

/* Opens a TCP connection: pick an initial send sequence, enter SYN_SENT, note
 * the tick and send the SYN segment, then wait (under the interrupt lock) for
 * the peer to answer, retrying the handshake up to three times.  Returns 0 once
 * the connection is established, 1 when the link is down or every attempt
 * timed out. */
s32 TcpConnect(void *conn);

/* Connect the running socket object's socket on its own transport: TLS when the
 * socket wraps its payload in TLS records, a plain TCP connect otherwise.
 * Returns 1 when the socket object has no socket. */
s32 ConnectTransport(void);

/* Report the endpoint of the socket's connection once its transport is up (a TCP
 * stream established or a raw connection listening): *portOut gets the peer port,
 * *localAddrOut the local address, and the peer address is returned. 0 while the
 * socket has no such connection. */
s32 GetSocketEndpoints(u16 *portOut,u32 *localAddrOut);

/* Start closing a TCP connection: a connection in SYN_RCVD or ESTABLISHED sends
 * its FIN (with ACK) and moves to FIN_WAIT1, a closed one does nothing, and any
 * other state is answered with a bare ACK. */
void TcpCloseConnection(void *conn);

void CloseTransport(void);

void WaitForTlsCloseNotify(void);

/* Waits for a datagram connection's pending datagram (an ICMP reply): reports
 * the datagram's byte length in sizeOut and returns the connection's receive
 * buffer it sits in.  Sleeps until the connection has one, first asking its
 * task to service the connection. */
s32 PeekDatagramReceivedData(s32 *sizeOut, void *connection);

/* Peek at what a raw connection has received: when it has no data and is still
 * established, ask its task for some and sleep until the data arrives (or the
 * connection closes).  Reports the byte count in sizeOut and returns the
 * receive buffer, or reports 0 and returns 0 when nothing is available. */
s32 PeekReceivedData(u32 *sizeOut, M2C_UNK connection);

/* Peek at the current socket's received data without consuming it: a datagram
 * (UDP/ICMP) raw connection waits for and returns its pending datagram, a TLS
 * connection returns its pending record, and anything else returns its
 * established TCP receive window.  The byte count goes to sizeOut; a socket with
 * no current connection reports sizeOut 0 and returns 0. */
s32 PeekSocketReceivedData(s32 *sizeOut);

void ConsumeReceivedData(u32 arg0, void *arg1);

/* Consume `count` bytes of the current socket's received data: a TLS socket drops
 * them from its pending record, any other socket from its receive buffer. */
void ConsumeConnectionReceivedData(u32 count);

s32 TcpSendBuffer(M2C_UNK data, s32 length, M2C_UNK socket, s32 probe);

/* Send the first buffer through the TCP socket; when that made progress and a
 * second buffer is given, send that one too (in normal, non-probe mode). */
void TcpSendBuffers(M2C_UNK src1, s32 len1, M2C_UNK src2, s32 len2, s32 sock, s32 probe);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Sends up to two buffers through the TCP socket until the link stops accepting
 * data or 0x9F ticks pass without progress; returns the number of bytes sent. */
s32 TcpSendData(s32 src1, s32 len1, s32 src2, s32 len2, void *sock);
#pragma pop
/* Send up to two buffers through the current socket: a UDP (kind 10) or ICMP
 * (kind 11) socket sends each buffer as its own datagram, while a stream socket
 * (TLS or plain TCP) sends both in one call.  Returns the bytes sent, or 0 when
 * the socket or the link is unavailable. */
s32 SendSocketData(s32 src1,s32 len1,s32 src2,s32 len2);

