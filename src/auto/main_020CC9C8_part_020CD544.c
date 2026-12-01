/* Split from main_020CC9C8.c; original range 0x020CD544–0x020CD8A8. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"


/* Starts a zoom-in or zoom-out of the map view: picks the new zoom level and
 * the view size it gives, clamps the view scroll so the cursor stays visible,
 * and initialises the transition object (start/end zoom and scroll, 16-frame
 * timer) that Func_020ccbc0 then animates. */
void BeginMapZoom(void *transition);

/* One frame of the map-view zoom animation BeginMapZoom set up: advance the
 * frame counter, ease the zoom level (transition+0x5c..0x60) and the view
 * scroll (transition+0x6c/0x6e = x, +0x70/0x72 = y, from..to) towards their
 * targets and, once the last frame is reached, run the transition's end
 * callback. */
void StepMapZoom(void *transition);

/* Map-cursor dispatch thunk: recompute how the cursor cell is displayed,
 * forwarded to UpdateCursorCellDisplayMode. */
void UpdateCursorCellDisplayModeThunk(void);

/* Spawn the map menu's zoom-control sprite on the default sprite layer. */
void CreateMapMenu(void);

/* Nonzero while the map-view zoom transition is running (an object of the map
 * zoom sprite class exists). */
u8 IsMapZoomRunning(void);

#pragma opt_strength_reduction off
/* Counts the map's destroyed stone/pipe tiles and hidden-terrain cells: with 99
 * or more of them the map's hidden terrain is gone, so it must not be saved. */
s32 CanSaveHiddenTerrainMap(void);
#pragma opt_strength_reduction reset
/* Tell the link peers the battle has ended: post a match start request tagged
 * with the battle-end match id ('GMED'), owned by `owner`. */
void SendBattleEndStartRequest(s32 owner);

/* Once the battle has ended, spawn the battle-end request object under `owner`:
 * its script sends the link start request that tells the peers the battle is
 * over.  Does nothing while the battle is still running. */
void SpawnBattleEndRequest(s32 owner);

/* Battle-results screen entry for results sprite `sprite`: compute the battle's
 * win ratings, record its outcome, then play the sprite's defeat animation when
 * the player lost a campaign battle, its normal one otherwise. */
void ShowBattleResultsScreen(s32 sprite);

/* Creates the battle-finish sequence object: its script holds the map view,
 * runs the map-clear effect, shows the results screen, saves and sends the
 * battle-end request before releasing the hold. */
void CreateBattleFinishSprite(void);

/* Returns a player's battle outcome (BATTLE_RESULT_*): handles the link-battle
 * end conditions from the battle-end state first, otherwise counts the players
 * still active and compares armies to decide win/lose/draw. */
s32 GetPlayerResult(s32 player);

/* A player's battle result as seen against another player: BATTLE_RESULT_NONE
 * unless both players are present, different, and on opposing armies. */
s32 GetPlayerResultAgainst(s32 player, s32 other);

/* Whether the battle is won: a win by any human player decides it; otherwise a
 * human player who lost (a defeat condition was hit) decides it was not won; and
 * failing both, a win by any player still in the battle (an AI, say) counts. */
s32 DidPlayerWin(void);

/* Whether the player's side lost the battle: the battle is not a draw and was
 * not won. */
u8 DidPlayerLose(void);

/* Whether the battle ended in a draw: true as soon as any player 1..4 is
 * present and their battle result is BATTLE_RESULT_DRAW. */
s32 IsBattleDraw(void);

/* The player who won the battle: the map's current player while the battle is
 * still running, otherwise the first human player (then the first present
 * player) whose result is a win; 0 when nobody won. */
s32 GetWinningPlayer(void);

/* Returns the id of the player who lost the battle (0 when nobody did): the
 * current player while the battle is still running, then the first human player
 * and then the first present player whose result is BATTLE_RESULT_LOSE. */
s32 GetLosingPlayer(void);

void func_020cd544(s32);
void StartCampaignFromSlot(s32 a);

/* Starts a battle over the chosen map: reads the map kind, clears the map
 * config's mode bits, sets the map up, and either opens the field or (with no
 * unit data) spawns the placeholder menu object. */
void func_020cd544(s32 mapKind) {
    extern u16 gMapConfig;
    extern M2C_UNK gCampaignMapScreenClass;
    s32 GetSaveType(s32, s32);
    s32 IsUnitAvailable(s32);
    u8 kind;
    EnsureResource4Loaded();
    kind = GetSaveType(0, mapKind);
    gMapConfig &= ~7;
    LoadSaveSlotProgress(mapKind);
    if (IsUnitAvailable(kind)) {
        CreateSavedBattleView(kind);
    } else {
        CreateSpriteFromClass(&gCampaignMapScreenClass, 7);
    }
}

/* Leave the battle and open the campaign-map screen: reset the map config's
 * mode bits to the campaign mode and create the campaign-map scene object. */
void OpenCampaignMapScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gCampaignMapScreenClass;
    extern u16 gMapConfig;

    gMapConfig &= ~MAPCONFIG_MODE_MASK;
    CreateSpriteFromClass(&gCampaignMapScreenClass, 7);
}

/* True unless the options turn battle animations off. */
s32 func_020cd5d8(void) {
    extern M2C_UNK gOptionBits;
    switch ((u32)(M2C_FIELD(&gOptionBits, u16 *, 6) << 20) >> 30) {
    case 0: return 1;
    case 1: return 1;
    default: return 0;
    }
}

/* True while captures may start: always on in free battles, and in a campaign
 * battle only when the current player is human. */
