/* Split from main_020270B4.c; original range 0x02027D60–0x02028018. */
#include "common.h"
#include "wfc.h"
extern s32 gWfcSession;
void WFC_FillRequest(s32, void *, s32);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32);
void WFC_SetState(s32);

void WFC_InitSessionStatus(void);
/* Sets up the WFC session on a caller-provided buffer.  The buffer must be
 * 32-byte aligned and at least 0x2300 bytes long, and only one session can exist
 * at a time.  The session's state, send path, status word and timer list are
 * initialised; 0 is returned once the session is ready. */
s32 WFC_InitSession(void *buffer, u32 size);

/* Release the WFC session: only a session that has merely been started can be
 * dropped. Returns 0 once gWfcSession has been cleared, 1 when there is no
 * session or it is already past WFC_SESSION_STATE_STARTED. */
s32 Wfc_ReleaseSession(void);

/* One step of the WFC session's connection startup: queues the send request,
 * verifies the wireless link and starts hosting/joining with the operation
 * callback installed. Returns the shared step status (3 = still running). */
s32 WFC_ConnectStep(void *request, s32 callback);

void WFC_OperationCallback(void);
/* Step run while the WFC session is ready: queues the wireless start command with
 * the operation callback and moves the session to WFC_SESSION_STATE_WIRELESS.
 * Returns 3 (progressed), 2 when that command is already running, 0 when the
 * session has only started, and 1 in any other state or without a session. */
s32 WFC_StartWirelessStep(void);

/* One WFC step: without a friend code or a player name, advance the connect
 * phase; otherwise submit the match request, whose arguments are already in
 * place in the registers.  Returns the status of whichever step ran. */
s32 WFC_ProcessConnectOrMatch(s32 friendCode, s32 playerName, s32 statusBits);

void WFC_ProcessCallback(void);
/* Fills the local player's match request from the friend code, name and status
 * bits and submits it: in the connected state it flushes the request buffer and
 * sends the packet, while in the waiting states it only stages the request.
 * Returns the shared WFC progress code (3 = sent, 1 = wrong session state,
 * 4/7 = send result). */
s32 WFC_SubmitMatchRequest(s32 friendCode,s32 playerName,s32 statusBits);

/* One step of the WFC session in its connect phase (state 6): moves the session on
 * to state 7 with substep 4 (the match is settled and the connection opens) and
 * reports 3, its "progressed" code.  Returns 2 when the session is already past
 * that phase, 0 while it is back in its ready state (3), and 1 when there is no
 * session at all or it is in none of those states. */
s32 WFC_ProcessConnectStep(void);

/* Starts the WFC connection: while the session is in the ready state, checks
 * the local player's connection data and match settings, copies them into the
 * session and sends the connection request (operation 0x1D); advances the
 * session state and returns its progress code. */
s32 WFC_StartConnection(void *connData, void *settings, s32 flags);

void WFC_ProcessLinkCallback(void);
/* One step of the WFC session while it waits to exchange packets with the other
 * player (state 9): once the session has been aborted it moves straight to the
 * connected state (10), otherwise it starts the link operation and reports the
 * outcome (3 = still running, 4 = busy, 7 = error). */
s32 WFC_ProcessLinkStep(void);

/* One step of the WFC session while it waits for the DWC link: reads the link
 * state, starts hosting or joining, and moves the session to the next state
 * (or to the error/finished state on failure). */
s32 WFC_ProcessLinkState(void);

/* The current WFC session's link state (one of WFC_SESSION_STATE_*), read with
 * interrupts disabled; WFC_SESSION_STATE_NONE when no session exists. */
s32 Wfc_GetLinkState(void);

u32 WFC_SetStatusBits(u32 v);

/* The current WFC session object (gWfcSession), or NULL when no session is open. */
s32 GetSession(void);

