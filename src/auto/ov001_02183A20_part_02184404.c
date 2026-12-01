/* Split from ov001_02183A20.c; original range 0x02184404–0x02184960. */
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
void Ov001_ParseFriendRosterReply(u16 *arg0);
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
/* Allocate the ov001 save data block, build its CRC16 lookup table and read the
 * four saved slots from the ARM7 save area into it. */
void Ov001_AllocSaveData(void) {
    s32 Ov001_Alloc(s32, M2C_UNK);
    void BuildCrc16Table(u16 *, u32);
    s32 FifoReadSaveSlots(M2C_UNK);
    extern s32 gSaveData;

    gSaveData = Ov001_Alloc(SAVE_DATA_SIZE, 0x20);
    BuildCrc16Table((u16 *)(gSaveData + SAVE_CRC_TABLE), CRC16_POLYNOMIAL);
    FifoReadSaveSlots((M2C_UNK)gSaveData);
}

/* Free the ov001 save data block allocated by Ov001_AllocSaveData. */
void Ov001_FreeSaveData(void) {
    M2C_UNK Ov001_FreeAlloc(M2C_UNK *);
    extern M2C_UNK gSaveData;
    Ov001_FreeAlloc(&gSaveData);
}

/* The working copy of the current ov001 save slot (the slot being edited in
 * gSaveData, at SAVE_WORK_SLOT). */
s32 GetCurrentMapRecord(void) {
    extern s32 gSaveData;
    return gSaveData + SAVE_WORK_SLOT;
}

/* Record whether the first pair of players' dotted codes is absent from the
 * working save slot. */
void Ov001_SetSaveExtraEmptyA(s8 empty) {
    extern s32 gSaveData;
    M2C_FIELD((void *)gSaveData, s8 *, SAVE_EXTRA_EMPTY_A) = empty;
}

/* Set whether the current map's second optional player code is absent
 * (SAVE_EXTRA_EMPTY_B) in the working save slot. */
void Ov001_SetSaveExtraEmptyB(s8 empty) {
    extern s32 gSaveData;
    M2C_FIELD((void *)gSaveData, s8 *, SAVE_EXTRA_EMPTY_B) = empty;
}

/* Store a 32-byte map name in the working save slot and mark the slot unwritten. */
void Ov001_SetSaveMapName(void *name) {
    void MI_CpuCopy8(void *, void *, u32);
    extern s32 gSaveData;

    MI_CpuCopy8(name, (void *)((s8 *)gSaveData + SAVE_MAP_NAME), SAVE_MAP_NAME_SIZE);
    *(u8 *)((s8 *)gSaveData + SAVE_SLOT_STATUS) = 0;
}

/* Store a player name in the working save slot: even-length hex text is decoded
 * two digits per byte, anything else is copied raw; the slot's mode bits record
 * the name-length class and whether the name was stored raw. */
