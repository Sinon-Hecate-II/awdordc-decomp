/* WhJoinSelectedHost: matching reconstruction from the source draft; neighboring routines are declarations. */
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
s32 WhStartSession(s32 eventCallback, s32 workBlock, s32 extraLength);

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
