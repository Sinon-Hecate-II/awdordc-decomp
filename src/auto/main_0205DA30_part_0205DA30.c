/* Split from main_0205DA30.c; original range 0x0205DA30–0x0205DC78. */
#include "common.h"
#include "natneg.h"
#include "qr2.h"
#include "net_socket.h"

typedef struct { u8 bytes[6]; } NetworkAddress6;
typedef struct { NetworkAddress6 address; u8 type,length; u32 ip; u8 reserved,value,flag,addr[4],port[2]; char name[64]; } NetworkHandshakePacket;
typedef struct { u8 bytes[20]; } NetworkPacket20Bytes;
typedef struct { NetworkAddress6 address; u8 type, length; u32 ip, value; u16 port; u8 flag, mode; } NetworkPacket20;
typedef struct { u8 bytes[21]; } NetworkPacket21Bytes;
typedef struct { NetworkAddress6 address; u8 type, length; u32 ip; u8 reserved, value; u8 tail[7]; } NetworkPacket21;
extern NetworkAddress6 gNatNegMagic;

#pragma opt_propagation off
/* Build and send a NAT-negotiation connect-pong packet (kind 7) to the peer: the
 * six magic bytes, the packet type, the peer's address, its remote address and
 * byte-swapped port and its flag/mode bytes. The peer's deadline is pushed out
 * by 700 ms, its retry budget is set to 12 and its second flag is set when the
 * first one is. The register-bound locals reproduce the original allocation. */
void NatNeg_SendConnectPong(void *peer);
#pragma opt_propagation reset
/* The IPv4 address of `hostName`: its numeric form when it is an address,
 * otherwise the first address ghiResolveHostname looks up.  0 when the name
 * does not resolve. */
s32 ResolveHostNameAddress(M2C_UNK hostName);

/* The IPv4 address of the NAT-negotiation `serverName`: resolve `hostName`, or
 * first build the service-qualified name "<service name>.<server name>" into a
 * local buffer when none was given. */
s32 NatNeg_ResolveServerAddress(void *hostName, s32 serverName);

/* Resolve the addresses of the two NAT-negotiation servers: look up each
 * server's host name, falling back to the built-in natneg1/natneg2 host names
 * when the manager has none.  Returns 1 once both are resolved, 0 when either
 * lookup failed. */
s32 NatNeg_ResolveServers(void);

#pragma scheduling off
extern void NatNeg_FreePeer(s32 *);
/* Start NAT negotiation for one peer: allocate its record, keep the socket the
 * reports go through, the peer address, the join flag and the three callbacks,
 * open the peer's own UDP socket and send the initial requests.  Returns 0 when
 * started, 1 when no peer record is free, 2 when the service-availability lookup
 * is not idle or the socket cannot be opened, and 3 while the NATNEG server names
 * are still being resolved (the caller retries). */
s32 NatNeg_BeginNegotiation(s32 reportSocket, s32 peerAddress, s32 isJoin, s32 event, s32 send, s32 data);
#pragma scheduling reset
/* Release the NAT-negotiation peer the caller's address selects (it is still in
 * r0 when FindNatNegPeer is called): close the peer's socket and mark it
 * finished, so the peer poll frees it. */
void NatNeg_ReleasePeer(void);

/* Polls one NAT-negotiation peer: drains its socket, retries the current step
   when the deadline passes, and releases the peer on completion or timeout. */
void UpdateNatNegPeer(void *peer);

/* Polls every NAT-negotiation peer once per network frame: walks the manager's
 * peer vector from the last record back to the first and lets UpdateNatNegPeer
 * drain and advance each one. Does nothing before any peer has been created. */
void NatNeg_Think(void);

#pragma scheduling off
/* Answers a connect ping: builds a 21-byte connect ack (kind 6) holding the magic
 * bytes, the peer's address as its cookie and the low byte of its echoed value,
 * and sends it to the address the ping came from. */
M2C_UNK NatNeg_SendConnectAck(void *peer, M2C_UNK fromAddress);
#pragma scheduling reset
/* Handle a CONNECT_PING from another peer: when the sender is still in its connect
 * step (packet mode 0) answer it with a connect ack; then, unless the peer itself
 * has already moved past its connect step, either report the packet's mode as send
 * kind 1..3 and release the peer, or take the sender's address and port as the
 * peer's remote ones, clear the retries, move to the connect step and answer with
 * a connect pong. */
void NatNeg_HandleConnectPing(void *peer, void *packet, void *fromAddress);

/* NatNeg_HandleConnectPong: handles a CONNECT_PONG packet from a peer — records
   the packet's source address and port as the peer's remote address, then either
   re-sends a pong or, in the connect step, moves on to the report step and tells
   the send callback. */
void NatNeg_HandleConnectPong(void *peer, void *packet, void *fromAddress);

/* Handles the two partner packets of the NAT negotiation: an INIT_ACK (kind 1)
   records which of the partner's three responses arrived, and once all of them
   have the peer moves on to its connect step (state 1, a 10 s deadline and an
   event 1 report); an ERT_TEST (kind 2) is answered by turning the packet into
   an ERT_ACK (kind 3) and sending it back to the peer's address and port. */
void NatNeg_HandleInitAndErt(void *peer, void *packet, void *fromAddress);

/* Dispatches one received NAT-negotiation packet: checks the magic, copies the
   packet into a local 20- or 21-byte buffer according to its kind, looks the peer
   up by the (byte-swapped) source address and hands it to that kind's handler. */
void HandleNatNegPacket(u8 *packet,s32 length,M2C_UNK fromAddress);

