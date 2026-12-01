/* 16 functions from 0x0201BDE0 to 0x0201CB4C (main), found by ds-decomp. */
#include "common.h"
#include "tcp_socket.h"
#include "net_socket.h"

/* Finds the active connection behind a socket-manager entry whose local/remote
 * ports and peer address match this received segment, so the segment can be
 * routed to its socket.  Returns the raw connection, or NULL when none matches. */
void *TcpFindConnection(s32 ipHeader,s32 seg) {
 s32 TcpConnectionMatchesSegment(s32,s32,void *);
 extern M2C_UNK gSocketManager;
 void *entry;
 void *node=M2C_FIELD(&gSocketManager,void **,SOCKMGR_SOCKETS);
 while(node) {
 entry=M2C_FIELD(node,void **,SOCK_OBJECT_RAW);
 if(entry && M2C_FIELD(entry,s32 *,CONN_ID) && TcpConnectionMatchesSegment(ipHeader,seg,entry))return entry;
 node=M2C_FIELD(node,void **,SOCK_OBJECT_NEXT);
 }
 return NULL;
}

/* Save the peer's advertised TCP maximum segment size, defaulting to 536 bytes. */
void TcpReadPeerMss(const TcpSegment *segment, void *connection) {
    s32 remaining, length;
    const u8 *option;

    M2C_FIELD(connection, u16 *, TCP_CONN_PEER_MSS) = TCP_DEFAULT_MSS;
    option = (const u8 *)segment + sizeof(*segment);
    length = segment->dataOffset & TCP_DATA_OFFSET_MASK;
    remaining = ((s32)(length + ((u32)(length >> 1) >> 30)) >> 2) - (s32)sizeof(*segment);
    while (remaining--) {
        u8 kind = *option++;
        if (kind == TCP_OPTION_END) {
            return;
        }
        if (kind == TCP_OPTION_NOP) {
            continue;
        }
        if (kind == TCP_OPTION_MSS) {
            u8 mssHigh = option[1], mssLow = option[2];
            option += 3;
            remaining -= 3;
            M2C_FIELD(connection, u16 *, TCP_CONN_PEER_MSS) = mssLow | (mssHigh << 8);
        } else {
            length = option[0] - 1;
            remaining -= length;
            option += length;
        }
    }
}

/* True when a frame for IPv4 address `destIp` can be sent right away: there is
 * no next hop to reach, or the next hop's MAC address is already in the ARP
 * cache (otherwise the caller has to resolve it first). */
s32 CanSendToNextHop(s32 destIp) {
    M2C_UNK GetIpNextHop(s32);
    M2C_UNK FindArpMacAddress(s32);
    s32 nextHop = GetIpNextHop(destIp);
    if (nextHop == 0) {
        return 1;
    }
    return FindArpMacAddress(nextHop);
}

/* Send a TCP control segment (no payload) for `conn` with the given flags.  On
 * the network receive thread, when the next hop's MAC is not known yet, only
 * start ARP resolution; otherwise send the segment now. */
M2C_UNK TcpTransmitSegment(M2C_UNK conn, M2C_UNK flags, M2C_UNK reserved) {
    extern M2C_UNK gSocketManager, gNetReceiveThread;
    if (CanSendToNextHop(M2C_FIELD(conn, s32 *, SOCKET_PEER_ADDR)) || M2C_FIELD(&gSocketManager, void **, 4) != &gNetReceiveThread) {
        TcpSendSegment(0, 0, conn, flags, reserved);
        return;
    }
    SendArpRequest(GetIpNextHop(M2C_FIELD(conn, s32 *, SOCKET_PEER_ADDR)));
}

/* Send a bare ACK segment (no payload) on connection `conn`; `reserved` is
 * passed through to the segment builder's extra argument. */
void TcpSendAck(M2C_UNK conn, M2C_UNK reserved) {
    M2C_UNK TcpTransmitSegment(M2C_UNK, M2C_UNK, M2C_UNK);
    TcpTransmitSegment(conn, TCP_FLAG_ACK, reserved);
}

