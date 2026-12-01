/* Split from ov000_021707D8.c; original range 0x02171468–0x02171774. */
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
s32 func_ov000_0217122c(s32 arg0);
#pragma pop
/* Loads the player-name entry screen: opens the username archive, uploads its
   graphics and sprite layer, and sets the screen's per-player "needs a name"
   flags (screen[0x34+i]) from func_ov000_0217122c. */
void LoadUsernameScreen(u8 *screen){
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern M2C_UNK sUsernameDir,sUsernameNarcName,sUsernameCgName,sUsernameClName;
void AcquireUsernameFont(void);void SetFileDirectory(void *);void *GetLocalizedFileName(void *);
void OpenNarcArchive(void *);void LoadNarcFileDecompressed(void *,void *);void LoadNarcFileToSpriteBuffer(void *,s32,s32);
s32 func_ov000_0217122c(s32);void CloseNarcArchive(void);void LoadScenePanelPalette(s32);
s32 Get3DSpriteLayerSize(u8,s32);void OffsetTileIndices(void *,u16,s32);void CreateMenuUnitSprite(void *);
void *oldEngine=gCur3DSpriteEngine;s32 i;
gCur3DSpriteEngine=g3DSpriteEngineMain;
AcquireUsernameFont();SetFileDirectory(&sUsernameDir);
OpenNarcArchive(GetLocalizedFileName(&sUsernameNarcName));
LoadNarcFileDecompressed(GetLocalizedFileName(&sUsernameCgName),M2C_FIELD(gCur3DSpriteEngine,void **,0x14));
LoadNarcFileToSpriteBuffer(GetLocalizedFileName(&sUsernameClName),0x60,0x20);
for(i=1;i<5;i++){if(func_ov000_0217122c(i))screen[0x34+i]=1;else screen[0x34+i]=0;}
CloseNarcArchive();LoadScenePanelPalette(0);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,void **,0x28),(u16)Get3DSpriteLayerSize((u8)((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<29)>>29),2),0x3000);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x3a)=0;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x42)=3;
CreateMenuUnitSprite(screen);gCur3DSpriteEngine=oldEngine;
}

/* Draw the username entry rows set up by LoadUsernameScreen: for each player slot
 * flagged in screen[0x34+slot], add the 32x16 name-field sprite and the 16x16
 * player icon beside it. */
void DrawUsernameRows(u8 *screen){
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern M2C_UNK gSpriteDesc16x16;
void AddSprite32x16(s32,u16,u16,s32);
void AddSprite(s32,s32,u16,void *,s32);
void *oldEngine=gCur3DSpriteEngine;s32 slot;
gCur3DSpriteEngine=g3DSpriteEngineMain;
for(slot=1;slot<5;slot++){
if(screen[0x34+slot]){
s32 row=slot-1;
AddSprite32x16(0x42,(u16)((row*40+21)&511),(u16)(((row*12+0x35c)>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<17)>>30)&1023)|0xb000),11);
AddSprite(8,(row*40+14)&255,(u16)(((row*12+0x364)>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<17)>>30)&1023)|(u16)((row+12)<<12)),&gSpriteDesc16x16,11);
}
}
gCur3DSpriteEngine=oldEngine;
}

/* Unload the player-name entry screen: drop the two layers it drew (1 and 2),
 * mark them dirty, reset the second layer's corner, release the screen's shared
 * resource and play the close sound. */
void UnloadUsernameScreen(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK ReleaseUsernameFont();
    extern void *gCur3DSpriteEngine;
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER1;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER2;
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, DS3D_CORNER_X(1)) = 0;
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, DS3D_CORNER_Y(1)) = 0;
    ReleaseUsernameFont();
    PlaySoundEffect(SOUND_MENU_BACK);
}

/* Username screen input: while the B button is held, resume the screen object's
 * animation. */
void ResumeUsernameScreenAnimation(void *screen) {
    M2C_UNK Sprite_ResumeAnimation(s32);
    extern u16 *gKeyState;

    if (!(*gKeyState & KEY_B)) return;
    Sprite_ResumeAnimation((s32)screen);
}

/* Spawn the player-name entry screen (class gUsernameScreenClass) on the default
 * sprite layer: it holds the map view, loads the username graphics and draws one
 * name row per player that still needs a name. */
void OpenUsernameScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gUsernameScreenClass;
    CreateSpriteFromClass(&gUsernameScreenClass, 7);
}

// Returns the tile id of status icon `index` in the battle-setup icon sheet;
// each icon occupies 16 consecutive tiles starting at 0x430.
/* Return the first tile of a rule status icon: the icon atlas starts at tile 0x430 and each icon uses 16 tiles. */
s32 GetRuleStatusIconTile(s32 index) {
    return (index * 0x10) + 0x430;
}
