/* 11 functions from 0x020362D4 to 0x02037214 (main), found by ds-decomp. */
#include "common.h"
#include "wfc.h"
#include "net_socket.h"
extern void *gWfcMatchSession;
extern s32 gNasServer;
extern s32 data_0213d13c[];
extern s32 gSocketManager[];
extern u8 sWfcMatchPath[], sWfcProfilePath[], sWfcParamRegion[], sWfcParamEncoding[], sWfcEncodingUtf16[], sWfcParamType[], sWfcTypeQuery[], sWfcParamWords[];

/* Open the HTTP connection to the WFC server whose address is at gWfcNet+8:
 * allocate and clear the connection object, create a non-blocking TCP socket,
 * fill in the server address and port, and start the connect. arg0 is the
 * give-up timeout in ms (0 or less uses the default). Returns 0 if the socket
 * could not be set up, 1 once the connection attempt is under way. */
s32 OpenWfcHttpConnection(s32 timeout){
M2C_UNK HeapAlloc();void MI_CpuFill8(void *,s32,s32);s32 SocketCreate(s32,s32,s32);s32 SocketFcntl(s32,s32,s32);s32 SocketConnectAddress(s32,void *);s32 SocketShutdownVeneer(s32,s32);s32 SocketCloseVeneer(s32);M2C_UNK HeapFree();u64 GetSystemTick(void);extern M2C_UNK gWfcNet;
s32 r;u32 ip;
if(M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION)||!M2C_FIELD(&gWfcNet,u32 *,WFC_NET_SERVER_ADDRESS))return 0;
M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION)=HeapAlloc(0,72);
if(!M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))return 0;
MI_CpuFill8(M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION),0,72);
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket=-1;
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket=SocketCreate(2,1,0);
if(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket<0){HeapFree(0,M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION),0);M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION)=0;return 0;}
r=SocketFcntl(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket,3,0);
SocketFcntl(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket,4,r|4);
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->addrLen=8;
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->addrFamily=2;
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->port=0x5000;
ip=M2C_FIELD(&gWfcNet,u32 *,WFC_NET_SERVER_ADDRESS);
((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->addr=((ip>>24)&255)|((ip>>8)&0xff00)|((ip<<8)&0xff0000)|((ip<<24)&0xff000000);
r=SocketConnectAddress(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket,M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION)+4);
if(r<0&&r!=-26){
  ((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->result=WFC_HTTP_RESULT_CONNECT;
  ((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->state=WFC_HTTP_DONE;
  SocketShutdownVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket,2);SocketCloseVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->socket);return 1;}
  ((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->state=WFC_HTTP_CONNECTING;
if(timeout>0)((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->deadline=GetSystemTick()+((u64)((s64)timeout*0x82ea)>>6);
else ((WfcHttpConnection *)M2C_FIELD(&gWfcNet,void **,WFC_NET_HTTP_CONNECTION))->deadline=GetSystemTick()+0x17f898;
return 1;}

/* Advance the WFC HTTP connection test: time out a stalled attempt, poll the
   connect, send the request or read the status line, and free the connection
   when it is done. Returns 0 while running, the connection's result when it is
   freed, or 4 when there is no connection to update. */
s32 UpdateWfcHttpConnection(void) {
    u64 GetSystemTick(void);
    s32 SocketConnectAddress(M2C_UNK, void *);
    M2C_UNK SocketShutdownVeneer(s32, s32);
    M2C_UNK SocketCloseVeneer(s32);
    void SendWfcHttpRequest(void);
    void ReceiveWfcHttpResponse(void);
    M2C_UNK HeapFree(s32, M2C_UNK *, s32);
    extern M2C_UNK gWfcNet;

    WfcHttpConnection *p;
    s32 r;

    p = M2C_FIELD(&gWfcNet, WfcHttpConnection **, 0x10);
    if (p == 0 || p->state == WFC_HTTP_IDLE) {
        return 4;
    }

    if (p->result == 0) {
        if (p->deadline != 0 && p->deadline < GetSystemTick()) {
            p->result = WFC_HTTP_RESULT_ERROR;
            ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->state = WFC_HTTP_DONE;
            SocketShutdownVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket, 2);
            SocketCloseVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket);
        }
    }

    switch (((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->state) {
    case WFC_HTTP_CONNECTING:
        r = SocketConnectAddress(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket,
                          (char *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION) + 4);
        if (r < 0 && r != -26) {
            ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->result = WFC_HTTP_RESULT_CONNECT;
            ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->state = WFC_HTTP_DONE;
            SocketShutdownVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket, 2);
            SocketCloseVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket);
            return 0;
        }
        SendWfcHttpRequest();
        return 0;
    case WFC_HTTP_RECEIVING:
        ReceiveWfcHttpResponse();
        return 0;
    case WFC_HTTP_DONE:
        r = ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->result;
        HeapFree(0, M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION), 0);
        M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION) = 0;
        return r;
    default:
        ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->result = WFC_HTTP_RESULT_CONNECT;
        ((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->state = WFC_HTTP_DONE;
        SocketShutdownVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket, 2);
        SocketCloseVeneer(((WfcHttpConnection *)M2C_FIELD(&gWfcNet, void **, WFC_NET_HTTP_CONNECTION))->socket);
        return 0;
    }
}

/* Send the WFC connection test's fixed "GET / HTTP/1.0" request over the
 * connection's socket: a busy-socket result just waits for the next poll, a failed
 * send marks the connection failed and shuts it down, and a successful send moves
 * the connection on to reading the response. */
void SendWfcHttpRequest(void) {
    s32 SocketSend(s32, M2C_UNK *, s32);
    M2C_UNK SocketShutdownVeneer(s32, s32);
    M2C_UNK SocketCloseVeneer(s32);
    s32 StringLength(M2C_UNK *);
    extern M2C_UNK sWfcConnTestRequest;
    extern M2C_UNK gWfcNet;
    s32 sent;

    sent = StringLength(&sWfcConnTestRequest);
    sent = SocketSend(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket, &sWfcConnTestRequest, sent);
    if (sent == SOCK_ABORTED) return;
    if (sent <= 0) {
        M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->result = WFC_HTTP_RESULT_ERROR;
        M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->state = WFC_HTTP_DONE;
        SocketShutdownVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket, 2);
        SocketCloseVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket);
        return;
    }
    M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->state = WFC_HTTP_RECEIVING;
    M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->received = 0;
}

/* Poll the WFC HTTP connection's response: receive the next chunk of the status
 * line; once the buffer is full or the peer closed, find the space after the
 * status code and mark the connection OK when the code is "200" and failed
 * otherwise; then stop the socket and put the connection into the done state.
 * A recv result of -6 (would block) just waits for the next poll. */
void ReceiveWfcHttpResponse(void) {
    s32 SocketReceive(s32, void *, s32);
    M2C_UNK SocketShutdownVeneer(s32, s32);
    M2C_UNK SocketCloseVeneer(s32);
    s32 StringCompareN(void *, void *, s32);
    extern M2C_UNK gWfcNet, sWfcHttpOkStatus;
    WfcHttpConnection *conn;
    s32 got, index;
    s8 *scan;

    conn = M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION);
    got = SocketReceive(conn->socket, conn->response + conn->received, WFC_HTTP_RESPONSE_SIZE - conn->received);
    if (got == -6) return;
    if (got >= 0) {
        M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->received += got;
        if (got == 0 || M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->received >= WFC_HTTP_RESPONSE_SIZE) {
            conn = M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION);
            for (index = 0, scan = (s8 *)conn; scan[20] != 32 && index < WFC_HTTP_RESPONSE_SIZE; scan++, index++) {
                ;
            }
            index++;
            if (index >= WFC_HTTP_RESPONSE_SIZE) conn->result = WFC_HTTP_RESULT_ERROR;
            else if (StringCompareN(conn->response + index, &sWfcHttpOkStatus, 3) != 0) conn->result = WFC_HTTP_RESULT_ERROR;
            else conn->result = WFC_HTTP_RESULT_OK;
            M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->state = WFC_HTTP_DONE;
            SocketShutdownVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket, 2);
            SocketCloseVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket);
        }
    } else {
        M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->result = WFC_HTTP_RESULT_ERROR;
        M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->state = WFC_HTTP_DONE;
        SocketShutdownVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket, 2);
        SocketCloseVeneer(M2C_FIELD(&gWfcNet, WfcHttpConnection **, WFC_NET_HTTP_CONNECTION)->socket);
    }
}

