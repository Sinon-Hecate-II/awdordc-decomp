/* Split from ov001_021887EC.c; original range 0x02188A20–0x02188B20. */
#include "common.h"
#include "ov001_wh.h"
#include "wfc.h"
/* The ov001 profile / download-play setup state (gOv001ProfileState). */
#define PROFILE_STATE      0xA90 /* u8: current profile / download-play screen state */
#define PROFILE_PREV_STATE 0xA91 /* u8: state PROFILE_STATE held on the previous poll */
#define PROFILE_RESULT     0xAAC /* u8: result the state-2 list start acts on (1 start list, 2 leave) */
#define PROFILE_LINK_FRAMES 0xA98 /* u32: frames the download-play link step has been running */
#define PROFILE_STATE_TIMER 0xA9C /* u32: frames the current profile state has been held */
#define PROFILE_CHILD      0x64A /* u16: child the channel measurement picked (1..16, 0 = none) */
#define PROFILE_PROGRAM_ID 0x648 /* u16: program id the download-play parent starts this run with */
#define PROFILE_GROUP_ID   0xAC8 /* s32: group id handed to the WH link */
#define PROFILE_SAVE_DATA  0xAA4 /* void *: the save data (GetSaveData) */
#define PROFILE_SAVE_COPY  0xA50 /* u8[0x40]: copy of the save data header */
#define PROFILE_LINKED     0xA93 /* u8: the download-play link is connected */
#define PROFILE_LIST_TIMER 0x204 /* u32: frames the profile list has been shown */
#define PROFILE_STATE_DELAY 30   /* frames a state waits for the link task to settle before it advances */
extern M2C_UNK gWhWork;
extern M2C_UNK data_ov001_0219169c;
extern M2C_UNK data_ov001_0219166c, data_ov001_02191684, data_ov001_021916cc;

#pragma peephole off

#pragma peephole reset

/* Initialize the active map state pointed to by the global from the allocated buffer p and the config a. */

/* General WFC event handler installed for the download-play command channel: a
 * connect-failed status is fatal, so record the failure state and halt. */
void Ov001_HandleGeneralWfcEvent(void *event);

/* Start the WH connection's WFC command channel: mark the link busy and post the
 * start command with the overlay's completion callback; when the command cannot
 * be queued, report it through the WH error state and return 0. */
s32 Ov001_StartCommandChannel(void);

/* Completion callback of the WFC command-channel start for the WH (download-play)
 * session: a reported failure aborts the session, otherwise the overlay's general
 * WFC event handler is installed and the link goes idle. */
void Ov001_HandleCommandChannelStartResult(void *event);

#pragma peephole off
s32 func_ov001_021888a8(s32 mode, s32 option, s32 channel);
#pragma peephole reset
/* Install the callback run when a child connects; a callback that returns 0 aborts the connection. */
void Ov001_SetChildIndicateCallback(s32 callback) {
    M2C_FIELD(M2C_FIELD(&gWhWork, void **, WH_WORK_CONNECTION), s32 *, WH_CHILD_INDICATE_CB) = callback;
}

/* Return player `playerIndex`'s data block in the download-play (data-sharing)
 * channel of the WH connection's work object. */
void Ov001_GetPlayerData(s32 playerIndex) {
extern M2C_UNK gWhWork;
void WFC_GetPlayerData(void *, void *, s32);
void *connection = M2C_FIELD(&gWhWork, void **, WH_WORK_CONNECTION);
WFC_GetPlayerData((u8 *)connection+WH_DS_CHANNEL,(u8 *)connection+WH_DS_PLAYERS,playerIndex);
}

/* Step the DWC data-sharing exchange on the connection's channel: pass the step's
 * result to the WH state machine.  A progress result advances (returns 1); a
 * missing child or data set is logged and reported as a failure; any other result
 * fails through SetWhError. */
