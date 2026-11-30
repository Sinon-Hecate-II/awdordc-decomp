/* 27 functions from 0x0216DBDC to 0x0216EB84 (ov001), found by ds-decomp. */
#include "common.h"
#include "ov001_wh.h"
#include "ghttp.h"
typedef struct { volatile s32 count; s32 index; } ScanCounters;

#pragma thumb on

/* Runs the WFC step of the WH connection's current phase: the connect step from
 * the idle phase, the connecting (data-sharing) step, or the link (measure-
 * channel) step.  Returns 1 when that step was queued, 0 when the phase has no
 * step to run or its step failed. */
s32 WhAdvanceConnectionState(void) {
    s32 WFC_ProcessConnectOrMatch(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 WFC_ProcessLinkStep();
    M2C_UNK WFC_ConnectStep(void *, void (*)(void));
    void func_ov001_0216dbdc(void);
    extern M2C_UNK gWhState;

    switch (M2C_FIELD(&gWhState, u32 *, WH_STATE_PHASE)) {
    case 5: /* connecting: advance the WFC connect step */
        if (WFC_ProcessConnectOrMatch(0, 0, 0) != WH_WFC_STEP_QUEUED) return 0;
        break;
    case 7: /* link: advance the WFC link step */
        if (WFC_ProcessLinkStep() != WH_WFC_STEP_QUEUED) return 0;
        break;
    case 1: /* idle: start connecting */
        if (WFC_ConnectStep(M2C_FIELD(&gWhState, void **, 0x8), func_ov001_0216dbdc) != WH_WFC_STEP_QUEUED) return 0;
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return 0;
    }
    return 1;
}

/* Lock the WFC player list and copy up to maxRecords of its 0xC0-byte
 * connection records into dest, then unlock it.  Returns the total number of
 * players in the list. */
s32 WhCopyPlayerRecords(s32 dest, s32 maxRecords) {
    M2C_UNK MIi_CpuCopy32(s32, s32, M2C_UNK);
    s32 WFC_GetPlayerListCount();
    M2C_UNK WFC_SetDataLock(M2C_UNK);
    s32 WFC_GetPlayerRecordByIndex(u16);
    s32 count;
    s32 index;
    s32 destPtr;

    destPtr = dest;
    WFC_SetDataLock(1);
    count = WFC_GetPlayerListCount();
    if (count > 0) {
        index = 0;
        if (count > 0) {
loop_2:
            if (index < maxRecords) {
                MIi_CpuCopy32(WFC_GetPlayerRecordByIndex((u16) index), destPtr, 0xC0);
                index += 1;
                destPtr += 0xC0;
                if (index < count) {
                    goto loop_2;
                }
            }
        }
    }
    WFC_SetDataLock(0);
    return count;
}

/* Advance the WH connection's link step: with interrupts disabled, queue the
 * WFC link step only while the connection is in its link phase; on success move
 * the phase to "step queued" and return 1, else 0. */
s32 WhProcessLinkStep(void) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 WFC_ProcessLinkStep();
    extern M2C_UNK gWhState;
    s32 interruptState;

    interruptState = OS_DisableInterrupts();
    if ((M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) == WH_PHASE_LINK) && (WFC_ProcessLinkStep() == WH_WFC_STEP_QUEUED)) {
        M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) = WH_PHASE_WFC_STEP_QUEUED;
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    OS_RestoreInterrupts(interruptState);
    return 0;
}

/* WH connection start step: while the connection phase is ready to connect,
 * start the wireless (WM) step; otherwise advance the current connection state.
 * On success the phase moves to 2, so the started step is not begun again, and
 * 1 is returned; 0 while it still has to be retried. */
