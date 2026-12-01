/* Split from ov003_021F25CC.c; original range 0x021F2878–0x021F2A9C. */
#include "common.h"
#include "ov003_mapselect.h"
#include "ov003_scene.h"
static inline s32 IsTerrain2878(s32 v) { switch(v) { case 6: case 18: case 19: case 20: case 21: return 1; default: return 0; } }
static inline s32 Active2878(void) { s32 Ov003_IsSceneReady(void); return Ov003_IsSceneReady()!=0; }
static inline u8 Block2878(s32 entry) { void *p; if(Active2878()) return 1; p=M2C_FIELD(entry,void **,0x40); return IsTerrain2878(M2C_FIELD(p,u8 **,8)[M2C_FIELD(p,s8 *,5)]) != 0; }
static inline s32 IsSpecial2e98(s32 v) {
 switch(v-8) {case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: return 1; default:return 0;}
}
static inline u8 AtEnd2e98(void *p) {return M2C_FIELD(p,s8 *,5)==M2C_FIELD(p,s8 *,6);}
static inline u8 AtStart2e98(void *p) {
 switch(M2C_FIELD(p,u8 *,4)) {
 case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 12: return M2C_FIELD(p,s8 *,5)<=1;
 default:return M2C_FIELD(p,s8 *,5)==0;
 }
}

static inline s32 BlockNext2e98(void *p) {if(AtEnd2e98(p))return 1; return IsSpecial2e98(M2C_FIELD(p,u8 **,8)[M2C_FIELD(p,s8 *,5)+1]);}
static inline s32 BlockPrev2e98(void *p) {if(AtStart2e98(p))return 1; return IsSpecial2e98(M2C_FIELD(p,u8 **,8)[M2C_FIELD(p,s8 *,5)-1]);}
static inline void AdvanceState2e98(s32 a) {
 s32 IsOv003SceneActive(void); void Ov003_CreateScreenTransition(void);
 if(M2C_FIELD(a,u8 *,0x44)) {M2C_FIELD(a,u8 *,0x34)=2; return;}
 if(IsOv003SceneActive()) {Ov003_CreateScreenTransition(); M2C_FIELD(a,u8 *,0x44)=1;M2C_FIELD(a,u8 *,0x34)=2;}
}
/* True while the map-select list's current category (gMapCategory) is one that
 * lists the campaign map records (ids 225..424): the story and the trial-map
 * categories.  The other categories show different map lists. */
s32 IsCampaignMapCategory(void);

/* True while the current map category shows the game's campaign maps directly:
 * its campaign map ids (225..424) are loaded from the cached campaign map
 * headers, one 50-map block per player, instead of a saved map record, so its
 * maps never need the unavailable shading.  A subset of IsCampaignMapCategory,
 * which also covers the categories whose campaign-range ids are player records. */
s32 IsCampaignMapHeaderCategory(void);

/* Return the slot `mapId` holds in a side's five-slot map-pick list, or
 * MAP_PICK_NOT_FOUND when that side has not picked the map. */
u8 FindMapPick(s32 unused, u16 *picks, s32 mapId);

/* Pick one map for a side of the ov003 link map-select screen.  `block` holds
 * both sides' pick lists (at +4 and +0xE) and `picks` is the list of the side
 * that is choosing: a map that side already picked is unpicked (sound 0x1000F);
 * a map the other side already picked, or a full list, is refused (0x1001D);
 * otherwise the map fills the first free slot (sound 0x1000D). */
void ToggleMapPick(s32 block, s32 picks, M2C_UNK map);

/* Count the maps picked in a side's five-slot map-pick list: every slot that is
 * not MAP_PICK_EMPTY counts. */
s32 CountMapPicks(s32 unused, u16 *picks);

/* True when a side's five-slot map-pick list already holds MAP_PICK_SLOTS maps,
 * so no further map can be picked.  `block` and `picks` are passed straight
 * through to CountMapPicks by its old-style declaration. */
u8 IsMapPickListFull(s32 block, s32 picks);

/* Return the first free (MAP_PICK_EMPTY) slot of a side's five-slot map-pick
 * list, or MAP_PICK_NOT_FOUND when it is full. */
s32 FindFreeMapPick(s32 unused, s32 picks);

/* Pick or unpick the map the first side has selected in the link map-select
 * screen, after checking its campaign map record: a map whose record is not
 * valid is refused with sound 0x1001D instead. */
void ToggleFirstSideMapPick(s32 block, s32 map);

/* Copy the shared saved map picks back into the panel block's two pick lists
 * (at +4 and +0xE), dropping whatever the player had toggled. */
void RestoreMapPickLists(s32 block);

