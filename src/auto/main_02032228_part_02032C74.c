/* Split from main_02032228.c; original range 0x02032C74–0x02032D84. */
#include "common.h"
#include "wfc.h"

typedef struct { u32 words[3]; } Unk032Record;

/* Fill the 12-byte NAS login key record: the local WFC profile's 64-bit id (its
 * first id, or the second when the first is unset) and a check word derived from
 * console entropy, marked as a kind-1 record. */
void InitNasLoginKey(void *record);

/* True when a NAS player record's code is this console's own: its friend code
 * when the local WFC profile has one, otherwise its generated profile code. */
s32 IsLocalPlayerCode(void *record);

/* True when the record at `record` is a NAS key record: InitNasLoginKey marks a
 * fresh key with PLAYER_RECORD_KIND_UNRESOLVED until it is looked up. */
s32 IsNasKeyRecord(s32 record);

/* True when a profile-id block's NAS player key record is unresolved (not yet
 * looked up). */
s32 HasNasKeyRecord(s32 block);

/* True when the player record `record` holds a player (its kind field is not
 * PLAYER_RECORD_KIND_EMPTY). */
s32 IsPlayerRecordPresent(void *record);

/* Tail-call alias for IsPlayerRecordPresent, returning its result. */
s32 IsPlayerRecordPresentThunk(void *record);

/* Tail-call alias for InitProfileIdBlock, forwarding block and game id. */
void InitProfileIdBlockThunk(void *block, s32 gameId);

/* True when the stored CRC32 at the end of the profile-id block (+0x3C) matches
 * the CRC32 of the block's first PROFILE_ID_BLOCK_CRC bytes. */
s32 VerifyProfileIdBlockCrc(void *block);

/* True when a profile-id block holds a kind-1 NAS key record whose profile id has
 * been resolved to a positive GameSpy profile id. */
s32 HasResolvedNasProfileKey(void *block);

/* True when the profile record `record` has no player code yet, or its player
 * code (at +0x10) is this console's friend code; false when it belongs to
 * another console or this one has no friend code. */
s32 IsLocalProfileRecord(void *record);

/* Store the NAS player key of a just-verified login in the profile-id block,
 * with the GameSpy profile id it resolved to, then mark the block's key as set
 * and refresh its CRC32. */
void SetNasProfileKey(void *block, Unk032Record *key, s32 profileId);

/* Veneer forwarding to IsNasProfileKeySet: report whether the NAS player key of
 * profile-id block `block` is marked set. */
s32 IsNasProfileKeySetVeneer(void *block);

/* True when the profile-id block `block` has a NAS player key stored in it
 * (PROFILE_ID_BLOCK_KEY_SET bit 0). */
s32 IsNasProfileKeySet(void *block);

/* Tail-call alias for ClearNasProfileKey: clear the profile-id block's NAS key. */
s32 ClearNasProfileKeyVeneer(void *block);

/* Mark the profile-id block's NAS key as unset and refresh the block's CRC32. */
s32 ClearNasProfileKey(void *block);

/* The player code stored in `record`, or 0 when the record is not a code
 * record (an empty, unresolved or profile-id record holds no code). */
u64 GetPlayerRecordCode(void *record);

/* Resolve the GameSpy profile id behind a match player record: -1 while the
 * record's profile is still unresolved, 0 when it has no player or its player
 * code does not check out against the local game id, otherwise the profile id. */
s32 GetPlayerRecordId(void *localInfo,void *record);

/* Build the player code of a profile-id block: zero while the block holds no
 * resolved GameSpy profile id, otherwise the code the block's profile id and game
 * id make up. */
u64 BuildProfilePlayerCode(void *block);

/* Initialise a player record that holds the given 64-bit player code (its low
 * and high words) and mark it as a code record. */
void InitPlayerCodeRecord(void *record, s32 codeLow, s32 codeHigh);

/* Copy the local player's 12-byte identity record out of the profile-id block
 * `block`: once the block's +0x10 key has been resolved to a profile id, build a
 * profile record from that id, otherwise copy the block's NAS login key. */
void GetLocalPlayerRecord(void *block,Unk032Record *out);

/* Fill a 12-byte player record with the given GameSpy profile id, marked as a
 * profile record (PLAYER_RECORD_KIND_PROFILE). */
void AssignPlayerRecordId(void *record, s32 profileId);

/* Render the NAS id text of the player record `record` into `out`, salted with
 * the game id of the local profile-id block `profile`. */
void FormatPlayerNasId(void *profile,s32 record,s32 out);

/* Compares two NAS session/profile records (Unk032Record).  Records of
 * different kinds never match; keyed records compare their whole key, joined
 * records their profile id, and gpi records their encoded gpi user id. */
s32 PlayerRecordsEqual(void *a,void *b);