void StorePlayerName(u8 *arg0) {
    void MI_CpuFill8(void *, s32, u32);
    void MI_CpuCopy8(void *, void *, u32);
    s32 StringLengthUpTo(u8 *, s32);
    s32 HexCharValue(u8);
    extern s32 gSaveData;

    register s32 i;
    register s32 length;
    register s32 highNibble;
    register u8 *dest;
    s32 lowNibble;

    MI_CpuFill8((u8 *)gSaveData + SAVE_PLAYER_NAMES, 0, SAVE_NAME_SIZE);
    length = StringLengthUpTo(arg0, SAVE_NAME_TEXT_MAX);

    switch (length) {
        case 0:
        case 10:
        case 0x1a:
        case 0x20: {
            i = 0;
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)(((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_FLAGS_MASK);
            dest = (u8 *)gSaveData + SAVE_PLAYER_NAMES;
            if (length > 0) {
                do {
                    highNibble = HexCharValue(arg0[i]);
                    lowNibble = HexCharValue(arg0[i + 1]);
                    *dest++ = (u8)((highNibble << 4) + lowNibble);
                    i += 2;
                } while (i < length);
            }
            break;
        }
        default:
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)((((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_FLAGS_MASK) | SAVE_NAME_RAW);
            MI_CpuCopy8(arg0, (u8 *)gSaveData + SAVE_PLAYER_NAMES, SAVE_NAME_SIZE);
            break;
    }

    switch (length) {
        case 0:
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)(((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_MODE_MASK);
            break;
        case 5:
        case 10:
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)((((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_MODE_MASK) | 0x01);
            break;
        case 13:
        case 0x1a:
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)((((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_MODE_MASK) | 0x02);
            break;
        default:
            ((u8 *)gSaveData)[SAVE_NAME_FLAGS] = (u8)((((u8 *)gSaveData)[SAVE_NAME_FLAGS] & ~SAVE_NAME_MODE_MASK) | 0x03);
            break;
    }
}

/* Parse `text` into the first player's 4-byte code field (SAVE_PLAYER_CODES)
 * of the working save slot. */
void Ov001_ParseSavePlayerCode1(u8 *text) {
    void ParsePlayerCode(u8 *, u8 *);
    extern s32 gSaveData;
    ParsePlayerCode(text, (u8 *)gSaveData + SAVE_PLAYER_CODES);
}

/* Parse `text` into the working save slot's 4-byte map/verification code
 * (SAVE_CODE, which exists only in the working copy of the slot). */
void Ov001_ParseSaveCode(u8 *text) {
    void ParsePlayerCode(u8 *, u8 *);
    extern s32 gSaveData;
    ParsePlayerCode(text, (u8 *)gSaveData + SAVE_CODE);
}

/* Parse `text` into the second saved player code (SAVE_PLAYER_CODES + 4). */
void Ov001_ParseSavePlayerCode2(u8 *text) {
    void ParsePlayerCode(u8 *, u8 *);
    extern s32 gSaveData;
    ParsePlayerCode(text, (u8 *)gSaveData + SAVE_PLAYER_CODES + 4);
}

/* Parse the player-code text into the third player's 4-byte code field
 * (SAVE_PLAYER_CODES + 8) of the working save slot. */
void Ov001_ParseSavePlayerCode3(u8 *text) {
    void ParsePlayerCode(u8 *, u8 *);
    extern s32 gSaveData;
    ParsePlayerCode(text, (u8 *)gSaveData + SAVE_PLAYER_CODES + 8);
}

/* Parse the player-supplied code text into the fourth player's 4-byte code field
 * (SAVE_PLAYER_CODES + 12) of the working save slot. */
void Ov001_ParseSavePlayerCode4(u8 *text) {
    void ParsePlayerCode(u8 *, u8 *);
    extern s32 gSaveData;
    ParsePlayerCode(text, (u8 *)gSaveData + SAVE_PLAYER_CODES + 12);
}

/* Copy the working save slot's saved map name (SAVE_MAP_NAME) into `dest`,
 * used to prime the name-entry field with the last saved name. */
void Ov001_LoadSavedMapName(u8 *dest) {
    void MI_CpuCopy8(void *, void *, u32);
    extern s32 gSaveData;
    MI_CpuCopy8((void *)((u8 *)gSaveData + SAVE_MAP_NAME), dest, SAVE_MAP_NAME_SIZE);
}

/* Format the first saved player-code value (SAVE_PLAYER_CODES) as four decimal
 * groups for the UI. */
void Ov001_FormatSavePlayerCode1(s32 output) {
    void StringFormatUnbounded(s32, s32, ...);
    extern s32 gSaveData;
    extern char gOv001CodeFormat[];
    u8 *saveData = (u8 *)gSaveData;
    u8 *playerCode = saveData + SAVE_PLAYER_CODES;
    u8 group2 = playerCode[2];
    u8 group3 = playerCode[3];
    StringFormatUnbounded(output, (s32)gOv001CodeFormat, saveData[SAVE_PLAYER_CODES], playerCode[1], group2, group3);
}

/* Format the working save copy's 4-byte verification code (SAVE_CODE) as four
 * decimal groups for the UI. */
void Ov001_FormatSaveCode(s32 output) {
    void StringFormatUnbounded(s32, s32, ...);
    extern s32 gSaveData;
    extern char gOv001CodeFormat[];
    u8 *saveData = (u8 *)gSaveData;
    u8 group2 = saveData[SAVE_CODE + 2];
    u8 group3 = saveData[SAVE_CODE + 3];
    StringFormatUnbounded(output, (s32)gOv001CodeFormat, saveData[SAVE_CODE], saveData[SAVE_CODE + 1], group2, group3);
}

#pragma opt_peephole off
/* Format the second saved player-code value (SAVE_PLAYER_CODES + 4) as four
 * decimal groups for the UI. */
void Ov001_FormatSavePlayerCode2(s32 output) {
    void StringFormatUnbounded(s32, s32, ...);
    extern s32 gSaveData;
    extern char gOv001CodeFormat[];
    u8 *saveData = (u8 *)gSaveData;
    u8 *playerCode = saveData + SAVE_PLAYER_CODES + 4;
    u8 group2 = playerCode[2];
    u8 group3 = playerCode[3];
    StringFormatUnbounded(output, (s32)gOv001CodeFormat, saveData[SAVE_PLAYER_CODES + 4], playerCode[1], group2, group3);
}
#pragma opt_peephole reset
/* Format the fourth saved player-code value as four decimal groups for the UI. */
void Ov001_FormatSavePlayerCode3(s32 output) {
    void StringFormatUnbounded(s32, s32, ...);
    extern s32 gSaveData;
    extern char gOv001CodeFormat[];
    u8 *saveData = (u8 *)gSaveData;
    u8 *playerCode = saveData + SAVE_PLAYER_CODES + 8;
    u8 group2 = playerCode[2];
    u8 group3 = playerCode[3];
    StringFormatUnbounded(output, (s32)gOv001CodeFormat, saveData[SAVE_PLAYER_CODES + 8], playerCode[1], group2, group3);
}

#pragma opt_strength_reduction off
/* Format the fourth saved player-code value (SAVE_PLAYER_CODES + 12) as four
 * decimal groups for the UI. */
void Ov001_FormatSavePlayerCode4(s32 output) {
    void StringFormatUnbounded(s32, s32, ...);
    extern s32 gSaveData;
    extern char gOv001CodeFormat[];
    u8 *saveData = (u8 *)gSaveData;
    u8 *playerCode = saveData + SAVE_PLAYER_CODES + 12;
    u8 group2 = playerCode[2];
    u8 group3 = playerCode[3];
    StringFormatUnbounded(output, (s32)gOv001CodeFormat, saveData[SAVE_PLAYER_CODES + 12], playerCode[1], group2, group3);
}
#pragma opt_strength_reduction reset
/* Return save slot `slot`'s status byte (1 or 2 when written,
 * SAVE_SLOT_STATUS_ERASED when empty), read from its 0x100-byte slot image. */
u8 Ov001_GetSaveSlotStatus(s32 slot) {
    extern s32 gSaveData;
    return *((u8 *)((s8 *)gSaveData + (slot << 8) + SAVE_SLOT_STATUS_REL));
}

#pragma opt_common_subs off
/* Loads physical save slot `slotIndex` into the working copy: copies the slot
 * image, records which slot it is, marks absent player codes from the zero
 * sentinel, and rebuilds the working code from the slot's set-bit count. */
void LoadSaveSlot(s32 slotIndex) {
    s32 ByteCompareN(M2C_UNK, M2C_UNK, M2C_UNK);
    void BuildSaveCodeWord(u8, M2C_UNK *);
    extern s32 gSaveData;
    extern u8 gEmptyPlayerCode[];
    u32 count;
    u8 *page;
    u8 *dst;
    u8 *src;
    u8 *base;

    count = SAVE_SLOT_IMAGE_SIZE / 2;
    base = (u8 *)gSaveData;
    page = base + (slotIndex << 8);
    src = page;
    dst = base + SAVE_WORK_SLOT;
    do {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        count--;
        dst[0] = a;
        dst[1] = b;
        dst += 2;
    } while (count != 0);
    base[SAVE_SLOT_INDEX] = (u8)slotIndex;
    if (ByteCompareN((M2C_UNK)(page + SAVE_SLOT_PLAYER_CODES), (M2C_UNK)gEmptyPlayerCode, 4) != 0) {
        ((u8 *)gSaveData)[SAVE_EXTRA_EMPTY_A] = 0;
    } else {
        ((u8 *)gSaveData)[SAVE_EXTRA_EMPTY_A] = 1;
    }
    if (ByteCompareN((M2C_UNK)(page + SAVE_SLOT_PLAYER_CODES + 8), (M2C_UNK)gEmptyPlayerCode, 4) != 0 ||
        ByteCompareN((M2C_UNK)(page + SAVE_SLOT_PLAYER_CODES + 12), (M2C_UNK)gEmptyPlayerCode, 4) != 0) {
        ((u8 *)gSaveData)[SAVE_EXTRA_EMPTY_B] = 0;
    } else {
        ((u8 *)gSaveData)[SAVE_EXTRA_EMPTY_B] = 1;
    }
    BuildSaveCodeWord(page[SAVE_SLOT_CODE_BITS], (M2C_UNK *)((u8 *)gSaveData + SAVE_CODE));
}
#pragma opt_common_subs reset
