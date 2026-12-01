/* Split from ov006_022162F4.c; original range 0x02216BAC–0x022172B0. */
#include "common.h"
#include "ov006_map_transfer.h"
#include "battle_map.h"
#include "map_selection.h"

static inline u16 NegativePanelScroll(s32 value) { return -value; }
#include "ov006_panel.h"

/* Attaches a shared argument to a block of 3D sprite entries in three tables, then draws a 6x2 grid of 24x24 sprites from a sprite list. */
void func_ov006_022162f4(void *arg0);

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
void ShowMapCodeEntryPanelEntry(void) {
    void ShowMapCodeEntryPanel();
    ShowMapCodeEntryPanel();
}

/* Entry thunk: hide the map-code entry panel (tail-call thunk; the panel object
 * is already in r0). */
void HideMapCodeEntryPanelEntry(void) {
    void HideMapCodeEntryPanel();
    HideMapCodeEntryPanel();
}

/* Frame step of the map-code entry panel: advance its reveal tween and, once the
 * tween has reached its end, resume the panel sprite's animation. */
void UpdateMapCodeEntryPanel(void *panel) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK UpdateSpriteAnimation(void *);
    SpriteTween *tween = M2C_FIELD(panel, SpriteTween **, MAP_CODE_PANEL_SPRITE);
    u8 finished = M2C_FIELD(tween, u16 *, 2) == M2C_FIELD(tween, s16 *, 0xC);
    if (finished) {
        Sprite_ResumeAnimation(panel);
        return;
    }
    UpdateSpriteAnimation(tween);
}

/* Class-script action of the ov006 map-code entry panel: forward to the panel
 * object's virtual per-frame update/input method at the base class's vtable
 * slot 8 (gMapCodeEntryPanelVTable+8 is the code-entry input handler). */
void Ov006_MapCodeEntryPanel_CallUpdate(void **panel) {
    M2C_FIELD(*panel, void (**)(void *), 8)(panel);
}

/* Reset the sprite-slot manager's scroll offset to the origin. */
void ResetSpriteSlotScroll(void) {
    M2C_UNK SetSpriteSlotScroll(M2C_UNK, M2C_UNK);
    SetSpriteSlotScroll(0, 0);
}

/* Creates and fully initializes a map/UI cursor object from the overlay's object pool,
   attaching its sprite, panel and tile-selection children. */