/* Send a FIN|ACK control segment for `conn`: close the local direction and
 * acknowledge the peer's data. `reserved` is passed through to TcpTransmitSegment. */
void TcpSendFinAck(M2C_UNK conn, M2C_UNK reserved) {
    M2C_UNK TcpTransmitSegment(M2C_UNK, M2C_UNK, M2C_UNK);
    TcpTransmitSegment(conn, TCP_FLAG_FIN | TCP_FLAG_ACK, reserved);
}

/* Reply to an unacceptable TCP segment with a reset.  The reset is built in the
 * stack's global reset connection gTcpResetConn (which gTcpResetSocket and
 * gNetStack's peer address alias): its ports are the offending segment's ports
 * swapped and its destination address is the packet's source.  A segment that
 * carried ACK is answered with a bare RST whose sequence is the segment's
 * acknowledgement number; any other segment gets a RST|ACK that acknowledges
 * the segment's sequence number plus its length (plus one for SYN or FIN). */
M2C_UNK TcpSendReset(M2C_UNK ipHeader,M2C_UNK seg,s32 len,M2C_UNK arg){
extern M2C_UNK gTcpResetSocket,gTcpResetConn,gNetStack;
void MI_CpuFill8(void *,s32,s32);
u16 dstPort,srcPort,ipSrcLo,ipSrcHi,ackLo,ackHi,seqLo,seqHi; s32 ackNum;void *conn=&gTcpResetConn;
MI_CpuFill8(conn,0,100);
dstPort=M2C_FIELD(seg,u16 *,TCPH_DST_PORT);M2C_FIELD(&gTcpResetSocket,u16 *,78)=((s32)dstPort>>8)|(dstPort<<8);
srcPort=M2C_FIELD(seg,u16 *,TCPH_SRC_PORT);M2C_FIELD(&gTcpResetSocket,u16 *,92)=((s32)srcPort>>8)|(srcPort<<8);
ipSrcLo=M2C_FIELD(ipHeader,u16 *,IPH_SRC_IP_LO);ipSrcHi=M2C_FIELD(ipHeader,u16 *,IPH_SRC_IP_HI);
M2C_FIELD(&gNetStack,u32 *,352)=((u16)(((s32)ipSrcHi>>8)|(ipSrcHi<<8))<<16)|(u16)(((s32)ipSrcLo>>8)|(ipSrcLo<<8));
if(M2C_FIELD(seg,u8 *,TCPH_FLAGS)&TCP_FLAG_ACK){
ackLo=M2C_FIELD(seg,u16 *,TCPH_ACK+2);ackHi=M2C_FIELD(seg,u16 *,TCPH_ACK);
M2C_FIELD(conn,u32 *,TCP_CONN_SEND_SEQ)=((u16)(((s32)ackHi>>8)|(ackHi<<8))<<16)|(u16)(((s32)ackLo>>8)|(ackLo<<8));
TcpTransmitSegment((s32)conn,TCP_FLAG_RST,arg);return;
}
M2C_FIELD(conn,s32 *,TCP_CONN_SEND_SEQ)=0;
seqLo=M2C_FIELD(seg,u16 *,TCPH_SEQ+2);seqHi=M2C_FIELD(seg,u16 *,TCPH_SEQ);
ackNum=len+(((u16)(((s32)seqHi>>8)|(seqHi<<8))<<16)|(u16)(((s32)seqLo>>8)|(seqLo<<8)));
M2C_FIELD(conn,s32 *,TCP_CONN_ACK_NUM)=ackNum;
if(M2C_FIELD(seg,u8 *,TCPH_FLAGS)&(TCP_FLAG_SYN|TCP_FLAG_FIN))M2C_FIELD(conn,s32 *,TCP_CONN_ACK_NUM)=ackNum+1;
TcpTransmitSegment((s32)conn,TCP_FLAG_RST|TCP_FLAG_ACK,arg);
}

