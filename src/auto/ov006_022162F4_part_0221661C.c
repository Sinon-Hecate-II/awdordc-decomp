/* Split from ov006_022162F4.c; original range 0x0221661C–0x022167C4. */
#include "common.h"
#include "ov006_map_transfer.h"
#include "battle_map.h"
#include "map_selection.h"

static inline u16 NegativePanelScroll(s32 value) { return -value; }
#include "ov006_panel.h"

/* Attaches a shared argument to a block of 3D sprite entries in three tables, then draws a 6x2 grid of 24x24 sprites from a sprite list. */
void func_ov006_022162f4(void *arg0);

void ShowMapCodeEntryPanel(void *spriteList) {
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain;
    extern u8 data_ov006_02218340[], data_ov006_0221837c[], data_ov006_02218388[];
    extern u8 data_ov006_02218778[], data_ov006_022187a0[], data_ov006_022187c8[];
    void *AddSpriteSlot(u8, u8, void *, s32);
    void SelectSpriteSlot(s32);
    void SetSpriteSlotFocusFlag(s32);
    void AddSpriteCell(s32, s16, s16, s32, s32, u16, s32);
    void *savedEngine = gCur3DSpriteEngine;
    s32 i, j, k;
    u8 x, y;
    u8 *entry;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    for (entry = data_ov006_02218340, i = 0; i < 10; i++, entry += 6)
        M2C_FIELD(AddSpriteSlot(entry[0], entry[1], data_ov006_02218778, i), void **, 0x10) = spriteList;
    for (entry = data_ov006_0221837c, j = 10; j <= 11; j++, entry += 6)
        M2C_FIELD(AddSpriteSlot(entry[0], entry[1], data_ov006_022187a0, j), void **, 0x10) = spriteList;
    for (entry = data_ov006_02218388, k = 12; k <= 13; k++, entry += 6)
        M2C_FIELD(AddSpriteSlot(entry[0], entry[1], data_ov006_022187c8, k), void **, 0x10) = spriteList;
    gCur3DSpriteEngine = savedEngine;
    SelectSpriteSlot(4);
    SetSpriteSlotFocusFlag(0);
    for (y = 0; y < 2; y++)
        for (x = 0; x < 6; x++)
            AddSpriteCell(M2C_FIELD(spriteList, s32 *, 0x40), (s16)(x * 24 + 56), (s16)(y * 24 + 8), 24, 24, (u16)(x + y * 6), 14);
}

/* Hide the map-code entry panel: hide every sprite slot, clear the panel's
 * sprite grid and clear the sprite-slot focus flag. */
void HideMapCodeEntryPanel(void *panel) {
    M2C_UNK SpriteCellListClear(s32);
    M2C_UNK ClearSpriteSlotFocusFlag();
    M2C_UNK HideAllSpriteSlots();
    HideAllSpriteSlots();
    SpriteCellListClear(M2C_FIELD(panel, s32 *, MAP_CODE_PANEL_GRID));
    ClearSpriteSlotFocusFlag();
}

/* Entry thunk: draw the friend-code entry panel (tail-call thunk; the panel
 * object is already in r0). */
void FriendCodeEntry_DrawPanelEntry(void) {
    M2C_UNK FriendCodeEntry_DrawPanel();
    FriendCodeEntry_DrawPanel();
}

#pragma push
#pragma scheduling off
void func_ov006_022167c4(void *arg0);
#pragma pop
/* Entry thunk: build the map-code entry panel's sprites (tail-call thunk; the
 * panel object is already in r0). */
void ShowMapCodeEntryPanelEntry(void);

/* Entry thunk: hide the map-code entry panel (tail-call thunk; the panel object
 * is already in r0). */
void HideMapCodeEntryPanelEntry(void);

/* Frame step of the map-code entry panel: advance its reveal tween and, once the
 * tween has reached its end, resume the panel sprite's animation. */
void UpdateMapCodeEntryPanel(void *panel);

/* Class-script action of the ov006 map-code entry panel: forward to the panel
 * object's virtual per-frame update/input method at the base class's vtable
 * slot 8 (gMapCodeEntryPanelVTable+8 is the code-entry input handler). */