s32 DWCi_MOV_WH_StepDataSharing(void *arg0){
extern M2C_UNK gWhWork;
extern M2C_UNK sWhLogNoChild;
extern M2C_UNK sWhLogNoDataSet;
s32 func_02013248(void *,void *,void *);
s32 result=func_02013248((u8 *)M2C_FIELD(&gWhWork,void **,4)+WH_DS_CHANNEL,arg0,(u8 *)M2C_FIELD(&gWhWork,void **,4)+WH_DS_PLAYERS);
if(result==WH_DS_STEP_NO_CHILD){
if(M2C_FIELD(&gWhWork,void (**)(s32,void *),0))M2C_FIELD(&gWhWork,void (**)(s32,void *),0)(0x8000000,&sWhLogNoChild);
return 0;}
if(result==WH_DS_STEP_NO_DATASET){
if(M2C_FIELD(&gWhWork,void (**)(s32,void *),0))M2C_FIELD(&gWhWork,void (**)(s32,void *),0)(0x8000000,&sWhLogNoDataSet);
SetWhError(result);return 0;}
if(result==WH_DS_STEP_PROGRESS)return 1;
SetWhError();return 0;
}

/* Fallback of the WH teardown steps: queue the WH stop command and, when it
 * cannot be queued, put the session into its error state. */
void Ov001_AbortWhSession(void) {
    M2C_UNK SetWhStatus(M2C_UNK);
    s32 QueueWhStopCommand();
    if (QueueWhStopCommand() != 0) {
        return;
    }
    SetWhStatus(WH_STATUS_ERROR);
}

void func_ov001_02188b20(void);

/* End the WH (download-play) connection: it must currently be idle, then the WFC
 * end-link command is issued (status BUSY) with Ov001_HandleEndLinkResult as its
 * callback.  Returns 1 when the command was queued, 0 when it failed. */
s32 Ov001_EndLink(void);

void func_ov001_02188c78(void *p, void *a);

/* Leaves the profile / download-play setup screen from its current state: moves the
 * state machine on to an exit state (ending the multiboot transfer when a download-play
 * link is up) and returns whether the current state could be left. */
int Ov001_LeaveProfileSetup(void);

/* Begin a profile / download-play run: hand the saved group id to the link, set
 * the screen to its initial state, take a fresh program id, copy the save data
 * header into the link buffer and clear the link and list-timer flags. */
void Ov001_BeginProfileTransfer(void);

/* Start a profile / download-play transfer from one of the setup screen's idle
 * states: reset the profile run and the WH link work and move the screen to its
 * child-search state.  Returns 0 when the screen is in no state that may start a
 * transfer. */
s32 Ov001_StartProfileTransfer(void);

/* Leave the download-play link's joining state: move the profile setup from state
 * 5 on to state 6 and drop the players that never acknowledged, so the setup's
 * update task can carry on.  Returns 1 when the state allowed the move. */
s32 Ov001_AdvanceLinkState(void);

/* Per-frame state machine of the ov001 profile / download-play setup screen.
 * It walks the screen states: wait for the list, find and connect to a
 * download-play child, run the profile list task, and then run the teardown
 * sequence that ends the WFC link (each step gives the link task
 * PROFILE_STATE_DELAY frames to settle before Ov001_EndLink closes it). */
void Ov001_UpdateProfileSetup(void);

/* Read the profile screen's current state and whether it changed since the last
 * poll, then remember it as the previous state. */
void Ov001_PollProfileState(u8 *stateOut,u8 *changedOut);

/* Return the parent's (player 1) multiboot info block, the source of the profile message. */
void Ov001_GetParentPlayerInfo(void);

/* Step the download-play child search from the wireless task status: while idle
 * start scanning the children's channels, once the measurement has picked the
 * best child remember it and keep the state on the search step, and report a
 * failed setup. */
void Ov001_UpdateChildSearch(void);

/* Profile-state step 3: start the DS Download Play transfer with the profile's
 * group id and program id. */
void Ov001_StartProfileDownloadPlay(void);