s32 WhBeginWirelessConnection(void) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 WFC_StartWirelessStep();
    s32 WhAdvanceConnectionState();
    extern M2C_UNK gWhState;
    s32 temp_r4;

    temp_r4 = OS_DisableInterrupts();
    if (M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) == WH_PHASE_READY_TO_CONNECT) {
        if (WFC_StartWirelessStep() != WH_WFC_STEP_QUEUED) {
            OS_RestoreInterrupts(temp_r4);
            return 0;
        }
        M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) = 2;
        OS_RestoreInterrupts(temp_r4);
        return 1;
    }
    if (WhAdvanceConnectionState() == 1) {
        M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) = 2;
        OS_RestoreInterrupts(temp_r4);
        return 1;
    }
    OS_RestoreInterrupts(temp_r4);
    return 0;
}

/* Stage the host descriptor and settings, then queue the connection or its prerequisite step. */
s32 WhStartConnection(s32 hostDescriptor, s32 settings, s32 connectionFlags) {
    extern M2C_UNK gWhState;
    s32 interruptState = OS_DisableInterrupts();

    M2C_FIELD(&gWhState, s32 *, WH_STATE_CONNECT_FLAGS) = connectionFlags;
    if (settings) {
        MI_CpuCopy8(settings, M2C_FIELD(&gWhState, s32 *, WH_STATE_CONNECT_SETTINGS), WH_CONNECT_SETTINGS_BYTES);
    } else {
        MI_CpuFill8(M2C_FIELD(&gWhState, s32 *, WH_STATE_CONNECT_SETTINGS), 0, WH_CONNECT_SETTINGS_BYTES);
    }
    MIi_CpuCopy32(hostDescriptor, M2C_FIELD(&gWhState, s32 *, WH_STATE_BSS_DESC), WH_BSS_DESC_BYTES);
    if (WhAdvanceConnectionState() == 1) {
        M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) = WH_PHASE_CONNECT_PENDING;
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    if (M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) == WH_PHASE_READY_TO_CONNECT &&
        WFC_StartConnection(M2C_FIELD(&gWhState, s32 *, WH_STATE_BSS_DESC),
                            M2C_FIELD(&gWhState, s32 *, WH_STATE_CONNECT_SETTINGS),
                            M2C_FIELD(&gWhState, s32 *, WH_STATE_CONNECT_FLAGS)) == WH_WFC_STEP_QUEUED) {
        M2C_FIELD(&gWhState, s32 *, WH_STATE_PHASE) = WH_PHASE_CONNECT_PENDING;
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    OS_RestoreInterrupts(interruptState);
    return 0;
}

/* Start the Nintendo WFC session on the caller's work block: carve the block
 * into the 0x60-byte peer-address area, the connection parameters, the
 * 0x2300-byte WFC session area and the 0xC0-byte aux area, initialise the
 * session once, then run the connection step.  Returns 1 once the connect step
 * has started, 0 while it has to be retried. */
