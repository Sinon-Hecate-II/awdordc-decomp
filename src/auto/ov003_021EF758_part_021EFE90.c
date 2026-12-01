/* Split from ov003_021EF758.c; original range 0x021EFE90–0x021F01F0. */
#include "common.h"
#include "ov003_scene.h"

u32 func_ov003_021ef758(void *arg0, u32 arg1);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual init method at vtable offset 0xC. */
void Ov003_BattleScene_CallInit(void **scene);

/* Class-script action of the ov003 battle scene: run its per-frame update/draw
 * handler on the carried scene object. */
void Ov003_BattleScene_CallUpdate(void);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual show/enter method at vtable offset 0x14. */
void Ov003_BattleScene_CallShow(void **scene);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov003_021efb74(void *arg0);
#pragma pop
/* Class-script action of the ov003 battle scene: run the waypoint panel's
 * network sync and input handler on the carried scene object. */
void Ov003_BattleScene_CallWaypointSync(void) {
    M2C_UNK func_ov003_021eaed0();
    func_ov003_021eaed0();
}

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual hide method at vtable offset 0x18, which slides the map and its
 * panels back out. */
void Ov003_BattleScene_CallHide(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_HIDE)(scene);
}

/* Resets the battle scene's slide: starts a 12-frame tween of the map and the
 * side panels from their current positions to the scene offset or the panel
 * home x, clears the CO panel record and hides the panel sprites. */
void ResetBattleSceneSlide(void *scene) {
M2C_UNK Hide3DSpriteSlide(s32);s16 GetSpriteAnimValue(void *);s32 GetSceneSlideDirection();s16 GetSceneSlideOffset();
s16 offset;void *tween,*panel;
offset=GetSceneSlideOffset();
tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SLIDE_MAP); ((SpriteTween *)tween)->from=GetSpriteAnimValue(tween);((SpriteTween *)tween)->to=offset;((SpriteTween *)tween)->duration=BATTLE_SCENE_SLIDE_FRAMES;((SpriteTween *)tween)->current=((SpriteTween *)tween)->start;
panel=M2C_FIELD(scene,void **,BATTLE_SCENE_PANEL_INFO);M2C_FIELD(panel,s8 *,BATTLE_PANEL_CURRENT)=BATTLE_PANEL_NONE;M2C_FIELD(panel,s8 *,BATTLE_PANEL_ICON)=BATTLE_PANEL_NONE;
tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SLIDE_A); ((SpriteTween *)tween)->from=GetSpriteAnimValue(tween);((SpriteTween *)tween)->to=offset;((SpriteTween *)tween)->duration=BATTLE_SCENE_SLIDE_FRAMES;((SpriteTween *)tween)->current=((SpriteTween *)tween)->start;
tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SLIDE_PANEL); ((SpriteTween *)tween)->from=GetSpriteAnimValue(tween);((SpriteTween *)tween)->to=BATTLE_SCENE_PANEL_HOME_X;((SpriteTween *)tween)->duration=BATTLE_SCENE_SLIDE_FRAMES;((SpriteTween *)tween)->current=((SpriteTween *)tween)->start;
tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SLIDE_C); ((SpriteTween *)tween)->from=GetSpriteAnimValue(tween);((SpriteTween *)tween)->to=offset;((SpriteTween *)tween)->duration=BATTLE_SCENE_SLIDE_FRAMES;((SpriteTween *)tween)->current=((SpriteTween *)tween)->start;
tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SLIDE_B); ((SpriteTween *)tween)->from=GetSpriteAnimValue(tween);((SpriteTween *)tween)->to=BATTLE_SCENE_PANEL_HOME_X;((SpriteTween *)tween)->duration=BATTLE_SCENE_SLIDE_FRAMES;((SpriteTween *)tween)->current=((SpriteTween *)tween)->start;
Hide3DSpriteSlide(M2C_FIELD(scene,s32 *,BATTLE_SCENE_PANEL_SPRITE));if(GetSceneSlideDirection()==0)return;tween=M2C_FIELD(scene,void **,BATTLE_SCENE_SPRITES);Hide3DSpriteSlide(M2C_FIELD(tween,s32 *,0));Hide3DSpriteSlide(M2C_FIELD(tween,s32 *,4));}

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual resume method at vtable offset 0x10, which restarts the map's sprite
 * animation after it was paused. */
void Ov003_BattleScene_CallResume(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_RESUME)(scene);
}

/* Whether the battle scene's map slide tween is still running (its frame
 * counter has not reached its duration); the iface method the state machine polls. */
u8 Ov003_IsBattleSceneSlideRunning(void *scene) {
    s32 finished;
    u8 running;
    SpriteTween *tween;

    tween = M2C_FIELD(scene, SpriteTween **, BATTLE_SCENE_SLIDE_MAP);
    if (tween->current == tween->duration) {
        finished = 1;
    } else {
        finished = 0;
    }
    if (!(finished & 0xFF)) {
        running = 1;
    } else {
        running = 0;
    }
    return running;
}

/* Class-script action: sync the ov003 link player slots (tail-call thunk). */
void Ov003_SyncLinkSlotsEntry(void) {
    M2C_UNK Ov003_SyncLinkSlots();
    Ov003_SyncLinkSlots();
}

/* Entry thunk: refresh the waypoint panel's per-player ready flags (tail-call thunk). */
void WaypointPanel_RefreshPlayerReadyEntry(void *panel) {
    void WaypointPanel_RefreshPlayerReady(void *);
    WaypointPanel_RefreshPlayerReady(panel);
}

/* Intentionally empty ov003 battle-scene action stub (a bare bx lr); no C code
 * calls it. */
void Ov003_BattleScene_NoOpAction1(void) {

}

