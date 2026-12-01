/* Split from ov006_022162F4.c; original range 0x022167C4–0x02216BAC. */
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
void func_ov006_022167c4(void *arg0) {
extern s8 gFriendCodeInput[];extern u8 data_ov006_022188a8[],data_ov006_02218776[],data_ov006_02218774[],data_ov006_022188a0[],data_ov006_022188cc[],data_ov006_022188dc[],data_ov006_022188b0[],data_ov006_022188bc[];
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain,*g3DSpriteEngineSub;
void *CreateScrollingTextSprite(void*);s32 GetSpriteAnimValue(void*);s32 GetLocalizedFileName(void*);s32 GetUiColor(s32);
void *w,*saved;s32 scroll;
MI_CpuCopy8(M2C_FIELD(arg0,void**,0x34),gFriendCodeInput,13);
M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0x16)=4;M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0x14)=16;M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0x17)=16;
SetTextSpriteValue(M2C_FIELD(arg0,void**,0x44),0);
w=M2C_FIELD(arg0,void**,0x44);M2C_FIELD(w,u8*,0x20)&=~0xe0;w=M2C_FIELD(arg0,void**,0x44);M2C_FIELD(w,u8*,0x28)&=~0xe0;
M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u16*,0x12)=0x1d0;M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0x21)=22;M2C_FIELD(M2C_FIELD(arg0,void**,0x44),void**,0x24)=data_ov006_022188a8;
w=M2C_FIELD(arg0,void**,0x48);M2C_FIELD(w,u16*,14)=256;M2C_FIELD(w,u16*,16)=0;M2C_FIELD(w,u16*,12)=12;M2C_FIELD(w,u16*,2)=M2C_FIELD(w,u16*,4);
scroll=GetSpriteAnimValue(M2C_FIELD(arg0,void**,0x48));SetSpriteSlotScroll(scroll,0);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
Configure3DSpriteLayer(0,data_ov006_02218776);Configure3DSpriteLayer(1,data_ov006_02218774);
{u16 *volatile reg=M2C_FIELD(gCur3DSpriteEngine,void**,0);*reg=*reg|16;}
{u16 *volatile reg=M2C_FIELD(gCur3DSpriteEngine,void**,0);*reg=*reg|32;}
{u16 *volatile reg=M2C_FIELD(gCur3DSpriteEngine,void**,0);*reg=*reg|64;}
{u16 *volatile reg=M2C_FIELD(gCur3DSpriteEngine,void**,0);*reg=*reg|128;}
{u16 *volatile reg=M2C_FIELD(gCur3DSpriteEngine,void**,0);*reg=*reg|256;}
{u16 *volatile reg=(u16*)((u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0)+18);*reg=*reg&~192;}
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,81)=0;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,82)=0;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,83)=0;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,58)=NegativePanelScroll(scroll);
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,66)=0;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,56)=NegativePanelScroll(scroll);
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,64)=0;
Clear3DSpriteLayer(0);Clear3DSpriteLayer(1);Clear3DSpriteLayer(3);
SetFileDirectory(data_ov006_022188a0);OpenNarcArchive(GetLocalizedFileName(data_ov006_022188cc));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov006_022188dc),M2C_FIELD(gCur3DSpriteEngine,s32*,0x20));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov006_022188b0),M2C_FIELD(gCur3DSpriteEngine,s32*,0x24));CloseNarcArchive();
LoadFileToSpriteBuffer(data_ov006_022188bc,0,96);
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32*,0x20),32,24,0);SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32*,0x24),32,24,0);Clear3DSpriteLayerVram(3);
M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=1;M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=2;M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=8;
LoadSpriteResource(1,0,5,M2C_FIELD(gCur3DSpriteEngine,s32*,0x1c)+0x3a00);
LoadSpriteResource(1,2,0,M2C_FIELD(gCur3DSpriteEngine,s32*,0x30)+0x2c0);
Load3DSpritePattern(0x1000,1,GetUiColor(9),2);
gCur3DSpriteEngine=g3DSpriteEngineSub;
M2C_FIELD(arg0,void**,0x4c)=CreateScrollingTextSprite(arg0);
M2C_FIELD(M2C_FIELD(arg0,void**,0x4c),u16*,0x3e)=320;
w=M2C_FIELD(arg0,void**,0x4c);M2C_FIELD(w,u32*,0x40)=(M2C_FIELD(w,u32*,0x40)&~0x3fc0000)|0x180000;
SetTextById(M2C_FIELD(arg0,void**,0x4c),0x4400000f);Show3DSpriteSlide(M2C_FIELD(arg0,void**,0x4c));gCur3DSpriteEngine=saved;HideAllSpriteSlots();
}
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

