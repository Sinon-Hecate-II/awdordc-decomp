/* Split from ov003_021F25CC.c; original range 0x021F25CC–0x021F2878. */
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
s32 IsCampaignMapCategory(void) {
 s32 GetMapCategory();
 switch(GetMapCategory()) {
 case 6: case 8: case 12: case 14: case 15: case 16: case 17: case 22: case 23: case 24: return 1;
 case 0: case 1: case 2: case 3: case 4: case 5: case 7: case 9: case 10: case 11: case 13: case 18: case 19: case 20: case 21: default: return 0;
 }
}

/* True while the current map category shows the game's campaign maps directly:
 * its campaign map ids (225..424) are loaded from the cached campaign map
 * headers, one 50-map block per player, instead of a saved map record, so its
 * maps never need the unavailable shading.  A subset of IsCampaignMapCategory,
 * which also covers the categories whose campaign-range ids are player records. */
s32 IsCampaignMapHeaderCategory(void) {
 s32 GetMapCategory();
 switch(GetMapCategory()) {
 case 6: case 12: case 22: case 23: return 1;
 default: return 0;
 }
}

/* Return the slot `mapId` holds in a side's five-slot map-pick list, or
 * MAP_PICK_NOT_FOUND when that side has not picked the map. */
u8 FindMapPick(s32 unused, u16 *picks, s32 mapId) {
    u8 i = 0;
    do { if (mapId == picks[i]) return i; ++i; } while (i < MAP_PICK_SLOTS);
    return MAP_PICK_NOT_FOUND;
}

/* Pick one map for a side of the ov003 link map-select screen.  `block` holds
 * both sides' pick lists (at +4 and +0xE) and `picks` is the list of the side
 * that is choosing: a map that side already picked is unpicked (sound 0x1000F);
 * a map the other side already picked, or a full list, is refused (0x1001D);
 * otherwise the map fills the first free slot (sound 0x1000D). */
void ToggleMapPick(s32 block, s32 picks, M2C_UNK map) {
    u8 IsMapPickListFull();
    M2C_UNK PlaySoundEffect(s32);
    s32 FindFreeMapPick(s32,s32);
    s32 i; s32 other;
    i = FindMapPick(block, (u16 *)picks, map);
    if (i != MAP_PICK_NOT_FOUND) {
        PlaySoundEffect(0x1000f); ((u16 *)picks)[i] = MAP_PICK_EMPTY; return;
    }
    if (IsMapPickListFull(block, picks)) { PlaySoundEffect(0x1001d); return; }
    other = block + 4; if (picks == other) other = block + 14;
    if (FindMapPick(block, (u16 *)other, map) != MAP_PICK_NOT_FOUND) { PlaySoundEffect(0x1001d); return; }
    i = FindFreeMapPick(block, picks);
    PlaySoundEffect(0x1000d);
    ((u16 *)picks)[i] = map;
}

/* Count the maps picked in a side's five-slot map-pick list: every slot that is
 * not MAP_PICK_EMPTY counts. */
s32 CountMapPicks(s32 unused, u16 *picks) {
    u8 count = 0, i = 0;

    do {
        if (picks[i] != MAP_PICK_EMPTY) count++;
        i++;
    } while (i < MAP_PICK_SLOTS);
    return count;
}

/* True when a side's five-slot map-pick list already holds MAP_PICK_SLOTS maps,
 * so no further map can be picked.  `block` and `picks` are passed straight
 * through to CountMapPicks by its old-style declaration. */
u8 IsMapPickListFull(s32 block, s32 picks) {
    s32 CountMapPicks();
    u8 full;

    if (CountMapPicks() == MAP_PICK_SLOTS) {
        full = 1;
    } else {
        full = 0;
    }
    return full;
}

/* Return the first free (MAP_PICK_EMPTY) slot of a side's five-slot map-pick
 * list, or MAP_PICK_NOT_FOUND when it is full. */
s32 FindFreeMapPick(s32 unused, s32 picks) {
    u8 i = 0;
    do { if (((u16 *)picks)[i] == MAP_PICK_EMPTY) return i; ++i; } while (i < MAP_PICK_SLOTS);
    return MAP_PICK_NOT_FOUND;
}

/* Pick or unpick the map the first side has selected in the link map-select
 * screen, after checking its campaign map record: a map whose record is not
 * valid is refused with sound 0x1001D instead. */
void ToggleFirstSideMapPick(s32 block, s32 map) {
    M2C_UNK PlaySoundEffect(s32);
    s32 IsCampaignMapRecordValid(M2C_UNK);
    void ToggleMapPick(s32, s32, M2C_UNK);
    if (IsCampaignMapRecordValid(map) == 0) {
        PlaySoundEffect(0x1001D);
        return;
    }
    ToggleMapPick(block, block + 4, map);
}

/* Copy the shared saved map picks back into the panel block's two pick lists
 * (at +4 and +0xE), dropping whatever the player had toggled. */
void RestoreMapPickLists(s32 block) {
    M2C_UNK CopyMapPickLists(s32, s32);
    CopyMapPickLists(block + 4, block + 0xE);
}

/* Fill the panel block's two five-entry map-id pick lists (at +4 and +0xE) from
 * the saved selection and downloaded lists, leaving the stored lists as they are. */
void LoadSavedMapPickLists(s32 block) {
    M2C_UNK LoadMapPickLists(s32, s32);
    LoadMapPickLists(block + 4, block + 0xE);
}

#pragma push
#pragma optimization_level 2
void func_ov003_021f2878(s32 entry);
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