/* Parses the server's RFC-1123 Date header and records the local clock, the
 * server time and their difference in the server-time sync record. */
s32 ParseHttpDate(const char *text){
s32 StringLength(M2C_UNK *);s32 GetRtcDateTime(void *,void *);s64 MakeTime(void *,void *);void StringCopy(void *,const char *);s32 ParseInt();s32 StringCompare(void *,void *);
extern M2C_UNK gHttpDateTemplate,gServerTimeSync;extern s32 gErrno;extern char *gMonthNames[];
s32 date[4],time[3];char buf[32];s64 now,serverTime;s32 i,n;
n=StringLength((M2C_UNK *)text);
if(n!=StringLength(&gHttpDateTemplate)||text[HTTP_DATE_DAY_SPACE]!=32||text[HTTP_DATE_MONTH_SPACE]!=32||text[HTTP_DATE_YEAR_SPACE]!=32||text[HTTP_DATE_HOUR_COLON]!=58||text[HTTP_DATE_MIN_COLON]!=58||text[HTTP_DATE_TZ_SPACE]!=32)goto fail;
if(GetRtcDateTime(date,time))goto fail;
now=MakeTime(date,time);if(now==-1)goto fail;
StringCopy(buf,text);buf[7]=0;buf[11]=0;buf[16]=0;buf[19]=0;buf[22]=0;buf[25]=0;
gErrno=0;date[0]=ParseInt(buf+12);if(gErrno==34)goto fail;date[0]-=2000;
date[1]=13;for(i=0;i<12;i++){if(!StringCompare(gMonthNames[i],buf+8)){date[1]=i+1;break;}}
if((u32)date[1]>12)goto fail;
gErrno=0;date[2]=ParseInt(buf+5);if(gErrno==34)goto fail;
gErrno=0;time[0]=ParseInt(buf+17);if(gErrno==34)goto fail;
gErrno=0;time[1]=ParseInt(buf+20);if(gErrno==34)goto fail;
gErrno=0;time[2]=ParseInt(buf+23);if(gErrno==34)goto fail;
serverTime=MakeTime(date,time);if(serverTime==-1)goto fail;
M2C_FIELD(&gServerTimeSync,s64 *,SERVER_TIME_OFFSET)=now-serverTime;M2C_FIELD(&gServerTimeSync,s64 *,SERVER_TIME_NOW)=now;M2C_FIELD(&gServerTimeSync,s32 *,SERVER_TIME_VALID)=1;return 1;
fail:return 0;
}

