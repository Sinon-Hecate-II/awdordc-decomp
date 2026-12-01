/* Split from ov003_021E9638.c; original range 0x021EA134–0x021EA4A8. */
#include "common.h"
#include "ds3dsprite.h"
typedef struct {u8 pad[0x14];void *sprites[12];void *labels[12];void *last;void *main;} SpriteGroup9638;
static inline u8 E9638Mode(void *p, u32 n) { return ((u32)(M2C_FIELD(p,u8*,0x39)<<24)>>28)==n; }
static inline u8 E9638Toggle(void *p) { return ((u32)(M2C_FIELD(p,volatile u8*,0x3a)<<30)>>31)==0; }
static inline u8 E9638IsFF(u8 v) { return v==255; }
static inline u8 E9638Value(void *p) { return M2C_FIELD(p,s32*,0x18); }
#include "coordinate_bits.h"
#include "waypoint_panel.h"

/* Create the waypoint panel's sprites: the panel's main 3D sprite, one sprite
   per waypoint slot (12) and one label sprite per slot plus a trailing label,
   all allocated on the sub engine. */
void CreateWaypointPanelSprites(SpriteGroup9638 *group,void *panel);

/* Move the 3D sprite actor `sprite` to (x, y) and give it a width x height size. */
void SetSpriteActorPositionAndSize(void *sprite, s16 x, s16 y, s32 width, s32 height);

/* Enable or disable the highlight tile row a frame-border sprite draws. */
void SetFrameActorHighlight(void *sprite, s8 highlight);

/* Stop the pulsing highlight animation of a frame-border sprite; its static
 * highlight tile row (FRAME_ACTOR_HIGHLIGHT) stays on. */
void ClearFrameActorPulse(void *sprite);

/* Set the texture row (in device tiles) a sprite actor draws its graphics from. */
void SetSpriteActorTileRow(void *sprite, s16 tileRow);

/* Set a sprite actor's OBJ palette row: bits 18..25 of its palette word. */
void SetSpriteActorPaletteRow(void *sprite, s32 paletteRow);

/* Put the sprite tween at rest at `value`: both its ends are set to the value,
 * its duration cleared, and its current frame restarted from the start value. */
void SetSpriteTweenValue(SpriteTween *tween, s16 value);

#pragma opt_common_subs off
/* Switch the waypoint panel between its wide layout (all four player columns
 * visible, background strips spread out) and its compact one: store the layout
 * in the panel flags, show or hide the player-select sprites, retarget the three
 * strip tweens, re-lay the slot list, then move the target cursor onto the
 * selected unit and pick the description text for the selected slot. */
void SetWaypointPanelMode(void *panel, s32 layout);
#pragma opt_common_subs reset
/* Whether the waypoint panel is in its wide layout: bits 2-3 of the panel flag
 * byte hold WAYPOINT_PANEL_LAYOUT_WIDE. */
u8 IsWaypointPanelWide(void *panel);

/* Number of waypoint slots in use by the panel's list (0..26). */
s8 GetWaypointSlotCount(void *panel);

/* Whether the waypoint panel is in its compact layout: bits 2-3 of the panel
 * flag byte hold WAYPOINT_PANEL_LAYOUT_COMPACT. */
u8 IsWaypointPanelCompact(void *panel);

/* Place the waypoint panel's target cursor over the selected slot's unit, sized
 * to that unit's sprite, and the slot marker at the selected slot's column. */
void PlaceWaypointPanelCursor(void *panel);

/* Return the slot id represented by the currently selected waypoint unit sprite. */
u8 GetSelectedWaypointSlotId(void *waypointList);

/* Whether the waypoint panel's map is not a two-player map: the inverse of the
 * WAYPOINT_PANEL_TWO_PLAYER flag in the packed panel flags. */
u8 IsWaypointPanelNotTwoPlayer(void *panel);

/* Switches the waypoint panel to a state (0 idle, 1..3 animations): stores the
 * state nibble and panel flags, enables the panel's own sprite layer in state 1
 * and shows or hides the trailing label sprite depending on the state. */
void SetWaypointPanelState(void *panel,s32 state);

/* Whether the waypoint panel is in its counter-adjustment animation state: the
 * high nibble of the panel flag byte holds WAYPOINT_PANEL_STATE_COUNTER.
 * Clicking a waypoint counter then commits the value instead of opening it. */
