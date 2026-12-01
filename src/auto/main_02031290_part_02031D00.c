/* Split from main_02031290.c; original range 0x02031D00–0x02032228. */
#include "common.h"
#include "wfc.h"

M2C_UNK Wfc_GetWorkBlock(M2C_UNK);

/* Dispatch the next state depending on the current game mode. */
s32 Wfc_StepMatch(void);

/* WFC session step 0xA: build the host configuration (WFC work block
 * WFC_WORK_AUX) from the control block and the selected friend's save-slot player
 * codes, then start the network host.  Returns 0xC (the friend-connect step) when
 * the host started, or 0x11 (error, result code 2) when it would not. */
s32 Wfc_StepStartHost(M2C_UNK state);

/* Friend-connection step 12: once the console has a local IP address, prepare the
 * selected friend's player codes and return the next state -- 0xF to connect a
 * built-in access-point entry directly, 0xD for the matchmaking step.  Without an
 * address it waits WFC_ADDRESS_WAIT_SECONDS, then fails with 0xB and marks the
 * selected friend record's result. */
s32 Wfc_StepFriendConnect(void *state);

/* Session step 0xD: start the DWC HTTP matchmaking session on the WFC callback
 * block.  On success move on to the HTTP step (WFC_SESSION_STATE_HTTP); on
 * failure record result code 3 and go to the state that waits for the network
 * to come down (0x11). */
s32 Wfc_StepHttpStartup(void);

/* HTTP matchmaking step: poll the network-check worker. While it is still running
 * stay in state 0xE; once it finishes, keep its result code when it was taken for the
 * selected friend's save slot, release the network and return 0xF on success, or mark
 * the selected record's result and fall back to 0xB. */
s32 Wfc_StepHttp(void *state);

/* Last step of the WFC matchmaking walk (state 0xF): record which save slot the
 * resolved friend belongs to in the control block, then report the friend
 * connection finished (WFC_SESSION_STATE_RESULT). */
s32 Wfc_StepFinishMatchmaking(void *state);

/* Session step 0xB (connection error): wait for the closing sockets to go, then
 * shut the network stack down.  Returns the link-wait state once it is down, but
 * stays in the error state while the teardown runs or when the shutdown fails. */
s32 Wfc_StepCloseNetwork(void);

/* Build the WFC host configuration block (WFC work block 4) for the save slot the
 * selected friend code belongs to: start from the default template, give the record
 * the control block's allocator pair, then store the slot's four player codes and
 * the mask of its code's set-bit count. A slot with no player code is marked empty. */
void Wfc_BuildHostConfig(M2C_UNK control, M2C_UNK state, M2C_UNK config);

/* Wfc_BuildHostConfig (void) is written by compile_and_diff below */

/* Read the 4-byte big-endian player code at `code` and return it byte-swapped
 * into the little-endian word the WFC host config stores. */
s32 Wfc_EncodePlayerCode(void *code);

/* Build the WFC host config's player-code mask for a code with `codeBits` set
 * bits: the top codeBits bits of a big-endian word, byte-swapped like the codes
 * Wfc_EncodePlayerCode writes (0 set bits give 0, all 32 give -1). */
s32 Wfc_EncodeCodeMask(s32 codeBits);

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
s32 CheckSaveAndWfcProfile(M2C_UNK arg0)
{
  M2C_UNK Main_Noop(s32);
  s32 VerifySaveBlock(M2C_UNK);
  M2C_UNK CreateWfcProfile(M2C_UNK);
  s32 IsWfcProfileEmpty();
  u32 saveStatus;
  s32 profileCreated;
  profileCreated = 0;
  Main_Noop(0x02000C34);
  saveStatus = (u32) VerifySaveBlock(arg0);
  if (IsWfcProfileEmpty() != 0)
  {
    if (1)
    {
      CreateWfcProfile(arg0);
    }
    profileCreated = 1;
  }
  if ((s32) saveStatus < 0)
  {
    if (profileCreated != 0)
    {
      return 2;
    }
    else
    {
      return 3;
    }
  }
  if (profileCreated != 0)
  {
    return 1;
  }
  return 0;
}

/* Write `value` into the `mask`-wide field at bit `shift` of the u32 type word
 * at *word (a player record's PLAYER_RECORD_TYPE).  Returns 0 without writing
 * anything when `value` has bits outside the field, 1 once it is written. */
s32 SetPlayerRecordTypeField(M2C_UNK word, M2C_UNK value, M2C_UNK shift, M2C_UNK mask) {
    if (((u32) value & ~(u32) mask) != 0U) {
        return 0;
    }
    *(u32 *) word = (*(u32 *) word & ~((u32) mask << (u32) shift)) | ((u32) value << (u32) shift);
    return 1;
}