/* Creates a Nintendo WFC match: allocates and configures the session, loads the
 * profile, then uploads the region, type and tab-separated player-name
 * parameters. Returns 1 on success, 0 on failure. */
M2C_UNK CreateWfcMatch(s32 names,s32 count,s32 typeValue,s32 timeout,s32 flagsOut,s32 countOut,s8 *region) {
 s32 StringLengthWide();void StringCopyWide();void MI_CpuFill8();M2C_UNK HeapAlloc();M2C_UNK HeapFree();void StringCopyPad();void *StringFind();void MI_CpuCopy8();s32 HttpClientInit();s32 BuildLocalFriendProfile();s32 func_02033988();s32 func_020346d0();s32 HttpBufferAppendString();s32 HttpAppendConnectionHeaders();s32 GetThreadPriority();void HttpClientStartTask();M2C_UNK HttpClientCleanup(void *);void WfcHttpAlloc();void WfcHttpFree();
 s32 options[7];u8 work[0x94];s32 totalLen,i,pos,n;u16 *namesBuf=0;void *p;
 if(!names||count<=0||count>50||!flagsOut||!countOut)return 0;
 totalLen=0;for(i=0;i<count;i++)totalLen+=StringLengthWide(((s32 *)names)[i])+1;
 if(totalLen-1<=0||totalLen-1>500)return 0;
 if(gWfcMatchSession)return 0;
 MI_CpuFill8(flagsOut,0,count);
 gWfcMatchSession=(void *)HeapAlloc(0,0x1d28);
 if(!gWfcMatchSession)goto fail;
 MI_CpuFill8(gWfcMatchSession,0,0x1d28);
 M2C_FIELD(gWfcMatchSession,s32 *,0x1c14)=0;
 MI_CpuFill8(work,0,0x94);
 M2C_FIELD(gWfcMatchSession,s32 *,0x1d1c)=flagsOut;
 M2C_FIELD(gWfcMatchSession,s32 *,0x1d20)=countOut;
 M2C_FIELD(gWfcMatchSession,s32 *,0x1d24)=count;
 StringCopyPad(gWfcMatchSession+0x1c18,gNasServer,256);
 M2C_FIELD(gWfcMatchSession,u8 *,0x1d18)=0;
 p=StringFind(gWfcMatchSession+0x1c18,sWfcMatchPath);
 if(!p)goto fail;
 MI_CpuCopy8(sWfcProfilePath,p,4);
 p=gWfcMatchSession+0x1c18;
 options[0]=(s32)p;options[1]=0;options[2]=0x400;options[3]=(s32)WfcHttpAlloc;options[4]=(s32)WfcHttpFree;options[5]=0;if(timeout<=0)options[6]=10000;else options[6]=timeout;
 if(HttpClientInit(gWfcMatchSession,options)!=0)goto fail;
 M2C_FIELD(gWfcMatchSession,s32 *,0x1c14)=1;
 if(!BuildLocalFriendProfile(work))goto fail;
 if(!func_02033988(gWfcMatchSession,work,data_0213d13c[0]))goto fail;
 if(func_020346d0(gWfcMatchSession,sWfcParamRegion,region,1))goto fail;
 if(func_020346d0(gWfcMatchSession,sWfcParamEncoding,sWfcEncodingUtf16,8))goto fail;
 if(typeValue&&func_020346d0(gWfcMatchSession,sWfcParamType,typeValue,4))goto fail;
 if(HttpBufferAppendString(gWfcMatchSession,sWfcTypeQuery))goto fail;
 namesBuf=(u16 *)HeapAlloc(0,totalLen*2);
 if(!namesBuf)goto fail;
 pos=0;for(i=0;i<count;i++){StringCopyWide(namesBuf+pos,((s32 *)names)[i]);n=pos+StringLengthWide(((s32 *)names)[i]);if(n>=totalLen-1)break;namesBuf[n]=9;pos=n+1;}
 if(func_020346d0(gWfcMatchSession,sWfcParamWords,namesBuf,(totalLen-1)*2))goto fail;
 HeapFree(0,namesBuf,0);namesBuf=0;
 if(HttpAppendConnectionHeaders(gWfcMatchSession))goto fail;
 n=GetThreadPriority(gSocketManager[1]);
 HttpClientStartTask(gWfcMatchSession,n-1);
 if(M2C_FIELD(gWfcMatchSession,s32 *,0x1ba4))return 1;
fail:
 if(namesBuf)HeapFree(0,namesBuf,0);
 if(gWfcMatchSession){if(M2C_FIELD(gWfcMatchSession,s32 *,0x1c14)==1)HttpClientCleanup(gWfcMatchSession);HeapFree(0,gWfcMatchSession,0);gWfcMatchSession=0;}
 return 0;
}

