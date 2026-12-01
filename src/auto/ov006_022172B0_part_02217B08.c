/* Split from ov006_022172B0.c; original range 0x02217B08–0x02217F20. */
#include "common.h"
#include "ov006_map_transfer.h"
#include "battle_map.h"
extern void *CreateSpriteObject(void *, M2C_UNK);
typedef struct { s32 v[4]; } Ov006Date;

/* The map-code screen object: what its digit display shows (kind 1 is the local
 * online player id, kind 2 a received 64-bit map code) and the code being
 * displayed or edited. */
#define MAP_CODE_SCREEN_KIND 0x3B /* u8 display kind: 1 = own player id, 2 = received map code */
#define MAP_CODE_SCREEN_CODE 0x3C /* u64 map code shown, edited in place by the display */

extern const Ov006Date data_ov006_02218394;

/* Status texts of the map-transfer screen: the valid pair is shown when the
 * campaign map record exists, the missing pair otherwise, one per transfer mode. */
#define MAP_TRANSFER_MSG_VALID_0   0x4600002C
#define MAP_TRANSFER_MSG_VALID_1   0x4600002D
#define MAP_TRANSFER_MSG_MISSING_0 0x46000020
#define MAP_TRANSFER_MSG_MISSING_1 0x46000021

/* Create the map-transfer panel of the link map-setup screen at transfer step 3,
 * attached to `owner`: it shows the campaign map header pages of the players that
 * are ready and starts without any received-record buffer chosen yet. */
void CreateMapTransferPanelStep3(M2C_UNK owner);

/* Creates the transfer screen's downloaded-map panel: links each ready player's
   campaign-map page, and remembers the received map records and the chosen
   record. */
void CreateMapTransferPanel(M2C_UNK owner, s32 records, s32 chosen);

/* Deleting destructor of the map-transfer panel object (slot 1 of
 * gMapTransferPanelVtable; its class has nothing to tear down): free it and
 * return it. */
s32 MapTransferPanel_Delete(s32 panel);

/* Non-deleting destructor of the map-transfer panel (slot 0 of
 * gMapTransferPanelVtable): its class owns nothing, so it is intentionally
 * empty. MapTransferPanel_Delete is the freeing twin. */
void MapTransferPanel_Destroy(void);

/* Allocate the player-record buffer the map-offer search receives into and clear
 * the state's received and finished flags, ready for a new search. */
void InitMapOfferState(void);

/* Release the player-record buffer the map-offer search receives into, so the
 * next search allocates a fresh one (see the map offer state's init). */
void FreeMapOfferState(void);

/* Create the map-offer search's state sprite, owned by `owner`: its class script
 * allocates the shared received-player-record buffer when the search starts and
 * frees it when the search ends. */
void CreateMapOfferStateSprite(void *owner);

/* Allocate the ov006 map-offer object's name, map-record and packed-record
 * buffers, clear its found-player count, then set the screen up for the search
 * (UI graphics bank 4, frame border hidden and the map-confirm prompt off). */
void InitMapOfferObject(void *offer);

/* Tear down the ov006 map-offer object: finish its web request, free the name,
 * map-record and packed-record buffers InitMapOfferObject allocated, release UI
 * graphics bank 4 and show the shared frame border again. */
void FreeMapOfferObject(void *offer);

/* Begin the ov006 map-offer search: turn the offered map's name into glyphs in
 * the object's text buffer, then create the link match request that finds
 * another player to exchange the map with. */
void StartMapOfferSearch(void *offer);

/* Fill in the map-offer search's player list on `offer`: once the search is
 * finished it found a single player, so the count is 1; otherwise build the
 * online player list from the received player record, the list writing its count
 * to MAP_OFFER_PLAYER_COUNT and being owned by the offer object. */
void InitMapOfferPlayerList(void *offer);

/* Map-offer step: once the link match request has reported result flags,
 * advance the offer sprite to its label 1 so the search moves on to the
 * player it found. */
void AdvanceMapOfferMatchResult(void *offer);