/* Read the 43-bit player code of a NAS player record: its high 11 bits are the
 * low field of the record's type word, its low 32 bits the code word at +0x04. */
u64 GetNasPlayerCode(void *record) {
    u32 codeHigh = M2C_FIELD(record, u32 *, PLAYER_RECORD_TYPE) & PLAYER_CODE_HIGH_MASK;
    u32 codeLow = M2C_FIELD(record, u32 *, PLAYER_RECORD_CODE);
    return ((u64) codeHigh << 32) | codeLow;
}

/* The 32-bit check word of a 12-byte NAS player/key record (its +0x08 word,
 * PLAYER_RECORD_CHECK_WORD). */
s32 GetNasRecordCheckWord(void *record) {
    return M2C_FIELD(record, s32 *, PLAYER_RECORD_CHECK_WORD);
}

/* Return a player record's 64-bit player code (PLAYER_RECORD_CODE). */
u64 GetPlayerCodeValue(void *record) {
    u32 codeHigh;
    u32 codeLow;

    codeHigh = M2C_FIELD(record, u32 *, PLAYER_RECORD_CODE + 4);
    codeLow = M2C_FIELD(record, u32 *, PLAYER_RECORD_CODE);
    return ((u64) codeHigh << 32) | codeLow;
}

/* The GameSpy profile id stored in a PLAYER_RECORD_KIND_PROFILE player record
 * (the record's +0x04 word, PLAYER_RECORD_ID). */
s32 GetProfileRecordId(void *record) {
    return M2C_FIELD(record, s32 *, PLAYER_RECORD_ID);
}

/* Set a NAS player record's 43-bit player code: its high 11 bits go into the type
 * word's low field (mask 0x7FF) and its low 32 bits into the code word at +0x04. */
void SetNasPlayerCode(void *record, s32 codeLow, M2C_UNK codeHigh) {
    SetPlayerRecordTypeField((M2C_UNK)record, codeHigh, 0, 0x7FF);
    M2C_FIELD(record, s32 *, 4) = codeLow;
}

/* Store a NAS player record's check word (PLAYER_RECORD_CHECK_WORD at +0x08):
 * the second half of the record's id, a counter over the id's player code and
 * seed. GetNasRecordCheckWord reads it back. */
void SetNasRecordCheckWord(void *record, u32 checkWord) {
    M2C_FIELD(record, u32 *, PLAYER_RECORD_CHECK_WORD) = checkWord;
}

/* Store the 64-bit player code of a PLAYER_RECORD_KIND_CODE record: its low word
 * in PLAYER_RECORD_CODE (the high word at +0x08 is the code's checksum). */
void SetPlayerCodeValue(void *record, s32 codeLow, s32 codeHigh) {
    M2C_FIELD(record, s32 *, PLAYER_RECORD_CODE) = codeLow;
    M2C_FIELD(record, s32 *, PLAYER_RECORD_CODE + 4) = codeHigh;
}

/* Store the GameSpy profile id of a PLAYER_RECORD_KIND_PROFILE player record. */
void SetProfileRecordId(void *record, s32 profileId) {
    M2C_FIELD(record, s32 *, PLAYER_RECORD_ID) = profileId;
}

/* The 21-bit type word of the player record whose first word is at `record`:
 * the record kind and joined mark in its low bits (PLAYER_RECORD_KIND_*). */
s32 GetPlayerRecordTypeWord(u32 *record) {
    return PLAYER_RECORD_TYPE_MASK & ((u32) *record >> PLAYER_RECORD_TYPE_SHIFT);
}

/* Kind (a PLAYER_RECORD_KIND_* value) of the player record the caller passes in
 * r0: the low two bits of the record's type word.  Declared with no parameter
 * because the record is forwarded to GetPlayerRecordTypeWord through r0. */
s32 GetPlayerRecordKind(void) {
    s32 GetPlayerRecordTypeWord();
    return GetPlayerRecordTypeWord() & PLAYER_RECORD_KIND_MASK;
}

/* True when the player record at `record` is a profile record (its kind is
 * PLAYER_RECORD_KIND_PROFILE) whose player has joined the match: the joined
 * mark of its type word is set. */
s32 IsPlayerRecordJoined(void *record) {
    s32 GetPlayerRecordTypeWord(u32 *);

    if (GetPlayerRecordKind() == PLAYER_RECORD_KIND_PROFILE) {
        return (GetPlayerRecordTypeWord((u32 *)record) & PLAYER_RECORD_JOINED) == PLAYER_RECORD_JOINED;
    }
    return 0;
}

/* Get the kind (a PLAYER_RECORD_KIND_* value) of the player record whose pointer
   the caller passes in r0; forwards to GetPlayerRecordKind, which reads it. */
s32 GetPlayerRecordType(void *record) {
    M2C_UNK GetPlayerRecordKind();
    return GetPlayerRecordKind();
}

