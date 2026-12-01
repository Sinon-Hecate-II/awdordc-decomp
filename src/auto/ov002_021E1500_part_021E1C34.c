/* Split from ov002_021E1500.c; original range 0x021E1C34–0x021E1CAC. */
#include "common.h"
#include "ov002_panel.h"
#include "gx.h"

/* Give the battle scene its VRAM: hand back every bank, then map banks A+B to
 * the 3D textures, bank E to the background, bank G to the 3D sprites and bank F
 * to their extended palette. */
void SetBattleSceneVramBanks(void);

/* Set up the battle scene's graphics: select the GX banks, apply the scene's
 * 3D-sprite layout, fill in the demo battle's player settings when the automatic
 * demo is running, then initialise the battle scene and its sprite overlay. */
void SetupBattleScene(void);

/* The battle screen's per-frame callback: advance the battle scene, then draw
 * its unit view. */
void UpdateAndDrawBattleScene(void);

/* Let the battle scene's per-frame step end the scene. */
void Ov002_MarkBattleSceneReady(void);

/* Tear down the battle screen: remove the sprite overlay's per-frame callbacks,
 * destroy the battle's unit views and effect resources, stop its sound and restore
 * the normal screen layout. */
void TeardownBattleScreen(void);

/* Resume the battle screen's sprite scene: restart the animation of the sprite
 * class that drives it. */
void ResumeBattleScreenAnimation(void);

/* Open the battle screen for a real battle: turn the demo battle off, set the
 * battle scene up and create its sprite with `owner` as the parent sprite. */
void CreateBattleSceneSprite(void *owner);

/* Battle-scene step that reads whether the LCD/2D view is the swapped one (bit 0
 * of the battle sprite state's phase); this step does not use the answer. */
void Ov002_QueryBattleScreenSwapped(void);

/* Clear script playback state and restore the default transform and polygon alpha. */
s32 ResetEffectNodeScriptState(void *node);

/* Reset an effect node's script state, then give it the palette/effect bank and
 * the effect-table row it draws from. */
void InitEffectNodeAppearance(void *node, s8 palette, s8 tableIndex);

/* Point an effect node at a resource and one of its scripts: store the resource
 * id, shape and kind, the resource's frame-offset table and the selected script's
 * start/next command, and clear the node's timers, frame data and motion flags. */
void SetEffectNodeResourceCore(void *node,s32 resource,s16 shape,s8 kind,u8 script);

/* Point an effect node at script `script` of the resource it already holds: take
 * the script's first command from the resource's offset table, make it the node's
 * current and next command, and reset its timers, polygon slot and flags.  A node
 * with no resource, or a script index of 0xFF, is left alone. */
void SetEffectNodeScript(void *node, s8 script);

/* Clear the effect node's resource id and current-frame data pointer. */
void ClearEffectNode(void *node);

/* Set an effect node's whole-pixel translation in x and y, leaving z unchanged. */
void SetEffectNodeXY(void *node, s16 x, s16 y);

/* Set an effect node's whole-pixel translation (x, y, z). */
void SetEffectNodeTranslation(void *node, s16 x, s16 y, s16 z);

/* Set an effect node's script scale (8.8 fixed point, 0x100 = 1.0). */
void SetEffectScale(void *node, s16 scale);

/* Start an effect node's palette flash and pass it on: the node blinks for
 * `frames` ticks (counting the phase it is already in) drawing `palette` as its
 * alternate palette, and so does every child marked FX_NODE_FLASH_CHILD. */
void SetEffectNodeFlash(void *effect, s32 frames, s8 palette);

#pragma optimization_level 3
void func_ov002_021e1844(void *arg0);
#pragma optimization_level reset
/* Effect-node class transform callback (vtable +0x0C): queue the node's
 * translation into the geometry engine's matrix (x negated on the flipped side),
 * then, unless its script scale is exactly 1.0, a uniform scale of it in the
 * GX's 20.12 fixed point. */
void SetEffectNodeMatrix(void *node, s32 flip) {
    s32 x,y,z;
    u16 scale;
    s32 value;
    if(!flip) {
        z=M2C_FIELD(node,s16 *,FX_NODE_Z);
        y=M2C_FIELD(node,s16 *,FX_NODE_Y);
        x=M2C_FIELD(node,s16 *,FX_NODE_X);
        REG_GX_MTX_TRANS=x;
        REG_GX_MTX_TRANS=y;
        REG_GX_MTX_TRANS=z;
    } else {
        x=M2C_FIELD(node,s16 *,FX_NODE_X);
        z=M2C_FIELD(node,s16 *,FX_NODE_Z);
        y=M2C_FIELD(node,s16 *,FX_NODE_Y);
        REG_GX_MTX_TRANS=-x;
        REG_GX_MTX_TRANS=y;
        REG_GX_MTX_TRANS=z;
    }
    scale=M2C_FIELD(node,u16 *,FX_NODE_SCRIPT_SCALE);
    if(scale==FX_SCRIPT_SCALE_ONE) return;
    value=(s32)(scale<<12)>>8;
    REG_GX_MTX_SCALE=value;
    REG_GX_MTX_SCALE=value;
    REG_GX_MTX_SCALE=GX_FX_ONE;
}

#pragma push
#pragma scheduling off
void func_ov002_021e1cac(void *obj, s32 flip, s32 orient, void *ptr, void *ptr2, u8 kind, volatile s32 diff, volatile s32 temp);
#pragma push
#pragma optimization_level 3
void func_ov002_021e1ef8(void *arg0, s32 arg1);
#pragma opt_common_subs off
void func_ov002_021e2204(void *arg0);
#pragma opt_common_subs reset
void func_ov002_021e2364(void *arg0);