/* Finish the search for a player to exchange the offered map with: when the
 * search found a player, mark whether its record was received, then show the
 * found or no-player status text and close the search. */
void FinishMapOfferSearch(void *offer);

void func_ov006_0221762c(void *arg0);

/* Cancel the map-offer search when no other player has answered or the session
 * is in error: drop the map-confirm prompt, then play the sprite's cancel
 * animation (label 2). */
void CancelMapOfferSearch(void *offer);

/* Create the map-offer object that searches for another linked player to
 * exchange the given campaign map with, attached to `parent`. */
void CreateMapOfferObject(s32 mapId, void *parent);

/* Campaign map menu UI object init: load the UI graphics bank and hide the frame
 * border, then show the menu's one-time hint text; a mid event flag records that
 * the hint was shown, so later openings only clear the message. */
void InitCampaignMapMenuUi(void);

/* Campaign map menu UI teardown: release the menu's UI graphics bank and show the
 * shared frame border again. */
void ShutdownCampaignMapMenuUi(void);

/* Create the campaign map menu's UI object, owned by `owner`: its class script
 * loads the menu's UI graphics bank and shows the one-time hint, and restores the
 * graphics bank and frame border when the menu closes. */
void CreateCampaignMapMenuUi(void *owner);

/* Set up the map-transfer object: allocate the received-player and map-record
 * buffers, initialise its graphics, then show the status text of the selected
 * campaign map for this transfer mode. */
void InitMapTransferObject(void *object);

/* Tear down the map-transfer object: finish its link request, free the received
 * player-entry and map-record buffers InitMapTransferObject allocated, release
 * UI graphics bank 4 and show the shared frame border again. */
void FreeMapTransferObject(void *transfer);

/* Rebuild the map-transfer object's received-player list for its transfer mode:
 * reset the collected count to MAP_TRANSFER_SLOTS and build the online-player list
 * node that fills MAP_TRANSFER_ENTRIES -- mode 0 caps it at 100 players, mode 1
 * has no cap, mode 2 keeps only the ids named in MAP_TRANSFER_SOURCE. */
void BuildMapTransferPlayerList(void *transfer);

void func_ov006_022179b4(void *arg0);

/* Queue the map record received in a transfer: create the campaign map load
 * queue and append the transfer's chosen map id and record, which the queue's
 * per-frame step expands into the campaign map headers. */
void QueueTransferredMapRecord(void *transfer) {
    M2C_UNK CreateCampaignMapLoadQueue();
    M2C_UNK AppendCampaignMapLoadEntry(s32, s32);
    CreateCampaignMapLoadQueue();
    AppendCampaignMapLoadEntry(M2C_FIELD(transfer, s32 *, MAP_TRANSFER_MAP_ID), M2C_FIELD(transfer, s32 *, MAP_TRANSFER_CHOSEN));
}

/* Show the map-transfer screen's chosen map: create a text layer with the
 * transfer status text, append the chosen record's name, reload the campaign map
 * headers and schedule the campaign scene's teardown. */
void ShowMapTransferChosenName(void *transfer) {
    M2C_UNK RenderTextLayerMessageDefault(s32, M2C_UNK, s32);
    M2C_UNK TextLayer_AppendText(s32, M2C_UNK *);
    s32 CreateTextLayer();
    M2C_UNK CreateQueuedSpriteTask(M2C_UNK *, M2C_UNK);
    M2C_UNK LoadCampaignMapHeaders();
    extern M2C_UNK sMapTransferNameBreak;
    extern M2C_UNK Ov003_RedrawMapList;
    s32 layer;

    layer = CreateTextLayer();
    RenderTextLayerMessageDefault(layer, 2, MAP_TRANSFER_MSG_CHOSEN_MAP);
    TextLayer_AppendText(layer, &sMapTransferNameBreak);
    TextLayer_AppendText(layer, M2C_FIELD(transfer, s32 *, MAP_TRANSFER_CHOSEN) + MAP_RECORD_NAME);
    LoadCampaignMapHeaders();
    CreateQueuedSpriteTask(&Ov003_RedrawMapList, 6);
}

