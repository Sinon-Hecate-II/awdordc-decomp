/* Split from ov001_021867AC.c; original range 0x02186D90–0x02186E40. */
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
void Ov001_RegionMenuCloseFinish(s32 a) {
    extern void *data_ov001_02193e18; extern u8 gOv001RegionItemCount[];
    s32 i;
    *(volatile u32 *)0x4000000 &= ~0xe000;
    Ov001_DestroySprite(((s32**)data_ov001_02193e18)[0]);
    Ov001_DestroySprite(((s32**)data_ov001_02193e18)[1]);
    for (i = 0; i < gOv001RegionItemCount[((u8*)data_ov001_02193e18)[0x1c]]; i++) {
        if (((s32**)data_ov001_02193e18)[2 + i]) Ov001_DestroySprite(((s32**)data_ov001_02193e18)[2 + i]);
    }
    Ov001_ReleaseTextPanel(((s32**)data_ov001_02193e18)[4]);
    Ov001_PostTaskMessage(1, a);
    Ov001_FreeAlloc((void*)0x02193e18);
}
#pragma opt_strength_reduction reset
/* Bind the Download Play link work block: publish it as gOv001LinkWork, attach the
 * WH connection object embedded in it, and clear the two multiboot buffers. */
void Ov001_InitLinkWork(void *work);

/* Start the overlay's DS Download Play (multiboot) parent transfer: build the
 * parent's owner info (flags and nickname) from the system owner record, clear
 * the link work header, hand the transfer buffer at +0x10040 to the multiboot
 * library - halting if it refuses - then set the library up and enter the link
 * state machine. */
void Ov001_StartDownloadPlay(s32 param,s32 programId);

/* Begin the download-play parent's multiboot program transfer: mark the link as
 * waiting, initialise the multiboot library with bootParam (link status 7 when
 * that fails), then load and register the program image described by
 * fileRequest, halting the console when it cannot be loaded. */
void Ov001_StartMultibootProgramTransfer(s32 fileRequest, s32 bootParam);

/* Load the DS Download Play program image into the link work block and register
 * it with the multiboot library: when the caller's file request block carries a
 * path the image is read from that file, otherwise from the ROM's program area.
 * A request block opened here is closed again; returns 1 once the image is
 * registered, 0 when it could not be loaded. */
s32 Ov001_LoadDownloadPlayProgram(s32 fileRequest);

/* Reacts to a download-play child acknowledging link phase 1: a child that has
   not reached the phase's expected multiboot state is dropped from every link
   bitmap (with interrupts off) and its connection closed. */
void Ov001_HandleChildPhase1(s32 player);

/* Reacts to a download-play child acknowledging link phase 0: if the child has
 * not reached the phase's expected multiboot state, drop it from every link
 * bitmap (players +2, +4, +6, +8, +10, +12) and close its connection; if it
 * has, only clear its joined (+2) and kicked (+4) bits. */
void Ov001_HandleChildPhase0(s32 player);

/* Finish a player's leave: if the child took the setup step, move its bit from
 * kick-pending to kick-answered; if it did not, clear it from every link bitmap
 * and close its connection. */
void Ov001_CompletePlayerLeave(s32 player);

/* Drop every joined player (bit set in work+2) that has not been kicked (+4): once
   acknowledge (+6) is not pending, clear all six link-header bits with interrupts
   off and close that player's connection; players still mid-kick go through the
   same echo-group check that may finish the drop (Ov001_CompletePlayerLeave). */
void Ov001_DropUnacknowledgedPlayers(void);

/* Whether every joined download-play player has completed its multiboot setup:
 * false when no player has joined, or when any joined player is not yet ready. */
s32 Ov001_AreJoinedPlayersReady(void);

/* For each ready player (bit in +10), drop those failing the connection check; set state 7 if none remain, else 4. */
void func_ov001_02187454(void);

/* The link setup failed: mark the link as closing, then close its multiboot link. */
void Ov001_CloseFailedLink(void);

/* Close the Download Play link once every joined player has been given up on:
 * in the ready-to-start state, when the joined bitmap equals its kick copy (no
 * joined player is left to transfer), close the link's connection. */
void Ov001_TryStartTransfer(void);

