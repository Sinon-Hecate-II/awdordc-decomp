/* Split from ov001_02183A20.c; original range 0x02183A20–0x02183BA4. */
#include "common.h"
#include "wfc.h"

#pragma opt_common_subs off
void Ov001_ScrollbarUpdateTask(void) {
    s32 Ov001_HitScrollbarPart(void);
    void Ov001_PressScrollbarCap(s8);
    s32 Ov001_HitReleasedScrollbarCap(void);
    void Ov001_ScrollbarJumpToTouch(void);
    void Ov001_UpdateScrollbarDrag(void);
    void Ov001_PlaySound(s32);
    void Ov001_SetScrollDragSoundLevel(s32);
    void Ov001_ReadTouchPoint(M2C_UNK *);
    extern void *gOv001Scrollbar;
    s32 r;

    M2C_FIELD(gOv001Scrollbar, u8 *, 0x1d) = 0;
    switch ((u8)M2C_FIELD(gOv001Scrollbar, u8 *, 0x1c)) {
        case 0: {
            r = (s32)(u8)M2C_FIELD(gOv001Scrollbar, u8 *, 0x1e);
            if (r != 0) {
                return;
            }
            r = Ov001_HitScrollbarPart();
            switch (r) {
                case 1: {
                    if ((u8)M2C_FIELD(gOv001Scrollbar, u8 *, 0x1b) == 0) {
                        return;
                    }
                    Ov001_PlaySound(0x16);
                    Ov001_SetScrollDragSoundLevel(0);
                    M2C_FIELD(gOv001Scrollbar, u8 *, 0x1d) = 1;
                    Ov001_ReadTouchPoint((M2C_UNK *)((u8 *)gOv001Scrollbar + 0x14));
                    M2C_FIELD(gOv001Scrollbar, u8 *, 0x18) = M2C_FIELD(gOv001Scrollbar, u8 *, 0x1a);
                    M2C_FIELD(gOv001Scrollbar, u8 *, 0x1c) = 1;
                    return;
                }
                case 2:
                    Ov001_PressScrollbarCap(2);
                    return;
                case 3:
                    Ov001_PressScrollbarCap(3);
                    return;
                case 4:
                    Ov001_ScrollbarJumpToTouch();
                    return;
            }
            return;
        }
        case 1:
            Ov001_UpdateScrollbarDrag();
            return;
        case 2: {
            r = ((s32 (*)(s32))Ov001_HitReleasedScrollbarCap)(2);
            if (r != 2) {
                M2C_FIELD(gOv001Scrollbar, u8 *, 0x1d) = 5;
                M2C_FIELD(gOv001Scrollbar, u8 *, 0x1c) = 0;
                return;
            }
            r = Ov001_HitScrollbarPart();
            if (r != 2) {
                return;
            }
            Ov001_PressScrollbarCap(2);
            return;
        }
        case 3: {
            r = ((s32 (*)(s32))Ov001_HitReleasedScrollbarCap)(3);
            if (r != 3) {
                M2C_FIELD(gOv001Scrollbar, u8 *, 0x1d) = 7;
                M2C_FIELD(gOv001Scrollbar, u8 *, 0x1c) = 0;
                return;
            }
            r = Ov001_HitScrollbarPart();
            if (r != 3) {
                return;
            }
            Ov001_PressScrollbarCap(3);
            return;
        }
        default:
            return;
    }
}
#pragma opt_common_subs reset
/* The friend roster's scroll bar, drag state: while the stylus is down, move the
 * handle to follow its y (clamped into the track); once it lifts, stop the drag
 * sound and report the idle event. */
void Ov001_UpdateScrollbarDrag(void);

/* Play the scrollbar's drag sound for a handle moved from its current offset to
 * `handlePos`: the farther it moved, the louder and higher-pitched the tick; a
 * move under two pixels is silent and a move of six or more is full level. */
void Ov001_PlayScrollDragSound(s32 handlePos);

/* A scroll bar cap was pressed (`cap` is OV001_SCROLLBAR_PART_UP or _DOWN):
 * hold the bar in cap-scroll state and report the matching press event so the
 * owning list starts scrolling one page. */
void Ov001_PressScrollbarCap(s8 cap);

#pragma peephole off
/* A tap on the scrollbar track: move the handle so its middle sits under the
 * touch y, clamped into the track, and report the bar-scroll event. */
void Ov001_ScrollbarJumpToTouch(void);
#pragma peephole reset
/* Which part of the friend roster's scrollbar the stylus tapped: the handle, the
 * up or down cap, the track, or 0 when it missed the bar. */
s32 Ov001_HitScrollbarPart(void);

/* Which scroll-bar cap a released touch hit: checks the up then the down cap and
 * returns its OV001_SCROLLBAR_PART_*, or 0 when the release missed both. */
s32 Ov001_HitReleasedScrollbarCap(void);

/* Fill `rect` with the touch rectangle (left, top, right, bottom) of one part of
 * the friend roster's vertical scroll bar: the handle, the cap above or below
 * the track, or the track itself.  The bar is a 12-pixel-wide column. */
void Ov001_GetScrollbarPartRect(s32 part, M2C_UNK *rect);

/* Move the scrollbar's handle sprite to `handlePos` pixels down the track and
 * remember the new handle offset. */
void Ov001_SetScrollbarHandlePos(s32 handlePos);

/* Allocate the Wi-Fi friend roster buffer once, a 32-byte-aligned
 * WFC_FRIEND_ROSTER_SIZE block, and keep its handle in gWfcFriendRoster. */
