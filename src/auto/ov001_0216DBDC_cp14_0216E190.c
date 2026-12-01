/* WhStartSession: independently compiled from the existing reviewed source draft. */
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
s32 WhAdvanceConnectionState(void);

/* Lock the WFC player list and copy up to maxRecords of its 0xC0-byte
 * connection records into dest, then unlock it.  Returns the total number of
 * players in the list. */
s32 WhCopyPlayerRecords(s32 dest, s32 maxRecords);

/* Advance the WH connection's link step: with interrupts disabled, queue the
 * WFC link step only while the connection is in its link phase; on success move
 * the phase to "step queued" and return 1, else 0. */
s32 WhProcessLinkStep(void);

/* WH connection start step: while the connection phase is ready to connect,
 * start the wireless (WM) step; otherwise advance the current connection state.
 * On success the phase moves to 2, so the started step is not begun again, and
 * 1 is returned; 0 while it still has to be retried. */
s32 WhBeginWirelessConnection(void);

/* Stage the host descriptor and settings, then queue the connection or its prerequisite step. */
s32 WhStartConnection(s32 hostDescriptor, s32 settings, s32 connectionFlags);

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
void WhCleanupContext(void *unused, void *context, s32 count);

/* Clear the shared WH event ring: both indices and every WH_EVENT_QUEUE_LEN
 * slot, with interrupts disabled. */
void WhResetEventQueue(void);

/* Push one WH event onto the shared event ring: drop it when the next write slot
 * would reach the read index (the ring is full), otherwise store it and advance
 * the write index, wrapping back to 0 after the last slot. */
void WhPushEvent(s32 event, s32 unused);

/* OS timer callback installed by the WH connection wait: pushes the argument the
 * timer hands it as a WH event so the link event loop wakes up. */
void WhEventTimerCallback(s32 event);

#pragma opt_propagation off
s32 func_ov001_0216e34c(s32 a);
#pragma opt_propagation on
/* Connects the console over the wireless (multi-card) link: starts the
 * connection and pumps its events until the connect attempt is over (events 4
 * and 5 are progress reports), then runs the overlay's cleanup callback and
 * drops the connection context.  Always returns 1. */
s32 WhConnectWireless(void);

#pragma thumb on
/* Join the host selected by the last WH scan: connect to it, then pump the WH
 * event queue until the join completes, is aborted or reaches the configured
 * deadline; on success initialise the network config and mark the join ready. */
s32 WhJoinSelectedHost(void);

#pragma opt_propagation off
#pragma opt_common_subs on
s32 func_ov001_0216e79c(void);
#pragma opt_propagation reset
#pragma opt_common_subs reset

#pragma thumb on
/* Send `length` bytes from `buffer` to the peer address struct `address` over
 * `socket`, with no send flags.  A failed send is reported as -4. */
s32 WhSendPacketToAddress(s32 socket, s32 address, s32 unused, s32 buffer, s32 length);

#pragma thumb on
/* Send the overlay's local-IP discovery packet on `socket`: the 4 bytes of
 * payload before the address are this console's IPv4 address, and the packet
 * goes to a GhiSocketAddress (length 8, AF_INET) on port 0x1E6 at the broadcast
 * address 0xFFFFFFFF, so every player on the local link hears it. */
void WhBroadcastLocalIp(s32 socket, s32 length, s32 flags);

#pragma thumb on
/* Callback entry for WhBroadcastLocalIp: forwards the socket, payload length and
 * flags, dropping the caller's context argument (the second parameter). */
void WhBroadcastLocalIpThunk(s32 socket, s32 context, s32 length, s32 flags);

/* Verify a wrapped WH packet and return its payload: read the big-endian type and
 * payload length from the 6-byte header, compare the byte sum of header and
 * payload with the trailing big-endian checksum, and return the payload pointer
 * (0 when the checksum does not match).  The type and length go out through the
 * two pointer parameters. */
void *WhPacket_Unwrap(u8 *packet, s32 *typeOut, s32 *lengthOut);

#pragma thumb on
/* Read one 8-byte-aligned WH packet entry: the header's two big-endian words go
   out as the entry type and payload length; advance the cursor past the entry and
   return its payload address (0 at the end of the buffer). */
s32 WhPacket_ReadEntry(s32 *cursor, s32 end, s32 typeOut, s32 lengthOut);

#pragma thumb on
/* Read the first tagged field of the WH user-data packet at `packet`: the packet's
 * 8-byte prefix starts with the big-endian u16 byte count of its fields, which ends
 * the field block; WhPacket_ReadEntry reports the field's type and length. */
void WhPacket_ReadFirstField(u16 *packet, s32 typeOut, s32 lengthOut);