/* Per-frame check of the ov006 map-transfer screen: cancel the transfer when
 * the session is in error -- drop the map-confirm prompt and jump the sprite to
 * its cancel animation (label 4). */
void CancelMapTransferOnSessionError(void *transfer) {
    if (IsSessionInError() == 0) {
        return;
    }
    DisableMapConfirm();
    GotoSpriteAnimationLabel(transfer, 4);
}

/* Start the map-transfer screen's target-player id display: a nine-digit number
 * at (0xa0, 0x58) that starts empty and writes its value back to the transfer
 * object's target player id. */
void CreateMapTransferTargetIdDisplay(s32 transfer) {
    M2C_UNK SetNumberDisplayGraphics(void *, M2C_UNK, M2C_UNK);
    void *CreateNumberDisplay();
    void *display;

    display = CreateNumberDisplay();
    SetNumberDisplayGraphics(display, 0xCC00, 0xF);
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_SOURCE) = (s32) (transfer + MAP_TRANSFER_TARGET_ID);
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_VALUE) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_HIGH) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_DIGITS) = 9;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_X) = 0xA0;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_Y) = 0x58;
}

/* Start the transfer to the single player whose id the target-id display
 * entered: ids mode with one collected player, named in the source slot. */
void BeginMapTransferToTargetPlayer(void *transfer) {
    M2C_FIELD(transfer, s32 *, MAP_TRANSFER_COUNT) = 1;
    M2C_FIELD(transfer, s32 *, MAP_TRANSFER_SOURCE) = (s32) M2C_FIELD(transfer, s32 *, MAP_TRANSFER_TARGET_ID);
    M2C_FIELD(transfer, s32 *, MAP_TRANSFER_MODE) = MAP_TRANSFER_MODE_IDS;
}

/* Open the map-transfer screen for campaign map `mapId` in transfer mode 0: build
 * its object, which then collects an online-player list capped at 100 players. */
void CreateMapTransferObjectMode0(s32 mapId) {
    extern M2C_UNK gMapTransferClass;
    void *transfer = ((void *(*)())CreateSpriteObject)(&gMapTransferClass);
    M2C_FIELD(transfer, s32 *, MAP_TRANSFER_MAP_ID) = mapId;
    M2C_FIELD(transfer, s32 *, MAP_TRANSFER_MODE) = 0;
}

/* Open the map-transfer screen for campaign map `mapId` in transfer mode 1: build
 * its object, which then collects the uncapped list of online players. */
void CreateMapTransferObjectMode1(s32 mapId) {
 extern M2C_UNK gMapTransferClass;
 void *transfer=((void *(*)())CreateSpriteObject)(&gMapTransferClass);
 M2C_FIELD(transfer,s32 *,MAP_TRANSFER_MAP_ID)=mapId;M2C_FIELD(transfer,s32 *,MAP_TRANSFER_MODE)=1;
}

/* Map-transfer screen enter step: load UI graphics bank 4. */
void LoadMapTransferUiGraphics(void) {
    LoadUiGraphicsBank(4);
}

/* Release UI graphics bank 4 when the map-transfer screen closes. */
void FreeMapTransferUiGraphics(void) {
    FreeUiGraphicsBank(4);
}

/* Show the map-pick list 8 hint once: create the hint sprite under `owner` and
 * show its text, recording in a mid event flag that the hint has been shown so
 * later openings of the list keep quiet. */
void ShowMapPickHint8(M2C_UNK owner) {
    M2C_UNK SetUiMessageText(s32);
    M2C_UNK SetEventFlagMid(M2C_UNK, M2C_UNK);
    s32 IsEventFlagMidSet(M2C_UNK);
    extern M2C_UNK gMapPickHintClass;
    if (IsEventFlagMidSet(MAP_PICK_HINT_FLAG_8) != 0) {
        return;
    }
    SetUiMessageText(MAP_PICK_HINT_MSG_8);
    SetEventFlagMid(MAP_PICK_HINT_FLAG_8, 1);
    CreateSpriteObject(&gMapPickHintClass, owner);
}

