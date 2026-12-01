/* Split from main_02031290.c; original range 0x02031290–0x020316C4. */
#include "common.h"
#include "wfc.h"

M2C_UNK Wfc_GetWorkBlock(M2C_UNK);

/* Dispatch the next state depending on the current game mode. */
s32 Wfc_StepMatch(void) {
    s32 Wfc_GetLinkState();
    s32 Wfc_GetSessionState();
    s32 Wfc_StepFriendConnect(void *);
    s32 Wfc_StepCloseNetwork();
    M2C_UNK Wfc_AbortNetworkSession();
    s32 state;
    u32 tmp;
    void *ctx;

    state = Wfc_GetSessionState();
    ctx = (void *)Wfc_GetWorkBlock(0x10);
    if (Wfc_GetLinkState() == 9) {
        tmp = state - 0xA;
        switch (tmp) {                          /* switch 1 */
        default:                                /* switch 1 */
            break;
        case 0:                                 /* switch 1 */
            state = Wfc_StepStartHost(ctx);
            break;
        case 2:                                 /* switch 1 */
            state = Wfc_StepFriendConnect(ctx);
            break;
        case 3:                                 /* switch 1 */
            state = Wfc_StepHttpStartup();
            break;
        case 4:                                 /* switch 1 */
            state = Wfc_StepHttp(ctx);
            break;
        case 5:                                 /* switch 1 */
            state = Wfc_StepFinishMatchmaking(ctx);
            break;
        case 1:                                 /* switch 1 */
            state = Wfc_StepCloseNetwork();
            break;
        }
    } else {
        switch (state) {                       /* switch 2; irregular */
        case 15:                               /* switch 2 */
            state = Wfc_StepFinishMatchmaking(ctx);
            break;
        case 11:                               /* switch 2 */
            state = Wfc_StepCloseNetwork();
            break;
        case 14:                               /* switch 2 */
            Wfc_AbortNetworkSession();
            Wfc_ReleaseNetwork();
            /* fallthrough */
        default:                               /* switch 2 */
            state = 0xB;
            M2C_FIELD((ctx + (M2C_FIELD(ctx, u8 *, 0xD13) * 4)), s8 *, 0x444) = 2;
            break;
        }
    }
    return state;
}

/* WFC session step 0xA: build the host configuration (WFC work block
 * WFC_WORK_AUX) from the control block and the selected friend's save-slot player
 * codes, then start the network host.  Returns 0xC (the friend-connect step) when
 * the host started, or 0x11 (error, result code 2) when it would not. */
s32 Wfc_StepStartHost(M2C_UNK state) {
    s32 func_02021a90(s32);
    void Wfc_BuildHostConfig(M2C_UNK, M2C_UNK, M2C_UNK);
    extern s32 gNetTaskState;
    s32 config;
    s32 control;

    control = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    config = Wfc_GetWorkBlock(WFC_WORK_AUX);
    Wfc_BuildHostConfig(control, state, config);
    gNetTaskState = 4;
    if (func_02021a90(config) == 0) {
        return 0xC;
    }
    Wfc_SetResultCode(2);
    return 0x11;
}

/* Friend-connection step 12: once the console has a local IP address, prepare the
 * selected friend's player codes and return the next state -- 0xF to connect a
 * built-in access-point entry directly, 0xD for the matchmaking step.  Without an
 * address it waits WFC_ADDRESS_WAIT_SECONDS, then fails with 0xB and marks the
 * selected friend record's result. */
s32 Wfc_StepFriendConnect(void *state) {
    s32 GetLocalIpAddressNetworkOrder();
    void func_020316c4(void *);
    u64 GetSystemTick(void);
    u64 _ll_udiv(u64, u64);
    u32 selection;

    if (GetLocalIpAddressNetworkOrder() != 0) {
        func_020316c4(state);
        selection = (u32)(M2C_FIELD(state, u8 *, WFC_STATE_FLAGS) << 0x1A) >> 0x1E;
        return (selection == 1) ? 0xF : 0xD;
    }
    if (_ll_udiv((GetSystemTick() - M2C_FIELD(state, u64 *, WFC_STATE_TIMER)) << 6, TICKS_TO_SECONDS_DIVISOR) < (u64)WFC_ADDRESS_WAIT_SECONDS) {
        return 0xC;
    }
    M2C_FIELD(((u8 *)state + (M2C_FIELD(state, u8 *, WFC_STATE_RECORD_INDEX) * 4)), u8 *, WFC_STATE_RECORD_RESULT) = 1;
    return 0xB;
}

