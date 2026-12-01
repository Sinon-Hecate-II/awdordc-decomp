/* Split from main_02084304.c; original range 0x02084304–0x020844F8. */
#include "common.h"
#include "ov009_link.h"
#include "battle_map.h"
#include "ov000_ai.h"

typedef struct {u8 pad[0x1e];u8 value;u8 rest[0x6d];} PlayerEntry;
typedef struct {u8 pad[0x67a4];PlayerEntry entries[5];} PlayerTable;
extern void **gCurrentMap;
extern u16 gLinkAiCommandStage;
extern u8 gAiCommand[];
extern u8 gBattleCommand[];
extern u8 data_02156e5c[];

/* Dispatcher of the battle state's replay of another console's battle commands
 * (battle states 14 and 19, main_020D3464.c): idle waits for a command, busy
 * carries one out. */
void UpdateLinkAiCommand(void) {
    void BeginLinkAiCommand(void);
    void RunLinkAiCommand(void);

    switch (gLinkAiCommandStage) {                  /* irregular */
    case AI_COMMAND_STAGE_IDLE:
        BeginLinkAiCommand();
        return;
    case AI_COMMAND_STAGE_BUSY:
        RunLinkAiCommand();
        return;
    }
}

/* True when a battle command record holds a command kind the game knows
 * (AI_COMMAND_KIND 1..0x18). */
s32 IsAiCommandKindValid(u8 *command) {
    u8 kind;

    kind = M2C_FIELD(command, u8 *, AI_COMMAND_KIND);
    if ((kind == 0) || ((u32) kind >= (u32) AI_COMMAND_KIND_LIMIT)) {
        return 0;
    }
    return 1;
}

/* Stage 0 of the battle state's replay of commands broadcast by another console
 * (AI_COMMAND_STAGE_IDLE): take the next command meant for the current player
 * off its queue and start carrying it out.  A CPU player's commands arrive on
 * queue 0, a link player's on the queue of their control kind (3..6 -> 0..3). */
