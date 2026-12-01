/* Split from ov006_022172B0.c; original range 0x0221762C–0x02217794. */
#include "common.h"
#include "ov006_map_transfer.h"
#include "battle_map.h"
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

void func_ov006_0221762c(void *arg0) {
    void GetServerDateTime(s32 *);
    M2C_UNK LoadMapRecord(M2C_UNK, M2C_UNK);
    M2C_UNK PackMapRecord(M2C_UNK, M2C_UNK);
    M2C_UNK ExpandMapRecord(M2C_UNK, M2C_UNK);
    s32 GetOnlineLocalPlayerId(void);
    s32 IsValidMapRecord(M2C_UNK);
    void CreateOnlinePlayerListCountedNode(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);
    extern const Ov006Date data_ov006_02218394;

    s32 dateTime[7];
    volatile s32 initialTime[3];
    Ov006Date initialDate = data_ov006_02218394;
    u32 *cell;
    volatile s32 *zeroTime = initialTime;
    u32 stamp;
    u32 part;

    dateTime[0] = initialDate.v[0];
    dateTime[1] = initialDate.v[1];
    dateTime[2] = initialDate.v[2];
    dateTime[3] = initialDate.v[3];
    zeroTime[0] = 0;
    zeroTime[1] = 0;
    zeroTime[2] = 0;
    dateTime[4] = 0;
    dateTime[5] = 0;
    dateTime[6] = 0;

    cell = (u32 *)M2C_FIELD(arg0, u32 *, 0x4C);

    GetServerDateTime(dateTime);
    LoadMapRecord(M2C_FIELD(arg0, M2C_UNK *, 0x34), M2C_FIELD(arg0, M2C_UNK *, 0x48));
    PackMapRecord(M2C_FIELD(arg0, M2C_UNK *, 0x48), M2C_FIELD(arg0, M2C_UNK *, 0x4C));
    ExpandMapRecord(M2C_FIELD(arg0, M2C_UNK *, 0x4C), M2C_FIELD(arg0, M2C_UNK *, 0x48));
    cell[0x14] = (u32)GetOnlineLocalPlayerId();

    part = (dateTime[0] & 0xFFU);
    stamp = (cell[0x12] & ~0xFFU) | part;
    cell[0x12] = stamp;
    part = (((u32)dateTime[1] << 26) >> 18);
    stamp = (stamp & ~0x3F00U) | part;
    cell[0x12] = stamp;
    part = (((u32)dateTime[2] << 26) >> 12);
    stamp = (stamp & ~0xFC000U) | part;
    cell[0x12] = stamp;
    part = (((u32)dateTime[4] << 26) >> 6);
    stamp = (stamp & ~0x3F00000U) | part;
    cell[0x12] = stamp;
    part = ((u32)dateTime[5] << 26);
    stamp = (stamp & ~0xFC000000U) | part;
    cell[0x12] = stamp;
    cell[0x13] = (cell[0x13] & ~0x3FU) | (dateTime[6] & 0x3FU);
    ((volatile u32 *)cell)[0x13] &= 0xF003FFFFU;

    if (IsValidMapRecord(M2C_FIELD(arg0, M2C_UNK *, 0x48)) != 0) {
        CreateOnlinePlayerListCountedNode((M2C_UNK)M2C_FIELD(arg0, M2C_UNK *, 0x4C), 0x2AC, (M2C_UNK)((u8 *)arg0 + 0x38), (M2C_UNK)arg0);
    } else {
        GotoSpriteAnimationLabel(arg0, 2);
    }
}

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
void QueueTransferredMapRecord(void *transfer);

/* Show the map-transfer screen's chosen map: create a text layer with the
 * transfer status text, append the chosen record's name, reload the campaign map
 * headers and schedule the campaign scene's teardown. */
void ShowMapTransferChosenName(void *transfer);

/* Per-frame check of the ov006 map-transfer screen: cancel the transfer when
 * the session is in error -- drop the map-confirm prompt and jump the sprite to
 * its cancel animation (label 4). */
void CancelMapTransferOnSessionError(void *transfer);

/* Start the map-transfer screen's target-player id display: a nine-digit number
 * at (0xa0, 0x58) that starts empty and writes its value back to the transfer
 * object's target player id. */
void CreateMapTransferTargetIdDisplay(s32 transfer);

/* Start the transfer to the single player whose id the target-id display
 * entered: ids mode with one collected player, named in the source slot. */
void BeginMapTransferToTargetPlayer(void *transfer);

/* Open the map-transfer screen for campaign map `mapId` in transfer mode 0: build
 * its object, which then collects an online-player list capped at 100 players. */
void CreateMapTransferObjectMode0(s32 mapId);

/* Open the map-transfer screen for campaign map `mapId` in transfer mode 1: build
 * its object, which then collects the uncapped list of online players. */
void CreateMapTransferObjectMode1(s32 mapId);

/* Map-transfer screen enter step: load UI graphics bank 4. */
void LoadMapTransferUiGraphics(void);

/* Release UI graphics bank 4 when the map-transfer screen closes. */
void FreeMapTransferUiGraphics(void);

/* Show the map-pick list 8 hint once: create the hint sprite under `owner` and
 * show its text, recording in a mid event flag that the hint has been shown so
 * later openings of the list keep quiet. */
void ShowMapPickHint8(M2C_UNK owner);

/* Show the map-pick list 7 hint once: create the hint sprite under `owner` and
 * show its text, recording in a mid event flag that the hint has been shown so
 * later openings of the list keep quiet. */
void ShowMapPickHint7(M2C_UNK owner);

/* Set the value of the map just received in an online map transfer, pegged from
 * the sender's entry (0 clears it; GetReceivedMapDisplayValue scales it). */
void SetReceivedMapValue(s32 value);

/* The received map's value gReceivedMapValue scaled to tenths (value * 10 / 256),
 * the number the map panel shows. */
s32 GetReceivedMapDisplayValue(void);

/* Sets up the online map-list screen object: allocates its ten received player
 * entries and the per-candidate player-id, map-id, status and joinable-id
 * arrays, resets the code display, hides the shared 3D sprite and clears the
 * map-confirm flag. */
void InitMapListObject(void *object);

/* Tear down the online map-list object: free the received player entries and the
 * per-candidate arrays it allocated, finish its web request, release the UI
 * graphics bank it loaded and show the shared frame border again. */
void FreeMapListObject(void *list);

/* Start the map-code screen's digit display, which shows and edits the 64-bit
 * code at object+0x3c.  Kind 1 starts from the local online player id, drawn as
 * nine digits at (0xa0, 0x58); kind 2 starts from zero, drawn as the sixteen
 * digits of a received map code at (0xc0, 0x58). */
void func_ov006_02217de4(void *object);

/* Fills the map-code screen's info text according to the display kind at
 * object+0x3b: kind 1 publishes the local online player id, kind 2 unfolds the
 * 64-bit map code at object+0x3c/+0x40 into its PID and CRC, publishes the PID and
 * renders "PID = %d\nCRC = %04X" in a text layer attached to the object. */
void DrawMapCodeInfo(void *object);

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