/* Session step 0xD: start the DWC HTTP matchmaking session on the WFC callback
 * block.  On success move on to the HTTP step (WFC_SESSION_STATE_HTTP); on
 * failure record result code 3 and go to the state that waits for the network
 * to come down (0x11). */
s32 Wfc_StepHttpStartup(void) {
    M2C_UNK Wfc_SetResultCode(M2C_UNK);
    s32 Dwc_HttpStartup(void *);

    if (Dwc_HttpStartup((void *)Wfc_GetWorkBlock(WFC_WORK_CALLBACKS)) == 0) {
        return WFC_SESSION_STATE_HTTP;
    }
    Wfc_SetResultCode(3);
    return 0x11;
}

/* HTTP matchmaking step: poll the network-check worker. While it is still running
 * stay in state 0xE; once it finishes, keep its result code when it was taken for the
 * selected friend's save slot, release the network and return 0xF on success, or mark
 * the selected record's result and fall back to 0xB. */
s32 Wfc_StepHttp(void *state) {
    s32 Wfc_FriendIdToSlot(u8);
    M2C_UNK Wfc_ReleaseNetwork();
    s32 Wfc_GetNetCheckState();
    s32 Wfc_GetNetResultCode();
    s32 checkState;
    void *control;

    control = (void *)Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    checkState = Wfc_GetNetCheckState();
    if (checkState != 0) {
        if (M2C_FIELD(control, u8 *, WFC_CONTROL_SLOT) == Wfc_FriendIdToSlot(M2C_FIELD(state, u8 *, WFC_STATE_RESULT_ID))) {
            M2C_FIELD(control, s32 *, WFC_CONTROL_NET_RESULT) = Wfc_GetNetResultCode();
        }
        Wfc_ReleaseNetwork();
        if (checkState == 0xB) {
            return 0xF;
        }
        M2C_FIELD((state + (M2C_FIELD(state, u8 *, WFC_STATE_RECORD_INDEX) * 4)), s8 *, WFC_STATE_RECORD_RESULT) = 1;
        return 0xB;
    }
    return 0xE;
}

/* Last step of the WFC matchmaking walk (state 0xF): record which save slot the
 * resolved friend belongs to in the control block, then report the friend
 * connection finished (WFC_SESSION_STATE_RESULT). */
s32 Wfc_StepFinishMatchmaking(void *state) {
    M2C_UNK Wfc_SetFriendSlot(u8);
    Wfc_SetFriendSlot(M2C_FIELD(state, u8 *, WFC_STATE_RESULT_ID));
    return WFC_SESSION_STATE_RESULT;
}

/* Session step 0xB (connection error): wait for the closing sockets to go, then
 * shut the network stack down.  Returns the link-wait state once it is down, but
 * stays in the error state while the teardown runs or when the shutdown fails. */
s32 Wfc_StepCloseNetwork(void) {
    s32 NetworkPollClosing(void);
    s32 ghiShutdown(void);
    u32 v;
    if (NetworkPollClosing() != 0) return WFC_SESSION_STATE_ERROR;
    v = ghiShutdown();
    return v == 0 || v == (u32)WFC_NET_ALREADY_DOWN ? WFC_SESSION_STATE_LINKING : WFC_SESSION_STATE_ERROR;
}

/* Build the WFC host configuration block (WFC work block 4) for the save slot the
 * selected friend code belongs to: start from the default template, give the record
 * the control block's allocator pair, then store the slot's four player codes and
 * the mask of its code's set-bit count. A slot with no player code is marked empty. */