/* Answer an incoming SYN segment on a connection in SYN_RCVD: fill the socket
 * with the SYN_ACK state, the tick it was sent at, the peer address/port and the
 * sequence numbers (the peer's sequence plus one in TCP_CONN_ACK_NUM), copy the
 * connection's SYN options into the reply and send it as segment type 18. */
M2C_UNK TcpSendSynAck(void *ipHeader,void *seg,void *conn){
u64 GetSystemTick(void);
u16 dstPortLo,dstPortHi,srcLo,srcHi,peerLo,peerHi,seqLo,seqHi;
u64 tick;
M2C_FIELD(conn,u8 *,SOCKET_STATE)=TCP_STATE_SYN_RCVD;tick=GetSystemTick();M2C_FIELD(conn,u32 *,SOCKET_STATE_TICK)=tick>>16;
dstPortLo=M2C_FIELD(ipHeader,u16 *,IPH_DST_IP_LO);dstPortHi=M2C_FIELD(ipHeader,u16 *,IPH_DST_IP_HI);
M2C_FIELD(conn,u32 *,SOCKET_LOCAL_ADDR)=((u16)(((s32)dstPortHi>>8)|(dstPortHi<<8))<<16)|(u16)(((s32)dstPortLo>>8)|(dstPortLo<<8));
seqLo=M2C_FIELD(seg,u16 *,TCPH_SRC_PORT);M2C_FIELD(conn,u16 *,SOCKET_PEER_PORT)=((s32)seqLo>>8)|(seqLo<<8);
srcLo=M2C_FIELD(ipHeader,u16 *,IPH_SRC_IP_LO);srcHi=M2C_FIELD(ipHeader,u16 *,IPH_SRC_IP_HI);
M2C_FIELD(conn,u32 *,SOCKET_PEER_ADDR)=((u16)(((s32)srcHi>>8)|(srcHi<<8))<<16)|(u16)(((s32)srcLo>>8)|(srcLo<<8));
peerLo=M2C_FIELD(seg,u16 *,6);peerHi=M2C_FIELD(seg,u16 *,4);
M2C_FIELD(conn,u32 *,TCP_CONN_ACK_NUM)=(((u16)(((s32)peerHi>>8)|(peerHi<<8))<<16)|(u16)(((s32)peerLo>>8)|(peerLo<<8)))+1;
TcpReadPeerMss(seg,conn);TcpTransmitSegment((s32)conn,18,0);
}

/* Answer a SYN that arrives on an existing connection: resend the SYN/ACK when
 * the connection is still handshaking (state 1, or SYN_RCVD/ESTABLISHED with
 * its send sequence wound back one), otherwise send a reset.  Returns whether a
 * connection was found. */
s32 TcpProcessSynExisting(s32 ipHeader,s32 seg,s32 len) {
 void *conn=TcpFindConnection(ipHeader,seg);
 u8 state;
 if(conn) {
 state=M2C_FIELD(conn,u8 *,SOCKET_STATE);
 if(state==1)TcpSendSynAck(ipHeader,seg,conn);
 else if((u8)(state+253)<=1) {M2C_FIELD(conn,s32 *,TCP_CONN_SEND_SEQ)--;TcpSendSynAck(ipHeader,seg,conn);}
 else TcpSendReset(ipHeader,seg,len,0);
 return 1;
 }
 return 0;
}

/* Handle a received SYN segment: drop it when either IP address is unusable,
 * let a connection that already exists answer a retransmitted SYN, otherwise
 * look for a listening socket and answer the SYN on a new connection; the
 * listening socket may only show up once other tasks have run, so look again
 * after yielding. */