void CreateMapCodeEntryPanel(s32 selectedUnit) {
    void *CreateSpriteObject(void *, s32);
    void MI_CpuFill8(void *, s32, u32);
    void *MemAlloc(u32);
    void *HeapAllocBlock(u32);
    extern M2C_UNK gHeapObjectVTable, data_ov006_022187f0, gMapCodeEntryPanelVTable;
    void *obj, *child;

    obj = ((void *(*)(void *)) CreateSpriteObject)(&data_ov006_022187f0);
    if (obj == NULL) {
        return;
    }
    M2C_FIELD(obj, void **, 0) = &gMapCodeEntryPanelVTable;
    M2C_FIELD(obj, s32 *, 0x34) = selectedUnit;
    M2C_FIELD(obj, u8 *, 0x38) = 0;
    M2C_FIELD(obj, s16 *, 0x3a) = -0x8000;
    M2C_FIELD(obj, s16 *, 0x3c) = -0x8000;
    child = MemAlloc(0x24);
    if (child != NULL) {
        M2C_FIELD(child, u16 *, 0x10) = 0xc;
        M2C_FIELD(child, u8 *, 0x12) = 0;
        M2C_FIELD(child, s32 *, 0) = 0;
        M2C_FIELD(child, s32 *, 4) = 0;
        M2C_FIELD(child, s8 *, 8) = -1;
        M2C_FIELD(child, s8 *, 9) = -1;
        M2C_FIELD(child, s8 *, 0xa) = -1;
        M2C_FIELD(child, s8 *, 0xb) = -1;
        M2C_FIELD(child, u8 *, 0xd) = 0xff;
        M2C_FIELD(child, s8 *, 0xc) = -1;
        M2C_FIELD(child, u8 *, 0xe) = 0;
        M2C_FIELD(child, u8 *, 0xf) = 0xff;
        M2C_FIELD(child, void **, 0x14) = HeapAllocBlock(0x90);
        MI_CpuFill8(M2C_FIELD(child, void **, 0x14), 0, 0x90);
    }
    M2C_FIELD(obj, void **, 0x40) = child;
    child = MemAlloc(0x2c);
    if (child != NULL) {
        M2C_FIELD(child, void **, 0) = &gHeapObjectVTable;
        M2C_FIELD(child, u8 *, 4) = 0;
        M2C_FIELD(child, u16 *, 0x12) = 0;
        M2C_FIELD(child, u8 *, 0x14) = 8;
        M2C_FIELD(child, u8 *, 0x15) = 8;
        M2C_FIELD(child, u8 *, 0x16) = 1;
        M2C_FIELD(child, u8 *, 0x17) = 8;
        M2C_FIELD(child, u8 *, 0x18) = 8;
        M2C_FIELD(child, Ov006C24Flags *, 0x20).active = 0;
        M2C_FIELD(child, Ov006C24Flags *, 0x20).mode = 0;
        M2C_FIELD(child, Ov006C24Flags *, 0x20).kind = 2;
        M2C_FIELD(child, u8 *, 0x21) = 0;
        M2C_FIELD(child, s32 *, 0x24) = 0;
        M2C_FIELD(child, u8 *, 0x28) &= ~0xe0;
        M2C_FIELD(child, u8 *, 0x29) = 0;
    }
    M2C_FIELD(obj, void **, 0x44) = child;
    child = MemAlloc(0x12);
    if (child != NULL) {
        M2C_FIELD(child, u8 *, 0) = 4;
        M2C_FIELD(child, u8 *, 1) = 0;
        M2C_FIELD(child, u16 *, 2) = 0;
        M2C_FIELD(child, u16 *, 4) = 0;
        M2C_FIELD(child, u16 *, 6) = 1;
        M2C_FIELD(child, u16 *, 8) = 0;
        M2C_FIELD(child, u16 *, 0xa) = 1;
        M2C_FIELD(child, u16 *, 0xc) = 1;
        M2C_FIELD(child, u16 *, 0xe) = 0;
        M2C_FIELD(child, u16 *, 0x10) = 0;
        M2C_FIELD(child, u16 *, 2) = M2C_FIELD(child, u16 *, 4);
    }
    M2C_FIELD(obj, void **, 0x48) = child;
}

/* The map-code entry panel's vtable free method: reset the vtable, free its grid
 * child and the glyph heap block the grid owns, destroy its sub-panel, free its
 * sprite and then free the panel itself. */
void *FreeMapCodeEntryPanel(void *panel) {
    M2C_UNK MemFree(void *);
    M2C_UNK HeapFreeBlock(s32);
    extern M2C_UNK gMapCodeEntryPanelVTable;
    void *child;
    void *sub;

    M2C_FIELD(panel, void **, 0) = &gMapCodeEntryPanelVTable;
    child = M2C_FIELD(panel, void **, MAP_CODE_PANEL_GRID);
    if (child != NULL) {
        HeapFreeBlock(M2C_FIELD(child, s32 *, 0x14));
        MemFree(child);
    }
    sub = M2C_FIELD(panel, void **, MAP_CODE_PANEL_SUBPANEL);
    if (sub != NULL) {
        M2C_FIELD(M2C_FIELD(sub, void **, 0), void (**)(void *), 4)(sub);
    }
    sub = M2C_FIELD(panel, void **, MAP_CODE_PANEL_SPRITE);
    if (sub != NULL) MemFree(sub);
    MemFree(panel);
    return panel;
}

/* The map-code entry panel's destroy method: reset its vtable, free its grid child
 * and the glyph heap block the grid owns, destroy its sub-panel and free its
 * sprite child, then hand the panel back (FreeMapCodeEntryPanel also frees the
 * panel itself). */
