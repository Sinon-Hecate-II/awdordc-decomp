/* Split from ov003_022001EC.c; original range 0x022001EC–0x022003E8. */
#include "common.h"
#include "battle_map.h"
#include "waypoint_panel.h"

/* Player-setup packet Ov003_BroadcastPlayerSetup sends to the peers when the
 * link map transfer starts: this console's own CO icon, then every player
 * slot's army (team position) and CO icon. */
#define PLAYER_SETUP_LOCAL_CO_ICON 0x0D /* u8: CO icon of this console's slot */
#define PLAYER_SETUP_ARMY_IDS      0x0E /* u8[4]: army id of player slots 1..4 */
#define PLAYER_SETUP_CO_ICONS      0x12 /* u8[4]: CO icon of player slots 1..4 */
#define PLAYER_SETUP_PACKET_SIZE   0x24

/* A polymorphic ov003 scene object: a vtable at +0, a second interface vtable at
 * +0x34, then the children, buffers and sprite-handle arrays it owns. */
typedef struct Ov003Object {
    void *vtable;        /* +0x00 */
    u8  filler_04[0x30];
    void *iface;         /* +0x34 second vtable */
    u8  filler_38[0x0C];
    void *child44;       /* +0x44 child object */
    u8  filler_48[4];
    void *child4C;       /* +0x4C child object */
    void *child50;       /* +0x50 child object */
    void *child54;       /* +0x54 child object */
    void *buffer58;      /* +0x58 buffer */
    void *child5C;       /* +0x5C child object */
    void *child60;       /* +0x60 child object */
    void *buffer64;      /* +0x64 buffer */
    void *sprites68;     /* +0x68 array of 10 sprite handles */
    void *sprites6C;     /* +0x6C array of 2 sprite handles */
    void *sub70;         /* +0x70 sub-object with a resource handle at +0x14 */
} Ov003Object;

extern s32 sShogunBgFileNames[4];
extern s16 sWaypointSlotBaseX[4];
extern s16 sWaypointSlotStrideX[4];

/* Destructor: resets the object's vtables to the base ones, releases every owned
 * child object, buffer and sprite array, then frees the object itself. */
void *DestroyOv003Object(Ov003Object *obj) {
    void DeleteSpriteObject(void *);
    void MemFree(void *);
    void RemoveMapViewSprites(void);
    void HeapFreeBlock(s32);
    void SetOv003SceneState(s32);
    extern M2C_UNK gOv003ObjectVTable, gOv003ObjectIfaceVTable;
    void *sub;
    void *child;

    obj->vtable = &gOv003ObjectVTable;
    obj->iface = &gOv003ObjectIfaceVTable;
    sub = obj->sub70;
    if (sub != NULL) {
        HeapFreeBlock(M2C_FIELD(sub, s32 *, 0x14));
        MemFree(sub);
    }
    child = obj->child44;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->child4C;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->child50;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->child54;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->child5C;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->child60;
    if (child != NULL) M2C_FIELD(*(void **)child, void (**)(void *), 4)(child);
    child = obj->buffer58;
    if (child != NULL) MemFree(child);
    child = obj->buffer64;
    if (child != NULL) MemFree(child);
    sub = obj->sprites68;
    if (sub != NULL) {
        if (M2C_FIELD(sub, void **, 0) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 0));
        if (M2C_FIELD(sub, void **, 4) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 4));
        if (M2C_FIELD(sub, void **, 8) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 8));
        if (M2C_FIELD(sub, void **, 12) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 12));
        if (M2C_FIELD(sub, void **, 16) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 16));
        if (M2C_FIELD(sub, void **, 20) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 20));
        if (M2C_FIELD(sub, void **, 24) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 24));
        if (M2C_FIELD(sub, void **, 28) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 28));
        if (M2C_FIELD(sub, void **, 32) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 32));
        if (M2C_FIELD(sub, void **, 36) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 36));
        MemFree(sub);
    }
    sub = obj->sprites6C;
    if (sub != NULL) {
        if (M2C_FIELD(sub, void **, 0) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 0));
        if (M2C_FIELD(sub, void **, 4) != NULL) DeleteSpriteObject(M2C_FIELD(sub, void **, 4));
        MemFree(sub);
    }
    SetOv003SceneState(4);
    RemoveMapViewSprites();
    MemFree(obj);
    return obj;
}

/* Non-freeing destructor of the ov003 paged map list (slot 0 of
 * gOv003MapListVTable): the list owns no heap of its own, so this does nothing.
 * Ov003MapList_Delete is its deleting twin. */
void Ov003MapList_Destroy(void) {

}

/* Non-freeing destructor of the ov003 battle-setup option-list list widget (slot
 * 0 of gOv003OptionListVTable): the list owns no separate allocation, so this
 * does nothing. Ov003OptionList_Delete is its deleting twin. */
void Ov003OptionList_Destroy(void) {

}

/* Non-freeing destructor of the ov003 option-list scroll widget (slot 0 of
 * gOv003OptionListScrollVTable): the widget owns no separate allocation, so this
 * does nothing. Ov003OptionListScroll_Delete is its deleting twin. */
void Ov003OptionListScroll_Destroy(void) {

}

/* X of waypoint slot `index` for the current map's player count: the row's base X
 * plus the slot's offset within it. */
s16 GetWaypointSlotX(M2C_UNK index);