void TcpProcessSyn(void *ipHeader, void *seg, s32 len) {
    s32 IsValidIpAddressPair(s32, s32);
    s32 TcpProcessSynExisting(s32, s32, s32);
    void *TcpFindListeningSocket();
    M2C_UNK TcpSendSynAck();
    M2C_UNK TaskYield();
    u16 ipDstLo, ipDstHi, ipSrcLo, ipSrcHi;
    u32 srcAddress, dstAddress;
    void *conn;

    ipDstLo = M2C_FIELD(ipHeader, u16 *, IPH_DST_IP_LO);
    ipDstHi = M2C_FIELD(ipHeader, u16 *, IPH_DST_IP_HI);
    ipSrcLo = M2C_FIELD(ipHeader, u16 *, IPH_SRC_IP_LO);
    ipSrcHi = M2C_FIELD(ipHeader, u16 *, IPH_SRC_IP_HI);
    srcAddress = ((u32)(u16)((ipSrcHi >> 8) | (ipSrcHi << 8)) << 16) | (u16)((ipSrcLo >> 8) | (ipSrcLo << 8));
    dstAddress = ((u32)(u16)((ipDstHi >> 8) | (ipDstHi << 8)) << 16) | (u16)((ipDstLo >> 8) | (ipDstLo << 8));
    if (!IsValidIpAddressPair(srcAddress, dstAddress)) return;
    if (TcpProcessSynExisting((s32)ipHeader, (s32)seg, len)) return;
    conn = TcpFindListeningSocket(ipHeader, seg);
    if (conn) {
        TcpSendSynAck(ipHeader, seg, conn);
        return;
    }
    TaskYield();
    conn = TcpFindListeningSocket(ipHeader, seg);
    if (conn) TcpSendSynAck(ipHeader, seg, conn);
}

/* Answer a SYN/ACK for an existing connection that is still in SYN_SENT:
 * record the peer's sequence (plus one) as the acknowledgement to send, keep
 * its ack number and window, copy the SYN options and send the ACK; move the
 * connection to ESTABLISHED and wake the task that was waiting on it. */
void TcpProcessSynAck(s32 ipHeader,void *seg,s32 len) {
void *conn=TcpFindConnection(ipHeader,(s32)seg);u16 seqLo,seqHi,ackLo,ackHi,window;
if(!conn || M2C_FIELD(conn,u8 *,SOCKET_STATE)!=2){TcpSendReset(ipHeader,seg,len,0);return;}
TaskYield();
seqLo=M2C_FIELD(seg,u16 *,6);seqHi=M2C_FIELD(seg,u16 *,4);
M2C_FIELD(conn,u32 *,CONN_SEQUENCE)=(((u16)(((s32)seqHi>>8)|(seqHi<<8))<<16)|(u16)(((s32)seqLo>>8)|(seqLo<<8)))+1;
ackLo=M2C_FIELD(seg,u16 *,10);ackHi=M2C_FIELD(seg,u16 *,8);
M2C_FIELD(conn,u32 *,TCP_SOCK_SENTPOS)=((u16)(((s32)ackHi>>8)|(ackHi<<8))<<16)|(u16)(((s32)ackLo>>8)|(ackLo<<8));
window=M2C_FIELD(seg,u16 *,14);M2C_FIELD(conn,u16 *,TCP_SOCK_ACKFLAG)=((s32)window>>8)|(window<<8);
TcpReadPeerMss(seg,conn);TcpSendAck(conn,0);M2C_FIELD(conn,u8 *,SOCKET_STATE)=TCP_STATE_ESTABLISHED;
if(M2C_FIELD(conn,s32 *,SOCKET_TASK_STATE)==1){M2C_FIELD(conn,s32 *,SOCKET_TASK_STATE)=0;TaskWake(M2C_FIELD(conn,s32 *,SOCKET_OWNER));}
}

/* Consume one incoming TCP segment for an established connection: track the
 * ACK number, copy the payload into the receive buffer and drive the
 * connection state machine, sending the ACK / FIN / RST it calls for. */