/* Show the map-pick list 7 hint once: create the hint sprite under `owner` and
 * show its text, recording in a mid event flag that the hint has been shown so
 * later openings of the list keep quiet. */
void ShowMapPickHint7(M2C_UNK owner) {
    M2C_UNK SetUiMessageText(s32);
    M2C_UNK SetEventFlagMid(M2C_UNK, M2C_UNK);
    s32 IsEventFlagMidSet(M2C_UNK);
    extern M2C_UNK gMapPickHintClass;
    if (IsEventFlagMidSet(MAP_PICK_HINT_FLAG_7) != 0) {
        return;
    }
    SetUiMessageText(MAP_PICK_HINT_MSG_7);
    SetEventFlagMid(MAP_PICK_HINT_FLAG_7, 1);
    CreateSpriteObject(&gMapPickHintClass, owner);
}

/* Set the value of the map just received in an online map transfer, pegged from
 * the sender's entry (0 clears it; GetReceivedMapDisplayValue scales it). */
void SetReceivedMapValue(s32 value) {
    extern s32 gReceivedMapValue;
    gReceivedMapValue = value;
}

/* The received map's value gReceivedMapValue scaled to tenths (value * 10 / 256),
 * the number the map panel shows. */
s32 GetReceivedMapDisplayValue(void) {
    extern s32 gReceivedMapValue;
    return (gReceivedMapValue * 10) >> 8;
}

/* Sets up the online map-list screen object: allocates its ten received player
 * entries and the per-candidate player-id, map-id, status and joinable-id
 * arrays, resets the code display, hides the shared 3D sprite and clears the
 * map-confirm flag. */
void InitMapListObject(void *object) {
    M2C_FIELD(object, s32 *, MAP_LIST_ENTRIES) = HeapAllocBlock(MAP_LIST_MAX_ENTRIES * MAP_LIST_ENTRY_SIZE);
    M2C_FIELD(object, s32 *, MAP_LIST_PLAYER_IDS) = HeapAllocBlock(MAP_LIST_MAX_ENTRIES * 4);
    M2C_FIELD(object, s32 *, MAP_LIST_MAP_IDS) = HeapAllocBlock(MAP_LIST_MAX_ENTRIES * 2);
    M2C_FIELD(object, s32 *, MAP_LIST_STATUS) = HeapAllocBlock(MAP_LIST_MAX_ENTRIES);
    M2C_FIELD(object, s32 *, MAP_LIST_JOINABLE_IDS) = HeapAllocBlock(MAP_LIST_MAX_JOINABLE * 2);
    M2C_FIELD(object, s8 *, MAP_LIST_DISPLAY_KIND) = 0;
    SubmitWebRegisterAndInvalidateCount(object);
    LoadUiGraphicsBank(4);
    HideFrameBorderSprite();
    SetReceivedMapValue(0);
    DisableMapConfirm();
}

/* Tear down the online map-list object: free the received player entries and the
 * per-candidate arrays it allocated, finish its web request, release the UI
 * graphics bank it loaded and show the shared frame border again. */
void FreeMapListObject(void *list) {
    HeapFreeBlock(M2C_FIELD(list, s32 *, MAP_LIST_ENTRIES));
    HeapFreeBlock(M2C_FIELD(list, s32 *, MAP_LIST_PLAYER_IDS));
    HeapFreeBlock(M2C_FIELD(list, s32 *, MAP_LIST_MAP_IDS));
    HeapFreeBlock(M2C_FIELD(list, s32 *, MAP_LIST_STATUS));
    HeapFreeBlock(M2C_FIELD(list, s32 *, MAP_LIST_JOINABLE_IDS));
    FinishWebRegisterAndInvalidateCount(list);
    FreeUiGraphicsBank(4);
    ShowFrameBorderSprite();
}

/* Start the map-code screen's digit display, which shows and edits the 64-bit
 * code at object+0x3c.  Kind 1 starts from the local online player id, drawn as
 * nine digits at (0xa0, 0x58); kind 2 starts from zero, drawn as the sixteen
 * digits of a received map code at (0xc0, 0x58). */