void BeginLinkAiCommand(void) {
    void UpdateLocalPlayerInput(void);
    s32 PopLinkCommand(u8, u8 *);
    s32 IsAiCommandKindValid(u8 *);
    void SetAiCommandPhase(s32);
    void SetAiCommandStep(s32);
    u8 control;
    u8 queue;
    void **map;
    u8 *players;

    UpdateLocalPlayerInput();
    map = gCurrentMap;
    players = (u8 *)*map + MAP_PLAYER_STATES;
    players += M2C_FIELD(*map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE;
    control = M2C_FIELD(players, u8 *, PLAYER_REC_CTRL);
    if (control == PLAYER_CONTROL_CPU) {
        queue = 0;
    } else {
        queue = control - 3;
    }
    if (PopLinkCommand(queue, gAiCommand) != 1) {
        return;
    }
    if (IsAiCommandKindValid(gAiCommand) != 1) {
        return;
    }
    SetAiCommandPhase(AI_COMMAND_PHASE_ACT);
    SetAiCommandStep(0); /* the new phase starts at its first step */
    gLinkAiCommandStage = AI_COMMAND_STAGE_BUSY;
}

/* Stage 1 of the battle state's replay (AI_COMMAND_STAGE_BUSY): step the command
 * popped by BeginLinkAiCommand while the map cursor is idle, and go back to
 * waiting for the next command once the AI picks its next action. */
void RunLinkAiCommand(void) {
    void UpdateLocalPlayerInput(void);
    u8 IsMapCursorIdle(void);
    s32 ProcessAiCommandStep(void);
    u8 GetAiCommandPhase(void);

    UpdateLocalPlayerInput();
    if (!IsMapCursorIdle()) {
        return;
    }
    ProcessAiCommandStep();
    if (GetAiCommandPhase() == AI_COMMAND_PHASE_PICK_ACTION) {
        gLinkAiCommandStage = AI_COMMAND_STAGE_IDLE;
    }
}

/* Let the local player keep working the map cursor and scrolling the view while
 * a link AI command is being replayed.  A CPU player takes no input, so its
 * turn only steps the command. */
void UpdateLocalPlayerInput(void) {
    void func_0207a7a4(s32, s32);
    void UpdateMapCursorInput(void);
    void *map;

    map = *gCurrentMap;
    if (M2C_FIELD((M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE) + map, u8 *, PLAYER_CONTROL_OFF) == PLAYER_CONTROL_CPU) {
        return;
    }
    UpdateMapCursorInput();
    func_0207a7a4(1, 4);
}

/* Pack a cursor path's twelve step bytes (MAP_CURSOR_PATH, one MOVE_DIR code per
 * byte) into the 6-byte command path gCommandPath, two 4-bit codes per byte.  The
 * inverse of UnpackCommandPath. */
void PackCommandPath(u8 *steps, u8 *packed) {
    s32 i = 0, j = 0;
    do {
        packed[i] = ((u32) (steps[j] << 28) >> 24) | (steps[j + 1] & 0xF);
        j += 2;
        i++;
    } while (i < 6);
}

/* Unpack the 6-byte compact command path (two 4-bit MOVE_DIR codes per byte, a
 * 0xF nibble for a missing step) into the map's 12-byte cursor path `dest`. */
void UnpackCommandPath(u8 *packed, u8 *dest) {
    s32 i = 0, j = 0, dir;
    do {
        dir = (packed[i] >> 4) & 0xF;
        if (dir == COMMAND_PATH_NONE) dest[j] = MOVE_DIR_NONE;
        else dest[j] = dir;
        dir = packed[i] & 0xF;
        if (dir == COMMAND_PATH_NONE) dest[j + 1] = MOVE_DIR_NONE;
        else dest[j + 1] = dir;
        i++;
        j += 2;
    } while (i < 6);
}

#pragma opt_common_subs off
void SendTurnEndPacket(void);
#pragma opt_common_subs reset
void SendBattleCommandPacket(s32 a,s32 b,s32 c,s32 d);

/* Which network overlay is loaded, as the link-mode value its callers switch on:
 * NET_OVERLAY_LINK when the single-card link overlay's resource is loaded,
 * NET_OVERLAY_ONLINE when the online one is, else NET_OVERLAY_NONE. */
s32 GetLinkMode(void);

/* Which network overlay is running, as the battle code asks for it: NET_OVERLAY_LINK
 * for the ov009 single-card (Download Play) link once its phase has come up,
 * NET_OVERLAY_ONLINE for the ov010 online (WFC) session once its flag is set, else
 * NET_OVERLAY_NONE.  Each counts only while its overlay resource is loaded. */
s32 GetActiveOverlay(void);

/* True when a network session is currently active: a single-card link once its
 * phase has come up, or an online (WFC) session once its flag is set. */
s32 IsLinkSessionActive(void);

/* Return the active network session's link status level, used to pick the link
 * signal sprite: the Download Play link's status value, or the online (WFC)
 * session's signal grade; 0 when no session is running. */
s32 GetLinkStatusLevel(void);

/* True when the active network session has failed: a single-card link whose
 * phase is LINK_PHASE_ERROR or LINK_PHASE_ABORTED, or an online session with a
 * nonzero network error code. */
s32 IsSessionInError(void);

/* True when the active network session's result has already been dealt with: the
 * link has marked its result flag, or the online session's error has been shown. */
s32 IsSessionResultHandled(void);

#pragma opt_common_subs off
s32 IsWfcLinkActive(void);
#pragma opt_common_subs reset
/* True when the player may soft reset: always outside a network overlay, and
 * inside one only while no WFC connection is up. */
s32 IsSoftResetAllowed(void);

/* Thunk: entry that reports whether a soft reset (and the screen sleep it
 * triggers) is allowed, forwarding to IsSoftResetAllowed. */
s32 IsSoftResetAllowedThunk(void);

/* True when the online (WFC) overlay is running and this console hosted the
 * match through matchmaking, rather than serving or joining one: the local
 * player's record's host state byte (ONLINE_PLAYER_SLOT_HOST) is zero. */
s32 IsOnlineMatchmakingHost(void);

/* True when the local console hosts the active network session: the Download Play
 * link host, or player 0 of the online (WFC) session; 0 when there is no session. */
s32 IsLocalSessionHost(void);

/* True when the local console is a guest (not the host) of the active network
 * session: the Download Play link guest, or a non-zero player of the online (WFC)
 * session; 0 when there is no session. */
s32 IsLocalSessionGuest(void);

/* This console's player index in the active network session: the single-card
 * link's local player index or the online (WFC) session's transport player id;
 * 0 when offline. */
s32 GetLocalPlayerIdForOverlay(void);

/* Bit mask of the players connected to the active network session: the
 * single-card link's connected-player bits, or the online (WFC) session's peer
 * mask; 0 when there is no session. */
s32 GetSessionPlayerMask(void);

/* This console's player slot in the active network session (0 when offline):
 * the single-card link's or the online session's own slot byte. */
s32 GetLocalPlayerSlot(void);

/* Bit mask of the player ids of every connected player: from the link
 * overlay's player slots, or from the online session's player records. */
u16 GetActivePlayerMask(void);

/* Number of players in the active network session: the single-card link's
 * connected-player bit count, or the online (WFC) session's player count; 0 when
 * offline. */
s32 GetSessionPlayerCount(void);

/* Clear the per-player event bits the active network session has raised (a
 * player joining or leaving, for example) so each is only handled once. */
void ClearOverlayEventFlags(void);

/* Per-player event bits raised by the active network session (bit n = the event
 * reported for player n+1, e.g. a player leaving); 0 when offline. */
s32 GetOverlayEventFlags(void);

/* Whether the active network session has raised the event bit of the player at
 * zero-based index `player` (bit 0 is the first player). */
s32 IsOverlayEventSet(s32 player);

/* The player record of `player` in the active network session: the single-card
 * link's player slot, or the online session's player record, or NULL when no
 * session overlay is running. */
s32 GetActivePlayerRecord(s32 player);

/* The rank of player `player` (the index used to load the player's rank icon),
 * read from the link overlay's player slot or, online, from the online player
 * record; -1 when the player is not found. */
s8 GetPlayerRank(M2C_UNK player);

/* The favourite CO/group index of player `player`, read from the link overlay's
 * player slot or, online, from the online player record; -2 when the player is
 * not found. */
s8 GetPlayerFavouriteGroup(M2C_UNK player);

/* The favourite CO/record index of player `player`, read from the link overlay's
 * player slot or, online, from the online player record; -2 when the player is
 * not found. */
s8 GetPlayerFavouriteRecord(M2C_UNK player);

/* Send one link message to every player (recipient mask 0xFFFF): through the
 * single-card link overlay when it is active, or through the online overlay.
 * Arguments are the per-overlay queue helpers' message id, payload pointer and
 * payload size.  Returns the overlay's result, or 0 while neither session runs. */
s32 Link_BroadcastMessage(M2C_UNK message, M2C_UNK payload, M2C_UNK payloadSize);

/* Send one link message to the players named by `recipients` (a bit per player
 * slot): through the single-card link overlay when it is active, or through the
 * online overlay.  Parameter meanings match the per-overlay queue helpers:
 * message id, payload pointer, payload size and recipient mask.  Returns the
 * overlay's result, or 0 while neither session is running. */
s32 Link_SendMessage(M2C_UNK message, M2C_UNK payload, M2C_UNK payloadSize, M2C_UNK recipients);

/* Create the departure object of the network overlay currently running: the
 * single-card link's or the online session's sprite that tears the session down
 * when a match is left. */
void CreateSessionDepartureObject(M2C_UNK owner);

/* Id the online session assigned to this console's player, or -1 when no online
 * (WFC) session is running. */
s32 GetOnlineLocalPlayerId(void);

/* Store the id the online session assigned to this console's player, when an
 * online (WFC) session is running. */
void SetOnlineLocalPlayerId(s32 playerId);

/* Copy the local player's record into `buffer`, which `length` bytes, through
 * whichever network overlay is running: the single-card link's copy or the
 * online session's, or 0 when neither session is up. */
s32 Link_ReceivePacket(M2C_UNK buffer, M2C_UNK length);

/* Hand a buffer of `size` bytes (`src`) to the active network overlay, which
 * stages it as this console's local-player record to be sent to the others. */
void Link_SendPacket(M2C_UNK src, M2C_UNK size);

/* Copy the active network session's player record into `buffer`, through the
 * running overlay's implementation (single-card link or online); returns `buffer`,
 * or 0 when neither session is up. */
s32 ReadActivePlayerRecord(M2C_UNK unused, M2C_UNK buffer, M2C_UNK length);

/* The network record of the connected player `playerId` in the running network
 * session: the single-card link's record or the online session's, or 0 when
 * neither session is up. */
s32 GetNetworkPlayerRecord(M2C_UNK playerId);

/* The network record of the local player (player id 0) in the running session. */
void *GetLocalNetworkPlayerRecord(void);

/* Send what the active network session owes: in a single-card link announce
 * this player, in an online match publish the local player's status.  With no
 * session loaded there is nothing to send. */
void Link_FlushSend(void);

/* Create the link match start-request node tagged with `matchId` and owned by
 * `owner`, dispatching to the active link overlay: local wireless (1) or online
 * Wi-Fi (2). */
s32 Link_CreateStartRequest(M2C_UNK matchId, M2C_UNK owner);

/* Spawn the player-announce sprite under `owner` through whichever network
 * overlay is running (single-card link or online), or return 0 when neither is
 * up. */
s32 SpawnPlayerAnnounce(M2C_UNK owner);

/* Create the match-request node that asks the active link overlay (local
 * wireless or Wi-Fi) to search for a game hosted with `nameCount` names, the
 * given game type and timeout, writing the search's flags and match count into
 * the caller's buffers. */
s32 Link_CreateMatchRequest(M2C_UNK names, M2C_UNK nameCount, M2C_UNK type, M2C_UNK timeout, s32 flags, s32 owner);

/* Install `handler` as the running network overlay's link message handler and
 * return the one it replaced (0 when neither overlay is up). */
s32 Link_SetMessageHandler(M2C_UNK handler);

/* Clear the link command queues, then create the local player's name label for
 * the active link provider: an ov009 label on a single-card link (link mode 1),
 * an ov010 label on a Nintendo WFC session (link mode 2). */
void CreateLocalPlayerNameLabel(M2C_UNK x, M2C_UNK y, M2C_UNK owner);

/* Create the name label shown for the local player during a match, through the
 * running overlay's implementation (the single-card link overlay's or the online
 * overlay's). */
void CreateMatchNameLabel(M2C_UNK x, M2C_UNK y, M2C_UNK owner);

/* Spawn the player-announce refresher sprite under `owner` through whichever
 * network overlay is running (single-card link or online): the sprite's per-frame
 * update re-announces the local player when its published record changed. */
void SpawnPlayerAnnounceRefresher(M2C_UNK owner);

/* Delete the player-announce refresher sprites of whichever network overlay is
 * running: the single-card link's or the online session's. */
void Link_DeleteAnnounceRefreshers(void);

/* One-shot creation callback of the link-status indicator sprite: clear its
 * main-engine flag and the companion byte kept in step with it, so the indicator
 * starts hidden until ShowLinkStatusSpriteOnMainScreen shows it. */
void ClearLinkStatusSpriteEngineFlags(void *sprite);

#pragma optimization_level 3
void func_02085118(void *p);
#pragma optimization_level reset
/* Create the link-status indicator sprite at (x, y) with the given tile and palette.
 * On a Download Play link (link mode 1) the tile is shifted by 0x10 to the variant the
 * sprite sheet uses there.  The link mode (or the shifted tile) is returned. */
s32 CreateLinkStatusSprite(s32 x, s32 y, s32 tile, s32 palette);

/* Create the link status sprite at (x, y) with the default tile and palette. */
void CreateLinkStatusSpriteAt(s32 x, s32 y);

/* Put the small session-status indicator on the sub (top) screen: make the sub
 * 3D sprite engine current, spawn the indicator sprite at the top-right corner
 * and restore the engine that was current. */
void CreateSubScreenLinkIndicator(void);

/* Remove the sub-screen session-status indicator sprite (the one
 * CreateSubScreenLinkIndicator put at the top-right corner). */
void DeleteSubScreenLinkIndicator(void);