void TcpProcessAck(void *net, void *seg, s32 len) {
  void *TcpFindConnection(s32, s32);
  void TcpSendAck(M2C_UNK, M2C_UNK);
  void TcpSendFinAck(M2C_UNK, M2C_UNK);
  M2C_UNK TcpSendReset(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
  M2C_UNK TaskWake(M2C_UNK);
  M2C_UNK TaskYield();
  M2C_UNK OS_DisableInterrupts();
  M2C_UNK OS_RestoreInterrupts(M2C_UNK);
  M2C_UNK MI_CpuCopy8(void *, s32, u32);
  void *conn;
  u16 seqLo, seqHi, ackLo, ackHi, window;
  u8 tcpFlags;
  u32 value, space;
  s32 isComplete;

  conn = TcpFindConnection((s32)net, (s32)seg);
  if (conn == NULL) {
    TcpSendReset(net, seg, len, 0);
    return;
  }

  ackLo = M2C_FIELD(seg, u16 *, 0xa);
  ackHi = M2C_FIELD(seg, u16 *, 0x8);
  value = ((u32)(u16)(((s32)ackHi >> 8) | (ackHi << 8)) << 16) | (u16)(((s32)ackLo >> 8) | (ackLo << 8));
  tcpFlags = M2C_FIELD(seg, u8 *, 0xd);
  if ((s32)(value - M2C_FIELD(conn, u32 *, TCP_SOCK_SENTPOS)) > 0) {
    M2C_FIELD(conn, u32 *, TCP_SOCK_SENTPOS) = value;
  }

  seqLo = M2C_FIELD(seg, u16 *, 0x6);
  seqHi = M2C_FIELD(seg, u16 *, 0x4);
  value = ((u32)(u16)(((s32)seqHi >> 8) | (seqHi << 8)) << 16) | (u16)(((s32)seqLo >> 8) | (seqLo << 8));
  if (M2C_FIELD(conn, u8 *, SOCKET_STATE) == TCP_STATE_ESTABLISHED && M2C_FIELD(conn, u32 *, CONN_SEQUENCE) != value) {
    TcpSendAck(conn, 0);
    return;
  }

  window = M2C_FIELD(seg, u16 *, 0xe);
  M2C_FIELD(conn, u16 *, TCP_SOCK_ACKFLAG) = (u16)(((s32)window >> 8) | (window << 8));

  switch (M2C_FIELD(conn, u8 *, SOCKET_STATE)) {
  case TCP_STATE_CLOSED:
  case TCP_STATE_SYN_SENT:
    TcpSendReset(net, seg, len, 0);
    break;
  case TCP_STATE_SYN_RCVD:
    M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_ESTABLISHED;
    if (M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) == 1) {
      M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
      TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
    }
    if (len == 0) break;
  case TCP_STATE_ESTABLISHED: {
    M2C_UNK irq;
    M2C_FIELD(conn, u32 *, 0x34)++;
    space = M2C_FIELD(conn, u32 *, CONN_IN_WINDOW) - M2C_FIELD(conn, u32 *, CONN_RX_POS);
    if ((u32)len > space) {
      isComplete = 0;
      len = space;
    } else {
      isComplete = 1;
    }
    if (len != 0) {
      irq = OS_DisableInterrupts();
      MI_CpuCopy8((u8 *)seg + (((u8)M2C_FIELD(seg, u8 *, 0xc) & 0xf0) / 4),
                  M2C_FIELD(conn, u32 *, CONN_RX_BUFFER) + M2C_FIELD(conn, u32 *, CONN_RX_POS), (u32)len);
      M2C_FIELD(conn, u32 *, CONN_RX_POS) += (u32)len;
      M2C_FIELD(conn, u32 *, CONN_SEQUENCE) += (u32)len;
      OS_RestoreInterrupts(irq);
      if (M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) == 2) {
        M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
        TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
      }
    }
    if (isComplete && (tcpFlags & TCP_FLAG_FIN)) {
      M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_LAST_ACK;
      M2C_FIELD(conn, u32 *, CONN_SEQUENCE)++;
      TcpSendFinAck(conn, 0);
      if (len == 0 && M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) == 2) {
        M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
        TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
      }
    } else if (len != 0) {
      TcpSendAck(conn, 0);
    }
    break;
  }
  case TCP_STATE_FIN_WAIT1:
  case TCP_STATE_FIN_WAIT2:
    if (tcpFlags & TCP_FLAG_FIN) {
      M2C_FIELD(conn, u32 *, CONN_SEQUENCE) += (u32)len + 1;
      TcpSendAck(conn, 0);
      M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_CLOSED;
      if (M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) == 2) {
        M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
        TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
      }
    } else {
      if (len != 0) {
        M2C_FIELD(conn, u32 *, CONN_SEQUENCE) += (u32)len;
        TcpSendAck(conn, 0);
      }
      M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_FIN_WAIT2;
    }
    break;
  case TCP_STATE_LAST_ACK:
  case TCP_STATE_TIME_WAIT:
    M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_CLOSED;
    if (M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) == 2) {
      M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
      TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
    }
    break;
  default:
    if (tcpFlags & TCP_FLAG_FIN) {
      M2C_FIELD(conn, u32 *, CONN_SEQUENCE)++;
    }
    TcpSendAck(conn, 0);
    break;
  }
  TaskYield();
}