s32 WhStartSession(s32 eventCallback, s32 workBlock, s32 extraLength) {
    extern M2C_UNK gWhState;
    extern s32 gWhEventCallback;
    void func_ov001_0216dbdc(void);
    s32 savedInterrupts, connectParams, session, aux;

    savedInterrupts = OS_DisableInterrupts();
    connectParams = (workBlock + 0x63) & ~3;
    M2C_FIELD(&gWhState, s32 *, 0x28) = workBlock;
    M2C_FIELD(&gWhState, s32 *, 8) = connectParams;
    session = (connectParams + 0x2f) & ~31;
    M2C_FIELD(&gWhState, s32 *, 0x3c) = session;
    aux = (session + 0x231f) & ~31;
    M2C_FIELD(&gWhState, s32 *, 0x4c) = aux;
    M2C_FIELD(connectParams, s32 *, 4) = (aux + 0xdf) & ~31;
    M2C_FIELD(M2C_FIELD(&gWhState, s32 *, 8), s32 *, 8) = workBlock + extraLength - M2C_FIELD(M2C_FIELD(&gWhState, s32 *, 8), s32 *, 4);
    M2C_FIELD(M2C_FIELD(&gWhState, s32 *, 8), s32 *, 12) = 0;
    M2C_FIELD(M2C_FIELD(&gWhState, s32 *, 8), s32 *, 0) = 3;
    gWhEventCallback = eventCallback;
    if (M2C_FIELD(&gWhState, s32 *, 0x2c) == 0) {
        if (WFC_InitSession(M2C_FIELD(&gWhState, s32 *, 0x3c), 0x2300)) {
            OS_RestoreInterrupts(savedInterrupts);
            return 0;
        }
        M2C_FIELD(&gWhState, s32 *, 0x2c) = 1;
    }
    if (M2C_FIELD(&gWhState, s32 *, 0x2c) == 1) {
        if (WFC_ConnectStep(M2C_FIELD(&gWhState, void **, 8), func_ov001_0216dbdc) != 3) {
            OS_RestoreInterrupts(savedInterrupts);
            return 0;
        }
        M2C_FIELD(&gWhState, s32 *, 0x2c) = 4;
        OS_RestoreInterrupts(savedInterrupts);
        return 1;
    }
    OS_RestoreInterrupts(savedInterrupts);
    return 0;
}

/* Run the overlay's session cleanup callback on `context` under the WH
 * cleanup mutex, when `context` is set and `count` is positive; the first
 * argument is not read. */
void WhCleanupContext(void *unused, void *context, s32 count) {
    void LockMutex(void *);
    void UnlockMutex(void *);
    extern M2C_UNK gWhState, gWhCleanupMutex;
    if (context && count > 0) {
        LockMutex(&gWhCleanupMutex);
        M2C_FIELD(&gWhState, void (**)(void *), WH_STATE_CLEANUP)(context);
        UnlockMutex(&gWhCleanupMutex);
    }
}

/* Clear the shared WH event ring: both indices and every WH_EVENT_QUEUE_LEN
 * slot, with interrupts disabled. */
void WhResetEventQueue(void) {
    extern M2C_UNK gWhState;
    extern s32 gWhEventRing;
    s32 interruptState;
    s32 *slot;
    s32 i;

    interruptState = OS_DisableInterrupts();
    i = 0;
    M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_WRITE) = 0;
    M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_READ) = 0;
    slot = &gWhEventRing;
    do { i++; *slot++ = 0; } while (i < WH_EVENT_QUEUE_LEN);
    OS_RestoreInterrupts(interruptState);
}

/* Push one WH event onto the shared event ring: drop it when the next write slot
 * would reach the read index (the ring is full), otherwise store it and advance
 * the write index, wrapping back to 0 after the last slot. */
void WhPushEvent(s32 event, s32 unused) {
    extern M2C_UNK gWhState;
    extern s32 gWhEventRing;
    s32 writeIndex, next, readIndex;

    writeIndex = M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_WRITE);
    readIndex = M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_READ);
    next = writeIndex + 1;
    if (next != readIndex && writeIndex != readIndex + WH_EVENT_QUEUE_LEN - 1) {
        (&gWhEventRing)[writeIndex] = event;
        M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_WRITE) = next;
        if (next >= WH_EVENT_QUEUE_LEN) M2C_FIELD(&gWhState, s32 *, WH_STATE_EVENT_WRITE) = (event = 0);
    }
}

/* OS timer callback installed by the WH connection wait: pushes the argument the
 * timer hands it as a WH event so the link event loop wakes up. */
void WhEventTimerCallback(s32 event) {
    void WhPushEvent(s32, s32);
    WhPushEvent(event, 0);
}