/* Link-session start step of the ov003 map-setup screen: once the map is
 * confirmed (scene flag at 0x39, bit 0), broadcasts the chosen map settings,
 * switches the scene to its map-transfer screen and, on a guest console,
 * answers the host's start packet with the local player's CO icon. */
void Ov003_StartLinkMapTransfer(void *scene) {
    s32 IsLinkSessionActive();
    s32 GetLocalPlayerIdForOverlay();
    s32 Link_ReceivePacket(void *, s32);
    void Link_SendPacket(void *, s32);
    void Link_FlushSend();
    s32 GetPlayerCoId(s32);
    s32 IsSessionGuest();
    void SetOv003SceneState(s32);
    void SetSceneEntryState(s32);
    void Ov003_BroadcastPlayerSetup(s32);
    s32 GetPlayerCoIconIndex(u8);
    void CreateMapTransferPanelStep3(void *);
    u8 packet[0x24];
    s32 mapConfirmed;
    if (!IsLinkSessionActive()) return;
    if (((u32)(M2C_FIELD(scene, u8 *, 0x39) << 31) >> 31) == 1) mapConfirmed = 1; else mapConfirmed = 0;
    if (!(mapConfirmed & 255)) return;
    Ov003_BroadcastPlayerSetup(0); SetSceneEntryState(1); SetOv003SceneState(1); CreateMapTransferPanelStep3(scene);
    if (!IsSessionGuest()) return;
    if (!Link_ReceivePacket(packet, 0x24)) return;
    packet[13] = GetPlayerCoIconIndex((u8)GetPlayerCoId(GetLocalPlayerIdForOverlay() + 1));
    Link_SendPacket(packet, 0x24); Link_FlushSend();
}

/* Intentionally empty ov003 battle-scene action stub (a bare bx lr); no C code
 * calls it. */
void Ov003_BattleScene_NoOpAction2(void) {

}

/* Entry thunk: run the waypoint panel's link-session update on `scene`. */
void WaypointPanel_LinkUpdateEntry(void *scene) {
    WaypointPanel_LinkUpdate(scene);
}

/* Refresh the CO icon of every player slot in the waypoint list from that
 * player's link/online record (the local player's record for an empty slot).
 * A changed icon is written back, marks the panel dirty and, on the selected
 * slot, goes to the CO panel record too. */
void WaypointPanel_RefreshCoIcons(void *panel) {
    void *GetNetworkPlayerRecord(); void *GetLocalNetworkPlayerRecord(); s32 GetPlayerCoId(s32); s32 GetPlayerCoIconIndex(u8);
    s32 isEmpty; u8 playerId; s8 oldIcon,count,newIcon; u8 i; void *slot,*record;
    i=0; count=M2C_FIELD(M2C_FIELD(panel,void **,WAYPOINT_PANEL_LIST),s8 *,WAYPOINT_LIST_COUNT);
    if(count<=0)return;
    do {
        slot=M2C_FIELD(panel,void **,WAYPOINT_PANEL_LIST)+i;
        playerId=M2C_FIELD(slot,u8 *,WAYPOINT_LIST_IDS);
        oldIcon=M2C_FIELD(slot,s8 *,WAYPOINT_LIST_SLOT_OPTIONS);
        if(playerId==255) isEmpty=1; else isEmpty=0;
        if(!(isEmpty&255)){
            record=GetNetworkPlayerRecord(playerId);
            if(record) newIcon=M2C_FIELD(record,s8 *,13); else newIcon=GetPlayerCoIconIndex((u8)GetPlayerCoId(i+1));
        }else{
            record=GetLocalNetworkPlayerRecord();
            if(record) newIcon=M2C_FIELD(record+i,s8 *,0x12); else newIcon=GetPlayerCoIconIndex((u8)GetPlayerCoId(i+1));
        }
        if(oldIcon!=newIcon){
            M2C_FIELD(M2C_FIELD(panel,void **,WAYPOINT_PANEL_LIST)+i,u8 *,WAYPOINT_LIST_SLOT_OPTIONS)=(u8)newIcon;
            M2C_FIELD(panel,u8 *,OV003_FLAGS)|=OV003_FLAG_PANEL_DIRTY;
            if(i==M2C_FIELD(M2C_FIELD(panel,void **,WAYPOINT_PANEL_LIST),u8 *,WAYPOINT_LIST_SELECTED)){
                record=M2C_FIELD(panel,void **,WAYPOINT_PANEL_ICON_RECORD); M2C_FIELD(record,u8 *,BATTLE_PANEL_CURRENT)=i; M2C_FIELD(record,u8 *,BATTLE_PANEL_ICON)=(u8)newIcon;
            }
        }
        i++;
    }while(i<count);
}

/* Mirror the waypoint panel's open flag into the scene's map-confirm state: map
 * confirm is enabled while the panel is open and disabled while it is closed. */
void Ov003_UpdateMapConfirmFromPanel(void *panel) {
    M2C_UNK Ov003_SetMapConfirmEnabled();
    M2C_UNK Ov003_SetMapConfirmDisabled();
    if (((u32) (M2C_FIELD(panel, u8 *, OV003_FLAGS) << 0x18) >> 0x1F) != 0) {
        Ov003_SetMapConfirmEnabled();
        return;
    }
    Ov003_SetMapConfirmDisabled();
}

void func_ov003_021f01f0(M2C_UNK arg0);

/* Construct an option-value record: install its vtable, clear the value and the
 * bounds, and start with wrapping off.  (The unk10 field is always 1.) */
void InitOv003OptionValue(void *option);

/* Non-freeing destructor of a bounded option-value record (Ov003OptionValue),
 * slot 0 of gOv003OptionRowVTable: the record owns nothing, so it only returns.
 * DestroyOv003OptionValue is its deleting twin. */
void Ov003OptionValue_Destructor(void);

