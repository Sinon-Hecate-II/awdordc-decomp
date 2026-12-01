/* Split from main_02028038.c; original range 0x0202899C–0x02028C00. */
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
void WFC_SetState(s32 state);
#pragma opt_common_subs on
/* Restarts the one-shot state timer while the session is waiting for its peer. */
M2C_UNK WFC_RearmStateTimer(void);

/* Request the next connection-data packet, then rearm the WFC state timer. */
void WFC_ConnectionDataTimerCallback(void);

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
void func_0202899c(const u16 *p){
extern void *gWfcSession;
void WFC_ProcessSendDataCallback(u16 *);s32 WFC_SendDataBuffer(void (*)(u16 *),void *,s32);
s32 result;
switch(p[1]){
case 0:
switch(p[4]){
case 6:goto done;
case 26:goto done;
case 8:case 9: {
void **g=&gWfcSession;
void *base=*g;
switch(M2C_FIELD(base,s32 *,0x2260)){
case 10:M2C_FIELD(base,u16 *,0x2282)=0;
case 8:WFC_SetState(12);return;
case 9:M2C_FIELD(base,u16 *,0x2282)=0;

case 12:M2C_FIELD(*g,u16 *,0x2280)=6;WFC_Finish();return;
default:goto done;}
}
case 7:
if(M2C_FIELD(gWfcSession,s32 *,0x2260)==12){WFC_SetState(8);WFC_Finish();return;}
if(p[5]>=1&&p[5]<=0x7d7){
M2C_FIELD(gWfcSession,u16 *,0x2282)=p[5];
result=WFC_SendDataBuffer(WFC_ProcessSendDataCallback,(u8 *)gWfcSession+0x1500,0x620);
switch(result){case 2:return;case 3:break;case 8:WFC_SetState(12);WFC_DispatchEvent(1,(s32)((u8 *)gWfcSession+0x2140),0,0x7ed);return;
}
WFC_SetState(11);WFC_DispatchEvent(7,(s32)((u8 *)gWfcSession+0x2140),0,0x7f6);return;
}
WFC_Finish();return;
default:WFC_SetState(11);WFC_DispatchEvent(7,(s32)((u8 *)gWfcSession+0x2140),p[4],0x804);return;
}
case 1:M2C_FIELD(gWfcSession,u16 *,0x22f8)=p[7];WFC_SetState(8);
case 6:case 11:case 12:WFC_Finish();return;
case 2:case 3:case 4:case 5:case 7:case 8:case 9:case 10:
default:WFC_SetState(11);WFC_DispatchEvent(7,(s32)((u8 *)gWfcSession+0x2140),0,0x81b);return;
}
done:return;
}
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