void Wfc_BuildHostConfig(M2C_UNK control, M2C_UNK state, M2C_UNK config) {
    extern u8 gWfcHostConfigDefaults[];
    void MI_CpuCopy8(void *, void *, u32);
    s32 Wfc_FriendIdToSlot(u8);
    s32 Wfc_EncodePlayerCode(void *);
    s32 Wfc_EncodeCodeMask(s32);
    u8 friendId;

    MI_CpuCopy8(gWfcHostConfigDefaults, (void *)config, WFC_AUX_SIZE);
    M2C_FIELD(config, s32 *, 4) = M2C_FIELD(control, s32 *, 0);
    M2C_FIELD(config, s32 *, 8) = M2C_FIELD(control, s32 *, 4);
    friendId = M2C_FIELD(state, u8 *, WFC_STATE_RESULT_ID);
    if (friendId >= WFC_FRIEND_CODE_IDS) {
        return;
    }
    state = (M2C_UNK) ((u8 *) state + (Wfc_FriendIdToSlot(friendId) << 8));
    if (M2C_FIELD(state, u8 *, SAVE_SLOT_PLAYER_CODES) != 0) {
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_NEW) = 0;
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE0) = Wfc_EncodePlayerCode((u8 *) state + SAVE_SLOT_PLAYER_CODES);
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_MASK) = Wfc_EncodeCodeMask(M2C_FIELD(state, u8 *, SAVE_SLOT_CODE_BITS));
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE1) = Wfc_EncodePlayerCode((u8 *) state + SAVE_SLOT_PLAYER_CODES + 4);
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE2) = Wfc_EncodePlayerCode((u8 *) state + SAVE_SLOT_PLAYER_CODES + 8);
        M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE3) = Wfc_EncodePlayerCode((u8 *) state + SAVE_SLOT_PLAYER_CODES + 0xC);
        return;
    }
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_NEW) = 1;
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE0) = 0;
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_MASK) = 0;
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE1) = 0;
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE2) = 0;
    M2C_FIELD(config, s32 *, WFC_HOST_CONFIG_CODE3) = 0;
}

/* Wfc_BuildHostConfig (void) is written by compile_and_diff below */

/* Read the 4-byte big-endian player code at `code` and return it byte-swapped
 * into the little-endian word the WFC host config stores. */
s32 Wfc_EncodePlayerCode(void *code) {
    u32 word;

    word = 0;
    word |= M2C_FIELD(code, u8 *, 0) << 0x18;
    word |= M2C_FIELD(code, u8 *, 1) << 0x10;
    word |= M2C_FIELD(code, u8 *, 2) << 0x8;
    word |= M2C_FIELD(code, u8 *, 3);
    return ((word << 0x18) & 0xFF000000) | (((word << 8) & 0xFF0000) | ((u8) (word >> 0x18) | ((word >> 8) & 0xFF00)));
}

/* Build the WFC host config's player-code mask for a code with `codeBits` set
 * bits: the top codeBits bits of a big-endian word, byte-swapped like the codes
 * Wfc_EncodePlayerCode writes (0 set bits give 0, all 32 give -1). */
s32 Wfc_EncodeCodeMask(s32 codeBits) {
    u32 mask;
    s32 count;
    s32 shift;

    shift = 0x20 - codeBits;
    mask = -1U;
    count = 0;
    if (shift > 0) {
        do {
            count += 1;
            mask *= 2;
        } while (count < shift);
    }
    return ((mask << 0x18) & 0xFF000000) | (((mask << 8) & 0xFF0000) | ((u8) (mask >> 0x18) | ((mask >> 8) & 0xFF00)));
}

#pragma opt_strength_reduction off
void func_020316c4(void *arg0);
#pragma opt_strength_reduction reset
/* Decode a WFC connection code and report whether it is the built-in shared
 * access point code: the decoded bytes begin with the "NDWCSHAP" tag. */
s32 Wfc_IsSharedApCode(M2C_UNK connCode);

/* Decode the 32-character connection code of a friend record and store the
 * 13-byte MD5-based friend-code hash that the connection settings send for it
 * at `hash`. */
void Wfc_HashFriendConnectionCode(M2C_UNK code, void *hash);

/* If `connCode` is a shared access point connection code, copies the 10-byte
 * access point code that follows its "NDWCSHAP" tag to `apCode`. */