void Ov001_AllocFriendRoster(void);

#pragma opt_common_subs off
#pragma pool_constants off
/* Free the Wi-Fi friend roster buffer once the WFC connection is up: the handle
 * Ov001_AllocFriendRoster allocated (the word just before gSaveData, which the
 * file reuses so the address shares its literal pool entry), or nothing when the
 * roster was never allocated. */
void Ov001_FreeFriendRoster(void);
#pragma pool_constants reset
#pragma opt_common_subs reset
/* Opens the friend roster: clears its slots, opens the WFC channel that fetches
 * the roster, waits for the reply, then builds the request packet from its
 * defaults and the local console id and sends it.  Returns 0 when the channel
 * or the request cannot be started. */
s32 Ov001_OpenFriendRoster(void);

/* Ask the WFC server for the friend roster by posting the roster request packet
 * at WFC_FRIEND_REQUEST; returns 1 once the request is queued (WFC_CMD_OK). */
s32 Ov001_SendFriendRosterRequest(void);

/* End the friend-roster link: mark the roster as closing, read its reply block
 * (and, while the request is still in flight, queue the cancel and wait for the
 * reply to arrive), then end the WFC link. */
s32 Ov001_CloseFriendRoster(void);

s32 Ov001_GetFriendSlots(void **arg0);

/* Completion callback of the friend-roster request: ignore a failed reply, then,
 * unless the roster link is closing, answer the server's operation - a profile
 * list is parsed into the roster slots and polling continues, the accepted "next"
 * operation just polls again, and any other operation halts the system. */
void Ov001_HandleFriendRosterReply(u16 *reply);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Ov001_ParseFriendRosterReply(u16 *arg0);
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
/* Allocate the ov001 save data block, build its CRC16 lookup table and read the
 * four saved slots from the ARM7 save area into it. */
void Ov001_AllocSaveData(void);

/* Free the ov001 save data block allocated by Ov001_AllocSaveData. */
void Ov001_FreeSaveData(void);

/* The working copy of the current ov001 save slot (the slot being edited in
 * gSaveData, at SAVE_WORK_SLOT). */
s32 GetCurrentMapRecord(void);

/* Record whether the first pair of players' dotted codes is absent from the
 * working save slot. */
void Ov001_SetSaveExtraEmptyA(s8 empty);

/* Set whether the current map's second optional player code is absent
 * (SAVE_EXTRA_EMPTY_B) in the working save slot. */
void Ov001_SetSaveExtraEmptyB(s8 empty);

/* Store a 32-byte map name in the working save slot and mark the slot unwritten. */
void Ov001_SetSaveMapName(void *name);

/* Store a player name in the working save slot: even-length hex text is decoded
 * two digits per byte, anything else is copied raw; the slot's mode bits record
 * the name-length class and whether the name was stored raw. */
void StorePlayerName(u8 *arg0);

/* Parse `text` into the first player's 4-byte code field (SAVE_PLAYER_CODES)
 * of the working save slot. */
void Ov001_ParseSavePlayerCode1(u8 *text);

/* Parse `text` into the working save slot's 4-byte map/verification code
 * (SAVE_CODE, which exists only in the working copy of the slot). */
void Ov001_ParseSaveCode(u8 *text);

/* Parse `text` into the second saved player code (SAVE_PLAYER_CODES + 4). */
void Ov001_ParseSavePlayerCode2(u8 *text);

/* Parse the player-code text into the third player's 4-byte code field
 * (SAVE_PLAYER_CODES + 8) of the working save slot. */
void Ov001_ParseSavePlayerCode3(u8 *text);

/* Parse the player-supplied code text into the fourth player's 4-byte code field
 * (SAVE_PLAYER_CODES + 12) of the working save slot. */
void Ov001_ParseSavePlayerCode4(u8 *text);

/* Copy the working save slot's saved map name (SAVE_MAP_NAME) into `dest`,
 * used to prime the name-entry field with the last saved name. */
void Ov001_LoadSavedMapName(u8 *dest);

/* Format the first saved player-code value (SAVE_PLAYER_CODES) as four decimal
 * groups for the UI. */
void Ov001_FormatSavePlayerCode1(s32 output);

/* Format the working save copy's 4-byte verification code (SAVE_CODE) as four
 * decimal groups for the UI. */
void Ov001_FormatSaveCode(s32 output);

#pragma opt_peephole off
/* Format the second saved player-code value (SAVE_PLAYER_CODES + 4) as four
 * decimal groups for the UI. */
void Ov001_FormatSavePlayerCode2(s32 output);
#pragma opt_peephole reset
/* Format the fourth saved player-code value as four decimal groups for the UI. */
void Ov001_FormatSavePlayerCode3(s32 output);

#pragma opt_strength_reduction off
/* Format the fourth saved player-code value (SAVE_PLAYER_CODES + 12) as four
 * decimal groups for the UI. */
void Ov001_FormatSavePlayerCode4(s32 output);
#pragma opt_strength_reduction reset
/* Return save slot `slot`'s status byte (1 or 2 when written,
 * SAVE_SLOT_STATUS_ERASED when empty), read from its 0x100-byte slot image. */
u8 Ov001_GetSaveSlotStatus(s32 slot);

#pragma opt_common_subs off
/* Loads physical save slot `slotIndex` into the working copy: copies the slot
 * image, records which slot it is, marks absent player codes from the zero
 * sentinel, and rebuilds the working code from the slot's set-bit count. */
void LoadSaveSlot(s32 slotIndex);
#pragma opt_common_subs reset
