/* Split from main_0201E944.c; original range 0x0201E944–0x0201ED20. */
#include "common.h"
#include "net_socket.h"
/* DNS wire format kinds, as used by the resolver in this file. */
#define DNS_MAX_NAME        60  /* longest name a query packet holds (name + length bytes) */
#define DNS_HEADER_BYTES    12  /* id, flags, question count, answer count */
#define DNS_QUESTION_CLASS  0x0100 /* u16 class (0x0100 swaps to IN on the wire) */
#define DNS_ANSWER_ADDRESS  1   /* answer type of an A record */
#define DNS_ANSWER_MX       12  /* answer type of an MX record: the host name it points at */
#define DNS_ANSWER_TYPE_MASK 0x0F /* flags byte low nibble: response type */
#define DNS_ANSWER_NXDOMAIN 3   /* flags byte: the name does not exist */
typedef struct DnsPacket0201e944 { u16 header[6]; u8 name[48]; } DnsPacket0201e944;
static inline u64 NextPacketRandom64(void) {
    extern M2C_UNK gNetStack;
    M2C_FIELD(&gNetStack, u64 *, 0x68) = M2C_FIELD(&gNetStack, u64 *, 0x70) * M2C_FIELD(&gNetStack, u64 *, 0x68) + M2C_FIELD(&gNetStack, u64 *, 0x78);
    return M2C_FIELD(&gNetStack, u64 *, 0x68);
}

#pragma push
#pragma opt_strength_reduction off
/* Sends a DNS query for host name `host` (type 1, or an MX lookup when the type is
   DNS_ANSWER_MX) and waits up to 15 ticks for the single answer.  An address is
   copied to out (result 1); an MX answer leaves its two name offsets in result
   (high, low half) when outLen is 0, or fails with 2 when the name does not fit in
   outLen bytes.  A "name does not exist" answer gives -1, a timeout 0. */
s32 DnsResolveName(M2C_UNK a,s32 b,M2C_UNK c,s32 d,u32 e) {
void SendNetPacket(void*,s32); s32 GetSocketReceivedDataSize(void); void NetStackWaitIdle(void); u8 *PeekSocketReceivedData(u32*); void ConsumeConnectionReceivedData(u32); u8 *DnsSkipName(u8*); u64 GetSystemTick(void); void MI_CpuCopy8(void*,void*,u32);
extern M2C_UNK gNetStack;
u8 qname[48]; u16 packet[6]; u32 size; u8 *name=(u8*)a; s32 result; u32 start;u8 *label,*p,*end; s32 n; u8 ch; s32 questions; u16 len,type,v1,v2;
packet[0]=(c>>8)|(c<<8);if(b!=32)packet[1]=1;else packet[1]=0x1001;packet[2]=DNS_QUESTION_CLASS;packet[3]=0;label=qname;p=label;packet[4]=0;packet[5]=0;
size=0;++p;
ch=*name++;if(ch){n=size;
do{
if(ch!='.'){if(p-(u8*)packet>=DNS_MAX_NAME)return -1;n=++size;*p++=ch;}
else{*label=n;label=p++;size=0;n=0;}
ch=*name++;
}while(ch);
}
*label=size;p[0]=0;p[1]=(u32)b>>8;p[2]=b;p[3]=0;p[4]=1;
SendNetPacket(packet,p+5-(u8*)packet);
result=0;start=(u32)(GetSystemTick()>>16);
while(M2C_FIELD(&gNetStack,s32 (**)(void),0x48)()!=0 && result==0 && (s32)((u32)(GetSystemTick()>>16)-start)<15){
if(!GetSocketReceivedDataSize()){NetStackWaitIdle();continue;}
p=PeekSocketReceivedData(&size);
if(size>12 && c==(u16)((M2C_FIELD(p,u16*,0)>>8)|(M2C_FIELD(p,u16*,0)<<8))){
type=p[3]&DNS_ANSWER_TYPE_MASK;
if(type==DNS_ANSWER_NXDOMAIN)result=-1;
else if(type==0){
end=p+size;questions=(u16)((p[4]<<8)|p[5]);p+=DNS_HEADER_BYTES;
while(questions--!=0){p=DnsSkipName(p)+4;}
while(p<end){
p=DnsSkipName(p);len=(u16)((p[8]<<8)|p[9]);type=(u16)((p[0]<<8)|p[1]);
if(b==type){
if(b!=DNS_ANSWER_MX){label=p+8;p+=6;v1=(u16)((p[len]<<8)|p[len+1]);v2=(u16)((label[len]<<8)|label[len+1]);result=(v1<<16)|v2;}
else if(len>e)result=2;
else{MI_CpuCopy8(p+10,(void*)d,len);result=1;}
break;
}
p+=len+10;
}
}
}
ConsumeConnectionReceivedData(size);
}
return result;
}
#pragma pop
/* Parse a run of decimal digits at `text` and return its value; *end gets the
 * character after the run (text itself when there are no digits). */
