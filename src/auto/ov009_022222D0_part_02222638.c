/* Split from ov009_022222D0.c; original range 0x02222638–0x02222A20. */
#include "common.h"
#include "ov009_link.h"
#include "wfc.h"

typedef struct LinkPlayerRemoval {
    s32 status;
    s32 disconnected;
    s32 kicked;
    u8 player;
    u8 padding[3];
} LinkPlayerRemoval;

extern const LinkPlayerRemoval data_ov009_022262f4, data_ov009_02226304;

static inline u32 ov009DisableInterrupts(void) {
    u32 previous = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    return previous;
}
static inline u32 ov009RestoreInterrupts(u32 saved) {
    u32 previous = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = saved;
    return previous;
}
#pragma cplusplus on
class Ov009InterruptGuard {
    u32 saved;
public:
    Ov009InterruptGuard() : saved(ov009DisableInterrupts()) {}
    ~Ov009InterruptGuard() { ov009RestoreInterrupts(saved); }
};
class Ov009Callback { public: void run(); };
typedef void (Ov009Callback::*Ov009CallbackFn)();
struct Ov009Functor {
 Ov009CallbackFn fn;
 explicit Ov009Functor(Ov009CallbackFn p):fn(p) {}
 Ov009Functor(const Ov009Functor& other):fn(other.fn) {}
 void operator()(u8 *p) const { (((Ov009Callback *)p)->*fn)(); }
};
static inline void ov009Apply(u8 *first,u8 *end,s32 size,Ov009Functor fn) {
 if(size) do { fn(first); first+=12; } while(first!=end);
}
#pragma push
#pragma optimization_level 1
static inline void ov009CallRange(u8 *first,s32 size,Ov009CallbackFn fn) {
 if(size) { u8 *end=first+size; do { (((Ov009Callback *)first)->*fn)(); first+=12; } while(first!=end); }
}
#pragma pop
#pragma cplusplus off


/* Sends the local player's player-info reply to one peer channel: link message 15,
 * the 12-byte player record (when one is present) followed by the local player's
 * NUL-padded name. */
void SendLinkPlayerInfo(s32 channel);

#pragma scheduling off
s32 func_ov009_02222348(s32 arg0);
#pragma scheduling on
/* Whether a link peer slot currently holds a peer. */
s32 IsLinkPeerSlotInUse(void *slot);

/* Seed the link overlay's pseudo-random generator with `seed`. */
void LinkRngSeed(s32 seed);

/* Advance the link overlay's pseudo-random generator one step and return the new
 * state: state = ((4*state + 2) * (4*state + 3)) >> 2. */
u32 LinkRngNext(void);

/* Empty a pending-send queue with interrupts held off: unlink and free every
 * queued packet (its 16-byte header plus its payload), then reset the queue. */
void ClearLinkSendQueue(void *queue);

#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_propagation off
extern "C" void ResetLinkQueues(void);
#pragma opt_propagation reset
#pragma optimization_level 4
#pragma cplusplus off

#pragma cplusplus on
/* Whether a packet for `channel` is waiting in the overlay's pending-send queue.
 * Interrupts are held off while the queue is walked because the link interrupt
 * may unlink packets from it. */
extern "C" s32 IsLinkPacketQueued(s32 channel) {
    extern M2C_UNK gLinkState;
    Ov009InterruptGuard guard;
    void *packet = M2C_FIELD(&gLinkState, void **, LINK_STATE_SEND_QUEUE);

    while (packet) {
        if (channel == M2C_FIELD(packet, u8 *, LINK_SEND_CHANNEL)) return 1;
        packet = M2C_FIELD(packet, void **, LINK_SEND_NEXT);
    }
    return 0;
}
#pragma cplusplus off
/* General WFC event callback of the link overlay: a fatal result halts the
 * console, the Download Play host-ready event clears the link actor's retry
 * count, and every event is then forwarded to the installed event handler. */
