/* Split from ov001_021867AC.c; original range 0x02186E40–0x02187590. */
#include "common.h"
#include "ov001_link.h"
#include "ov001_menu.h"
/* The ov001 wireless-link work header: the seven status words the link code
 * (Ov001_GetLinkStatus and friends) clears when the link is set up. */
typedef struct { u16 value[7]; } Ov001LinkHeader;
/* The parent's owner info sent to the download-play children: a flags byte, the
 * nickname length and the nickname. */
typedef struct { u8 low:4, high:4; u8 len; u16 name[10]; } MbParentInfo;
static inline void ClearLinkHeader(Ov001LinkHeader *p) { p->value[0]=0; p->value[1]=0; p->value[2]=0; p->value[3]=0; p->value[4]=0; p->value[5]=0; p->value[6]=0; }
extern void *gOv001LinkWork;
void Ov001_SetLinkStatus(s16);
void MultiBoot_CloseLink(void);
extern void *gOv001RegionMenu;
extern const u8 data_ov001_0218fc66[], gOv001RegionItemSlot[];
extern const u16 gOv001RegionItemPos[], data_ov001_0218fcce[];

/* Selects the UI button under the cursor in the active button group, or deselects. */
void Ov001_UpdateRegionMenuInput(void);

/* Per-frame task for a region whose menu has no items: keep the selection
 * cleared, count frames towards OV001_REGION_EMPTY_TIMEOUT, then report the
 * timeout and schedule Ov001_RegionMenuCloseDelay that many frames later. */
void Ov001_RegionMenuEmptyTimeout(s32 task);

/* Slide the selected region's menu column to vertical position topY: move the
 * two side sprites and every item sprite, hide those that leave the screen, and
 * set the clip window over the region's column. */
void Ov001_SetRegionMenuY(s32 topY);

/* Hide the entries of a sprite layout that are not on screen: each entry is shown
 * when its y lies between topY and the bottom of the 192-pixel screen, and hidden
 * with SPRITE_ENTRY_HIDDEN otherwise. */
void Ov001_ClipSpriteLayout(M2C_UNK obj, s32 topY);

/* Give the region menu item `item` its selected look: load its highlighted sprite
 * frame, move the item's sprite onto the item's slot position in the open column
 * and reset its palette. */
void Ov001_ShowRegionMenuItem(s32 item);

/* Close-delay step of the region column: stay on screen for
 * OV001_REGION_CLOSE_DELAY_FRAMES frames, then hand the task to the step that
 * slides the column out. */
void Ov001_RegionMenuCloseDelay(s32 task);

/* One frame of the region column closing: slide it down by OV001_REGION_OPEN_STEP
 * pixels and stop once it is below the 192-pixel screen, then hand the task to
 * the fade-out step or straight to the close. */
void Ov001_SlideRegionMenuOut(s32 task);

/* Final close step of the region column when it fades out: raise the blend level
 * one step a frame until it is back to 0 (fully opaque), then hand the task to the
 * close-finish step. */
void Ov001_RegionMenuFadeOutStep(s32 task);

#pragma opt_strength_reduction off
void Ov001_RegionMenuCloseFinish(s32 a);
#pragma opt_strength_reduction reset
/* Bind the Download Play link work block: publish it as gOv001LinkWork, attach the
 * WH connection object embedded in it, and clear the two multiboot buffers. */
void Ov001_InitLinkWork(void *work) {
    M2C_UNK Ov001_SetWhConnection(void *);
    gOv001LinkWork = work;
    Ov001_SetWhConnection(work + OV001_LINK_WH_CONNECTION);
    M2C_FIELD(gOv001LinkWork, s32 *, OV001_LINK_TRANSFER) = 0;
    M2C_FIELD(gOv001LinkWork, s32 *, OV001_LINK_PROGRAM) = 0;
}

/* Start the overlay's DS Download Play (multiboot) parent transfer: build the
 * parent's owner info (flags and nickname) from the system owner record, clear
 * the link work header, hand the transfer buffer at +0x10040 to the multiboot
 * library - halting if it refuses - then set the library up and enter the link
 * state machine. */