u8 IsWaypointPanelAdjustingCounter(void *panel);

/* Start the pulsing highlight animation of a frame-border sprite (requires its
 * static highlight row, FRAME_ACTOR_HIGHLIGHT, to be on). */
void SetFrameActorPulse(void *sprite);

/* Whether the waypoint panel's slot option menu is open (state nibble 2). */
u8 IsWaypointPanelOptionsOpen(void *panel);

/* Reset the waypoint panel's slot/option transition state to the selected slot
 * and option: all three keyframe pairs take those values, the transition counters
 * restart from zero, both amplitudes are 0xA0 and the state is marked ready. */
void InitWaypointOptionState(void *state, s8 slot, s8 option);

#pragma optimization_level 3
void func_ov003_021e9eb4(void *p);
#pragma optimization_level reset
/* Flag 3D sprite layer `layer` dirty on the current engine, so its texture is
 * re-uploaded. */
void Mark3DSpriteLayerDirty(s32 layer) {
    extern void *gCur3DSpriteEngine;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | (1 << layer));
}

/* Draw the selected waypoint option's icon and description on the sub engine,
 * then flip the text palette colour for the next frame. */
void DrawWaypointOption(void *p){
extern void *gCur3DSpriteEngine; extern void *g3DSpriteEngineSub;
void Clear3DSpriteLayer(s32); s32 GetWaypointOptionCoId(u8); void Hide3DSprite(void*); void Show3DSprite(void*); void SetFaceSpritePose(void*,s32,s32,s32); void *GetWaypointOptionTextId(s32); void *GetLocalizedText(void*); void DrawTextLine(s32,s32,s32,void*,s32,u16);
void *savedEngine; s8 optionIndex,iconIndex; u8 paletteBit;
savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
Clear3DSpriteLayer(3);
optionIndex=M2C_FIELD(M2C_FIELD(p,void**,0x40),s8*,15);
iconIndex=GetWaypointOptionCoId((u8)optionIndex);
if(!iconIndex)Hide3DSprite(M2C_FIELD(M2C_FIELD(p,void**,0x68),void**,0x78));
else {
if(((u32)(M2C_FIELD(p,u8*,0x3a)<<31)>>31))Show3DSprite(M2C_FIELD(M2C_FIELD(p,void**,0x68),void**,0x78));
SetFaceSpritePose(M2C_FIELD(M2C_FIELD(p,void**,0x68),void**,0x78),iconIndex,8,0);
DrawTextLine(1,8,3,GetLocalizedText(GetWaypointOptionTextId(optionIndex)),0x2000,(u16)(1+224*((u32)(M2C_FIELD(p,u8*,0x3a)<<30)>>31)));
}
M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=8;gCur3DSpriteEngine=savedEngine;
paletteBit=E9638Toggle(p);
M2C_FIELD(p,u8*,0x3a)=(M2C_FIELD(p,u8*,0x3a)&~2)|((u32)(paletteBit<<31)>>30);
}

/* Load the image of resource family `family` at `index` into `destination` in the
 * current 3D sprite engine (LoadSpriteResource with resource kind 0). */
void LoadSpriteImage(s32 family, s32 index, s32 destination) {
    M2C_UNK LoadSpriteResource(s32, s32, s32, s32);
    LoadSpriteResource(family, 0, index, destination);
}

/* Load the palette of resource family `family` at `index` into `destination` in
 * the current 3D sprite engine (LoadSpriteResource with resource kind 2). */
void LoadSpritePalette(s32 family, s32 index, s32 destination) {
    M2C_UNK LoadSpriteResource(s32, s32, s32, s32);
    LoadSpriteResource(family, 2, index, destination);
}

/* Reset the display state of the current 3D sprite engine's bank: clear the
 * OBJ priority bits so the sprite draws on top, un-split the cell grid and
 * clear the display blend. */
void Reset3DSpriteBankDisplay(void) {
    extern void *gCur3DSpriteEngine;
    u16 *volatile oamAttr;
    oamAttr = (u16 *)((s8 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) + DS3D_BANK_OAMATTR);
    *oamAttr = (u16)(*oamAttr & ~DS3D_BANK_OAMATTR_PRIORITY);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_ABOVE) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_BELOW) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_BLEND) = 0;
}

