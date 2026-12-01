/* Split from ov001_02187590.c; original range 0x02187590–0x021878DC. */
#include "common.h"
#include "ov001_wh.h"
#include "ov001_link.h"
#include "wfc.h"

#pragma merge_duplicate_code off
/* Callback the multiboot command layer runs for the ov001 Download Play link.
 * Each event moves the child's bit between the link header's stage bitmaps as it
 * joins, reports its info block or leaves, and fills the child's work-block
 * record.  On teardown the pending multiboot requests are dropped; a status event
 * either fails the link or is ignored.  Events are MB_EVENT_* ids; packet is the
 * event's record (a join request or a status word) or NULL. */
void Ov001_HandleLinkEvent(s32 player, u32 event, const u8 *packet) {
    extern s16 *gOv001LinkWork;
    u16 Ov001_GetLinkStatus(void);
    void Ov001_SetLinkStatus(s16);
    s32 Ov001_GetPlayerStage(s32);
    void Ov001_TryStartTransfer(void);
    void Ov001_HandleChildPhase1(s32);
    void Ov001_HandleChildPhase0(s32);
    void Ov001_CompletePlayerLeave(s32);
    void *MultiBoot_GetPlayerInfo(s32);
    void *OS_DisableInterrupts();
    void OS_RestoreInterrupts(void *);
    s32 MI_CpuCopy8(void *, void *, s32);
    void SystemHalt(void);
    u16 *header;
    u8 *address;
    s32 offset;
    void *interrupts;
    void *child;
    u16 clearMask;
    u16 status;

    switch (event) {
    case MB_EVENT_JOIN:
        if (Ov001_GetLinkStatus() != 2) return;
        header = (u16 *)gOv001LinkWork;
        interrupts = OS_DisableInterrupts();
        header[OV001_LINK_JOINED / 2] |= 1 << player;
        OS_RestoreInterrupts(interrupts);
        offset = (player - 1) * OV001_LINK_RECORD_SIZE;
        address = (u8 *)gOv001LinkWork + OV001_LINK_RECORDS + OV001_LINK_RECORD_ADDRESS + offset;
        address[0] = packet[0xa];
        address[1] = packet[0xb];
        address[2] = packet[0xc];
        address[3] = packet[0xd];
        address[4] = packet[0xe];
        address[5] = packet[0xf];
        M2C_FIELD((u8 *)gOv001LinkWork + OV001_LINK_RECORDS + offset, u16 *, OV001_LINK_RECORD_ID) = player;
        return;
    case MB_EVENT_LEAVE:
        if (Ov001_GetPlayerStage(player) == 6) return;
        clearMask = ~(1 << player);
        interrupts = OS_DisableInterrupts();
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) &= clearMask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICKED) &= clearMask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_PENDING) &= clearMask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_ANSWERED) &= clearMask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_READY) &= clearMask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED_COPY) &= clearMask;
        OS_RestoreInterrupts(interrupts);
        Ov001_TryStartTransfer();
        return;
    case MB_EVENT_PLAYER_DATA:
        if (Ov001_GetLinkStatus() != 2) {
            Ov001_HandleChildPhase0(player);
            return;
        }
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICKED) |= 1 << player;
        Ov001_HandleChildPhase1(player);
        child = MultiBoot_GetPlayerInfo(player);
        if (child == NULL) return;
        MI_CpuCopy8(child, (u8 *)gOv001LinkWork + OV001_LINK_RECORDS + (player - 1) * OV001_LINK_RECORD_SIZE, OV001_LINK_RECORD_INFO_SIZE);
        return;
    case MB_EVENT_GROUP_LEAVE:
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICKED) &= ~(1 << player);
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_PENDING) |= 1 << player;
        if (Ov001_GetLinkStatus() == 3) Ov001_CompletePlayerLeave(player);
        return;
    case MB_EVENT_CHUNK_ACK:
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_ANSWERED) &= ~(1 << player);
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_READY) |= 1 << player;
        return;
    case MB_EVENT_KICK:
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_READY) &= ~(1 << player);
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED_COPY) |= 1 << player;
        Ov001_TryStartTransfer();
        return;
    case MB_EVENT_TEARDOWN: {
        u8 *tail;
        void *request;
        if (Ov001_GetLinkStatus() == 4) Ov001_SetLinkStatus(5);
        else Ov001_SetLinkStatus(0);
        /* drop the pending multiboot program (+0x144) and transfer (+0x140) requests */
        tail = (u8 *)gOv001LinkWork;
        tail += 0x1b000;
        request = M2C_FIELD(tail, void **, 0x144);
        if (request != NULL)
            M2C_FIELD(tail, void **, 0x144) = NULL;
        tail = (u8 *)gOv001LinkWork;
        tail += 0x1b000;
        request = M2C_FIELD(tail, void **, 0x140);
        if (request != NULL)
            M2C_FIELD(tail, void **, 0x140) = NULL;
        return;
    }
    case MB_EVENT_STATUS:
        status = *(const u16 *)packet;
        switch (status) {
        case 1:
        case 2:
        case 9:
            Ov001_SetLinkStatus(7);
            return;
        case 8:
        default:
            return;
        }
    case 1: break;
    case MB_EVENT_GROUP_REJECT: break;
    case MB_EVENT_GROUP_JOIN: break;
    case MB_EVENT_GROUP_DATA: break;
    case MB_EVENT_CHUNK_SENT: break;
    case MB_EVENT_ROSTER_DONE: break;
    default:
        SystemHalt();
        break;
    }
}
#pragma merge_duplicate_code reset
/* Set the ov001 Download Play link's status word. */
void Ov001_SetLinkStatus(s16 status) {
    extern s16 *gOv001LinkWork;
    *gOv001LinkWork = status;
}

