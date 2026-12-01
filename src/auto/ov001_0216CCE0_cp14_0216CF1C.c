/* Ov001GetRandomSeed: independently compiled from the existing reviewed source draft. */
/* 44 functions from 0x0216CCE0 to 0x0216DBDC (ov001), found by ds-decomp. */
#include "common.h"
#include "ov001_room.h"
#include "ov001_wh.h"
#include "wfc.h"
#include "ghttp.h"
extern M2C_UNK gWhConnTaskState;

#pragma thumb on
/* Swap the two halves of the `size`-byte buffer `data` in place: stage the second
 * half, then the first half, in the equally sized scratch buffer `swapBuffer`, and
 * copy the staged buffer back over `data`. */
void Ov001_SwapHalves(s32 data, s32 size, s32 swapBuffer);
/* Allocate `size` bytes from the room protocol's installed allocator hook
 * (gRoomHooks[0], the one Ov001_AllocHook calls); a non-positive size
 * allocates nothing and returns 0.  The first argument is ignored. */
s32 Ov001_AllocRoomBuffer(s32 unused, s32 size);

/* Free `buffer` through the room protocol's installed free hook (gRoomFreeHook);
 * the first argument is ignored, like Ov001_AllocRoomBuffer's. */
void Ov001_FreeRoomBuffer(s32 unused, s32 buffer);

/* Bring the ov001 network stack up with three endpoint addresses: the addresses
   are byte-swapped into the config's three address words and applied by
   func_02021a90, then the routine blocks until the console has a local IP
   address.  Returns 0 once it does, or -1 when the stack fails to start. */
s32 WhInitNetwork(s32 address0, s32 address1, s32 address2);

/* Shut the network stack down, then wait for the connection task's link-status
 * message: returns 0 when it arrived, -1 when the shutdown failed or no link
 * status came. */
s32 WhConnTaskShutdown(void);

/* Compare up to maxLength bytes, returning the first unsigned-byte difference or zero. */
s32 Ov001CompareBytes(u8 *left, u8 *right, s32 maxLength);

/* Copy `size` bytes from `src` to `dest`; a thin wrapper over the SDK's
 * MI_CpuCopy8, whose (source, destination) order is reversed. */
void Ov001MemCopy(s32 dest, s32 src, s32 size);

/* Zero `size` bytes at `dest`, forwarding to the SDK's MI_CpuFill8: the fill
 * value is the second argument and `size` is the implicit third argument that
 * passes through to the callee unchanged. */
void Ov001MemClear(s32 dest, s32 value);

/* Receive up to `length` bytes on `socket` with `flags` and report the sender in
 * `address`: its length byte is set from `addressLength` first, then the socket
 * layer fills in the rest (a thin wrapper over SocketRecvFromAddress). */
void Ov001_RecvFromAddress(s32 socket, s32 buffer, s32 length, s32 flags, GhiSocketAddress *address, s32 *addressLength);

void func_ov001_0216ce04(M2C_UNK arg0, s32 *arg1, M2C_UNK arg2, M2C_UNK arg3, s32 *arg4);

/* Send `length` bytes of `buffer` over `socket` to the peer in `address`, after
 * storing `addressLength` (8) in the address's length byte; the send flags are
 * passed through unchanged. */
void Ov001_SendToAddress(s32 socket, s32 buffer, s32 length, s32 flags, GhiSocketAddress *address, s32 addressLength);

/* Empty placeholder: a no-op the room protocol never calls. */
void Ov001_Noop(void);

#pragma thumb on
/* Tail-call thunk to the socket layer's create (open a socket). */
s32 Ov001_SocketCreate(s32 domain, s32 type, s32 protocol);

/* Bind `socket` to `address`, storing the caller's `addressLength` in the
 * address's length byte first (the byte the socket layer validates). */
void Ov001_BindAddress(s32 socket, GhiSocketAddress *address, s32 addressLength);

/* Close `socket`; ov001's tail-call veneer over SocketCloseVeneer. */
s32 Ov001_SocketClose(s32 socket);

/* Reverse the byte order of a 32-bit value (big-endian <-> little-endian). */
s32 Ov001SwapEndian32(s32 value);

/* Reverse the byte order of the low 16 bits of a value (big-endian <->
 * little-endian); the upper half of the argument is ignored. */
u16 Ov001SwapEndian16Alt(s32 value);

/* Reverse the byte order of a 32-bit value (big-endian to little-endian). */
s32 Ov001SwapEndian32Alt(s32 value);

/* Reverse the byte order of the low 16 bits of a value (big-endian <->
 * little-endian); the upper half of the argument is ignored. */