void HandleLinkWfcEvent(void *event) {
    void SignalLinkEvent();
    void *FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gLinkActorClass;
    extern M2C_UNK gLinkState;
    void *actor;
    if(M2C_FIELD(event,u16 *,LINK_WFC_EVENT_RESULT)==LINK_WFC_RESULT_FATAL) {
        SignalLinkEvent();
        SetLinkPhase(LINK_PHASE_ERROR);
        SystemHalt();
    }
    switch((u32)(M2C_FIELD(event,u16 *,LINK_WFC_EVENT_KIND)-LINK_WFC_KIND_HOST_READY)) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: break;
    default: break;
    case 0:
        actor=FindObjectByClass(&gLinkActorClass);
        if(actor!=NULL) M2C_FIELD(actor,u16 *,LINK_ACTOR_RETRY)=0;
        break;
    }
    if(M2C_FIELD(&gLinkState,void (**)(void *),LINK_STATE_EVENT_HANDLER)==NULL) return;
    M2C_FIELD(&gLinkState,void (**)(void *),LINK_STATE_EVENT_HANDLER)(event);
}

/* Signal a link event code: record it in the link state and hand it to the result
 * handler, unless the link already failed or was aborted. */
void SignalLinkEvent(code)
s32 code;
{
    s32 GetLinkPhase();
    extern M2C_UNK gLinkState;
    void *state;
    if (GetLinkPhase() == LINK_PHASE_ERROR) return;
    if (GetLinkPhase() == LINK_PHASE_ABORTED) return;
    state = &gLinkState;
    M2C_FIELD(state, s32 *, LINK_STATE_RESULT_CODE) = code;
    if (M2C_FIELD(state, void (**)(s32, s32), LINK_STATE_RESULT_HANDLER) == NULL) return;
    M2C_FIELD(state, void (**)(s32, s32), LINK_STATE_RESULT_HANDLER)(code, 0);
}

/* Start the link overlay's WFC command channel: move to the pending phase and
 * queue its start command, whose completion HandleLinkStartResult takes.  A
 * failed queue signals the link error and aborts the session. */
s32 StartLinkCommandChannel(void) {
    s32 WFC_StartCommandChannel(M2C_UNK *, M2C_UNK *, M2C_UNK);
    void SignalLinkError();
    extern M2C_UNK gLinkCommandChannelWork;
    extern M2C_UNK HandleLinkStartResult;
    SetLinkPhase(LINK_PHASE_PENDING);
    if (WFC_StartCommandChannel(&gLinkCommandChannelWork, &HandleLinkStartResult, 2) == 2 /* WFC_CMD_OK */) {
        return 1;
    }
    SignalLinkError();
    SetLinkPhase(LINK_PHASE_ABORTED);
    return 0;
}

/* Signal a link error code: record it in the link state and hand it to the result
 * handler, unless the link already failed or was aborted. */
void SignalLinkError(errorCode)
s32 errorCode;
{
    s32 GetLinkPhase();
    extern M2C_UNK gLinkState;
    void *state;
    if (GetLinkPhase() == LINK_PHASE_ERROR) return;
    if (GetLinkPhase() == LINK_PHASE_ABORTED) return;
    state=&gLinkState;
    M2C_FIELD(state,s32 *,LINK_STATE_RESULT_CODE)=errorCode;
    if (M2C_FIELD(state,void (**)(s32,s32),LINK_STATE_RESULT_HANDLER)==NULL) return;
    M2C_FIELD(state,void (**)(s32,s32),LINK_STATE_RESULT_HANDLER)(errorCode,0);
}

/* Completion callback of the WFC command that prepares the link channel: a reported
 * failure aborts the link; otherwise it installs the overlay's general WFC event
 * handler, resets the per-slot link-result flags and moves the link to the ready
 * phase. */