#pragma opt_propagation off
s32 func_ov001_0216e34c(s32 a) {
extern M2C_UNK gWhState;
s32 WhPopEvent(void);
s32 active=1; s32 result; s32 x,y,r; s32 v=31;
M2C_FIELD(&gWhState,s32 *,0x70)=a;WhResetEventQueue();
x=a*0xd0;
r=M2C_FIELD(&gWhState,s32 (**)(s32),4)(x+0x24d0+a*0xc0);
M2C_FIELD(&gWhState,s32 *,0x54)=r;
if(!r)return -1;
y=(r+v)&(v-0x3f);M2C_FIELD(&gWhState,s32 *,0x40)=y;
M2C_FIELD(&gWhState,s32 *,0x5c)=(y+x+0x2490+v)&(v-0x3f);
if(!WhStartSession((s32)WhPushEvent,y,0))return -2;
do {SleepMilliseconds(10);r=WhPopEvent();
while(r) { if(r==4 || r==5) {} else if(r==6) {active=0;result=1;} else {active=0;result=-2;} r=WhPopEvent(); }
}while(active);return result;
}
#pragma opt_propagation on
/* Connects the console over the wireless (multi-card) link: starts the
 * connection and pumps its events until the connect attempt is over (events 4
 * and 5 are progress reports), then runs the overlay's cleanup callback and
 * drops the connection context.  Always returns 1. */
s32 WhConnectWireless(void) {
    extern M2C_UNK gWhState;
    s32 event;
    s32 waiting = 1;

    if (WhBeginWirelessConnection()) {
        do {
            SleepMilliseconds(10);
            event = WhPopEvent();
            while (event) {
                switch (event) {
                case 4:
                case 5:
                    break;
                case 20:
                    waiting = 0;
                    break;
                default:
                    waiting = 0;
                    break;
                }
                event = WhPopEvent();
            }
        } while (waiting);
    }
    if (M2C_FIELD(&gWhState, s32 *, WH_STATE_CONTEXT)) {
        M2C_FIELD(&gWhState, void (**)(s32), WH_STATE_CLEANUP)(M2C_FIELD(&gWhState, s32 *, WH_STATE_CONTEXT));
        M2C_FIELD(&gWhState, s32 *, WH_STATE_CONTEXT) = 0;
    }
    return 1;
}

#pragma thumb on
/* Join the host selected by the last WH scan: connect to it, then pump the WH
 * event queue until the join completes, is aborted or reaches the configured
 * deadline; on success initialise the network config and mark the join ready. */
s32 WhJoinSelectedHost(void) {
    M2C_UNK SleepMilliseconds(s32);
    M2C_UNK InitTimer(void *);
    M2C_UNK ScheduleTimer(void *, s32, s32, void *, s32);
    M2C_UNK CancelTimer(void *);
    s32 func_02021a90(void *);
    u32 WhGetTime();
    extern M2C_UNK gWhState, gWhPacketInfo, data_ov001_0218fdfc;
    u8 alarm[44];
    s32 running = 1;
    s32 result = -2;
    s32 candidate;
    s32 event;

    candidate = M2C_FIELD(&gWhState, s32 *, 0x5C)
              + M2C_FIELD(&gWhState, s32 *, 0x18) * 192;
    if (!candidate) return 0;
    if (!WhStartConnection(candidate, 0, 0x30000)) return -2;
    InitTimer(alarm);
    ScheduleTimer(alarm, 0x3fec42, 0, WhEventTimerCallback, 18);
    do {
        if (WhGetTime() >= M2C_FIELD(&gWhPacketInfo, u32 *, 12)) {
            result = -3;
            break;
        }
        if (M2C_FIELD(&gWhState, s32 *, 16)) {
            result = -8;
            break;
        }
        SleepMilliseconds(10);
        while ((event = WhPopEvent()) != 0) {
            switch (event) {
            case 12:
                running = 0;
                result = 1;
                break;
            case 13:
                if (M2C_FIELD(&gWhState, s32 *, 16)) {
                    running = 0;
                    result = -8;
                } else if (!WhStartConnection(candidate, 0, 0x30000)) {
                    return result;
                }
                break;
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            default:
                running = 0;
                break;
            }
        }
    } while (running);
    CancelTimer(alarm);
    while (WhPopEvent()) {}
    if (result > 0) {
        M2C_FIELD(&gWhState, s32 *, 32) = 1;
        if (func_02021a90(&data_ov001_0218fdfc) < 0) result = -2;
        else M2C_FIELD(&gWhState, s32 *, 36) = 1;
    }
    return result;
}