s32 func_020cd614(void) {
    extern M2C_UNK gOptionBits;
    extern s32 *gCurrentMap;
    s32 IsPlayerHuman(s32);
    switch ((u32)(M2C_FIELD(&gOptionBits, u16 *, 6) << 18) >> 30) {
    case 0: return 1;
    case 1:
        if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, 0x52A4))) return 1;
    }
    return 0;
}

/* True while the battle animations run at a fast speed: the two high codes of
 * their 2-bit setting field in the game options count as fast. */
s32 IsFastAnimation(void) {
    extern M2C_UNK gOptionBits;

    switch ((u32)(M2C_FIELD(&gOptionBits, u16 *, GAME_OPTIONS_HALFWORD) << 20) >> 30) {
    case GAME_OPTION_ANIMATION_FASTEST: return 1;
    case GAME_OPTION_ANIMATION_FAST: return 1;
    }
    return 0;
}

/* Whether the battlefield grid overlay is on: bit 14 of the packed game options
 * is clear while the grid is drawn over the terrain. */
u8 IsMapGridEnabled(void) {
    extern M2C_UNK gOptionBits;
    u8 enabled;

    if (((u32) (M2C_FIELD(&gOptionBits, u16 *, GAME_OPTIONS_HALFWORD) << 0x11) >> 0x1F) == 0) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    return enabled;
}

/* Whether the battle uses the campaign's rules: the map's battle-mode bits
 * (the low bits of MAPDATA_RULES) are MAPDATA_MODE_CAMPAIGN, which is 0. */
u8 IsCampaignBattleRules(void) {
    extern M2C_UNK gMapData;
    u8 value;

    if (!(((u32) (M2C_FIELD(&gMapData, u16 *, MAPDATA_RULES) << 0x1D) >> 0x1D) & 0xFF)) {
        value = 1;
    } else {
        value = 0;
    }
    return value;
}

/* Whether the battle is a free-play (non-campaign) battle: the map's rules
 * carry free play in their battle-mode bits. */
u8 IsFreePlayBattleMode(void) {
    extern M2C_UNK gMapData;
    u8 value;

    if ((u8)((u32)(M2C_FIELD(&gMapData, u16 *, MAPDATA_RULES) << 29) >> 29) == MAPDATA_MODE_FREE_PLAY) value = 1;
    else value = 0;
    return value;
}

/* Whether the map configuration is in mode 2, the map editor's mode (the mode
 * bits of the map configuration word, which EnterMapEditorScreen sets to 2). */
u8 IsMapEditorMode(void) {
    extern M2C_UNK gMapData;
    u8 value;

    if ((u8)((u32)(M2C_FIELD(&gMapData, u16 *, MAPDATA_RULES) << 29) >> 29) == MAPDATA_MODE_MAP_EDITOR) value = 1;
    else value = 0;
    return value;
}

#pragma push
#pragma opt_common_subs off
/* Fills a team's cell-sight bitmap with every cell visible when the map has no
 * fog and no snow, and clears it otherwise: the team sees the whole map or
 * nothing. */
void FillTeamSightBitmap(s32 team) {
    extern s32 *gCurrentMap;
    void MI_CpuFill8(s32, s32, s32);
    s32 map = *gCurrentMap;

    if (M2C_FIELD(map, u8 *, MAP_FOG) == 0 && M2C_FIELD(map, u8 *, MAP_WEATHER) != MAP_WEATHER_SNOW) {
        MI_CpuFill8(map + MAP_CELL_BITMAP_TEAM_A + MAP_CELL_BITMAP_SIZE * team, 255, MAP_CELL_BITMAP_SIZE);
    } else {
        MI_CpuFill8(map + MAP_CELL_BITMAP_TEAM_A + MAP_CELL_BITMAP_SIZE * team, 0, MAP_CELL_BITMAP_SIZE);
    }
}
#pragma pop
/* Copy one team's cell-sight bitmap over the other team's: the bitmap of team slot
 * `fromTeam` into the one of slot `toTeam` (the two bitmaps sit back to back at
 * MAP_CELL_BITMAP_TEAM_A = 0x5160), so both teams share the same view. */
void CopyTeamSightBitmap(s32 fromTeam, s32 toTeam) {
 extern s32 *gCurrentMap;
 void MI_CpuCopy8(s32,s32);
 s32 base=*gCurrentMap+0x160;
 s32 size=MAP_CELL_BITMAP_SIZE;
 base=base+0x5000;
 MI_CpuCopy8(size*fromTeam+base,size*toTeam+base);
}

/* How `player` relates to `other`: PLAYER_RELATION_NONE if `other` is not in the
 * battle, ENEMY when the two players' armies (nations) differ, ALLY when they
 * match. */
s32 GetPlayerRelation(s32 player, s32 other) {
    extern s32 *gCurrentMap;
    s32 players;

    if (IsPlayerPresent(other) == 0) {
        return PLAYER_RELATION_NONE;
    }
    players = *gCurrentMap + MAP_PLAYER_STATES;
    if (M2C_FIELD(((player * MAP_PLAYER_STRIDE) + players), u8 *, PLAYER_REC_ARMY) != M2C_FIELD(((other * MAP_PLAYER_STRIDE) + players), u8 *, PLAYER_REC_ARMY)) {
        return PLAYER_RELATION_ENEMY;
    }
    return PLAYER_RELATION_ALLY;
}

/* True when a human player is on the given player's side (any of the other
 * three players is both an ally and human). */
s32 PlayerHasHumanAlly(s32 player) {
 s32 i, v, n;
 n = player + 1;
 i = 1;
 do {
 v = n;
 if (n >= 5) v = n - 4;
 if (GetPlayerRelation(player, (u16)v) == 2 && IsPlayerHuman(v) != 0) return 1;
 i++;
 n++;
 } while(i < 4);
 return 0;
}