#pragma push
#pragma opt_strength_reduction off
/* Creates and fills a GameSpy QR2 connection record: allocates a 0x110-byte
 * record (or uses the static default when outConnection is NULL), stores the
 * socket, game/player names, local port, state callbacks and NAT-negotiation
 * flag, seeds the random local address bytes, refreshes the local IP list and
 * resolves the master server for the record's request id. Returns 0, or 3 when
 * the master server cannot be resolved. */
s32 Qr2_CreateConnection(u8 **outConnection, s32 socket, s32 localPort, s32 gameName, s32 playerName, s32 reportToMaster, s32 natNeg, s32 appendKeyCb, s32 appendIdx1Cb, s32 appendIdx2Cb, s32 collectKeysCb, s32 repeatCountCb, s32 eventCb, s32 context);
#pragma pop
/* Set the state-changed callback (QR2_CB_STATE_CHANGED) of a QR2 connection: the
 * callback that is told the new peer target.  A NULL `connection` selects the
 * shared default gQr2Connection. */
void SetQr2StateChangedCallback(void *connection, s32 callback);

/* Set the receive-state callback (QR2_CB_RECEIVE_STATE) of a QR2 connection: the
 * callback handed a raw message relayed from another player.  A NULL `connection`
 * selects the shared default gQr2Connection. */
void SetQr2ReceiveStateCallback(void *connection, s32 callback);

/* Set the public-address callback (QR2_CB_PUBLIC_ADDRESS) of a QR2 connection: the
 * callback told the public address the master sees.  A NULL `connection` selects the
 * shared default gQr2Connection. */
void SetQr2PublicAddressCallback(void *connection, s32 callback);

/* Service a QR2 connection (the global one when `qr2` is NULL): while it reports
 * its state to the master, run its timeout and keep-alive checks, then drain the
 * replies that arrived on its socket. */
void Qr2_Think(void *qr2);

/* Drain the QR2 socket: while it has data, receive one reply from the master into
   gQr2RecvBuffer, NUL-terminate it and hand it to Qr2_HandlePacket. The record only
   reads replies while its +0xC4 field is set. */
void Qr2_ReadPackets(void *qr2);
#pragma push
#pragma opt_propagation off
#pragma scheduling on
void NatNeg_SendInitRequests(void *arg0) {
s32 GetPreferredLocalIp(void); s32 GetSocketLocalPort(s32); s32 GetSystemTickMilliseconds(void);
void func_0205d944(s32,s32,u16,void *,s32);
s32 StringCopy(void *,s32); s32 StringLength(void *);
extern M2C_UNK gServiceNameBuffer,gNatNegManager;
union { NetworkHandshakePacket header; u8 bytes[88]; } packet; NetworkHandshakePacket *p=&packet.header; u8 *buf=packet.bytes;
u32 ip,a,b,c,d;
s32 len,sock,pa,pb;
u16 port;
{
u8 a0=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[0],a1=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[1],a2=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[2],a3=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[3],a4=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[4],a5=((volatile NetworkAddress6 *)&gNatNegMagic)->bytes[5];
p->address.bytes[0]=a0;p->address.bytes[1]=a1;p->address.bytes[2]=a2;p->address.bytes[3]=a3;p->address.bytes[4]=a4;p->address.bytes[5]=a5;
p->length=0;
}
p->type=2;
p->value=M2C_FIELD(arg0,s32 *,12);
ip=M2C_FIELD(arg0,u32 *,8);
p->ip=((ip>>24)&255)|((ip>>8)&0xff00)|((ip<<8)&0xff0000)|((ip<<24)&0xff000000);
p->flag=M2C_FIELD(arg0,s32 *,4)!=(s32)(p->length-1);
a=GetPreferredLocalIp();b=GetPreferredLocalIp();c=GetPreferredLocalIp();d=GetPreferredLocalIp();
ip=((c>>24)&255)|((d>>8)&0xff00)|((b<<8)&0xff0000)|((a<<24)&0xff000000);
packet.bytes[15]=ip>>24;packet.bytes[16]=ip>>16;packet.bytes[17]=ip>>8;packet.bytes[18]=ip;
packet.bytes[19]=0;packet.bytes[20]=0;
StringCopy(packet.bytes+21,(s32)&gServiceNameBuffer);
len=StringLength(&gServiceNameBuffer)+22;
if(p->flag && M2C_FIELD(arg0,s32 *,20)==0){
buf[12]=0;func_0205d944(M2C_FIELD(arg0,s32 *,4),M2C_FIELD(&gNatNegManager,s32 *,12),0x6cfd,buf,len);
}
if(M2C_FIELD(arg0,s32 *,24)==0){
buf[12]=1;func_0205d944(M2C_FIELD(arg0,s32 *,0),M2C_FIELD(&gNatNegManager,s32 *,12),0x6cfd,buf,len);
}
sock=p->flag?M2C_FIELD(arg0,s32 *,4):M2C_FIELD(arg0,s32 *,0);
pa=GetSocketLocalPort(p->flag?M2C_FIELD(arg0,s32 *,4):M2C_FIELD(arg0,s32 *,0));
pb=GetSocketLocalPort(sock);
port=((pa>>8)&255)|((pb<<8)&0xff00);
packet.bytes[20]=port;packet.bytes[19]=port>>8;
if(M2C_FIELD(arg0,s32 *,28)==0){
buf[12]=2;func_0205d944(M2C_FIELD(arg0,s32 *,0),M2C_FIELD(&gNatNegManager,s32 *,8),0x6cfd,buf,len);
}
M2C_FIELD(arg0,s32 *,40)=GetSystemTickMilliseconds()+500;
M2C_FIELD(arg0,s32 *,36)=30;

}
#pragma pop