void *DestroyMapCodeEntryPanel(void *panel) {
    M2C_UNK MemFree(void *);
    M2C_UNK HeapFreeBlock(s32);
    extern M2C_UNK gMapCodeEntryPanelVTable;
    void *child;
    void *sub;

    M2C_FIELD(panel, void **, 0) = &gMapCodeEntryPanelVTable;
    child = M2C_FIELD(panel, void **, MAP_CODE_PANEL_GRID);
    if (child != NULL) {
        HeapFreeBlock(M2C_FIELD(child, s32 *, 0x14));
        MemFree(child);
    }
    sub = M2C_FIELD(panel, void **, MAP_CODE_PANEL_SUBPANEL);
    if (sub != NULL) {
        M2C_FIELD(M2C_FIELD(sub, void **, 0), void (**)(void *), 4)(sub);
    }
    sub = M2C_FIELD(panel, void **, MAP_CODE_PANEL_SPRITE);
    if (sub != NULL) MemFree(sub);

    return panel;
}

/* True when value lies within the inclusive range [min, max]. */
u8 IsValueInRange(s32 value, s32 min, s32 max) {
    s32 inRange;

    if ((min <= value) && (value <= max)) inRange = 1;
    else inRange = 0;
    return inRange;
}

/* Whether this console hosts an active link session (a session is running and
 * the local side is its host, not a guest); the map-record exchange of the
 * transfer panel sends on the host and receives on the guests. */
u8 IsLinkSessionHost(void) {
    s32 IsLinkSessionActive();
    s32 IsLocalSessionHost();
    s32 result;

    if (IsLinkSessionActive() && IsLocalSessionHost()) result = 1;
    else result = 0;
    return result;
}

/* Whether the link map-transfer panel is showing transfer step 1. */
u8 IsMapTransferPanelStep1(void) {
    void *GetMapTransferPanelState(void);
    return M2C_FIELD(GetMapTransferPanelState(), u8 *, MAP_TRANSFER_PANEL_STEP) == 1;
}

/* Whether the link map-transfer panel is showing transfer step 2. */
u8 IsMapTransferPanelStep2(void) {
    void *GetMapTransferPanelState(void);
    return M2C_FIELD(GetMapTransferPanelState(), u8 *, MAP_TRANSFER_PANEL_STEP) == 2;
}

/* Whether the link map-transfer panel is showing transfer step 3. */
u8 IsMapTransferPanelStep3(void) {
    void *GetMapTransferPanelState(void);
    return M2C_FIELD(GetMapTransferPanelState(), u8 *, MAP_TRANSFER_PANEL_STEP) == 3;
}

/* Whether the link map-transfer panel is showing transfer step 4. */
u8 IsMapTransferPanelStep4(void) {
    void *GetMapTransferPanelState(void);
    return M2C_FIELD(GetMapTransferPanelState(), u8 *, MAP_TRANSFER_PANEL_STEP) == 4;
}

/* True when the battle map in play is a custom map (id in the custom range). */
void Ov006_IsCurrentMapCustom(void) {
    u8 IsValueInRange(s32, s32, s32);
    extern void **gCurrentMap;
    IsValueInRange(M2C_FIELD(*gCurrentMap, s16 *, MAP_ID), MAP_CUSTOM_FIRST, MAP_CUSTOM_LINK_END);
}

/* Rebuild the campaign map headers, clear the other players' pages in the
 * transfer panel, copy the fresh header page into the local player's slot and
 * start the link exchange that gathers every player's page. */
void SyncLinkCampaignMapPages(void *panel) {
    M2C_UNK MI_CpuFill32(M2C_UNK, s32, s32);
    M2C_UNK MI_CpuCopy32(s32, s32, s32);
    M2C_UNK CreateLinkPlayerDataListener(void *, s32, s32, void *);
    M2C_UNK LoadCampaignMapHeaders();
    s32 pageBase;
    u8 local;

    LoadCampaignMapHeaders();
    MI_CpuFill32(0, M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_PAGE0) + 0x1068, 0x3138);
    local = M2C_FIELD(panel, u8 *, MAP_TRANSFER_PANEL_LOCAL);
    if (local) {
        pageBase = M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_PAGE0);
        MI_CpuCopy32(pageBase, (s32)((s32 (*)[21])pageBase + local * 0x32), 0x1068);
    }
    CreateLinkPlayerDataListener((void *)((u8 *)panel + MAP_TRANSFER_PANEL_PAGES), M2C_FIELD((u8 *)panel + M2C_FIELD(panel, u8 *, MAP_TRANSFER_PANEL_LOCAL) * 4, s32 *, MAP_TRANSFER_PANEL_PAGES), 0x1068, panel);
}

