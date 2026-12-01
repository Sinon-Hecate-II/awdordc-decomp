/* Split from ov011_02221320.c; original range 0x0222134C–0x0222140C. */
#include "common.h"
#include "ds3dsprite.h"

/* Install the intro sprite vtable and the presentation mode it was created for. */
void InitIntroObject(void *sprite, s32 mode);

/* Non-deleting destructor of an ov011 intro presentation sprite (slot 0 of
 * gIntroSpriteVTable, installed by InitIntroObject): it owns nothing to release. */
void IntroSprite_Destroy(void);

/* Deleting destructor of an ov011 intro presentation sprite (slot 1 of
 * gIntroSpriteVTable, installed by InitIntroObject): the sprite owns nothing, so
 * just free it and hand the pointer back. */
s32 IntroSprite_Delete(s32 sprite);

#pragma scheduling off
void ConfigureIntroScreens(void *arg0) {
    M2C_UNK Apply3DSpriteLayout(u16 *);
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    extern M2C_UNK data_ov011_02227f08;
    typedef struct { u16 a, b, c, d, e, f; } T;
    T first;
    s32 mainEngine;
    T second;
    s32 temp_r4;
    mainEngine = g3DSpriteEngineMain;
    first = M2C_FIELD(&data_ov011_02227f08, T *, 0x12);
    second = M2C_FIELD(&data_ov011_02227f08, T *, 6);
    temp_r4 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = mainEngine;
    Apply3DSpriteLayout((u16 *)&first);
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Apply3DSpriteLayout((u16 *)&second);
    gCur3DSpriteEngine = temp_r4;
}
#pragma scheduling reset
/* Initialise the intro overlay's display: configure the VRAM banks, both 3D
   sprite engines and the intro screen configurations, then start the logo
   animation in its initial state. */
void InitIntroScene(void *logo);
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Start the intro logo's first animation: if it has not started yet (INTRO_STATE
 * 0) begin the opening animation (state 1); otherwise the initial call already
 * picked the opening, so advance to state 2.  Either way the state timer is
 * reset, the stage and sub-state cleared and animation 0x20 selected. */
void InitIntroLogo(void *logo);

/* Pick the intro logo's next state and animation from its presentation mode:
 * in stage 0 mode 1 goes to the title (state 2, animation 2), any other mode
 * except 2 to the opening (state 1), and mode 2 to the stage sequence (state 3,
 * animation 6); on the later stages only mode 2 does anything, playing
 * animation 4. */
void AdvanceIntroLogo(void *logo);

/* Load one opening-sequence image set from its NARC archives into the 3D
 * sprite engines' texture and palette banks.  The asset id picks the archives
 * and the files inside them; the screen argument limits the load to the main
 * engine (0), the sub engine (1) or the engine already selected (3), and any
 * other value loads both.  slot selects the engine's image slot and palette
 * destination.  Both engines are walked, and the engine's asset-loaded bit for
 * the slot is set afterwards. */
void LoadOpeningAssetSet(void *unused, u32 asset, s32 screen, s32 slot);

void LoadOpeningScreenAssets(s32 unused, u32 asset, s32 screen);