void Wfc_GetSharedApCode(M2C_UNK connCode, M2C_UNK apCode);

/* Whether `code` is the built-in access-point tag "NWCUSBAP" (the code of the
 * Nintendo Wi-Fi USB Connector used with a Download Play friend). */
s32 Wfc_IsUsbApCode(M2C_UNK code);

/* Scrambles the 13-byte connection code that begins 0xC bytes into the WFC
 * friend code at `code` (a friend record's code block) and writes it to `dst`. */
void Wfc_ScrambleFriendCode(s32 code, u8 *dst);

#pragma push
#pragma opt_strength_reduction off
M2C_UNK Wfc_DecodeSharedApCode(M2C_UNK arg0, M2C_UNK *arg1);
#pragma pop
/* Build the 13-byte WFC friend-code check value from a decoded 24-byte
   friend-code block: MD5 it and keep digest bytes 3..15. */
void Wfc_ComputeFriendCodeHash(M2C_UNK *code, M2C_UNK out);

void Wfc_ScrambleConnectionCode(u8 *src, u8 *dst);

/* The 6-bit value of a base64 character (the standard alphabet A-Z, a-z, 0-9,
 * '+' and '/', with '=' accepted as padding), or -1 when it is not one. */
s32 Base64DecodeChar(u32 ch);

#pragma opt_strength_reduction off
s32 func_02031b98(s32 arg,u8 *dst,s32 n,s32 capacity);
#pragma opt_strength_reduction on
/* Check the save block and make sure the console has a WFC profile: verify the
 * save data, and when the profile is empty build one from the save.  Returns 3
 * when the save is bad and no profile could be made, 2 when the save is bad but a
 * profile was made, 1 when the save is good and a profile was made, 0 when both
 * were already fine. */
s32 CheckSaveAndWfcProfile(M2C_UNK arg0);

/* Write `value` into the `mask`-wide field at bit `shift` of the u32 type word
 * at *word (a player record's PLAYER_RECORD_TYPE).  Returns 0 without writing
 * anything when `value` has bits outside the field, 1 once it is written. */
s32 SetPlayerRecordTypeField(M2C_UNK word, M2C_UNK value, M2C_UNK shift, M2C_UNK mask);

/* Read the 43-bit player code of a NAS player record: its high 11 bits are the
 * low field of the record's type word, its low 32 bits the code word at +0x04. */
u64 GetNasPlayerCode(void *record);

/* The 32-bit check word of a 12-byte NAS player/key record (its +0x08 word,
 * PLAYER_RECORD_CHECK_WORD). */
s32 GetNasRecordCheckWord(void *record);

/* Return a player record's 64-bit player code (PLAYER_RECORD_CODE). */
u64 GetPlayerCodeValue(void *record);

/* The GameSpy profile id stored in a PLAYER_RECORD_KIND_PROFILE player record
 * (the record's +0x04 word, PLAYER_RECORD_ID). */
s32 GetProfileRecordId(void *record);

/* Set a NAS player record's 43-bit player code: its high 11 bits go into the type
 * word's low field (mask 0x7FF) and its low 32 bits into the code word at +0x04. */
void SetNasPlayerCode(void *record, s32 codeLow, M2C_UNK codeHigh);

/* Store a NAS player record's check word (PLAYER_RECORD_CHECK_WORD at +0x08):
 * the second half of the record's id, a counter over the id's player code and
 * seed. GetNasRecordCheckWord reads it back. */
void SetNasRecordCheckWord(void *record, u32 checkWord);

/* Store the 64-bit player code of a PLAYER_RECORD_KIND_CODE record: its low word
 * in PLAYER_RECORD_CODE (the high word at +0x08 is the code's checksum). */
void SetPlayerCodeValue(void *record, s32 codeLow, s32 codeHigh);

/* Store the GameSpy profile id of a PLAYER_RECORD_KIND_PROFILE player record. */
void SetProfileRecordId(void *record, s32 profileId);

/* The 21-bit type word of the player record whose first word is at `record`:
 * the record kind and joined mark in its low bits (PLAYER_RECORD_KIND_*). */