/* Fill a 33-byte text buffer with the id of the player record `record` of the
 * match session `session`: a record whose profile is still unresolved has no text,
 * a player code is written as the two words of its text, and a known profile is
 * formatted together with the session's local profile id.  A record of a player
 * who already joined the match is only marked as joined. */
s32 FormatPlayerRecordId(s32 session, s32 record);

/* Format the player-id text of the profile-id block's two 12-byte player
 * records: its NAS login key at PROFILE_ID_BLOCK_LOGIN_KEY and its NAS player key
 * at PROFILE_ID_BLOCK_KEY, salted with the block's game id. */
void FormatProfilePlayerIds(void *block);

/* Point the NAS client at a server URL string (the test, dev or production
 * NAS host; see NAS_SERVER_*). */
void SetNasServerUrl(const char *url);

/* Create the NAS client's connection block for a login request. Fails with 2 if
 * a connection is already open or its allocation fails; otherwise allocates and
 * zeroes NAS_CONNECTION_SIZE bytes with the request's allocator, remembers the
 * network handle, copies the request descriptor in, resets the status block to
 * NAS_STATUS_IDLE, runs the first connect step (its result goes to
 * NAS_CONN_RESULT) and spawns the task that drives the rest. */
s32 CreateNasConnection(NasRequest *request,s32 handle);

/* Starts the task that drives a NAS connection: resets the connection's mutex and
 * abort flag, and unless the previous task is still running, creates the task
 * that runs NasConnectTask on the connection block's stack and wakes it. */
void NasStartTask(void);

/* Ask a running NAS connection to stop: set its abort flag under the connection
 * mutex, abort the HTTP client it is using, and wait for its task to finish. */
void NasAbort(void);

/* Tear down the open NAS connection: clean up the HTTP client it runs on,
 * release the connection block with the request's free function, and clear
 * the slot. Does nothing when no connection is open. */
void FreeNasConnection(void);

/* Wait for the running NAS connection's task to finish: do nothing when no task
 * has been created, otherwise join its thread. */
void Nas_JoinTask(void);

/* NAS connection outcome: NAS_CONN_RESULT_NO_CONNECTION while no connection
 * block exists, otherwise the result code the connection task last published,
 * read under the mutex that guards it. */
s32 Nas_GetConnectionResult(void);

/* Copies the NAS connection's result block (its head word is the NAS result
 * status) out to `result`, or zeroes it when no connection is open, and
 * normalizes that head word: a word outside the NAS status range becomes
 * NAS_STATUS_UNKNOWN, and a failure code is handed back negated. */
void Nas_GetResult(void *result);

#pragma optimization_level 2
s32 NasConnect(s32 arg0){
extern M2C_UNK gNasServer,data_020fb35c,gNasConnection,data_0213d120,gSocketManager;
s32 StringCompare(void *,void *);s32 HttpClientInit(void *,void *);void GetWfcProfile(void *);s32 func_020334d8(void *,void *,void *);s32 HttpAppendConnectionHeaders(void *);s32 GetThreadPriority(s32);void HttpClientStartTask(void *,s32);
if(StringCompare(M2C_FIELD(&gNasServer,void **,0),&data_020fb35c))M2C_FIELD(&gNasServer,s32 *,20)=1;
{ void *p=M2C_FIELD(&gNasConnection,void **,8);
M2C_FIELD(&gNasServer,s32 *,12)=M2C_FIELD(p,s32 *,0x120c);
M2C_FIELD(&gNasServer,s32 *,16)=M2C_FIELD(p,s32 *,0x1210);
if(HttpClientInit(M2C_FIELD(p,void **,0x1314),(const void *)&gNasServer))return 4;
}
if(arg0==1)GetWfcProfile(&data_0213d120);
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),s32 *,0x1004)=func_020334d8(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),(u8 *)M2C_FIELD(&gNasConnection,void **,8)+0x1200,(u8 *)M2C_FIELD(&gNasConnection,void **,8)+0x11cc);
if(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),s32 *,0x1004))return 4;
if(HttpAppendConnectionHeaders(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314)))return 4;
HttpClientStartTask(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),GetThreadPriority(M2C_FIELD(&gSocketManager,s32 *,4))-1);
return 0;
}
#pragma optimization_level reset
/* Task body for the Nintendo WFC authentication server (NAS) connection: drive the
   HTTP connect step, wait up to 5 s for it, then close and retry until the server
   answers or the retry budget is spent. */
void NasConnectTask(void);

/* One step of the Nintendo WFC authentication server (NAS) HTTP request: depending on the
 * session state (0x4e00 + the NAS status code) it builds/sends the request or allocates the
 * receive buffer, returning the next step status to NasConnectTask. */
s32 Nas_UpdateRequest(void);

