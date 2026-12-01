/* Split from main_02028038.c; original range 0x02028160–0x0202827C. */
#include "common.h"
#include "wfc.h"
typedef struct CallbackArgs_0202810c { s16 a,b; s32 c,d,e; } CallbackArgs_0202810c;
typedef struct State_02028038 { u8 pad[0x260]; s32 state; u32 bits; u8 pad268[0x14]; void (*callback)(CallbackArgs_0202810c *); } State_02028038;

#pragma opt_common_subs off
/* Returns the first player slot (1..13) whose bit in WFC_SESSION_STATUS is free,
 * scanning at most one round of the WFC_PLAYER_SLOT_COUNT slots from `startSlot`,
 * and falls back to the slot that round ends on when every slot is taken. */
u16 WFC_FindFreePlayerSlot(s32 startSlot);
#pragma opt_common_subs on
/* Deliver the session's pending substep to its event callback: take the substep
 * from WFC_SESSION_SUBSTATE, clear it and hand it, with the event's arguments,
 * to WFC_CallEventHandler (the callback the session installed). */
void WFC_DispatchEvent(M2C_UNK result, M2C_UNK data, M2C_UNK value, s32 tag);

void WFC_CallEventHandler(s16 a,s32 b,s32 c,s32 d,s32 e);

#pragma opt_common_subs off
/* Set the WFC session's connection state: leaving state 9 stops the session's
 * timer, entering state 9 (re)starts it with WFC_ConnectionDataTimerCallback, and state
 * 11 is final - no later state is stored.  Runs with interrupts held off. */
void WFC_SetState(s32 state) {
    void WFC_ConnectionDataTimerCallback(void);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void CancelTimer(void *);
    void ScheduleTimer(void *, s32, s32, void (*)(void), s32);
    extern void *gWfcSession;
    s32 irq = OS_DisableInterrupts();
    if (M2C_FIELD(gWfcSession, s32 *, 0x2260) == 9 && state != 9)
        CancelTimer((u8 *)gWfcSession + 0x22cc);
    if (M2C_FIELD(gWfcSession, s32 *, 0x2260) != 11)
        M2C_FIELD(gWfcSession, s32 *, 0x2260) = state;
    if (state == 9)
        ScheduleTimer((u8 *)gWfcSession + 0x22cc, 0x22f5341, 0, WFC_ConnectionDataTimerCallback, 0);
    OS_RestoreInterrupts(irq);
}
#pragma opt_common_subs on
/* Restarts the one-shot state timer while the session is waiting for its peer. */
M2C_UNK WFC_RearmStateTimer(void) {
    void WFC_ConnectionDataTimerCallback(void);
    extern void *gWfcSession;
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void CancelTimer(void *);
    void ScheduleTimer(void *, s32, s32, void (*)(void), s32);
    s32 interruptState = OS_DisableInterrupts();

    CancelTimer((u8 *)gWfcSession + WFC_SESSION_TIMER);
    if (M2C_FIELD(gWfcSession, s32 *, WFC_SESSION_STATE) == WFC_SESSION_STATE_LINKING)
        ScheduleTimer((u8 *)gWfcSession + WFC_SESSION_TIMER,
            WFC_STATE_TIMER_PERIOD, 0, WFC_ConnectionDataTimerCallback, 0);
    OS_RestoreInterrupts(interruptState);
}

/* Request the next connection-data packet, then rearm the WFC state timer. */
void WFC_ConnectionDataTimerCallback(void) {
    M2C_UNK WFC_RearmStateTimer();
    M2C_UNK WFC_SendConnDataRequest();
    WFC_SendConnDataRequest();
    WFC_RearmStateTimer();
}

u32 func_0202827c(u32 a);

s32 func_020282a8(u32 arg0);

#pragma optimization_level 2
/* Finishes the WFC session: raises its abort flag so later calls do nothing, and
   unless the session step task is still running, moves it to the final error
   state and reports WFC error event 7 (code 0x610). */
void WFC_Finish(void);
#pragma optimization_level reset
/* Handle the WFC peer-status event (index 8, kind 0x16, channel 0x25): when it
 * arrives while the session is in state 8 or matchmaking, the link is up; when
 * the session is already linking or linked, finish it. */
void WFC_ProcessPeerStatusEvent(u16 *event);

#pragma opt_propagation off
/* Completion callback for the WFC connection operations: dispatches on the
 * result kind and the operation id, runs the matching continuation, then
 * advances the session state machine and reports the outcome. */
void WFC_OperationCallback(u16 *msg);
#pragma opt_propagation on
/* Handle a message from the WFC socket: advance the connection state machine and report the result. */
void WFC_ProcessCallback(u16 *msg);

/* Completion callback of the WFC operation started by the session's send step:
 * result 0 leaves the session ready for the next connection, result 1 means the
 * operation was dropped and finishes the session, and any other result raises the
 * WFC error event. */
void WFC_ProcessSendCallback(u16 *reply);

#pragma opt_strength_reduction off
void func_0202899c(const u16 *p);
#pragma opt_strength_reduction reset
/* Completion callback of the WFC send started in WFC_ProcessLinkCallback (the
 * player's packet to peer 0).  On success it finishes the session when it is
 * already connected, otherwise it clears the link error, resumes the connection
 * step and reports the connection data as an event; a dropped operation finishes
 * the session and any other result raises the WFC error event. */
void WFC_ProcessLinkSendCallback(u16 *msg);

/* Completion callback of the session's 0x620-byte data send (WFC_SendDataBuffer in
 * func_0202899c).  A successful completion (p[1] == 0) dispatches on the operation
 * p[2]: a link status (0xe) finishes the session when the link is already up,
 * otherwise moves it to the linking state and reports the connection data; a
 * command completion (0xf) invalidates and processes the received block; anything
 * else, or any failed completion, raises the WFC error event. */
void WFC_ProcessSendDataCallback(u16 *p);

void WFC_ProcessLinkSendCallback(u16 *);
/* Completion callback for the DWC receive operation started in the session's
 * link step: on arrival it either finishes the session (state 12) or sends this
 * player's packet to peer 0 (completion handled by WFC_ProcessLinkSendCallback).  A dropped
 * operation finishes the session, and a failure raises the network error. */
void WFC_ProcessLinkCallback(u16 *p);