void Ov006_MapCodeEntryPanel_CallUpdate(void **panel);

/* Reset the sprite-slot manager's scroll offset to the origin. */
void ResetSpriteSlotScroll(void);

/* Creates and fully initializes a map/UI cursor object from the overlay's object pool,
   attaching its sprite, panel and tile-selection children. */
void CreateMapCodeEntryPanel(s32 selectedUnit);

/* The map-code entry panel's vtable free method: reset the vtable, free its grid
 * child and the glyph heap block the grid owns, destroy its sub-panel, free its
 * sprite and then free the panel itself. */
void *FreeMapCodeEntryPanel(void *panel);

/* The map-code entry panel's destroy method: reset its vtable, free its grid child
 * and the glyph heap block the grid owns, destroy its sub-panel and free its
 * sprite child, then hand the panel back (FreeMapCodeEntryPanel also frees the
 * panel itself). */
void *DestroyMapCodeEntryPanel(void *panel);

/* True when value lies within the inclusive range [min, max]. */
u8 IsValueInRange(s32 value, s32 min, s32 max);

/* Whether this console hosts an active link session (a session is running and
 * the local side is its host, not a guest); the map-record exchange of the
 * transfer panel sends on the host and receives on the guests. */
u8 IsLinkSessionHost(void);

/* Whether the link map-transfer panel is showing transfer step 1. */
u8 IsMapTransferPanelStep1(void);

/* Whether the link map-transfer panel is showing transfer step 2. */
u8 IsMapTransferPanelStep2(void);

/* Whether the link map-transfer panel is showing transfer step 3. */
u8 IsMapTransferPanelStep3(void);

/* Whether the link map-transfer panel is showing transfer step 4. */
u8 IsMapTransferPanelStep4(void);

/* True when the battle map in play is a custom map (id in the custom range). */
void Ov006_IsCurrentMapCustom(void);

/* Rebuild the campaign map headers, clear the other players' pages in the
 * transfer panel, copy the fresh header page into the local player's slot and
 * start the link exchange that gathers every player's page. */
void SyncLinkCampaignMapPages(void *panel);

/* Syncs the battle map chosen in a link/online session among the players: the map
 * id (gCurrentMap+0x5142, MAP_ID) is split into 4 blocks of 0x32 ids, one per
 * player.  When the current id belongs to this player (setup+0x4c is the local
 * player id) its map record is loaded and sent to the others; the other players
 * receive it instead. */
void SyncLinkBattleMap(void *setup);

/* Exchange the shared map settings with the other linked players when a battle
 * starts: the session host (local player 0, at setup+0x4C) sends its 16 bytes of
 * settings to them, while every other player receives the host's settings. */
void SyncLinkMapSettings(void *setup);

/* Start a linked battle: load the battle map its map settings select and, when the
 * local player is not slot 0 (a guest), apply the received map settings. */
void LoadLinkBattleMap(void *setup);

/* Start exchanging the transfer panel's five-map record list with the other linked
 * players: the session host sends its own list, while the guests receive the
 * others' lists into their downloaded-map list. */
void StartMapRecordExchange(void *panel);

/* Second half of the transfer panel's map-record exchange: the session host
 * receives the other players' five-map record list into its downloaded-map list,
 * while a guest sends its own list to the host. */
void CompleteMapRecordExchange(void *panel);

/* Intentionally empty ov006 map-transfer stub: no vtable in the unit points at
 * it and nothing in this build calls it. */
void Ov006_MapTransferNoOp(void);

/* The map-transfer panel that is up: the sprite of
 * gMapTransferPanelStateClass, or NULL when the transfer screen has none. */
void *GetMapTransferPanelState(void);

/* Creates the map-transfer panel at transfer step 1: records the local player
 * and the ready-player mask, and links each ready player's page of campaign map
 * headers. */
void CreateMapTransferPanelStep1(M2C_UNK owner);

/* Create the map-transfer panel of the link map-confirm screen at transfer step 2,
 * attached to `owner`: it points at the campaign map header pages of the players
 * that are ready, and starts without any received-record buffer chosen yet. */
void CreateMapTransferPanelStep2(M2C_UNK owner);

