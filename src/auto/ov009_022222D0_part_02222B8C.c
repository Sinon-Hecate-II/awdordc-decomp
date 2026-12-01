/* Split from ov009_022222D0.c; original range 0x02222B8C–0x02222E1C. */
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
extern "C" s32 IsLinkPacketQueued(s32 channel);
#pragma cplusplus off
/* General WFC event callback of the link overlay: a fatal result halts the
 * console, the Download Play host-ready event clears the link actor's retry
 * count, and every event is then forwarded to the installed event handler. */
void HandleLinkWfcEvent(void *event);

/* Signal a link event code: record it in the link state and hand it to the result
 * handler, unless the link already failed or was aborted. */
void SignalLinkEvent();

/* Start the link overlay's WFC command channel: move to the pending phase and
 * queue its start command, whose completion HandleLinkStartResult takes.  A
 * failed queue signals the link error and aborts the session. */
s32 StartLinkCommandChannel(void);

/* Signal a link error code: record it in the link state and hand it to the result
 * handler, unless the link already failed or was aborted. */
void SignalLinkError();

/* Completion callback of the WFC command that prepares the link channel: a reported
 * failure aborts the link; otherwise it installs the overlay's general WFC event
 * handler, resets the per-slot link-result flags and moves the link to the ready
 * phase. */
void HandleLinkStartResult(void *event);

/* Ask the next player slot to announce itself: queue the player-announcement
 * command (0x11) for the first slot at or after `firstSlot` that the WFC player
 * mask holds, and let HandleLinkAnnounceEvent take the slot's answer (its result
 * reaches the caller).  A mask that is not ready (0x8000) fails with code 3, and
 * an empty mask reports result 0x17 and ends the announcement: both it and
 * running past slot 16 end with LINK_ANNOUNCE_DONE. */
s32 AnnounceNextLinkPlayer(u16 firstSlot);

/* Signal a link result code: record it in the link state and hand it to the
 * result handler, unless the link already failed or was aborted. */
void SignalLinkResult(s32 result);

/* Handles the answer to one player-announcement command: the answering player's
 * slot joins the mask of players found so far (the answers that share the lowest
 * reported value), then the next slot is announced; once no slot is left the
 * link moves on to choosing the local player. */
void HandleLinkAnnounceEvent(void *event);

/* Ask the ARM7 to measure `channel` so the player on it announces itself to the
 * link; the scan's answer goes to `callback` (HandleLinkAnnounceEvent). */
void RequestLinkPlayerAnnounce(M2C_UNK callback, M2C_UNK channel);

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
void HandleLinkChildIndicate(void *event) {
    s32 StartLinkSession(void);
    void SignalLinkEvent(s32);
    void SignalLinkError();
    s32 func_0201280c(s32, s32);
    M2C_UNK QueueHostLinkPacket(M2C_UNK, void *, M2C_UNK, s32);
    void ClearPlayerActive(s32, s32, s32, s32, s32);
    void AnnounceLinkPlayer(void);
    extern M2C_UNK gLinkState;
    extern Ov009CallbackFn gLinkSession[];
    u16 status = M2C_FIELD(event, u16 *, LINK_EVENT_STATE);
    s32 one;
    if (status != 0) {
        SignalLinkEvent(status);
        SetLinkPhase(LINK_PHASE_ERROR);
        return;
    }
    switch (M2C_FIELD(event, u16 *, LINK_EVENT_COMMAND)) {
    case 7:
        if (M2C_FIELD(&gLinkState, s32 (**)(void *), 0x58) &&
            !M2C_FIELD(&gLinkState, s32 (**)(void *), 0x58)(event) &&
            func_0201280c(0, M2C_FIELD(event, u16 *, 0x10)) != LINK_TASK_QUEUED) {
            SignalLinkError();
            SetLinkPhase(LINK_PHASE_ERROR);
            return;
        }
        one = 1;
        M2C_FIELD(&gLinkSession, u16 *, 0) |= one << M2C_FIELD(event, u16 *, 0x10);
        QueueHostLinkPacket(7, gLinkSession, 2, 0x10000 - one);
        M2C_FIELD(&gLinkState, u8 *, 0x15b)++;
        AnnounceLinkPlayer();
        return;
    case 9:
        {
            LinkPlayerRemoval notice;
            one = 1;
            M2C_FIELD(&gLinkSession, u16 *, 0) &= (one - 2) ^ (one << M2C_FIELD(event, u16 *, 0x10));
            QueueHostLinkPacket(7, gLinkSession, 2, 0x10000 - one);
            M2C_FIELD(&gLinkState, u8 *, 0x15b)--;
            AnnounceLinkPlayer();
            ClearPlayerActive(M2C_FIELD(event, u16 *, LINK_EVENT_STATE), 1, 0, (u8)M2C_FIELD(event, u16 *, 0x10), 0);
            notice = data_ov009_022262f4;
            notice.status = M2C_FIELD(event, u16 *, LINK_EVENT_STATE);
            notice.player = M2C_FIELD(event, u16 *, 0x10);
            QueueHostLinkPacket(4, &notice, sizeof(notice), 0xffff);
            return;
        }
    case 0x1a:
        {
            LinkPlayerRemoval notice;
            one = 1;
            M2C_FIELD(&gLinkSession, u16 *, 0) &= (one - 2) ^ (one << M2C_FIELD(event, u16 *, 0x10));
            QueueHostLinkPacket(7, gLinkSession, 2, 0x10000 - one);
            M2C_FIELD(&gLinkState, u8 *, 0x15b)--;
            AnnounceLinkPlayer();
            ClearPlayerActive(M2C_FIELD(event, u16 *, LINK_EVENT_STATE), 0, 1, (u8)M2C_FIELD(event, u16 *, 0x10), 0);
            notice = data_ov009_02226304;
            notice.status = M2C_FIELD(event, u16 *, LINK_EVENT_STATE);
            notice.player = M2C_FIELD(event, u16 *, 0x10);
            QueueHostLinkPacket(4, &notice, sizeof(notice), 0xffff);
            return;
        }
    case 0:
        if (!StartLinkSession()) SetLinkPhase(LINK_PHASE_ERROR);
        return;
    case 2:
    default:
        return;
    }
}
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