u16 Ov001SwapEndian16(s32 value);

/* Length of the NUL-terminated string `text`, in bytes. */
s32 Ov001StringLength(s8 *text);

#pragma thumb on
/* Return a fresh 16-bit random value for the room protocol: seed the room's
 * random sequence once from the real-time clock, then step it and take its
 * middle bits scaled to 0..0x7FFE. */
u16 Ov001GetRandomSeed(void) {
    s32 GetRtcTime(void *);
    extern s32 gRoomState;
    u32 rtcTime[3];
    u32 seed;
    u32 next;

    if (M2C_FIELD(&gRoomState, s32 *, OV001_ROOM_RANDOM_READY) == 0) {
        seed = 0;
        ((void (*)(void *, s32, s32))Ov001MemClear)(rtcTime, 0, 12);
        if (GetRtcTime(rtcTime) == 0) {
            seed += rtcTime[0] << 10;
            seed += rtcTime[1] << 3;
            seed += rtcTime[2];
        }
        M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_STATE) = seed;
        M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_MUL) = OV001_ROOM_RANDOM_MULTIPLIER;
        M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_ADD) = OV001_ROOM_RANDOM_INCREMENT;
        M2C_FIELD(&gRoomState, s32 *, OV001_ROOM_RANDOM_READY) = 1;
    }
    next = M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_MUL) * M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_STATE) + M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_ADD);
    M2C_FIELD(&gRoomState, u32 *, OV001_ROOM_RANDOM_STATE) = next;
    return ((next >> 16) * 0x7FFF) >> 16;
}
/* Clear a poll descriptor: no fd, no requested or reported events. */
void Ov001_ClearPollFd(PollFd *pollFd);

/* Prepare a poll descriptor for `fd` that waits for the socket to become readable. */
void Ov001_InitPollFdRead(s32 fd, PollFd *pollFd);

/* Fill a WFC connection record's code from a length-prefixed room code: clear
 * the record's 32-byte code area, store the code length (at code[0]) and copy
 * the code text that follows it. */
void Ov001_SetConnectionCode(s32 *code, void *record);

#pragma thumb on
/* Store a WFC connection outcome: write `success` as the result buffer's first
 * word, then decode the connection record that follows it. */
void Ov001_StoreConnectionResult(s32 *result, M2C_UNK connectionRecord, s32 success);
#pragma thumb on

/* Post `message` to the WH connection task's message queue without blocking. */
void WhConnTaskPostMessage(s32 message);

/* Second copy of the WH connection task message poster: post `message` to the
 * task's queue without blocking. */
void WhConnTaskPostMessage2(s32 message);

/* After WhConnTaskProcessLinkStep reports that a WFC link step was queued, wait
 * for the connection task's next message and report success (0) only when it is
 * the link-status notification.  Returns -1 when no step was queued or the
 * message is another event. */
s32 WhConnTaskReceiveLinkStatus(void);

#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
#pragma thumb on
s32 func_ov001_0216d394(void *arg0,s32 *arg1);
#pragma pop
/* Tail-call thunk: sleep the current thread for `milliseconds`. */
void Ov001_SleepMilliseconds(s32 milliseconds);

/* Forward `value` to the room protocol's optional installed callback (the
 * +0x04 hook); does nothing and reports success while none is installed. */
s32 Ov001_InvokeRoomCallback(s32 value);

/* Lock the WFC player list and copy up to maxRecords of its 0xC0-byte
 * connection records into dest, then unlock it.  Returns the total number of
 * players in the list. */
s32 Ov001_CopyPlayerRecords(s32 dest, s32 maxRecords);

/* If the WH connection task is waiting on the WFC connect/match process, poll it
 * under an interrupt lock; once it queues a step, move the task to the next phase
 * and report that a step was started. */
s32 WhConnTaskProcessConnectStep(void);

/* If the WH connection task is in the link phase and its WFC link step was
 * queued, move the task on to the queued-step phase and report that a step was
 * started.  Runs under an interrupt lock. */
s32 WhConnTaskProcessLinkStep(void);

/* WH connection-task start step: while the connection phase is ready to connect,
 * start the wireless (WM) step; otherwise advance the task's current connection
 * state.  On success the phase moves to 2, so the started step is not begun
 * again, and 1 is returned; 0 while it still has to be retried. */
s32 WhConnTaskBeginConnection(void);

/* Stage the host descriptor and connection settings for the WH connection task,
 * then queue the connection or the prerequisite step it waits for: 1 once a step
 * is queued, 0 while it has to be retried. */
s32 WhConnTaskStartConnection(s32 hostDescriptor,s32 settings,s32 connectionFlags);