/* X of the left edge of the waypoint slot row for the current map's player
 * count: the row's base X, indexed by player count - 1. */
s16 GetWaypointSlotBaseX(void);

/* X offset of waypoint slot `index`: the slot's stride for the current map's
 * player count, times the index. */
s16 GetWaypointSlotOffsetX(s32 index);

/* The select-screen background file for a battle of `playerCount` players
 * (1..4). */
s32 GetShogunBgFileName(s32 playerCount);

/* BGR555 colour of the flag drawn on the select-screen background for player id
 * 1..4, or 0 when there is no such player (the panel counterpart is
 * GetPlayerPanelFlagColor). */
s32 GetPlayerBgFlagColor(u32 playerId);

/* BGR555 colour of the flag drawn on a player's panel for player id 1..4, or 0
 * when there is no such player (the select-screen counterpart is
 * GetPlayerBgFlagColor). */
s32 GetPlayerPanelFlagColor(u32 playerId);

/* Load the select-screen background for `playerCount` players: the per-count CG
 * into sprite layer `layer`, its tile data (engine +0x0C and +0x20 per layer),
 * and the shared background palette into OBJ palette row `palette`; then give
 * each joined player slot's flag its player's background flag colour and mark
 * the palette dirty. */
void Ov003_LoadPlayerSelectBg(s32 layer, s32 palette, u32 playerCount);

/* Set the flag colour of the player in player slot `slot` (0-based): look the
 * slot's player id up, then write that player's flag colour as entry 1 of the
 * 3D sprite OBJ palette row `palette` the panel's flag sprite draws with. */
void Ov003_SetPanelPlayerFlagColor(s32 palette, s32 slot);

/* Apply the map's player settings (unless `keepSettings` is set, randomizing the
 * map and defaulting the four slots) and broadcast each player's army id and CO
 * icon, plus the local player's own CO icon, over the link. */
void Ov003_BroadcastPlayerSetup(s32 keepSettings);

/* Maps a CO id to its index in the CO icon strip: ids 1..12 use icons 0..11 in
   order and the random/unset id 0 uses the last icon.  Any other id has no icon. */
s32 GetPlayerCoIconIndex(u32 coId);

/* CO id (1..12) of a waypoint-panel CO option: option 12 is the random choice,
   whose CO id is 0, and any other option has no CO. */
s32 GetWaypointOptionCoId(u32 option);

/* Icon frame index of a map-list icon id: ids 0..12 map to themselves and any
   other id falls back to frame 0. */
s32 GetMapIconFrameIndex(u32 iconId);

/* Icon tile a map-list row of `kind` uses for map `id`.  The map's player count
 * picks between the two-, three- and four-player icons (kinds 2 and 3 give one
 * group, 7 to 11 the map-record group), and a campaign map record that is not
 * playable keeps the "unavailable" icon 13. */
u16 GetMapListIconTile(u32 kind, M2C_UNK id);

/* Map a displayed property icon to its column in the per-owner count table. */
s32 GetPropertyGridCountIndex(u32 iconSlot);

/* Terrain id of map-preview slot `slot` (0..7): slots 0..4 select terrains 15..19
 * and slots 5..7 select 22..24; any other slot has no terrain.  The caller copies
 * each terrain's tile graphics into its preview strip slot. */
s32 GetPreviewTerrainId(u32 slot);

/* Translate a map record's kind byte (2..11) into the map-list icon id the
 * row draws, then resolve that id to its icon frame index. */
s32 GetMapKindIconFrameIndex(u32 kind);

/* Return 1 when value lies within the inclusive range min..max, else 0; a third
 * copy of Ov003_IsValueInRange, used by the ov003 panel code to test an entry
 * index against its group's bounds. */
u8 Ov003_IsValueInRange3(s32 value, s32 min, s32 max);

/* True when the local console hosts an active network session (the twin of
 * IsSessionHost used by the map-selection screens): a session is up and this
 * console is its host, otherwise 0. */
u8 IsSessionHostAlt(void);

/* Whether this console is a guest of an active link session: the scenes skip
 * their local-only setup (the host's own display and slide-in sprites) then. */
u8 Ov003_IsLinkSessionGuest(void);

/* Another copy of the ov003 battle scene's match start request ('BSLM') posting;
 * one of the duplicates kept by the battle's scene-setup code. */
void RequestBattleSceneMatchStart4(M2C_UNK owner);

/* Icon tile offset of a setup-menu entry's value: the value indexes the icon
 * table of the entry's kind (kinds 0 and 7 share one), and the tile index is
 * returned in 16-byte units.  Kinds without a table keep the value as it is. */
u16 Ov003_GetEntryValueIconTile(u32 kind, u16 value);

/* Text id of a setup-menu entry's value: the value indexes the text table of the
 * entry's kind, and kinds without a table keep the value as it is. */
s32 Ov003_GetEntryValueTextId(s32 kind, s32 value);

void Ov003_SelectSetupMenuEntry(void *a,u32 b);

/* Animate the ov003 setup menu's nine entry sprites and latch, for this frame,
 * the entry whose owner reports a click (SETUP_MENU_CLICKED) and the entry
 * showing its base frame advanced by one, i.e. mid press (SETUP_MENU_PRESSED). */
void Ov003_UpdateSetupMenuButtons(void *menu);