void MI_CpuFill8(void *, u32, u32);
void WFC_SetRequest(void *a, s32 b) {
    void MI_CpuFill8(void *, u32, u32);
    if (a == 0) {
        M2C_FIELD((void *)gWfcSession, s32 *, 0x226c) = 3;
        M2C_FIELD((void *)gWfcSession, s32 *, 0x2270) = 0;
        M2C_FIELD((void *)gWfcSession, s32 *, 0x2274) = 0;
        M2C_FIELD((void *)gWfcSession, s32 *, 0x2278) = 0;
        return;
    }
    M2C_FIELD((void *)gWfcSession, u32 *, 0x226c) = M2C_FIELD(a, u32 *, 0) & 3;
    if (((4 - (M2C_FIELD(a, u32 *, 4) & 3)) & 3) + 12 > M2C_FIELD(a, u32 *, 8)) {
        M2C_FIELD((void *)gWfcSession, u32 *, 0x2270) = 0;
        M2C_FIELD((void *)gWfcSession, u32 *, 0x2274) = 0;
    } else {
        M2C_FIELD((void *)gWfcSession, u32 *, 0x2270) = (M2C_FIELD(a, u32 *, 4) + 3) & ~3;
        M2C_FIELD((void *)gWfcSession, u32 *, 0x2274) = M2C_FIELD(a, u32 *, 8) - ((4 - (M2C_FIELD(a, u32 *, 4) & 3)) & 3);
    }
    MI_CpuFill8((void *)M2C_FIELD((void *)gWfcSession, u32 *, 0x2270), 0, M2C_FIELD((void *)gWfcSession, u32 *, 0x2274));
    M2C_FIELD((void *)gWfcSession, u32 *, 0x2278) = M2C_FIELD(a, u32 *, 12);
    M2C_FIELD((void *)gWfcSession, u32 *, 0x227c) = b;
}

void WFC_FillRequest(s32 a, void *b, s32 c) {
    u32 WFC_SetStatusBits(u32);
    u16 WFC_FindFreePlayerSlot(s32);
    u16 GetConsoleLocalId(void);
    void MI_CpuCopy8(void *, void *, u32);
    extern s32 gWfcSession;
    extern u8 data_020ea758[];
    extern u8 data_020ea760[];
    u8 *r4 = (u8 *)b;
    u16 tmp;
    WFC_SetStatusBits((u32)c);
    M2C_FIELD((void *)gWfcSession, void **, 0x2288) = (void *)((s32)gWfcSession + 0x1500);
    M2C_FIELD((void *)gWfcSession, u16 *, 0x228c) = 0x400;
    tmp = WFC_FindFreePlayerSlot(0);
    M2C_FIELD((void *)gWfcSession, u16 *, 0x228e) = (u16)(((s32)1 << tmp) >> 1);
    if (M2C_FIELD((void *)gWfcSession, u16 *, 0x2268) == 0) {
        u16 v = GetConsoleLocalId();
        M2C_FIELD((void *)gWfcSession, u16 *, 0x2290) = v;
        {
            u32 x = M2C_FIELD((void *)gWfcSession, u32 *, 0x2264);
            M2C_FIELD((void *)gWfcSession, u16 *, 0x2298) = (x & 0x300000) != 0x300000 ? 1 : 0;
        }
    }
    if (a == 0) {
        MI_CpuCopy8((void *)data_020ea758, (void *)((u8 *)gWfcSession + 0x2292), 6);
    } else {
        MI_CpuCopy8((void *)a, (void *)((u8 *)gWfcSession + 0x2292), 6);
    }
    if (b == 0 || b == data_020ea760) {
        MI_CpuCopy8((void *)data_020ea760, (void *)((u8 *)gWfcSession + 0x229c), 0x20);
        M2C_FIELD((void *)gWfcSession, u16 *, 0x229a) = 0;
    } else {
        s32 i;
        MI_CpuCopy8((void *)b, (void *)((u8 *)gWfcSession + 0x229c), 0x20);
        i = 0;
        do {
            if (*r4 == 0) break;
            i++;
            r4++;
        } while (i < 0x20);
        M2C_FIELD((void *)gWfcSession, u16 *, 0x229a) = (u16)i;
    }
    M2C_FIELD((void *)gWfcSession, u32 *, 0x2284) = 0;
}

/* Give the newly created WFC session its initial status word: the library's
 * starting link state, before any player slot or connection flag is reported. */
void WFC_InitSessionStatus(void);

