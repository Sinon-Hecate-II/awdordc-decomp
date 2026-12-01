/* Split from ov000_021707D8.c; original range 0x021707D8–0x02170CA0. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "sound.h"


#pragma opt_strength_reduction off
void func_ov000_021707d8(void) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern void **gCurrentMap;
extern u8 gMapConfig[];
s32 IsCampaignBattleRules(void);s32 MapData_GetDisplayNumber(u16);void *GetCurrentMapName(void);
void DrawTilemapNumber(s16,s16,void *,s32,s32,s32);
void DrawTextToTilemap(s16,s16,void *,void *,s32,s32);
s32 GetLanguage(void);s32 GetDigitCount(s32);s32 GetCurrentMapPlayerCount(void);
s32 CountPlayerUnitsBuilt(s32);s32 CountPlayerUnitsLost(s32);
void *GetDefeatedStatText(void);void *GetHiddenStatText(void);
volatile s32 e;
void *old;
void *dst;
s32 c,d;u8 *dummy; s32 y,color,a,b,x;
u8 *p,*map;
old=gCur3DSpriteEngine;dst=M2C_FIELD(old,void **,0x24);
gCur3DSpriteEngine=g3DSpriteEngineMain;
if(IsCampaignBattleRules()){
DrawTilemapNumber(3,1,dst,MapData_GetDisplayNumber(M2C_FIELD(*gCurrentMap,u16 *,0x5142)),0,0);
DrawTextToTilemap(5,1,dst,GetCurrentMapName(),0,0);
}else DrawTextToTilemap(2,1,dst,GetCurrentMapName(),0,0);
if(!GetLanguage()) x=26;
else x=30-(3-GetDigitCount(M2C_FIELD(*gCurrentMap,u16 *,0x52a2)));
DrawTilemapNumber((s16)x,1,dst,M2C_FIELD(*gCurrentMap,u16 *,0x52a2),0,0);
{s32 i=0;
if(GetCurrentMapPlayerCount()>0){y=6;do{
x=i+1;p=(u8 *)*gCurrentMap+0x67a4+x*140;
if(p[0x1e] && !p[0x19]){
a=CountPlayerUnitsBuilt(x);if(a>999)a=999;
b=CountPlayerUnitsLost(x);if(b>999)b=999;
x=M2C_FIELD(p,s32 *,0);c=p[0x18];if(c>999)c=999;d=M2C_FIELD(p,s32 *,8);if(d>999999)d=999999;e=x;if(x>999999)e=999999;
color=p[0x1c]?3:0;
DrawTilemapNumber(8,(s16)y,dst,a,0,color);
DrawTilemapNumber(12,(s16)y,dst,b,0,color);
if(p[0x1c]){
DrawTextToTilemap(16,(s16)y,dst,GetDefeatedStatText(),0,color);
DrawTextToTilemap(23,(s16)y,dst,GetDefeatedStatText(),0,color);
DrawTextToTilemap(30,(s16)y,dst,GetDefeatedStatText(),0,color);
}else{
map=*gCurrentMap;
if((!map[0x5156] && map[0x5158]!=2) || p[0x26]==map[0x67ca+M2C_FIELD(map,u16 *,0x52a4)*140]){
DrawTilemapNumber(16,(s16)y,dst,c,0,color);
DrawTilemapNumber(23,(s16)y,dst,d,0,color);
DrawTilemapNumber(30,(s16)y,dst,e,0,color);
}else{
if(gMapConfig[2]){
DrawTilemapNumber(16,(s16)y,dst,c,0,color);
DrawTilemapNumber(23,(s16)y,dst,d,0,color);
}else{
DrawTextToTilemap(16,(s16)y,dst,GetHiddenStatText(),0,color);
DrawTextToTilemap(23,(s16)y,dst,GetHiddenStatText(),0,color);
}
DrawTextToTilemap(30,(s16)y,dst,GetHiddenStatText(),0,color);
}}
y+=3;
}i++;}while(i<GetCurrentMapPlayerCount());}}
map=*gCurrentMap;
if((!map[0x5156] && map[0x5158]!=2)||gMapConfig[2]){
a=map[0x67bc];if(a>999)a=999;
DrawTilemapNumber(16,17,dst,a,0,0);
}else DrawTextToTilemap(16,17,dst,GetHiddenStatText(),0,0);
gCur3DSpriteEngine=old;
}
/* Situation screen's cancel (B) action: play the menu back sound and resume
 * the situation panel object's animation. */
void ResumeSituationScreenAnimation(void);

#pragma opt_strength_reduction off
/* Loads the map "situation" screen: opens the situation archive, uploads the
 * character, sprite and palette data, gives every player its portrait tile and
 * army colour palette, then refreshes the situation panel. */
void LoadSituationScreen(void *object);
#pragma opt_strength_reduction reset
void func_ov000_02170ea4(void);
#pragma opt_common_subs reset
/* Leave the map-situation screen: on the main engine clear the situation's two
 * overlay layers and mark them dirty, redraw the map view, then restore the
 * engine that was active. */
void UnloadSituationScreen(void);

/* Create the map-situation screen's sprite (its class is the one the screen's
 * actions find it by) on the default sprite layer. */
void CreateSituationScreenSprite(void);

#pragma optimization_level 2
void func_ov000_02171040(void *p);
#pragma optimization_level 4
/* Tear down the win-rule window: clear its two overlay layers on the current
 * engine, mark both dirty so the engine uploads them empty, and play the close
 * sound. */
void UnloadWinRuleWindow(void);

/* Win-rule window input: while the B button is held, resume the window's
 * scrolling text animation. */
void ResumeWinRuleWindowAnimation(void *window);

/* Create the win-rule window: it holds the map view, draws the map's
 * victory-condition text and releases the hold when the player closes it. */
void CreateWinRuleWindow(void);

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction on
s32 func_ov000_0217122c(s32 arg0);
#pragma pop
/* Loads the player-name entry screen: opens the username archive, uploads its
   graphics and sprite layer, and sets the screen's per-player "needs a name"
   flags (screen[0x34+i]) from func_ov000_0217122c. */
void LoadUsernameScreen(u8 *screen);

/* Draw the username entry rows set up by LoadUsernameScreen: for each player slot
 * flagged in screen[0x34+slot], add the 32x16 name-field sprite and the 16x16
 * player icon beside it. */
void DrawUsernameRows(u8 *screen);

/* Unload the player-name entry screen: drop the two layers it drew (1 and 2),
 * mark them dirty, reset the second layer's corner, release the screen's shared
 * resource and play the close sound. */
void UnloadUsernameScreen(void);

/* Username screen input: while the B button is held, resume the screen object's
 * animation. */
void ResumeUsernameScreenAnimation(void *screen);

/* Spawn the player-name entry screen (class gUsernameScreenClass) on the default
 * sprite layer: it holds the map view, loads the username graphics and draws one
 * name row per player that still needs a name. */
void OpenUsernameScreen(void);

// Returns the tile id of status icon `index` in the battle-setup icon sheet;
// each icon occupies 16 consecutive tiles starting at 0x430.
s32 GetRuleStatusIconTile(s32 index);