/* Handle a received FIN segment on an existing connection: acknowledge it and
 * move the connection to the state its current state calls for (FIN_WAIT1 ->
 * TIME_WAIT, FIN_WAIT2 -> CLOSED, ESTABLISHED -> LAST_ACK), waking the waiting
 * task when the connection closes; a FIN in any other state gets a reset. */
void TcpProcessFin(s32 ipHeader, s32 seg, s32 length) {
    void *TcpFindConnection(s32, s32);
    void TcpSendAck(M2C_UNK, M2C_UNK);
    void TcpSendFinAck(M2C_UNK, M2C_UNK);
    M2C_UNK TcpSendReset(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK TaskWake(M2C_UNK);
    void *p;
    u8 state;
    p = TcpFindConnection(ipHeader, seg);
    if (p == NULL) return;
    state = M2C_FIELD(p, u8 *, SOCKET_STATE);
    switch (state) {
    case TCP_STATE_FIN_WAIT1:
        M2C_FIELD(p, u32 *, TCP_CONN_ACK_NUM)++;
        TcpSendAck(p, 0);
        M2C_FIELD(p, u8 *, SOCKET_STATE) = TCP_STATE_TIME_WAIT;
        break;
    case TCP_STATE_FIN_WAIT2:
        M2C_FIELD(p, u32 *, TCP_CONN_ACK_NUM)++;
        TcpSendAck(p, 0);
        M2C_FIELD(p, u8 *, SOCKET_STATE) = TCP_STATE_CLOSED;
        if (M2C_FIELD(p, s32 *, SOCKET_TASK_STATE) == 2) {
            M2C_FIELD(p, s32 *, SOCKET_TASK_STATE) = 0;
            TaskWake(M2C_FIELD(p, s32 *, SOCKET_OWNER));
        }
        break;
    case TCP_STATE_ESTABLISHED:
        M2C_FIELD(p, u32 *, TCP_CONN_ACK_NUM)++;
        TcpSendFinAck(p, 0);
        M2C_FIELD(p, u8 *, SOCKET_STATE) = TCP_STATE_LAST_ACK;
        break;
    default:
        TcpSendReset(ipHeader, seg, length, 0);
        break;
    }
}

/* Handle a received RST segment: close the connection it names, and wake the
 * task waiting on it when that task was waiting for the connection to come up
 * or down (task state 1 or 2). */
void TcpProcessReset(s32 ipHeader, s32 seg) {
    M2C_UNK TaskWake(s32);
    M2C_UNK TaskYield();
    void *TcpFindConnection(s32, s32);
    void *conn;

    conn = TcpFindConnection(ipHeader, seg);
    if (conn == NULL) {
        return;
    }
    TaskYield();
    M2C_FIELD(conn, s8 *, SOCKET_STATE) = TCP_STATE_CLOSED;
    if ((u32) (M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) - 1) > 1U) {
        return;
    }
    M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 0;
    TaskWake(M2C_FIELD(conn, s32 *, SOCKET_OWNER));
}