/* The ov001 Download Play link's status word (one of the link status values; see
 * OV001_LINK_STATUS_* and Ov001_SetLinkStatus). */
u16 Ov001_GetLinkStatus(void) {
    extern s16 *gOv001LinkWork;
    return M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_STATUS);
}

#pragma common_subs off
u16 Ov001_GetLinkInfo(s32 arg0);
#pragma scheduling off
/* Which stage of the Download Play link the player is in: 0 when the player is in
 * no stage word at all, else the first link-header bitmap (joined, kicked, kick
 * pending, kick answered, ready, joined copy) that has the player's bit.  The
 * header is copied under an interrupt lock and then tested from the copy. */
s32 Ov001_GetPlayerStage(s32 player);
#pragma scheduling reset
/* Record of link player `player` (its OV001_LINK_RECORD_* fields), player 1
 * first, or 0 when that player is not in the link. */
s32 Ov001_GetLinkPlayerRecord(s32 player);

u16 Ov001_FindLinkPlayerByAddress(u8 *arg0);

/* Bind a WH connection object to the overlay's work block and reset its link
 * status and its callback slots (the user-info callback among them), so a reused
 * connection starts empty. */
void Ov001_SetWhConnection(void *connection);

/* SetWhStatus: record the connection's new WH status, logging the change as
 * "old -> new" through the work block's log callback when one is installed.
 * The old status name is logged before the status is stored, the new one after. */
void SetWhStatus(s32 status);

/* Record the code of a failed WH step on the connection object, unless the
 * connection already is in the parent-start or error state (the failure was
 * reported then, so the code is dropped).  Most steps report no code and call
 * this with no argument. */
s32 SetWhError();

/* Start the Download Play session; return 1 if WFC queued the asynchronous start, otherwise record an error and fail the connection. */
s32 Ov001_StartDownloadPlayConnection(void);

/* Completion callback of the download-play start request: when it reported an
 * error, record it and fail the connection; otherwise submit the player's user
 * info if the connection has a user-info callback, then start listening for child
 * indications. A failed follow-up step also fails the connection. */
void Ov001_HandleDownloadPlayStartResult(void *event);

/* Submit the player's user info: let the connection's WH_CONN_USER_INFO_CB fill
 * the user-info block and report the WFC user type, hand both to
 * WFC_SubmitUserInfo (which continues asynchronously through
 * Ov001_HandleUserInfoResult), and fail the connection when the submit does not
 * start (result 2). */
s32 Ov001_SubmitUserInfo(void);

/* Completion callback of WFC_SubmitUserInfo for the ov001 Download Play link:
 * on a reported step error, record it and put the connection back to the
 * parent-start state; otherwise queue the child-indication task, failing the
 * connection the same way if that step does not start. */
void Ov001_HandleUserInfoResult(void *event);

/* Queue the DWC child-indication task that delivers child connect/disconnect
   events: unless the connection already reached the connected/data/key-sharing
   statuses, start the task (and fail the connection on error) and reset the child
   state, leaving only this console's bit in the connected-child bitmap. */
s32 Ov001_StartChildIndicate(void);

#pragma push
#pragma opt_propagation off
/* Callback for the DWC child-connection indications: marks or clears the child's
   bit in the connection bitmap as it connects (kind 7) or disconnects (kind 9),
   handling the transport's request callback on connect and advancing the state on
   the other indication kinds. */
void HandleChildIndicate(void *event);
#pragma pop
/* WH connect step: start the parent task that makes this console the parent of
 * the group.  Returns 1 when the connection already passed this point or the
 * task was queued, 0 when it could not be started (the error is recorded). */