void Ov001_StartDownloadPlay(s32 param,s32 programId){
void GetSystemUserProfile(void *);
void MI_CpuCopy8(void *,void *,s32);
s32 MultiBoot_StartParent(void *,void *,s32,s32,s32);
void MultiBoot_SetParentParams(s32,s32);
void Mb_SetMatchEventCallback(void (*)(void));
void Ov001_HandleLinkEvent(void);
MbParentInfo parentInfo;
u8 ownerInfo[84];
GetSystemUserProfile(ownerInfo);
parentInfo.low=ownerInfo[1];
parentInfo.len=*(u16 *)(ownerInfo+26);
MI_CpuCopy8(ownerInfo+4,parentInfo.name,*(u16 *)(ownerInfo+26)*2);
parentInfo.high=0;
{
Ov001LinkHeader zero={0};
*(Ov001LinkHeader *)gOv001LinkWork=zero;
}
M2C_FIELD(gOv001LinkWork,void **,0x1b140)=(u8 *)gOv001LinkWork+0x10040;
if(MultiBoot_StartParent(M2C_FIELD(gOv001LinkWork,void **,0x1b140),&parentInfo,param,programId,2))SystemHalt();
MultiBoot_SetParentParams(256,1);
Mb_SetMatchEventCallback(Ov001_HandleLinkEvent);
Ov001_SetLinkStatus(1);
}

/* Begin the download-play parent's multiboot program transfer: mark the link as
 * waiting, initialise the multiboot library with bootParam (link status 7 when
 * that fails), then load and register the program image described by
 * fileRequest, halting the console when it cannot be loaded. */
void Ov001_StartMultibootProgramTransfer(s32 fileRequest, s32 bootParam) {
    M2C_UNK SystemHalt();
    s32 MultiBoot_Start(s32);
    s32 Ov001_LoadDownloadPlayProgram(M2C_UNK);
    Ov001_SetLinkStatus(2);
    if (MultiBoot_Start(bootParam) != 0) {
        Ov001_SetLinkStatus(7);
        return;
    }
    if (Ov001_LoadDownloadPlayProgram(fileRequest) != 0) {
        return;
    }
    SystemHalt();
}

/* Load the DS Download Play program image into the link work block and register
 * it with the multiboot library: when the caller's file request block carries a
 * path the image is read from that file, otherwise from the ROM's program area.
 * A request block opened here is closed again; returns 1 once the image is
 * registered, 0 when it could not be loaded. */
s32 Ov001_LoadDownloadPlayProgram(s32 fileRequest) {
    s32 OpenFileRequest(void *, s32);
    s32 Mb_GetProgramSize(void *);
    s32 Mb_LoadProgramImage(void *, void *, s32);
    s32 Mb_RegisterProgram(M2C_UNK, void *);
    u32 file[18];
    void *request;
    s32 result = 0;

    if (M2C_FIELD(fileRequest, s32 *, 0) == 0) request = 0;
    else {
        InitFileRequest(file);
        if (!OpenFileRequest(file, M2C_FIELD(fileRequest, s32 *, 0))) return 0;
        request = file;
    }
    if (Mb_GetProgramSize(request)) {
        M2C_FIELD(gOv001LinkWork, void **, OV001_LINK_PROGRAM) = (u8 *)gOv001LinkWork + 0x2c;
        if (M2C_FIELD(gOv001LinkWork, void **, OV001_LINK_PROGRAM) &&
            Mb_LoadProgramImage(request, M2C_FIELD(gOv001LinkWork, void **, OV001_LINK_PROGRAM), 0x10000) &&
            Mb_RegisterProgram(fileRequest, M2C_FIELD(gOv001LinkWork, void **, OV001_LINK_PROGRAM))) result = 1;
    }
    if (request == file) CloseFileRequest(file);
    return result;
}

/* Reacts to a download-play child acknowledging link phase 1: a child that has
   not reached the phase's expected multiboot state is dropped from every link
   bitmap (with interrupts off) and its connection closed. */
void Ov001_HandleChildPhase1(s32 player) {
    extern void *gOv001LinkWork;
    u16 mask;
    s32 state;

    if (Mb_AckPlayerPhase(player, 1)) return;
    mask = ~(1 << player);
    state = OS_DisableInterrupts();
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) &= mask;
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICKED) &= mask;
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_PENDING) &= mask;
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_ANSWERED) &= mask;
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_READY) &= mask;
    M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED_COPY) &= mask;
    OS_RestoreInterrupts(state);
    Mb_RemovePlayer(player);
}

/* Reacts to a download-play child acknowledging link phase 0: if the child has
 * not reached the phase's expected multiboot state, drop it from every link
 * bitmap (players +2, +4, +6, +8, +10, +12) and close its connection; if it
 * has, only clear its joined (+2) and kicked (+4) bits. */