/* Syncs the battle map chosen in a link/online session among the players: the map
 * id (gCurrentMap+0x5142, MAP_ID) is split into 4 blocks of 0x32 ids, one per
 * player.  When the current id belongs to this player (setup+0x4c is the local
 * player id) its map record is loaded and sent to the others; the other players
 * receive it instead. */
void SyncLinkBattleMap(void *setup) {
extern void **gCurrentMap;
s32 Divide(s32,s32);
s32 GetMapRecordBuffer();
M2C_UNK LoadMapRecord(u16,s32);
s32 GetSaveRecordBuffer();
M2C_UNK CreateLinkBlockSender(s32,s32,void *);
M2C_UNK CreateLinkBlockReceiver(s32,s32,void *);
u16 mapId=M2C_FIELD(*gCurrentMap,u16 *,0x5142);
u16 slot=Divide(mapId-0xe1,0x32);
if(!IsValueInRange((s16)mapId,0xe1,0x1a9)) return;
if(M2C_FIELD(setup,u8 *,0x4c)==slot) {
LoadMapRecord((u16)(mapId-slot*0x32),GetMapRecordBuffer());
CreateLinkBlockSender(GetSaveRecordBuffer(),0x6f8,setup);
return;
}
CreateLinkBlockReceiver(GetSaveRecordBuffer(),0x6f8,setup);
}

/* Exchange the shared map settings with the other linked players when a battle
 * starts: the session host (local player 0, at setup+0x4C) sends its 16 bytes of
 * settings to them, while every other player receives the host's settings. */
void SyncLinkMapSettings(void *setup) {
    void *GetMapSettings();
    M2C_UNK CreateLinkBlockSender(s32, s32, void *);
    M2C_UNK CreateLinkBlockReceiver(s32, s32, void *);

    if (M2C_FIELD(setup, u8 *, 0x4c) == 0) {
        CreateLinkBlockSender((s32)GetMapSettings(), 0x10, setup);
        return;
    }
    CreateLinkBlockReceiver((s32)GetMapSettings(), 0x10, setup);
}

/* Start a linked battle: load the battle map its map settings select and, when the
 * local player is not slot 0 (a guest), apply the received map settings. */
void LoadLinkBattleMap(void *setup) {
    M2C_UNK MapSettings_Apply(M2C_UNK);
    M2C_UNK LoadBattleMap(u32);
    LoadBattleMap((u32) (((MapSettings *) GetMapSettings())->rules << 0x14) >> 0x15);
    if (M2C_FIELD(setup, u8 *, 0x4C) == 0) {
        return;
    }
    MapSettings_Apply(0);
}

/* Start exchanging the transfer panel's five-map record list with the other linked
 * players: the session host sends its own list, while the guests receive the
 * others' lists into their downloaded-map list. */
void StartMapRecordExchange(void *panel) {
    M2C_UNK CreateLinkBlockSender(s32, s32, void *);
    M2C_UNK CreateLinkBlockReceiver(s32, s32, void *);
    u8 IsLinkSessionHost();
    if (IsLinkSessionHost() != 0) {
        CreateLinkBlockSender(M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_RECORDS), MAP_RECORD_LIST_SIZE, panel);
        return;
    }
    CreateLinkBlockReceiver(M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_CHOSEN), MAP_RECORD_LIST_SIZE, panel);
}

/* Second half of the transfer panel's map-record exchange: the session host
 * receives the other players' five-map record list into its downloaded-map list,
 * while a guest sends its own list to the host. */
void CompleteMapRecordExchange(void *panel) {
    if (IsLinkSessionHost() != 0) {
        CreateLinkBlockReceiver(M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_CHOSEN), MAP_RECORD_LIST_SIZE, panel);
        return;
    }
    CreateLinkBlockSender(M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_RECORDS), MAP_RECORD_LIST_SIZE, panel);
}

/* Intentionally empty ov006 map-transfer stub: no vtable in the unit points at
 * it and nothing in this build calls it. */