void HandleLinkStartResult(void *event) {
    s32 WFC_SetGeneralHandler(M2C_UNK *);
    M2C_UNK SetLinkResultFlagMask(M2C_UNK);
    void HandleLinkWfcEvent(void *);
    if (M2C_FIELD(event, u16 *, LINK_EVENT_STATE) != 0) {
        SignalLinkEvent();
        SetLinkPhase(LINK_PHASE_ABORTED);
        return;
    }
    if (WFC_SetGeneralHandler((M2C_UNK *)HandleLinkWfcEvent) != 0) {
        SignalLinkEvent(M2C_FIELD(event, u16 *, LINK_EVENT_STATE));
        SetLinkPhase(LINK_PHASE_ABORTED);
        return;
    }
    SetLinkResultFlagMask(0);
    SetLinkPhase(LINK_PHASE_READY);
}

/* Ask the next player slot to announce itself: queue the player-announcement
 * command (0x11) for the first slot at or after `firstSlot` that the WFC player
 * mask holds, and let HandleLinkAnnounceEvent take the slot's answer (its result
 * reaches the caller).  A mask that is not ready (0x8000) fails with code 3, and
 * an empty mask reports result 0x17 and ends the announcement: both it and
 * running past slot 16 end with LINK_ANNOUNCE_DONE. */
s32 AnnounceNextLinkPlayer(u16 firstSlot) {
    s32 WFC_GetPlayerMask();
    void SignalLinkResult();
    void RequestLinkPlayerAnnounce(M2C_UNK, M2C_UNK);
    void HandleLinkAnnounceEvent(void *);
    s32 mask = WFC_GetPlayerMask();

    if (mask == 0x8000) {
        SignalLinkError(3);
        SetLinkPhase(LINK_PHASE_ERROR);
        return 3;
    }
    if (mask == 0) {
        SignalLinkResult(0x17);
        SetLinkPhase(LINK_PHASE_ERROR);
        return LINK_ANNOUNCE_DONE;
    }
    while (!(mask & (1 << (firstSlot - 1)))) {
        if ((u32) firstSlot++ >= 0x10) return LINK_ANNOUNCE_DONE;
    }
    RequestLinkPlayerAnnounce((M2C_UNK) &HandleLinkAnnounceEvent, firstSlot);
}

/* Signal a link result code: record it in the link state and hand it to the
 * result handler, unless the link already failed or was aborted. */
void SignalLinkResult(s32 result) {
    s32 GetLinkPhase();
    extern M2C_UNK gLinkState;
    void *state;
    if (GetLinkPhase() == LINK_PHASE_ERROR) return;
    if (GetLinkPhase() == LINK_PHASE_ABORTED) return;
    state = &gLinkState;
    M2C_FIELD(state, s32 *, LINK_STATE_RESULT_CODE) = result;
    if (M2C_FIELD(state, void (**)(s32, s32), LINK_STATE_RESULT_HANDLER) == NULL) return;
    M2C_FIELD(state, void (**)(s32, s32), LINK_STATE_RESULT_HANDLER)(result, 0);
}

/* Handles the answer to one player-announcement command: the answering player's
 * slot joins the mask of players found so far (the answers that share the lowest
 * reported value), then the next slot is announced; once no slot is left the
 * link moves on to choosing the local player. */