s32 ParseDecimal(u8 *text, u8 **end) {
#pragma opt_propagation on
#pragma opt_common_subs on
    s32 value;
    u8 *cursor;
    u8 digit;

    cursor = text;
    *end = cursor;
    value = 0;
loop_1:
    digit = *cursor - '0';
    if ((u32) digit <= 9U) {
        value = (10 * value) + digit;
        cursor += 1;
        *end = cursor;
        goto loop_1;
    }
    return value;
}

/* Parses a dotted-decimal IPv4 address ("a.b.c.d", each part 0..255) and stores
 * its packed big-endian address; returns 1, or 0 when the text is not a complete
 * address. */
s32 ParseIpAddress(u8 *text, s32 *address) {
    u8 *end;
    s32 value = 0;
    s32 octet = 0;
    u32 part;
    for (; octet < 4; octet++) {
        part = ParseDecimal(text, &end);
        if (text == end) return 0;
        text = end;
        if (part > 255 || (octet != 3 && *text++ != '.') || (octet == 3 && *text != 0)) return 0;
        value = part | (value << 8);
    }
    *address = value;
    return 1;
}

/* Query one DNS server: point a fresh raw connection at `serverAddress` on the
 * DNS port, send the A-record query for `host` with the given query id, and
 * return DnsResolveName's result (1 an address, -1 no such name, 0 timeout). */
s32 DnsQueryServer(M2C_UNK host, s32 serverAddress, M2C_UNK queryId) {
    M2C_UNK OpenRawConnection();
    M2C_UNK SetConnectionEndpoint(M2C_UNK, M2C_UNK, s32);
    M2C_UNK ResetCurrentConnection();
    M2C_UNK CloseRawConnection();
    s32 DnsResolveName();
    s32 result;
    if (serverAddress == 0) return -1;
    ResetCurrentConnection();
    OpenRawConnection();
    SetConnectionEndpoint(0, DNS_SERVER_PORT, serverAddress);
    result = DnsResolveName(host, DNS_ANSWER_ADDRESS, queryId, 0, 0);
    CloseRawConnection();
    return result;
}

#pragma push
#pragma opt_strength_reduction off
#pragma peephole off
s32 DnsLookupAddress(s32 arg0);
#pragma pop
/* Brings the network up: installs `allocator` (the network heap interface) when
 * one is not installed yet, then configures the stack from the saved setup and
 * creates the socket layer.  Returns 0 when the network was already up. */
s32 NetworkInit(s32 allocator);

/* Network stack init step: allocate the socket task pool with the task count the
 * network allocator asks for, then create the stack's socket from
 * gNetSocketConfig and keep it in the stack state.  Returns the pool allocation
 * result (0, or -1 when the pool could not be allocated). */
s32 NetworkInitSocketLayer(void);

void NetworkInitStack(void);

#pragma opt_strength_reduction off
void func_0201f030(void);
#pragma opt_strength_reduction reset
/* Setup callback for a network task that was given its connection configuration
 * up front: mark it ready by setting the state flags' READY bit. */
void NetTask_MarkReady(void);

/* Reports whether the WFC session currently holds the connection record's
 * alternate code (1) or not (0). */
s32 IsConnectionAltCodeSet(void);

/* Create the socket task pool: allocate one block holding `count` message-queue
 * words followed by `count` TASK_BYTES task slots, initialise the free-task
 * queue over the block with room for `count` tasks, post every task slot to it,
 * and keep the block in gSocketTaskPool.
 * Returns 0, or -1 when the net allocator fails. */
s32 NetworkAllocTaskPool(s32 count);

/* Frees the socket task pool: hand the block NetworkAllocTaskPool allocated back
 * to the net allocator, unless some task slot is still in use (the free queue
 * holds fewer than the pool's full set).  Returns 0, or -1 while a slot is out. */
s32 NetworkFreeTaskPool(void);

/* Take a free socket task slot from the task pool's queue: wait for one when
 * `flags` asks (OS_MESSAGE_BLOCK) or return 0 when none is idle.  The received
 * message is the slot's address. */
s32 ReceiveSocketTaskSlot(s32 flags);

