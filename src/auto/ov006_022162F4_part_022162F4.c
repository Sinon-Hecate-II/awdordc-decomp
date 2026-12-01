/* Split from ov006_022162F4.c; original range 0x022162F4–0x0221661C. */
#include "common.h"
#include "ov006_map_transfer.h"
#include "battle_map.h"
#include "map_selection.h"

static inline u16 NegativePanelScroll(s32 value) { return -value; }
#include "ov006_panel.h"

/* Attaches a shared argument to a block of 3D sprite entries in three tables, then draws a 6x2 grid of 24x24 sprites from a sprite list. */
void func_ov006_022162f4(void *arg0) {
    s32 Divide(s32, M2C_UNK);
    s32 Modulo(u8, M2C_UNK);
    M2C_UNK SpriteCellListUpdateTouch(void *);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK UpdateSpriteAnimation(void *);
    M2C_UNK FocusSpriteSlotById(M2C_UNK);
    extern s8 gFriendCodeInput[];
    extern u16 *gKeyState;
    register void *p asm("r6") = arg0;
    s8 var_r4;
    u16 temp_r0;
    u16 temp_r1;
    s8 temp_r0_2;
    s8 temp_r2;
    s8 temp_r2_2;
    s8 temp_r2_3;
    s8 temp_r2_4;
    s8 var_r1;
    s16 temp_r2_5;
    s16 temp_r3;
    s16 temp_r5;
    s32 var_r0;
    s32 var_r0_2;
    s8 *var_r1_2;
    s8 *var_r2;

    UpdateSpriteAnimation(M2C_FIELD(p, void **, 0x48));
    SpriteCellListUpdateTouch(M2C_FIELD(p, void **, 0x40));
    var_r4 = M2C_FIELD(p, s8 *, 0x38);
    temp_r0 = gKeyState[0];
    temp_r1 = gKeyState[1];
    if (temp_r0 & 2) {
        FocusSpriteSlotById(0xC);
        return;
    }
    if (temp_r0 & 0x400) {
        if ((s32) var_r4 > 0) {
            if ((var_r4 == 0xB) && (gFriendCodeInput[var_r4] != 0)) {
                gFriendCodeInput[var_r4] = 0;
            } else {
                temp_r2 = var_r4 - 1;
                if (((s32) temp_r2 >= 0) && ((s32) temp_r2 < 0xC) && ((gFriendCodeInput[temp_r2] != 0) || (((s32) temp_r2 > 0) && (gFriendCodeInput[temp_r2 - 1] != 0)))) {
                    M2C_FIELD(p, s8 *, 0x38) = temp_r2;
                }
                var_r1 = M2C_FIELD(p, s8 *, 0x38);
                if ((s32) var_r1 < 0xB) {
                    var_r2 = gFriendCodeInput + var_r1;
                    do {
                        var_r1 += 1;
                        *var_r2 = (s8) var_r2[1];
                        var_r2 += 1;
                    } while ((s32) var_r1 < 0xB);
                }
                gFriendCodeInput[0xB] = 0;
            }
            PlaySoundEffect(0x1000D);
            return;
        }
        if ((var_r4 == 0) && (gFriendCodeInput[var_r4] != 0)) {
            if ((s32) var_r4 < 0xB) {
                var_r1_2 = gFriendCodeInput + var_r4;
                do {
                    var_r4 += 1;
                    *var_r1_2 = (s8) var_r1_2[1];
                    var_r1_2 += 1;
                } while ((s32) var_r4 < 0xB);
            }
            gFriendCodeInput[0xB] = 0;
            PlaySoundEffect(0x1000D);
            return;
        }
        PlaySoundEffect(0x1001D);
        return;
    }
    if (temp_r0 & 8) {
        FocusSpriteSlotById(0xD);
        return;
    }
    if (temp_r1 & 0x200) {
        temp_r2_2 = var_r4 - 1;
        if (((s32) temp_r2_2 >= 0) && ((s32) temp_r2_2 < 0xC) && ((gFriendCodeInput[temp_r2_2] != 0) || (((s32) temp_r2_2 > 0) && (gFriendCodeInput[temp_r2_2 - 1] != 0)))) {
            M2C_FIELD(p, s8 *, 0x38) = temp_r2_2;
        }
    } else if (temp_r1 & 0x100) {
        temp_r2_3 = var_r4 + 1;
        if (((s32) temp_r2_3 >= 0) && ((s32) temp_r2_3 < 0xC) && ((gFriendCodeInput[temp_r2_3] != 0) || (((s32) temp_r2_3 > 0) && (gFriendCodeInput[temp_r2_3 - 1] != 0)))) {
            M2C_FIELD(p, s8 *, 0x38) = temp_r2_3;
        }
    }
    temp_r0_2 = M2C_FIELD(M2C_FIELD(p, void **, 0x40), s8 *, 0xC);
    if ((s32) temp_r0_2 >= 0) {
        temp_r2_4 = temp_r0_2;
        if (((s32) temp_r2_4 >= 0) && ((s32) temp_r2_4 < 0xC) && ((gFriendCodeInput[temp_r2_4] != 0) || (((s32) temp_r2_4 > 0) && (gFriendCodeInput[temp_r2_4 - 1] != 0)))) {
            M2C_FIELD(p, s8 *, 0x38) = temp_r2_4;
        }
    }
    temp_r5 = (Modulo(M2C_FIELD(p, s8 *, 0x38), 6) * 0x18) + 0x38;
    temp_r3 = M2C_FIELD(p, s16 *, 0x3A);
    temp_r2_5 = (Divide(M2C_FIELD(p, s8 *, 0x38), 6) * 0x18) + 8;
    if ((temp_r3 == -0x8000) && (M2C_FIELD(p, s16 *, 0x3C) == -0x8000)) {
        goto block_57;
    }
    var_r0 = temp_r3 - temp_r5;
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    if (var_r0 <= 1) {
        var_r0_2 = M2C_FIELD(p, s16 *, 0x3C) - temp_r2_5;
        if (var_r0_2 < 0) {
            var_r0_2 = 0 - var_r0_2;
        }
        if (var_r0_2 <= 1) {
block_57:
            M2C_FIELD(p, s16 *, 0x3A) = temp_r5;
            M2C_FIELD(p, s16 *, 0x3C) = temp_r2_5;
        } else {
            goto block_58;
        }
    } else {
block_58:
        M2C_FIELD(p, s16 *, 0x3A) = (s16) ((s32) (temp_r5 + temp_r3 + 1) >> 1);
        M2C_FIELD(p, s16 *, 0x3C) = (s16) ((s32) (temp_r2_5 + M2C_FIELD(p, s16 *, 0x3C) + 1) >> 1);
    }
    if (var_r4 == M2C_FIELD(p, s8 *, 0x38)) {
        return;
    }
    PlaySoundEffect(0x10019);
}

void ShowMapCodeEntryPanel(void *spriteList);

/* Hide the map-code entry panel: hide every sprite slot, clear the panel's
 * sprite grid and clear the sprite-slot focus flag. */
void HideMapCodeEntryPanel(void *panel);

/* Entry thunk: draw the friend-code entry panel (tail-call thunk; the panel
 * object is already in r0). */
void FriendCodeEntry_DrawPanelEntry(void);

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

