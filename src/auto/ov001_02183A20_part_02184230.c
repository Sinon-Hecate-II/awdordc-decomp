/* Split from ov001_02183A20.c; original range 0x02184230–0x02184404. */
#include "common.h"
#include "wfc.h"

#pragma opt_common_subs off
void Ov001_ScrollbarUpdateTask(void);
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
void Ov001_ParseFriendRosterReply(u16 *arg0) {
    void DC_InvalidateRange(void *, s32);
    void MI_CpuCopy8(void *, void *, u32);
    s32 ByteCompareN(M2C_UNK, M2C_UNK, s32);
    void func_02011f2c(M2C_UNK *, M2C_UNK *);
    extern s32 gWfcFriendRoster;
    extern u8 data_ov001_0218fb64[];
    extern u8 data_ov001_0218fb60[];

    typedef struct { u8 kind; u8 length; u8 pad[2]; void *data; } ParsedItem;
    typedef struct { u8 count; u8 pad[3]; ParsedItem items[16]; } ParsedItems;
    typedef struct { WfcFriendSlot *slots; ParsedItems parsed; } Work;

    typedef struct { u8 pad[14]; u16 count; u8 *records[16]; u16 values[16]; } ScanResults;
    ScanResults *results = (ScanResults *)arg0;
    s32 i;
    register u8 *record;
    Work work;

    {
        u8 *roster = (u8 *)gWfcFriendRoster;
        void *cache = roster + 0xf00;
        work.slots = (WfcFriendSlot *)(roster + WFC_FRIEND_SLOTS);
        DC_InvalidateRange(cache, 0x400);
    }

    i = 0;
    if ((s32)results->count <= 0) {
        return;
    }
    do {
        record = results->records[i];
        if (record[0xc] != 0 && *(u16 *)(record + 0x3c) == 0) {
            WfcFriendSlot *searchSlot;
            s32 j;
            register s32 codeLength;

            searchSlot = work.slots;
            j = 0;
            codeLength = sizeof(searchSlot->code);
            do {
                if (ByteCompareN((M2C_UNK)(record + 4), (M2C_UNK)(searchSlot->code), codeLength) == 0) {
                    break;
                }
                j++;
                searchSlot++;
            } while (j < 20);

            if (j == 20) {
                register u8 *fallbackName;
                WfcFriendSlot *fallbackSlot;
                fallbackName = data_ov001_0218fb64;
                fallbackSlot = work.slots;
                j = 0;
            codeLength = sizeof(searchSlot->code);
                do {
                    if (ByteCompareN((M2C_UNK)(fallbackSlot->code), (M2C_UNK)fallbackName, codeLength) == 0) {
                        break;
                    }
                    j++;
                    fallbackSlot++;
                } while (j < 20);
                if (j == 20) {
                    return;
                }
            }

            {
                WfcFriendSlot *dest;
                ParsedItems *parsed;
                s32 k;
                s32 parsedCount;
                const u8 *signature;
                dest = &work.slots[j];
                MI_CpuCopy8((void *)(record + 4), (void *)(dest->code), 6);
                MI_CpuCopy8((void *)(record + 0xc), (void *)dest, 0x20);
                dest->unk26 = results->values[i];

                if ((*(u16 *)(record + 0x2c) & 0x10) == 0) {
                    dest->status = 0;
                } else {
                    dest->status = 1;
                    func_02011f2c((M2C_UNK *)&work.parsed, (M2C_UNK *)record);
                    parsedCount = work.parsed.count;
                    k = 0;
                    if (parsedCount <= 0) {
                        goto nextRecord;
                    }
                    parsed = &work.parsed;
                    signature = data_ov001_0218fb60;
                    do {
                        if (parsed->items[k].kind == 0x30) {
                            dest->status = 2;
                            break;
                        }
                        if (parsed->items[k].kind == 0xdd &&
                            parsed->items[k].length >= 4 &&
                            ByteCompareN((M2C_UNK)parsed->items[k].data,
                                          (M2C_UNK)signature, 4) == 0) {
                            dest->status = 2;
                            break;
                        }
                        k++;
                    } while (k < parsedCount);
                }
            }
        }
nextRecord:
        i++;
    } while (i < results->count);
}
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