/* Fill the panel block's two five-entry map-id pick lists (at +4 and +0xE) from
 * the saved selection and downloaded lists, leaving the stored lists as they are. */
void LoadSavedMapPickLists(s32 block);

#pragma push
#pragma optimization_level 2
void func_ov003_021f2878(s32 entry) {
    s32 IsLinkSessionActive(void);
    s32 IsSessionInError(void);
    s32 GetActiveOverlay(void);
    void SetLinkResultFlag(M2C_UNK);
    s32 IsLinkResultFlagSet(M2C_UNK);
    s32 IsOnlineSessionFlagSet(M2C_UNK);
    void SetOnlineSessionFlag(M2C_UNK);
    M2C_UNK GetNetErrorVeneer(M2C_UNK *, M2C_UNK *);
    s32 GetOverlayEventFlags(void);
    s32 GetSessionPlayerCount(void);
    s32 Ov003SceneObjectHasChildren(void);
    M2C_UNK Ov003_IsSceneReady(void);
    s32 var_sp4;
    s32 var_sp0;

    if (M2C_FIELD(entry, u8 *, 0x47) != 0) {
        goto ready;
    }
    if (IsLinkSessionActive() == 0) {
        return;
    }
    if (M2C_FIELD(entry, u8 *, 0x34) != 2) {
        return;
    }
    if (IsSpecial2e98(M2C_FIELD(M2C_FIELD(entry,void **,0x40),u8 **,8)[M2C_FIELD(M2C_FIELD(entry,void **,0x40),s8 *,5)])) return;
    {
        s32 t = Ov003SceneObjectHasChildren();
        if (t != 0) {
            return;
        }
    }
ready:
    if (M2C_FIELD(entry,u8 *,0x45) || M2C_FIELD(entry,u8 *,0x46)) return;
    if (IsSessionInError() != 0) {
        s32 sw = GetActiveOverlay();
        switch (sw) { case 1:
            if (IsLinkResultFlagSet(1) == 0) {
                SetLinkResultFlag(1);
                M2C_FIELD(entry, u8 *, 0x45) = 1;
            }
        break; case 2:
            if (IsOnlineSessionFlagSet(6) == 0) {
                SetOnlineSessionFlag(6);
                GetNetErrorVeneer(&var_sp4, &var_sp0);
                switch (var_sp0) {
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                    SetOnlineSessionFlag(6);
                    break;
                default:
                    break;
                }
                M2C_FIELD(entry,u8 *,0x45)=1;
            }
        }
    }

tail:
 if(M2C_FIELD(entry,u8 *,0x47)) { M2C_FIELD(entry,u8 *,0x47)=0; return; }
 if(!GetOverlayEventFlags() && (u32)GetSessionPlayerCount()>1) return;
 if(!Active2878() && !(u8)(IsTerrain2878(M2C_FIELD(M2C_FIELD(entry,void **,0x40),u8 **,8)[M2C_FIELD(M2C_FIELD(entry,void **,0x40),s8 *,5)]) != 0)) M2C_FIELD(entry,u8 *,0x46)=1;
}
#pragma pop
/* Attempt to start a contextual action (overlay-dependent); returns 1 if one was started. */
s32 ShowLinkResultPanel(s32 entry);

/* In a link session, when the highlighted map cannot be used (mapUnavailable)
 * and no link-result panel is due, create the notice text layer and report that
 * the action was started. */
s32 ShowMapUnavailableMessage(s32 arg0);

/* Initializes the ov003 map-select screen: configures both sprite engines'
 * background layers, sets up the cursor and preview-list objects at entry+0x3C
 * and entry+0x38, and marks the screen state ready (3). */
void InitMapSelectScreen(s32 arg0);

/* Advance the cursor/movement state machine for the current entry. */
void Ov003_AdvanceMapSelectState(s32 entry);
/* Tail-call thunk: forwards the map-select screen object in r0 to
 * InitMapSelectScreen. */
void InitMapSelectScreenEntry(s32 arg0);

/* Applies the map-select confirm state to the map, and in a link session on the
 * campaign or trial map list opens the map-transfer panel.  Kinds 1, 3 and 5
 * first reset the map settings to the global game settings. */
void ApplyMapConfirmState(void *entry);

/* Refresh the link status of the highlighted map-select entry: run the link
 * session handler, then if a link-result panel was shown or the "map
 * unavailable" notice was raised, cancel the cursor's animation and play the
 * refusal animation (5). */
void RefreshMapSelectLinkState(s32 entry);

/* Tail-call thunk: advance the map-select cursor/movement state machine for the
 * entry already in r0 (Ov003_AdvanceMapSelectState). */
void Ov003_AdvanceMapSelectStateEntry(s32 entry);