/* Link (overlay 9/10) side of the wireframe/cutscene sync: mark the local side
 * flag when the active player kind is 2, hand the overlay the current slots,
 * mark the record ready (and clear its second half) when this is the first slot,
 * spend the rest of the frame stepping slot turns, then finish with the
 * overlay's post-sync hook. */
void Ov003_SyncLinkSlots(void *p) {
s32 GetCurrentMapPlayerCount(void); s32 Link_ReceivePacket(void*,s32); void Link_SendPacket(void*,s32); void Link_FlushSend(void); void Sprite_ResumeAnimation(void*); s32 GetSessionPlayerCount(void); s32 GetSceneEntryOffset(void);
u32 buf[9]; u8 flag, n, start;
if(GetCurrentMapPlayerCount()==2) M2C_FIELD(p,u8*,0x39)=(M2C_FIELD(p,u8*,0x39)&~1)|1;
if(!Link_ReceivePacket(buf,0x24))return;
flag=(((u32)(M2C_FIELD(p,u8*,0x39)<<31)>>31)==0);
if(flag && GetSceneEntryOffset()==-256) M2C_FIELD(buf,u8*,8)=1;
else {M2C_FIELD(buf,u8*,8)=0;buf[6]=0;}
buf[0]=0;buf[1]=0;
start=GetSessionPlayerCount(); n=0;
if(GetCurrentMapPlayerCount()-start>0)do{n++;}while(n<GetCurrentMapPlayerCount()-start);
Link_SendPacket(buf,0x24);Link_FlushSend();Sprite_ResumeAnimation(p);
}

/* Refreshes the waypoint panel's per-player ready flags from the link player
 * records, silently: retracts the two player-select slides, then for every slot in
 * use looks the slot's player record up (an empty slot shows the first slot's
 * player) and records whether its data has arrived. */
void WaypointPanel_RefreshPlayerReady(void *panel) {
 void *GetNetworkPlayerRecord(u8);
 M2C_UNK Hide3DSpriteSlide(s32);
 s32 temp_r2,var_r1;
 u8 var_r0,var_r8;
 void *temp_r0,*temp_r1,*temp_r4;
 temp_r4=M2C_FIELD(panel,void**,WAYPOINT_PANEL_SELECT_SPRITES);
 Hide3DSpriteSlide(M2C_FIELD(temp_r4,s32*,0));
 Hide3DSpriteSlide(M2C_FIELD(temp_r4,s32*,4));
 var_r8=0;
 if(M2C_FIELD(M2C_FIELD(panel,void**,WAYPOINT_PANEL_LIST),s8*,WAYPOINT_LIST_COUNT)<=0)return;
 do {
 var_r0=M2C_FIELD((u8*)M2C_FIELD(panel,void**,WAYPOINT_PANEL_LIST)+var_r8,u8*,WAYPOINT_LIST_IDS);
 var_r1=E9638IsFF(var_r0);
 if(var_r1)var_r0=M2C_FIELD(M2C_FIELD(panel,void**,WAYPOINT_PANEL_LIST),u8*,WAYPOINT_LIST_IDS);
 temp_r0=GetNetworkPlayerRecord(var_r0);
 if(temp_r0==0)return;
 temp_r2=E9638Value(temp_r0);
 temp_r1=(u8*)M2C_FIELD(panel,void**,WAYPOINT_PANEL_GROUP)+var_r8;
 if(M2C_FIELD(temp_r1,u8*,WAYPOINT_GROUP_READY)!=0) {
 if(temp_r2==0)M2C_FIELD(temp_r1,u8*,WAYPOINT_GROUP_READY)=0;
 }else if(temp_r2!=0)M2C_FIELD(temp_r1,u8*,WAYPOINT_GROUP_READY)=1;
 var_r8++;
 }while(var_r8<M2C_FIELD(M2C_FIELD(panel,void**,WAYPOINT_PANEL_LIST),s8*,WAYPOINT_LIST_COUNT));
}

#pragma opt_loop_invariants off
void func_ov003_021ea4a8(void *arg0,s32 arg1);
#pragma opt_loop_invariants reset