void func_ov006_02217de4(void *object) {
    s32 GetOnlineLocalPlayerId();
    void *CreateNumberDisplay();
    M2C_UNK SetNumberDisplayGraphics(void *, M2C_UNK, M2C_UNK);
    s32 playerId;
    u8 kind;
    void *display;

    display = CreateNumberDisplay();
    SetNumberDisplayGraphics(display, 0x6B80, 0xB);
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_SOURCE) = (s32) (object + MAP_CODE_SCREEN_CODE);
    kind = M2C_FIELD(object, u8 *, MAP_CODE_SCREEN_KIND);
    switch (kind) {
    case 1:
        playerId = GetOnlineLocalPlayerId();
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_VALUE) = playerId;
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_HIGH) = (s32) (playerId >> 0x1F);
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_DIGITS) = 9;
        M2C_FIELD(display, s16 *, SPRITE_ACTOR_X) = 0xA0;
        M2C_FIELD(display, s16 *, SPRITE_ACTOR_Y) = 0x58;
        return;
    case 2:
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_VALUE) = 0;
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_HIGH) = 0;
        M2C_FIELD(display, s32 *, NUMBER_DISPLAY_DIGITS) = 0x10;
        M2C_FIELD(display, s16 *, SPRITE_ACTOR_X) = 0xC0;
        M2C_FIELD(display, s16 *, SPRITE_ACTOR_Y) = 0x58;
        return;
    }
}

/* Fills the map-code screen's info text according to the display kind at
 * object+0x3b: kind 1 publishes the local online player id, kind 2 unfolds the
 * 64-bit map code at object+0x3c/+0x40 into its PID and CRC, publishes the PID and
 * renders "PID = %d\nCRC = %04X" in a text layer attached to the object. */
void DrawMapCodeInfo(void *object) {
M2C_UNK StringFormat(void *,void *,s32,s32); M2C_UNK SetOnlineLocalPlayerId(s32); M2C_UNK RenderTextLayer(void *,s32,s32,void *); s32 MapCode_GetPid(s32,s32); s32 MapCode_GetCrc(s32,s32); 
extern M2C_UNK sMapCodeDebugFormat;
u8 buf[64]; s32 pid,crc; void *sprite;
switch(M2C_FIELD(object,u8 *,0x3b)) {
case 1: SetOnlineLocalPlayerId(M2C_FIELD(object,s32 *,0x3c)); return;
case 2: pid=MapCode_GetPid(M2C_FIELD(object,s32 *,0x3c),M2C_FIELD(object,s32 *,0x40)); crc=MapCode_GetCrc(M2C_FIELD(object,s32 *,0x3c),M2C_FIELD(object,s32 *,0x40)); SetOnlineLocalPlayerId(pid); StringFormat(buf,&sMapCodeDebugFormat,pid,crc); sprite=(void *)CreateTextLayer(object); RenderTextLayer(sprite,2,0xcc00,buf); M2C_FIELD(sprite,s32 *,0x58)|=0x400; return;
}}

void func_ov006_02217f20(void *arg0);

/* Fill the object's status/joinable arrays for an online game list: for each candidate map
 * id, find a saved entry that is not this console's own and whose recorded settings match the
 * map record, marking the id joinable (1) or rejected (2) and collecting up to three
 * joinable ids. */
void BuildJoinableMapList(void *list);

/* List-row step callback for the joinable campaign maps: create one online-player
 * id list row per joinable map id, taking the player id and flags of the map's
 * record stamp; the last row comes from the other id-list sprite bank.  Once every
 * row exists the list sprite goes back to its regular animation. */
void func_ov006_02218128(void *list);

/* Clear the campaign-map saved flag (SetCampaignMapSaved) of every map the list
 * holds: an entry whose join status is joinable (1) or rejected (2) maps it to its
 * save slot (map id minus the first campaign id). */
void ClearListedMapSavedFlags(void *list);