void HandleLinkAnnounceEvent(void *event) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    void SignalLinkEvent();
    s32 AnnounceNextLinkPlayer(u16);
    extern M2C_UNK gLinkState;
    u16 state;
    u16 answerKey;
    u16 foundKey;
    u16 playerSlot;
    s32 result;

    state = M2C_FIELD(event, u16 *, LINK_EVENT_STATE);
    if (state != 0) {
        SignalLinkEvent(state);
        SetLinkPhase(LINK_PHASE_ERROR);
        return;
    }
    answerKey = M2C_FIELD(event, u16 *, LINK_EVENT_VALUE);
    foundKey = M2C_FIELD(&gLinkState, u16 *, LINK_STATE_ANNOUNCE_KEY);
    playerSlot = M2C_FIELD(event, u16 *, LINK_EVENT_COMMAND);
    if (foundKey > answerKey) {
        M2C_FIELD(&gLinkState, u16 *, LINK_STATE_ANNOUNCE_KEY) = answerKey;
        M2C_FIELD(&gLinkState, u16 *, LINK_STATE_PLAYER_MASK) = (u16) (1 << (playerSlot - 1));
    } else if (foundKey == answerKey) {
        M2C_FIELD(&gLinkState, u16 *, LINK_STATE_PLAYER_MASK) = (u16) (M2C_FIELD(&gLinkState, u16 *, LINK_STATE_PLAYER_MASK) | (1 << (playerSlot - 1)));
    }
    result = AnnounceNextLinkPlayer((u16) (playerSlot + 1));
    if (result == LINK_ANNOUNCE_DONE) {
        SetLinkPhase(LINK_PHASE_FOUND);
        return;
    }
    if (result == LINK_TASK_QUEUED) return;
    SetLinkPhase(LINK_PHASE_ERROR);
}

/* Ask the ARM7 to measure `channel` so the player on it announces itself to the
 * link; the scan's answer goes to `callback` (HandleLinkAnnounceEvent). */
void RequestLinkPlayerAnnounce(M2C_UNK callback, M2C_UNK channel) {
    M2C_UNK WFC_MeasureChannel(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    WFC_MeasureChannel(callback, WFC_SCAN_CCA_MODE, WFC_SCAN_ED_THRESHOLD, channel, WFC_SCAN_MEASURE_TIME);
}

s32 __clz(u32);
s32 __cntlz(u32);
s32 _CountLeadingZeros(u32);
s32 __builtin_clz(u32);
#pragma intrinsic(__builtin_clz)
s16 PickRandomSetBit(s32 arg0);
/* Start the overlay's DS Download Play session: move the link to the pending
 * phase and queue the start request, whose completion HandleLinkDownloadPlayResult
 * takes.  A failed queue signals the link error and aborts the session. */
s32 StartLinkDownloadPlay(void);

/* Completion callback of the DS Download Play start (WFC_StartDownloadPlay): a
 * nonzero result signals the link event and moves the link to its error phase;
 * otherwise the child-indication task is queued, and if that fails the link is
 * put into the error phase too (StartLinkChildIndicate already signalled it). */
void HandleLinkDownloadPlayResult(void *result);

/* Queue the Download Play child-indication task, whose callback HandleLinkChildIndicate
 * reports child connect/disconnect events: a task that fails to queue aborts the link,
 * otherwise this console marks itself connected and clears the handled link results.  A
 * link already up (phase 4 or 5) needs nothing. */
s32 StartLinkChildIndicate(void);

#pragma opt_common_subs off
#pragma opt_propagation off
void HandleLinkChildIndicate(void *event);
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Starts the single-card link session: does nothing while a link is already
 * up (phases 4/5), otherwise registers the event handler on tasks 4 and 12,
 * enters phase 4 and starts the connect task; a failure signals a link error. */
s32 StartLinkSession(void);

/* Report a connection error or announce the local player when the link comes up. */
void HandleLinkConnectTaskEvent(void *event);

#pragma scheduling off
s32 func_ov009_02222f84(void);
#pragma scheduling reset
/* Per-frame per-peer-slot callback: count the slot's frames-left timer down and
 * release the slot when it runs out. */
void UpdateLinkPeerSlotTimer(void *slot);

/* Release a link peer slot by clearing its in-use flag. */
void ClearLinkPeerSlotInUse(void *slot);

#pragma scheduling off
void func_ov009_02223078(void *arg0);
#pragma scheduling reset
/* Queue the link's WFC link-step command (command 11), whose completion
 * HandleLinkStepResult takes; returns 1 once queued, or signals the link error
 * and returns 0. */
s32 SendLinkStepCommand(void);

/* Completion handler of the link step command: a nonzero task state is passed on
 * as the link event, otherwise the link moves on to the READY phase so the next
 * setup step can start. */
void HandleLinkStepResult(void *event);