/* Start a WFC match query: resolve the query's region byte (WFC_REGION_DEFAULT
 * asks for WFC_REGION_A, any other caller value reads the cartridge's own region
 * letter from the ROM header's game code) and hand the query to CreateWfcMatch. */
void CreateWfcMatchForRegion(s32 names,s32 count,s32 typeValue,s32 timeout,s32 flagsOut,s32 countOut,s32 region) {
 M2C_UNK CreateWfcMatch(s32,s32,s32,s32,s32,s32,s8 *);
 s8 regionByte[1];
 switch(region) {case WFC_REGION_DEFAULT: regionByte[0]=WFC_REGION_A; break; default: regionByte[0]=*(s8 *)ROM_HEADER_GAME_CODE_REGION; break;}
 CreateWfcMatch(names,count,typeValue,timeout,flagsOut,countOut,regionByte);
}

/* Poll the HTTP request that creates a WFC match: return NONE while no match
 * request is active and RUNNING until its task finishes.  Once it has, turn a
 * finished request into DONE or FAILED (recording a network error for every
 * failure) and free the match session. */
s32 PollWfcMatchRequest(void) {
    s32 TaskIsFinished(void *);
    u32 GetWfcFriendSlot();
    M2C_UNK HttpClientCleanup(void *);
    s32 ProcessWfcMatchResponse();
    M2C_UNK SetNetError(M2C_UNK, s32);
    extern void *gWfcMatchSession;
    void *session = gWfcMatchSession;
    s32 result;
    u32 status;
    u32 friendSlot;

    if (session == 0 || M2C_FIELD(session, s32 *, WFC_MATCH_READY) == 0) return WFC_HTTP_STEP_NONE;
    if (TaskIsFinished(session + WFC_MATCH_HTTP_TASK) == 1) {
        friendSlot = GetWfcFriendSlot();
        if (friendSlot > 0x63U) {
            friendSlot = 0x63;
        }
        status = M2C_FIELD(gWfcMatchSession, u32 *, WFC_MATCH_HTTP_STATUS);
        switch (status) {
        case WFC_MATCH_HTTP_DONE:
            if (ProcessWfcMatchResponse() == 0) {
                result = WFC_HTTP_STEP_FAILED;
            } else {
                result = WFC_HTTP_STEP_DONE;
            }
            break;
        case 2:
            SetNetError(8, 0xFFFF347C - friendSlot);
            result = WFC_HTTP_STEP_FAILED;
            break;
        case 3:
        case 4:
        case 6:
            SetNetError(0x13, 0xFFFF7F0E);
            result = WFC_HTTP_STEP_FAILED;
            break;
        default:
        case 0:
        case 1:
        case 5:
        case 7:
            SetNetError(0x13, 0xFFFF7EFA);
            result = WFC_HTTP_STEP_FAILED;
            break;
        }
    } else {
        return WFC_HTTP_STEP_RUNNING;
    }
    HttpClientCleanup(gWfcMatchSession);
    HeapFree(0, gWfcMatchSession, 0);
    gWfcMatchSession = 0;
    return result;
}