#pragma opt_propagation off
#pragma opt_common_subs on
s32 func_ov001_0216e79c(void) {
    M2C_UNK SleepMilliseconds(s32);
    M2C_UNK InitTimer(void *);
    M2C_UNK ScheduleTimer(void *, s32, s32, void *, s32);
    M2C_UNK CancelTimer(void *);
    M2C_UNK MemCopy(void *, void *, s32);
    M2C_UNK StringCopy(void *, void *);
    s32 WhCopyPlayerRecords(s32, s32);
    s32 func_ov001_0216df94(s32, s32, s32, s32);
    s32 WhPopEvent(void);
    s32 func_ov001_0216e5d0(void *, void *, s32 *);
    u32 WhGetTime();
    void *func_ov001_02171144(s32, s32);
    M2C_UNK func_ov001_02171168(void *);
    M2C_UNK Ov001_FormatMacAddress(u8 *, u8 *);
    M2C_UNK func_ov001_021713a8(void);
    extern M2C_UNK gWhState, gWhPacketInfo, data_ov001_02192ca0, data_ov001_02192c40;
    u32 str[8];
    u8 timer[44];
    s32 sel; volatile s32 n; ScanCounters counters; s32 size;
    u8 *buf1; u8 *buf2; u8 *q;
    u8 *p; u8 *r; u8 *units; void *state;
    s32 result; s32 event; s32 again; s32 m;

    buf2 = NULL;
    sel = 0;
    size = 0x30 * M2C_FIELD(&gWhState, s32 *, 0x70);
    size += 0x34;
    result = -1;
    buf1 = func_ov001_02171144(1, size);
    if (buf1 == NULL) goto ret;
    buf2 = func_ov001_02171144(1, size);
    if (buf2 == NULL) goto ret;
    for (n = 0; n < 30 && M2C_FIELD(&gWhState, s32 *, 0x10) == 0; n++) {
        if (WhGetTime() >= (u32) M2C_FIELD(&gWhPacketInfo, s32 *, 0xc)) goto process;
        if (func_ov001_0216df94(0, 0, 0, 0x30bffe) == 0) {
            result = -2;
            goto ret;
        }
        InitTimer(timer);
        ScheduleTimer(timer, 0xffb10, 0, WhEventTimerCallback, 0x13);
        again = 1;
        result = 0;
        do {
            SleepMilliseconds(10);
            if (WhGetTime() >= (u32) M2C_FIELD(&gWhPacketInfo, s32 *, 0xc)) break;
            if (M2C_FIELD(&gWhState, s32 *, 0x10)) break;
            event = WhPopEvent();
            while (event != 0) {
                switch (event) {
                case 19:
                    again = 0;
                    break;
                case 5:
                    m = WhCopyPlayerRecords(M2C_FIELD(&gWhState, s32 *, 0x5c), M2C_FIELD(&gWhState, s32 *, 0x70));
                    if (m > result) { result = m;
                    CancelTimer(timer);
                    ScheduleTimer(timer, 0xffb10, 0, WhEventTimerCallback, 0x13); }
                    break;
                case 10:
                    again = 0;
                    break;
                case 4:
                case 8:
                case 18:
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                default:
                    again = 0;
                    break;
                }
                event = WhPopEvent();
            }
        } while (again);
        CancelTimer(timer);
        while (WhPopEvent() != 0) {}
        state=&gWhState;
        if (M2C_FIELD(state, s32 *, 0x10)) break;
process:
        state=&gWhState;
        counters.count = 0;
        if (result >= M2C_FIELD(state, s32 *, 0x70)) {
            result = counters.count - 6;
            goto ret;
        }
        units = M2C_FIELD(state, u8 **, 0x5c);
        counters.index = counters.count;
        if (result > 0) {
            if(result > 0) {
            q = buf1;
            q += 8;
            p = buf1;
            r = p;
            r += 0x2c;
            do {
                MemCopy(q, units + 0xc, 0x20);
                M2C_FIELD(p, s32 *, 4) = M2C_FIELD(units, u16 *, 0xa);
                p[8+M2C_FIELD(units, u16 *, 0xa)] = 0;
                M2C_FIELD(p, u16 *, 0x32) = (M2C_FIELD(units, u16 *, 0x2c) & 0x10) ? 1 : 0;
                r[0] = M2C_FIELD(units, u8 *, 4);
                r[1] = M2C_FIELD(units, u8 *, 5);
                r[2] = M2C_FIELD(units, u8 *, 6);
                r[3] = M2C_FIELD(units, u8 *, 7);
                r[4] = M2C_FIELD(units, u8 *, 8);
                r[5] = M2C_FIELD(units, u8 *, 9);
                units += 0xc0;
                p += 0x30;
                q += 0x30;
                r += 0x30;
                counters.count++;
                counters.index++;
            } while(counters.index<result);
            }
        }
        M2C_FIELD(buf1, s32 *, 0) = result;
        if (M2C_FIELD(&gWhState, s32 *, 0x38) != 1 && func_ov001_0216e5d0(buf1, buf2, &sel) != 0) {
            p = buf1 + 4 + sel * 0x30;
            M2C_FIELD(&gWhState, s32 *, 0x18) = sel;
            StringCopy(&data_ov001_02192ca0, p + 4);
            q = p + 0x28;
            M2C_FIELD(&data_ov001_02192c40, u8 *, 0) = q[0];
            M2C_FIELD(&data_ov001_02192c40, u8 *, 1) = q[1];
            M2C_FIELD(&data_ov001_02192c40, u8 *, 2) = q[2];
            M2C_FIELD(&data_ov001_02192c40, u8 *, 3) = q[3];
            M2C_FIELD(&data_ov001_02192c40, u8 *, 4) = q[4];
            M2C_FIELD(&data_ov001_02192c40, u8 *, 5) = q[5];
            Ov001_FormatMacAddress((u8 *)str, &data_ov001_02192c40);
            break;
        }
        MemCopy(buf2, buf1, size);
        M2C_FIELD(&gWhState, s32 *, 0x38) = 2;
        func_ov001_021713a8();
    }
    if (n >= 30 || WhGetTime() > (u32) M2C_FIELD(&gWhPacketInfo, s32 *, 0xc)) result = -3;
    else if (M2C_FIELD(&gWhState, s32 *, 0x10)) result = -8;
    else result = 1;
ret:
    if (buf1 != NULL) func_ov001_02171168(buf1);
    if (buf2 != NULL) func_ov001_02171168(buf2);
    return result;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset

#pragma thumb on
/* Send `length` bytes from `buffer` to the peer address struct `address` over
 * `socket`, with no send flags.  A failed send is reported as -4. */
s32 WhSendPacketToAddress(s32 socket, s32 address, s32 unused, s32 buffer, s32 length) {
    s32 GhiSocketSendTo(s32, s32, s32, s32, s32);
    s32 result = GhiSocketSendTo(socket, buffer, length, 0, address);
    if (result < 0) result = -4;
    return result;
}

#pragma thumb on
/* Send the overlay's local-IP discovery packet on `socket`: the 4 bytes of
 * payload before the address are this console's IPv4 address, and the packet
 * goes to a GhiSocketAddress (length 8, AF_INET) on port 0x1E6 at the broadcast
 * address 0xFFFFFFFF, so every player on the local link hears it. */
void WhBroadcastLocalIp(s32 socket, s32 length, s32 flags) {
    s32 GetLocalIpAddress(void);
    void IpToBytes(s32, void *);
    s32 WhSendPacketToAddress(s32, s32, s32, s32, s32);
    u8 packet[12];

    packet[4] = 8; /* GhiSocketAddress.len */
    packet[5] = 2; /* GhiSocketAddress.family: AF_INET */
    *(s32 *)(packet + 8) = -1; /* GhiSocketAddress.addr: broadcast */
    *(u16 *)(packet + 6) = 0x1e6; /* GhiSocketAddress.port */
    IpToBytes(GetLocalIpAddress(), packet);
    WhSendPacketToAddress(socket, (s32)(packet + 4), (s32)packet, length, flags);
}

#pragma thumb on
/* Callback entry for WhBroadcastLocalIp: forwards the socket, payload length and
 * flags, dropping the caller's context argument (the second parameter). */
void WhBroadcastLocalIpThunk(s32 socket, s32 context, s32 length, s32 flags) {
    void WhBroadcastLocalIp(s32, s32, s32);
    WhBroadcastLocalIp(socket, length, flags);
}

/* Verify a wrapped WH packet and return its payload: read the big-endian type and
 * payload length from the 6-byte header, compare the byte sum of header and
 * payload with the trailing big-endian checksum, and return the payload pointer
 * (0 when the checksum does not match).  The type and length go out through the
 * two pointer parameters. */
void *WhPacket_Unwrap(u8 *packet, s32 *typeOut, s32 *lengthOut) {
    u16 word = *(u16 *)packet;
    u32 byteSum = 0;
    u16 payloadLength;
    u16 checksum;
    u8 *cur;
    u8 *checksumPos;

    *typeOut = WH_READ_BE16(word);
    word = *(u16 *)(packet + WH_PACKET_LENGTH);
    payloadLength = WH_READ_BE16(word);
    *lengthOut = payloadLength;
    checksumPos = packet + WH_PACKET_HEADER + payloadLength;
    cur = packet;
    while (cur < checksumPos) { byteSum += *cur++; }
    checksum = *(u16 *)checksumPos;
    if ((u16)byteSum != WH_READ_BE16(checksum)) return 0;
    return packet + WH_PACKET_HEADER;
}

#pragma thumb on
/* Read one 8-byte-aligned WH packet entry: the header's two big-endian words go
   out as the entry type and payload length; advance the cursor past the entry and
   return its payload address (0 at the end of the buffer). */
s32 WhPacket_ReadEntry(s32 *cursor, s32 end, s32 typeOut, s32 lengthOut) {
    u8 *p = (u8 *)*cursor;
    u16 v, n;
    if ((u32)p >= (u32)end) return 0;
    v = *(u16 *)p;
    *(s32 *)typeOut = WH_READ_BE16(v);
    v = *(u16 *)(p + 2); p += 4;
    n = WH_READ_BE16(v);
    *(s32 *)lengthOut = n;
    *cursor = (s32)(p + (((n + 11) & ~7) - 4));
    return (s32)p;
}

#pragma thumb on
/* Read the first tagged field of the WH user-data packet at `packet`: the packet's
 * 8-byte prefix starts with the big-endian u16 byte count of its fields, which ends
 * the field block; WhPacket_ReadEntry reports the field's type and length. */
void WhPacket_ReadFirstField(u16 *packet, s32 typeOut, s32 lengthOut) {
    s32 WhPacket_ReadEntry(s32 *, s32, s32, s32);
    s32 fields;
    s32 cursor;
    u16 fieldBytes;

    fields = (s32)packet + WH_PACKET_FIELDS;
    cursor = fields;
    fieldBytes = *packet;
    WhPacket_ReadEntry(&cursor, fields + (u16)WH_READ_BE16(fieldBytes), typeOut, lengthOut);
}