void Ov006_MapTransferNoOp(void) {

}

/* The map-transfer panel that is up: the sprite of
 * gMapTransferPanelStateClass, or NULL when the transfer screen has none. */
void *GetMapTransferPanelState(void) {
    void *FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gMapTransferPanelStateClass;
    return FindObjectByClass(&gMapTransferPanelStateClass);
}

/* Creates the map-transfer panel at transfer step 1: records the local player
 * and the ready-player mask, and links each ready player's page of campaign map
 * headers. */
void CreateMapTransferPanelStep1(M2C_UNK owner) {
s8 GetLocalPlayerIdForOverlay(); u8 GetSessionPlayerMask(); s32 GetCampaignMapHeader(M2C_UNK);
void *CreateSpriteObject(void *,M2C_UNK);
extern M2C_UNK gMapTransferPanelVtable,gMapTransferPanelStateClass;
u8 i; void *panel=CreateSpriteObject(&gMapTransferPanelStateClass,owner);
if(panel) {
M2C_FIELD(panel,void **,0)=&gMapTransferPanelVtable;
M2C_FIELD(panel,u8 *,MAP_TRANSFER_PANEL_STEP)=1;
M2C_FIELD(panel,s32 *,MAP_TRANSFER_PANEL_RECORDS)=0;M2C_FIELD(panel,s32 *,MAP_TRANSFER_PANEL_CHOSEN)=0;
M2C_FIELD(panel,s8 *,MAP_TRANSFER_PANEL_LOCAL)=GetLocalPlayerIdForOverlay();
M2C_FIELD(panel,u8 *,MAP_TRANSFER_PANEL_READY)=GetSessionPlayerMask();
M2C_FIELD(panel,s32 *,MAP_TRANSFER_PANEL_PAGE0)=GetCampaignMapHeader(0);
i=0;
do {
if(M2C_FIELD(panel,u8 *,MAP_TRANSFER_PANEL_READY)&(1<<i))
M2C_FIELD(panel+i*4,s32 *,MAP_TRANSFER_PANEL_PAGES)=(s32)((u8 (*)[0x54])M2C_FIELD(panel,s32 *,MAP_TRANSFER_PANEL_PAGE0)+i*CAMPAIGN_PAGE_HEADERS);
i++;
}while(i<4);
}
}

/* Create the map-transfer panel of the link map-confirm screen at transfer step 2,
 * attached to `owner`: it points at the campaign map header pages of the players
 * that are ready, and starts without any received-record buffer chosen yet. */
void CreateMapTransferPanelStep2(M2C_UNK owner) {
    s8 GetLocalPlayerIdForOverlay();
    u8 GetSessionPlayerMask();
    s32 GetCampaignMapHeader(M2C_UNK);
    void *CreateSpriteObject(void *, M2C_UNK);
    extern M2C_UNK gMapTransferPanelVtable, gMapTransferPanelStateClass;
    u8 i;
    void *panel = CreateSpriteObject(&gMapTransferPanelStateClass, owner);

    if (panel) {
        M2C_FIELD(panel, void **, 0) = &gMapTransferPanelVtable;
        M2C_FIELD(panel, u8 *, MAP_TRANSFER_PANEL_STEP) = 2;
        M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_RECORDS) = 0;
        M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_CHOSEN) = 0;
        M2C_FIELD(panel, s8 *, MAP_TRANSFER_PANEL_LOCAL) = GetLocalPlayerIdForOverlay();
        M2C_FIELD(panel, u8 *, MAP_TRANSFER_PANEL_READY) = GetSessionPlayerMask();
        M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_PAGE0) = GetCampaignMapHeader(0);
        i = 0;
        do {
            if (M2C_FIELD(panel, u8 *, MAP_TRANSFER_PANEL_READY) & (1 << i))
                M2C_FIELD(panel + i * 4, s32 *, MAP_TRANSFER_PANEL_PAGES) = (s32)((u8 (*)[0x54]) M2C_FIELD(panel, s32 *, MAP_TRANSFER_PANEL_PAGE0) + i * CAMPAIGN_PAGE_HEADERS);
            i++;
        } while (i < 4);
    }
}