/* Take a free socket-task slot from the task pool and fill it in to run
 * `taskFunc` on `socket`: record the function, socket and result queue, copy the
 * socket's state and remember whether the caller waits for the task.  Returns 0
 * when no slot could be taken. */
s32 SocketAllocTask(M2C_UNK *taskFunc, s32 socket, M2C_UNK wait);

/* Return a socket-task slot to the pool's free-task queue; the NULL task of a
 * stop message is not queued. */
void SocketFreeTask(s32 task);

/* The raw connection a socket's tasks are posted to: its receive connection
 * when it has one, otherwise its send connection. */
s32 GetSocketConnection(void *socket);

/* Post a socket task to a raw connection's task queue: a stop message (no task)
 * and a task whose caller waits (TASK_WAIT) are posted blocking, any other task
 * non-blocking.  A task the full queue refuses goes back to the task pool and
 * the call fails with SOCK_TASK_QUEUE_FULL; otherwise it returns 0. */
s32 SocketQueueTask(OSMessageQueue *queue, void *task);

/* Post a socket operation record to the socket's raw connection without waiting
 * for it to run: the record's caller does not wait for the result
 * (TASK_WAIT clear), so the queueing call's own result is the operation's. */
s32 SocketSubmitTask(void *socket, void *task);

/* Post a socket task to a connection's task queue and return its result.  When
 * the task's caller wants to wait (TASK_WAIT), the task reports to a one-message
 * queue whose address is stored in TASK_NOTIFY and this call blocks on it;
 * otherwise the queueing call's own return value is the result. */
s32 SocketPostTask();

/* Post the receive task `task` to socket `socket`'s raw connection (SOCK_RAW)
 * without waiting for it to run. */
s32 SocketSubmitRecvTask(void *socket, void *task);

/* Submit the socket's send operation to its transmit connection's task queue. */
void SocketSubmitSendTask(void *socket);

/* Post a socket operation task to `socket`'s connection and hand back its result,
 * blocking until the task runs when TASK_WAIT asks the caller to wait. */
s32 SocketSubmitTaskAndWait(s32 socket, s32 task);

void RunSocketWorker(s32 arg0);

/* Allocate a socket object for `config` and queue its initialisation task
 * (SocketInitTask) on the new socket, waiting for the task to run.  Returns the
 * socket object, or SOCK_NO_SOCKET when none could be allocated. */
s32 SocketCreateFromConfig(SocketConfigTemplate *config);

/* Socket task run when a socket is created: make the socket the network stack's
 * current one and open the directions its SOCK_STATE asks for, then mark it
 * ready.  A duplex socket has its send connection attached as the stack
 * socket; a receive-only socket also gets the record-queue callback, and either
 * one-way state opens a raw connection.  Always returns 0. */
s32 SocketInitTask(void *task);

/* Allocate a zeroed socket object for config, initialize its buffers and worker
 * tasks and put it on the active-socket list. */
s32 AllocSocketObject(void *config);

/* Bytes of the socket object SocketCreateFromConfig allocates for a socket
 * config template: a fixed header plus, for each enabled direction, the
 * connection header, its buffer sizes and its task's queue and stack. */
s32 GetSocketConfigSize(SocketConfigTemplate *config);

/* Bytes a socket worker's block takes: its message queue (messageCount
 * four-byte messages) and its thread stack, each rounded up to 4 bytes. */
s32 GetSocketTaskBlockSize(void *arg0);

/* Duplicate the sprite/frame data referenced by `src` into `dst`, advancing the cursor. */
s32 InitSocketFromConfig(void *dst, void *src);

/* Point the buffer descriptor `desc` (size at +0x00, pointer at +0x04) at the
 * socket block starting at `cursor`: a size of 0 leaves the pointer 0.  Returns
 * `cursor` advanced past the size, rounded up to 4 bytes. */
s32 InitSocketBuffer(s32 cursor, void *desc, s32 size);

/* Start a socket worker and return the address after its queue storage and stack. */
s32 StartSocketWorker(s32 storage, s32 worker, SocketConfigTask *config);

/* Check a socket is usable: the stack is registered, the socket is initialised,
 * no task is running on it, it is in a duplex state and it may block. Returns 0
 * when usable, otherwise the socket error that rejected it. */
s32 SocketCheckReady(void *sock);

/* Validate the template socket, create the real TCP socket from
 * gTcpSocketConfig on the template's receive port and put it into listen,
 * returning the new socket handle and the peer endpoint it ends up with. */
s32 SocketCreateListen(void *tmpl, u16 *peerPort, s32 *peerAddr);