/* Processes the match server's HTTP response: parses the Date header, checks the
 * "httpresult" code, then reads the "prwords" player-word string and turns every
 * '0'/'1' into a per-player flag, counting the set ones.  Returns 1 on success, or
 * 0 after SetNetError when the response is bad. */
s32 ProcessWfcMatchResponse(void) {
s32 ParseHttpResponse(void *,s32); s32 FindHttpHeader(void *,void *); s32 ParseHttpDate(); s32 ParseInt(); s32 ReadHttpHeader(void *,void *,void *,s32); s32 SetNetError(s32,s32);
extern void *gWfcMatchSession; extern s32 gErrno;
extern u8 sWfcHeaderDate[],sWfcHeaderHttpResult[],sWfcHeaderReturnCode[],sWfcHeaderPlayerWords[];
s32 value; s8 buf[51]; void *p=gWfcMatchSession; s32 r,i;
if(ParseHttpResponse(p,0)) {
if(FindHttpHeader(p,sWfcHeaderDate))ParseHttpDate();
if(FindHttpHeader(p,sWfcHeaderHttpResult)){
r=ParseInt();
if(gErrno!=34 && r==200 && ReadHttpHeader(p,sWfcHeaderReturnCode,&value,4)>0){
r=ParseInt(&value);
if(gErrno!=34){
if(r==1)goto error;
if(r<100)goto readbuf;
if(r==100)goto readbuf;
error:
SetNetError(18,-33000-r);return 0;
readbuf:
ReadHttpHeader(p,sWfcHeaderPlayerWords,buf,51);
process:
*M2C_FIELD(gWfcMatchSession,s32 **,WFC_MATCH_FLAG_COUNT)=0;
for(i=0;i<M2C_FIELD(gWfcMatchSession,s32 *,WFC_MATCH_PLAYER_COUNT);i++){
if(buf[i]=='0')M2C_FIELD(gWfcMatchSession,u8 **,WFC_MATCH_FLAGS)[i]=0;
else {M2C_FIELD(gWfcMatchSession,u8 **,WFC_MATCH_FLAGS)[i]=1; ++*M2C_FIELD(gWfcMatchSession,s32 **,WFC_MATCH_FLAG_COUNT);}
}return 1;
}
}
}
}
SetNetError(18,-33020);return 0;
}

/* HTTP client allocator callback: ignore the block name and allocate `size`
 * bytes from heap 0; the new block is left in r0 as the return value. */
void WfcHttpAlloc(const char *name, u32 size) {
    M2C_UNK HeapAlloc();
    HeapAlloc(0, size);
}

/* HTTP client deallocator callback: ignore the block name and return `block`
 * to heap 0. */
void WfcHttpFree(const char *name, void *block) {
    M2C_UNK HeapFree();
    HeapFree(0, block);
}