/* Dispatch one received TCP segment: verify its checksum, subtract the header
 * length from the payload length, then hand it to the handler for its flags. */
void TcpReceiveSegment(void *ipHeader,void *seg,s32 length){
s32 IsTransportChecksumBad(void *,s32,void *,s32);
void TcpProcessAck(void *,void *,s32);
s32 headerLength,kind;u8 flags;
if(IsTransportChecksumBad(seg,length,ipHeader,IP_PROTO_TCP))return;
headerLength=M2C_FIELD(seg,u8 *,12)&240;
flags=M2C_FIELD(seg,u8 *,13);
kind=flags&23;
length-=(headerLength/4);
switch(kind){
case TCP_FLAG_SYN:if(flags&(TCP_FLAG_PSH|TCP_FLAG_URG))return;TcpProcessSyn(ipHeader,seg,length);return;
case (TCP_FLAG_SYN|TCP_FLAG_ACK):if(flags&(TCP_FLAG_PSH|TCP_FLAG_URG))return;TcpProcessSynAck((s32)ipHeader,seg,length);return;
case (TCP_FLAG_FIN|TCP_FLAG_ACK):case TCP_FLAG_ACK:TcpProcessAck(ipHeader,seg,length);return;
case TCP_FLAG_FIN:TcpProcessFin((s32)ipHeader,(s32)seg,length);return;
default:if(flags&TCP_FLAG_RST){TcpProcessReset((s32)ipHeader,(s32)seg);return;}TcpSendReset(ipHeader,seg,length,0);return;
}
}

#pragma opt_common_subs off
#pragma opt_propagation off
/* Receives one UDP datagram: finds the listening socket with the matching local
 * and peer port, binds its peer address on first contact, copies the payload into
 * its receive buffer and wakes the waiting task or calls its data callback. */