void Ov001_HandleChildPhase0(s32 player) {
u16 mask; s32 state; s32 mask2;
if(!Mb_AckPlayerPhase(player,0)) {
mask=~(1<<player);
state=OS_DisableInterrupts();
M2C_FIELD(gOv001LinkWork,u16 *,2) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,4) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,6) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,8) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,10) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,12) &= mask;
OS_RestoreInterrupts(state); Mb_RemovePlayer(player);
} else {
state=OS_DisableInterrupts();
mask2=~(1<<player);
M2C_FIELD(gOv001LinkWork,u16 *,4) &= mask2;
M2C_FIELD(gOv001LinkWork,u16 *,2) &= mask2;
OS_RestoreInterrupts(state);
}
}

/* Finish a player's leave: if the child took the setup step, move its bit from
 * kick-pending to kick-answered; if it did not, clear it from every link bitmap
 * and close its connection. */
void Ov001_CompletePlayerLeave(s32 player) {
    u16 mask;
    s32 state;

    if (!Mb_AckPlayerPhase(player, 2)) {
        mask = ~(1 << player);
        state = OS_DisableInterrupts();
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) &= mask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICKED) &= mask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_PENDING) &= mask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_ANSWERED) &= mask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_READY) &= mask;
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED_COPY) &= mask;
        OS_RestoreInterrupts(state);
        Mb_RemovePlayer(player);
    } else {
        state = OS_DisableInterrupts();
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_PENDING) &= ~(1 << player);
        M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_KICK_ANSWERED) |= 1 << player;
        OS_RestoreInterrupts(state);
    }
}

/* Drop every joined player (bit set in work+2) that has not been kicked (+4): once
   acknowledge (+6) is not pending, clear all six link-header bits with interrupts
   off and close that player's connection; players still mid-kick go through the
   same echo-group check that may finish the drop (Ov001_CompletePlayerLeave). */
void Ov001_DropUnacknowledgedPlayers(void) {
u16 i,mask;
s32 state;
Ov001_SetLinkStatus(3);
for(i=1;i<16;i++) {
if((M2C_FIELD(gOv001LinkWork,u16 *,2)&(1<<i)) && !(M2C_FIELD(gOv001LinkWork,u16 *,4)&(1<<i))) {
if(!(M2C_FIELD(gOv001LinkWork,u16 *,6)&(1<<i))) {
mask=~(1<<i);
state=OS_DisableInterrupts();
M2C_FIELD(gOv001LinkWork,u16 *,2) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,4) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,6) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,8) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,10) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,12) &= mask;
OS_RestoreInterrupts(state); Mb_RemovePlayer(i);
} else Ov001_CompletePlayerLeave(i);
}
}
}

/* Whether every joined download-play player has completed its multiboot setup:
 * false when no player has joined, or when any joined player is not yet ready. */
s32 Ov001_AreJoinedPlayersReady(void) {
    s32 Mb_IsPlayerReady(u16);
    u16 player;
    if (M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) == 0) return 0;
    for (player = 1; player < 16; player++) {
        if (M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) & (1 << player)) {
            if (!Mb_IsPlayerReady(player)) return 0;
        }
    }
    return 1;
}

/* For each ready player (bit in +10), drop those failing the connection check; set state 7 if none remain, else 4. */
void func_ov001_02187454(void) {
u16 i,mask,remainingPlayers=0;
s32 savedState,ready;
for(i=1;i<16;i++) {
if(M2C_FIELD(gOv001LinkWork,u16 *,10)&(1<<i)) {
if(!Mb_AckPlayerPhase(i,3)) {
mask=~(1<<i);
savedState=OS_DisableInterrupts();
M2C_FIELD(gOv001LinkWork,u16 *,2) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,4) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,6) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,8) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,10) &= mask;
M2C_FIELD(gOv001LinkWork,u16 *,12) &= mask;
OS_RestoreInterrupts(savedState); Mb_RemovePlayer(i);
} else remainingPlayers |= 1<<i;
}
}
if(remainingPlayers==0)Ov001_SetLinkStatus(7);
else Ov001_SetLinkStatus(4);
}

/* The link setup failed: mark the link as closing, then close its multiboot link. */
void Ov001_CloseFailedLink(void) {
    Ov001_SetLinkStatus(OV001_LINK_STATUS_CLOSING);
    MultiBoot_CloseLink();
}

/* Close the Download Play link once every joined player has been given up on:
 * in the ready-to-start state, when the joined bitmap equals its kick copy (no
 * joined player is left to transfer), close the link's connection. */
void Ov001_TryStartTransfer(void) {
    if ((M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_STATUS) == OV001_LINK_STATUS_READY) &&
        (M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED) ==
         M2C_FIELD(gOv001LinkWork, u16 *, OV001_LINK_JOINED_COPY))) {
        MultiBoot_CloseLink();
    }
}

