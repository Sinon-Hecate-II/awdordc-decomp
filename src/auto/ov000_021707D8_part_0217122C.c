/* Split from ov000_021707D8.c; original range 0x0217122C–0x02171468. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "sound.h"


#pragma opt_strength_reduction off
void func_ov000_021707d8(void);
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
s32 func_ov000_0217122c(s32 arg0) {
extern void **gCurrentMap;extern void *gCur3DSpriteEngine;extern M2C_UNK data_ov000_021b8cdc;
s32 IsPlayerPresent(s32);s32 IsPlayerCpu(s32);s32 IsPlayerActive(s32);
void *GetLocalizedFileName(void *);void LoadNarcFileDecompressed(void *,void *);
s32 GetPlayerRank(s32);void LoadRankIconGraphics(s32,s32,s32);
void *GetArmyStateTiles(s32);void *GetArmyIconPalette(s32);
void MI_CpuCopy32(void *,void *,s32);void CopyToObjPaletteShadow(void *,s32,s32);void DimPalette(void *);
s32 GetActivePlayerRecord(s32);void DrawGlyphString(s32,void *,void *,s32,s32,u16,s32);
s32 GetPlayerFavouriteGroup(s32);s32 GetPlayerFavouriteRecord(s32);s32 GetFavouriteGroupTextId(s32);s32 GetFavouriteRecordTextId(s32);s32 GetLocalizedText(s32);
void DrawTextLineCore(s32,s16,s32,s32,s32,u16,u16);
s32 i=arg0-1,off;u8 *p=(u8 *)*gCurrentMap+0x67a4+arg0*140;
s32 n=i*5,a=p[0x27],b=p[0x1d],t,color;void *dst,*engine;
if(!IsPlayerPresent(arg0))return 0;
if(IsPlayerCpu(arg0))return 0;
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov000_021b8cdc),(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x28)+(n<<6));
t=i*12;off=t+0x35c;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
LoadRankIconGraphics(GetPlayerRank(i),off<<5,11);
dst=(u8 *)M2C_FIELD(gCur3DSpriteEngine,void * volatile *,0x1c)+((t+0x364)<<5);
MI_CpuCopy32(GetArmyStateTiles(a),dst,128);
off=(i+28)<<5;
CopyToObjPaletteShadow(GetArmyIconPalette(b),off,32);
if(!IsPlayerActive(arg0))DimPalette((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x30)+(off&~1));
color=IsPlayerActive(arg0)?0:3;off=(i<<7)+16;engine=*(void * volatile *)&gCur3DSpriteEngine;
DrawGlyphString(GetActivePlayerRecord(i),M2C_FIELD(engine,void **,0x10),M2C_FIELD(engine,void **,0x24),0,9,(u16)(n+1),off);
DrawTextLineCore(13,(s16)(n+3),1,GetLocalizedText(GetFavouriteGroupTextId(GetPlayerFavouriteGroup(i))),0,(u16)color,(u16)(off+80));
DrawTextLineCore(19,(s16)(n+3),1,GetLocalizedText(GetFavouriteRecordTextId(GetPlayerFavouriteRecord(i))),0,(u16)color,(u16)(off+96));
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;return 1;
}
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
