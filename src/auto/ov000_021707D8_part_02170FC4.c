/* Split from ov000_021707D8.c; original range 0x02170FC4–0x02171040. */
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
void UnloadSituationScreen(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK RefreshMapView();
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER1;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER2;
    RefreshMapView();
    gCur3DSpriteEngine = savedEngine;
}

/* Create the map-situation screen's sprite (its class is the one the screen's
 * actions find it by) on the default sprite layer. */
void CreateSituationScreenSprite(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gSituationScreenClass;
    CreateSpriteFromClass(&gSituationScreenClass, 7);
}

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