#pragma optimization_level 2
/* Store the 21-bit type word (bits 11..31) of the player record at `record`. */
void SetPlayerRecordTypeWord(M2C_UNK record, M2C_UNK typeWord) { M2C_UNK SetPlayerRecordTypeField(M2C_UNK,M2C_UNK,M2C_UNK,s32); SetPlayerRecordTypeField(record, typeWord, PLAYER_RECORD_TYPE_SHIFT, PLAYER_RECORD_TYPE_MASK); }
/* Set the kind field (the bits holding a PLAYER_RECORD_KIND_* value) of the player
 * record at `record` to `kind`, leaving the rest of its type word intact. */
void SetPlayerRecordKind(M2C_UNK record, M2C_UNK kind) {
    s32 GetPlayerRecordTypeWord(u32 *);
    void SetPlayerRecordTypeWord(M2C_UNK, M2C_UNK);
    s32 typeWord;

    typeWord = GetPlayerRecordTypeWord((u32 *) record);
    typeWord = typeWord & ~PLAYER_RECORD_KIND_MASK;
    SetPlayerRecordTypeWord(record, typeWord | kind);
}

/* Mark the player record at `record` as joined when it is a profile record
 * (PLAYER_RECORD_KIND_PROFILE): set its type word's PLAYER_RECORD_JOINED bit.
 * A record of any other kind is left alone. */
void MarkPlayerRecordJoined(M2C_UNK record) {
    s32 GetPlayerRecordTypeWord(u32 *);
    void SetPlayerRecordTypeWord(M2C_UNK, M2C_UNK);
    s32 typeWord;

    /* GetPlayerRecordKind (above) takes no declared argument, so `record` is
     * still in r0 from the call: it reads this record's kind. */
    if (GetPlayerRecordKind() != PLAYER_RECORD_KIND_PROFILE) {
        return;
    }
    typeWord = GetPlayerRecordTypeWord((u32 *) record) | PLAYER_RECORD_JOINED;
    SetPlayerRecordTypeWord(record, typeWord);
}

/* Clear the joined mark of a profile-type player record: the inverse of
 * MarkPlayerRecordJoined.  Other record kinds are left alone. */
void ClearPlayerRecordJoined(M2C_UNK record) {
    if (GetPlayerRecordKind() != PLAYER_RECORD_KIND_PROFILE) {
        return;
    }
    SetPlayerRecordTypeWord(record, GetPlayerRecordTypeWord((u32 *)record) & ~PLAYER_RECORD_JOINED);
}

/* Build a 64-bit player code from a GameSpy profile id and the game id: the low
 * word is the profile id, the high word the 7-bit CRC-8 check over { profile id,
 * game id }.  The inverse of IsPlayerCodeValid. */
u64 BuildPlayerCode(s32 profileId, s32 gameId) {
    void BuildCrc8Table(u8 *, s32);
    s32 Crc8Block(u8 *, s32 *, s32);
    u8 buf[0x100];
    s32 in[2];

    in[0] = profileId;
    in[1] = gameId;
    BuildCrc8Table(buf, 7);
    return (u32) profileId | ((u64) (Crc8Block(buf, in, 8) & 0x7f) << 32);
}

/* Whether `code` is a valid player code for the game id held at +0x24 of the
 * profile record `profile`; the check itself is IsPlayerCodeValid. */
s32 IsPlayerCodeValidForGameId(void *profile, u64 code) {
    s32 IsPlayerCodeValid(u64, s32);
    return IsPlayerCodeValid(code, M2C_FIELD(profile, s32 *, 0x24));
}
/* Whether `code` is a valid player code for game id `gameId`: the code's low word
 * must have bit 31 clear and its high word must hold the 7-bit CRC-8 check of the
 * low word and the game id. */
s32 IsPlayerCodeValid(u64 code,s32 gameId) {
void BuildCrc8Table(u8 *,s32);
s32 Crc8Block(u8 *,s32 *,s32);
u8 table[256]; s32 data[2]; s32 check;
if(code & 0x80000000ULL) return 0;
data[0]=(s32)code; data[1]=gameId;
BuildCrc8Table(table,7);
check=Crc8Block(table,data,8)&127;
return (s64)check == (code>>32);
}

#pragma opt_propagation off
/* Return the profile id in the low word of player `code` when the code is valid
 * for `gameId` (see IsPlayerCodeValid), or -1 when it is not. */
s32 GetPlayerCodeId(u64 code, s32 gameId) {
    s32 ok = IsPlayerCodeValid(code, gameId);
    s32 mask = 0;

    if (ok) { mask--; mask = (u32)code & mask; }
    return mask;
}
#pragma opt_propagation reset
/* Format a player code as its 12-digit zero-padded decimal text at `out` (the
 * 64-bit code arrives as its low and high words). */