void UdpReceiveDatagram(void *ipHeader, void *datagram, s32 length) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    M2C_UNK MI_CpuCopy8(void *, s32, u32);
    s32 IsTransportChecksumBad(void *, s32, void *, M2C_UNK);
    extern M2C_UNK gSocketManager;
    s32 (*dataCallback)(s32, u32, void *);
    void *socket;
    s32 socketPeerAddr;
    s32 irq;
    u16 ipSrcLo;
    u16 udpSrcPort2;
    u16 udpSrcPort;
    u16 ipDstLo;
    u16 ipSrcHi2;
    u16 udpDstPort;
    u16 socketPeerPort;
    u16 ipDstHi;
    u16 ipSrcLo2;
    u16 ipSrcHi;
    u32 payloadLength;
    u32 rxCapacity;
    void *node;

    if ((M2C_FIELD(datagram, u16 *, 6) != 0) && (IsTransportChecksumBad(datagram, length, ipHeader, 0x11) != 0)) {
        return;
    }
    irq = OS_DisableInterrupts();
    node = M2C_FIELD(&gSocketManager, void **, 8);
    if (node != NULL) {
loop_5:
        socket = M2C_FIELD(node, void **, 0xA4);
        if ((socket != NULL) && (M2C_FIELD(socket, s32 *, SOCKET_OWNER) != 0)) {
            if ((M2C_FIELD(socket, u8 *, SOCKET_STATE) == SOCKET_STATE_UDP_LISTEN) && (udpDstPort = M2C_FIELD(datagram, u16 *, 2), (M2C_FIELD(socket, u16 *, SOCKET_LOCAL_PORT) == (u16) (((s32)udpDstPort >> 8) | (udpDstPort << 8)))) && ((socketPeerPort = M2C_FIELD(socket, u16 *, SOCKET_PEER_PORT), (socketPeerPort == 0)) || (udpSrcPort = M2C_FIELD(datagram, u16 *, 0), (socketPeerPort == (u16) (((s32)udpSrcPort >> 8) | (udpSrcPort << 8)))))) {
                socketPeerAddr = M2C_FIELD(socket, s32 *, SOCKET_PEER_ADDR);
                if ((socketPeerAddr != 0) && (socketPeerAddr != -1)) {
                    ipSrcLo = M2C_FIELD(ipHeader, u16 *, 0xE);
                    ipSrcHi = M2C_FIELD(ipHeader, u16 *, 0xC);
                    if (socketPeerAddr == (((u16)(((s32)ipSrcHi >> 8) | (ipSrcHi << 8)) << 0x10) | (u16)(((s32)ipSrcLo >> 8) | (ipSrcLo << 8)))) {
                        goto block_18;
                    }
                    goto block_30;
                }
block_18:
                ipDstHi = M2C_FIELD(ipHeader, u16 *, 0x12);
                ipDstLo = M2C_FIELD(ipHeader, u16 *, 0x10);
                M2C_FIELD(socket, s32 *, SOCKET_LOCAL_ADDR) = (s32)(((u16)(((s32)ipDstLo >> 8) | (ipDstLo << 8)) << 0x10) | (u16)(((s32)ipDstHi >> 8) | (ipDstHi << 8)));
                if (M2C_FIELD(socket, s32 *, SOCKET_PEER_ADDR) == 0) {
                    ipSrcLo2 = M2C_FIELD(ipHeader, u16 *, 0xE);
                    ipSrcHi2 = M2C_FIELD(ipHeader, u16 *, 0xC);
                    M2C_FIELD(socket, s32 *, SOCKET_PEER_ADDR) = (s32)(((u16)(((s32)ipSrcHi2 >> 8) | (ipSrcHi2 << 8)) << 0x10) | (u16)(((s32)ipSrcLo2 >> 8) | (ipSrcLo2 << 8)));
                    udpSrcPort2 = M2C_FIELD(datagram, u16 *, 0);
                    M2C_FIELD(socket, u16 *, SOCKET_PEER_PORT) = (u16)(((s32)udpSrcPort2 >> 8) | (udpSrcPort2 << 8));
                }
                if (M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH) == 0) {
                    rxCapacity = M2C_FIELD(socket, u32 *, SOCKET_RX_CAP);
                    payloadLength = length - 8;
                    if (payloadLength > rxCapacity) {
                        M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH) = rxCapacity;
                    } else {
                        M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH) = payloadLength;
                    }
                    MI_CpuCopy8(datagram + 8, M2C_FIELD(socket, s32 *, SOCKET_RX_BUFFER), M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH));
                    if (M2C_FIELD(socket, s32 *, SOCKET_TASK_STATE) == 3) {
                        M2C_FIELD(socket, s32 *, SOCKET_TASK_STATE) = 0;
                        TaskWake(M2C_FIELD(socket, s32 *, SOCKET_OWNER));
                    } else {
                        dataCallback = M2C_FIELD(socket, s32 (**)(s32, u32, void *), SOCKET_DATA_CB);
                        if (dataCallback != NULL) {
                            if (dataCallback(M2C_FIELD(socket, s32 *, SOCKET_RX_BUFFER), M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH), socket) != 0) {
                                M2C_FIELD(socket, u32 *, SOCKET_RX_LENGTH) = 0U;
                            }
                        }
                    }
                }
            } else {
                goto block_30;
            }
        } else {
block_30:
            node = M2C_FIELD(node, void **, 0x68);
            if (node != NULL) {
                goto loop_5;
            }
        }
    }
    OS_RestoreInterrupts(irq);
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