s32 GetPlayerRecordTypeWord(u32 *record);

/* Kind (a PLAYER_RECORD_KIND_* value) of the player record the caller passes in
 * r0: the low two bits of the record's type word.  Declared with no parameter
 * because the record is forwarded to GetPlayerRecordTypeWord through r0. */
s32 GetPlayerRecordKind(void);

/* True when the player record at `record` is a profile record (its kind is
 * PLAYER_RECORD_KIND_PROFILE) whose player has joined the match: the joined
 * mark of its type word is set. */
s32 IsPlayerRecordJoined(void *record);

/* Get the kind (a PLAYER_RECORD_KIND_* value) of the player record whose pointer
   the caller passes in r0; forwards to GetPlayerRecordKind, which reads it. */
s32 GetPlayerRecordType(void *record);

#pragma optimization_level 2
/* Store the 21-bit type word (bits 11..31) of the player record at `record`. */
void SetPlayerRecordTypeWord(M2C_UNK record, M2C_UNK typeWord);
/* Set the kind field (the bits holding a PLAYER_RECORD_KIND_* value) of the player
 * record at `record` to `kind`, leaving the rest of its type word intact. */
void SetPlayerRecordKind(M2C_UNK record, M2C_UNK kind);

/* Mark the player record at `record` as joined when it is a profile record
 * (PLAYER_RECORD_KIND_PROFILE): set its type word's PLAYER_RECORD_JOINED bit.
 * A record of any other kind is left alone. */
void MarkPlayerRecordJoined(M2C_UNK record);

/* Clear the joined mark of a profile-type player record: the inverse of
 * MarkPlayerRecordJoined.  Other record kinds are left alone. */
void ClearPlayerRecordJoined(M2C_UNK record);

/* Build a 64-bit player code from a GameSpy profile id and the game id: the low
 * word is the profile id, the high word the 7-bit CRC-8 check over { profile id,
 * game id }.  The inverse of IsPlayerCodeValid. */
u64 BuildPlayerCode(s32 profileId, s32 gameId);

/* Whether `code` is a valid player code for the game id held at +0x24 of the
 * profile record `profile`; the check itself is IsPlayerCodeValid. */
s32 IsPlayerCodeValidForGameId(void *profile, u64 code);
/* Whether `code` is a valid player code for game id `gameId`: the code's low word
 * must have bit 31 clear and its high word must hold the 7-bit CRC-8 check of the
 * low word and the game id. */
s32 IsPlayerCodeValid(u64 code,s32 gameId);

#pragma opt_propagation off
/* Return the profile id in the low word of player `code` when the code is valid
 * for `gameId` (see IsPlayerCodeValid), or -1 when it is not. */
s32 GetPlayerCodeId(u64 code, s32 gameId);
#pragma opt_propagation reset
/* Format a player code as its 12-digit zero-padded decimal text at `out` (the
 * 64-bit code arrives as its low and high words). */
void FormatPlayerCode(char *out, u32 codeLow, u32 codeHigh);

#pragma opt_strength_reduction off
/* Parses the 12 ASCII digits at text[0..11] as a decimal u64, least significant
 * digit first.  Returns 0 if any byte is not a digit. */
u64 ParseFriendCodeDigits(void *text);
#pragma opt_strength_reduction reset
/* Render `value` in base 32 (the 0-9a-v alphabet), least significant digit last:
 * write one digit per BASE32_DIGIT_BITS of `bitCount` from the end of `out`, then
 * terminate the string. */
void Base32Encode(u64 value, s32 bitCount, char *out);

/* Render a NAS player/key record as the text id the server exchanges: the 43-bit
 * player code and the 32-bit check word in base 32, with the four bytes of the
 * key kind in between ("%s%c%c%c%c%s"). */
void FormatNasId(void *record, u32 keyType, void *out);

/* Build the 0x40-byte profile-id block: clear it, store its size and the game
 * id, create the NAS login key at +4, mark the key record at +0x10 unresolved
 * and store the CRC32 of the block's first 0x3C bytes at +0x3C. */
void InitProfileIdBlock(void *block, s32 gameId);