void FormatPlayerCode(char *out, u32 codeLow, u32 codeHigh) {
    M2C_UNK StringFormatN(M2C_UNK, M2C_UNK, M2C_UNK *, ...);
    extern u8 gFmtPlayerCode[];
    StringFormatN(out, 0xD, gFmtPlayerCode, codeLow, codeHigh);
}

#pragma opt_strength_reduction off
/* Parses the 12 ASCII digits at text[0..11] as a decimal u64, least significant
 * digit first.  Returns 0 if any byte is not a digit. */
u64 ParseFriendCodeDigits(void *text)
{
  s32 digitIndex;
  u64 value = 0;
  u64 placeValue = 1;
  s32 digitChar;
  text = (signed char *) text;
  text = text + (FRIEND_CODE_LENGTH - 1);
  digitIndex = 0;
  do
  {
    digitChar = *(((signed char *) text) - digitIndex);
    if (((digitChar < '0') || (digitChar > '9')) != 0)
    {
      return 0;
    }
    value += ((u64) (digitChar - '0')) * placeValue;
    placeValue *= 10;
    digitIndex++;
  }
  while (digitIndex < FRIEND_CODE_LENGTH);
  return value;
}
#pragma opt_strength_reduction reset
/* Render `value` in base 32 (the 0-9a-v alphabet), least significant digit last:
 * write one digit per BASE32_DIGIT_BITS of `bitCount` from the end of `out`, then
 * terminate the string. */
void Base32Encode(u64 value, s32 bitCount, char *out) {
    extern u8 gBase32Alphabet[];
    char *end;
    s32 digit;
    s32 index;
    s8 *alphabet = (s8 *)gBase32Alphabet;
    s32 length = (bitCount + BASE32_DIGIT_BITS - 1) / BASE32_DIGIT_BITS;

    index = 0;
    if (length > 0) {
        end = out + length;
        end--;
        do {
            digit = alphabet[value & BASE32_DIGIT_MASK];
            *(end - index) = digit;
            value >>= BASE32_DIGIT_BITS;
            index++;
        } while (index < length);
    }
    out[length] = 0;
}

/* Render a NAS player/key record as the text id the server exchanges: the 43-bit
 * player code and the 32-bit check word in base 32, with the four bytes of the
 * key kind in between ("%s%c%c%c%c%s"). */
void FormatNasId(void *record, u32 keyType, void *out) {
u64 GetNasPlayerCode(void *); s32 GetNasRecordCheckWord(void *);
void Base32Encode(u64,s32,char *);
M2C_UNK StringFormatN(M2C_UNK,M2C_UNK,M2C_UNK *,...);
extern M2C_UNK sNasIdFormat;
char code[NAS_ID_TEXT_SIZE]; char check[NAS_ID_TEXT_SIZE];
Base32Encode(GetNasPlayerCode(record),NAS_ID_CODE_BITS,code);
Base32Encode((u64)(u32)GetNasRecordCheckWord(record),NAS_ID_CHECK_BITS,check);
StringFormatN((M2C_UNK)out,NAS_ID_TEXT_SIZE,&sNasIdFormat,code,(keyType>>24)&255,(keyType>>16)&255,(keyType>>8)&255,keyType&255,check);
}

/* Build the 0x40-byte profile-id block: clear it, store its size and the game
 * id, create the NAS login key at +4, mark the key record at +0x10 unresolved
 * and store the CRC32 of the block's first 0x3C bytes at +0x3C. */
void InitProfileIdBlock(void *block, s32 gameId) {
    void MI_CpuFill8(M2C_UNK, M2C_UNK, M2C_UNK);
    void InitNasLoginKey(void *);
    void SetPlayerRecordKind(M2C_UNK, M2C_UNK);
    void BuildCrc32Table(M2C_UNK *, s32);
    s32 Crc32Block(M2C_UNK *, void *, M2C_UNK);
    u32 table[256];

    MI_CpuFill8((M2C_UNK)block, 0, PROFILE_ID_BLOCK_SIZE);
    M2C_FIELD(block, s32 *, 0) = PROFILE_ID_BLOCK_SIZE;
    M2C_FIELD(block, s32 *, 0x1C) = 0;
    M2C_FIELD(block, s32 *, PROFILE_ID_BLOCK_GAME_ID) = gameId;
    InitNasLoginKey((u8 *)block + 4);
    SetPlayerRecordKind((M2C_UNK)((u8 *)block + 0x10), 0);
    BuildCrc32Table((M2C_UNK *)table, 0xEDB88320);
    M2C_FIELD(block, s32 *, 0x3C) = Crc32Block((M2C_UNK *)table, block, 0x3C);
    M2C_FIELD(block, s32 *, 0x20) = (s32)(M2C_FIELD(block, s32 *, 0x20) | 1);
}