s32 Ov001_StartParent(void);

/* Completion callback of the WH parent-start task begun by the connect step:
 * on success it advances the connection to key sharing (status CONNECTED) or
 * data sharing, on failure it records the error and moves to the failure
 * status.  Command 10 is the parent task's completion; the other commands are
 * only logged. */
void HandleParentStartResult(void *event);

/* Start the WH key-sharing step: mark the connection as key-sharing and open the
   key-sharing channel to every peer.  Returns 1 when the open was queued, 0 when
   it failed (the error code is recorded for the status machine). */
s32 Ov001_StartKeySharing(void);

/* Close the WH key-sharing channel while tearing the session down: return 1 when
 * the close was queued (result 2), otherwise raise the WH error and return 0. */
s32 Ov001_CloseKeySharingChannel(void);

/* Reset the WH session this console hosts (a Download Play parent): mark the
 * connection busy and tear the link down.  Its completion,
 * DWCi_MOV_WH_StateInEndParent, sends the reset command and returns the
 * connection to idle; returns 0 when the teardown cannot be queued. */
s32 Ov001_ResetWhHostSession(void);

/* Teardown-completion callback for the end-parent WH state: a nonzero event status
   records the error, an unfinished teardown poll just waits, and once the teardown
   is done the failure is logged and the state machine advances. */
void DWCi_MOV_WH_StateInEndParent(void *event);

/* Queue the WH connection's WFC reset command (WFC command 9), whose completion
 * goes to Ov001_HandleWhResetResult; returns 1 once queued, or records the WH
 * error and returns 0. */
s32 Ov001_SendWhResetCommand(void);

/* Completion callback of Ov001_SendWhResetCommand's WFC reset command: a reported
 * step error fails the connection, otherwise the reset worked and the connection
 * goes idle. */
void Ov001_HandleWhResetResult(void *event);

/* End the WH connection's key-sharing step: only while the connection is in the
 * key-sharing status, mark it busy and stop the key-sharing channel; returns 1
 * when the stop was queued, 0 when it failed. */
s32 Ov001_EndKeySharing(void);

/* Tear the WH connection's current step down and queue the setup again: mark
 * the connection busy and send the WFC teardown command (its completion,
 * Ov001_HandleTeardownResult, queues the next setup command).  Returns 1 when
 * the command was queued, 0 when it failed. */
s32 Ov001_TeardownAndQueueSetup(void);

/* Completion handler of the WH teardown command (WFC command 0x10): on a reported
 * step error record it and advance the state machine; otherwise queue the next
 * setup command and, when that cannot be queued, put the connection into its
 * failure state. */
void Ov001_HandleTeardownResult(void *event);

/* Queue the WH connection's next setup command, a WFC command whose completion
 * callback FinishWhSetupCommand continues the state machine: the connection is
 * marked busy; when the command cannot be queued the WH error is raised and the
 * next step runs.  Returns 1 once the command is queued, 0 on failure. */
s32 QueueWhSetupCommand(void);

/* Completion callback of the WH setup command: a failed step records the WH error
 * and leaves the connection where it is, otherwise the connection becomes idle. */
void FinishWhSetupCommand(void *event);

/* Mark the WH connection busy and queue the WFC stop command; FinishWhStopCommand
 * handles its completion.  Returns 1 once the command is queued, 0 (with the WH
 * error recorded) when it cannot be sent. */
s32 QueueWhStopCommand(void);

/* Completion callback of the WH stop command: when the command reported an
 * error, record the error code and fail the connection (the parent-start
 * status); otherwise the connection returns to idle. */
void FinishWhStopCommand(void *event);

/* Completion callback of the ov001 WH end-link command: an event carrying a
 * failed status leaves the connection in WH_STATUS_ERROR, a clean one stops it. */
void Ov001_HandleEndLinkResult(void *event);

/* Set the group id the WH link matches players on (the profile's group id). */
void Ov001_SetLinkGroupId(s32 groupId);

/* Mask of the Wi-Fi link children connected so far (one bit per child, bit 0 is
 * this console). */
u16 Ov001_GetConnectedChildren(void);

/* Current state of the ov001 WH link machine for the menus that wait on it: one
 * of WH_STATUS_* (WH_STATUS_IDLE until the connection starts). */
s32 Ov001_GetWhStatus(void);

s32 WhStartChildScan(void);

/* Scan the children of the wireless link from `firstChild` on: queue the channel
 * scan of the next child present in WFC_GetPlayerMask and return its result. A
 * not-ready mask (0x8000) fails with error 3, an empty mask with error 0x16, and
 * running past child 16 reports WH_SCAN_DONE. */
u16 ScanNextChild(u16 firstChild);

