/* Split from ov002_021E1500.c; original range 0x021E1500–0x021E1844. */
#include "common.h"
#include "ov002_panel.h"
#include "gx.h"

/* Give the battle scene its VRAM: hand back every bank, then map banks A+B to
 * the 3D textures, bank E to the background, bank G to the 3D sprites and bank F
 * to their extended palette. */
void SetBattleSceneVramBanks(void) {
    void GX_SetBankForBG(s32);
    void GX_SetBankForOBJ(s32);
    void GX_SetBankForTex(s32);
    void GX_SetBankForOBJExtPltt(s32);
    void GX_ReleaseBankGrants(void);

    GX_ReleaseBankGrants();
    GX_SetBankForTex(VRAM_BANK_A | VRAM_BANK_B);
    GX_SetBankForBG(VRAM_BANK_E);
    GX_SetBankForOBJ(VRAM_BANK_G);
    GX_SetBankForOBJExtPltt(VRAM_BANK_F);
}

/* Set up the battle scene's graphics: select the GX banks, apply the scene's
 * 3D-sprite layout, fill in the demo battle's player settings when the automatic
 * demo is running, then initialise the battle scene and its sprite overlay. */
void SetupBattleScene(void) {
    void Apply3DSpriteLayout(void *);
    void SetDemoBattleDefaults(void *);
    void InitBattleScene(void *);
    void InitBattleSpriteScene(void *);
    extern M2C_UNK gBattleSceneLayout, gPlayerSettings, gBattleSceneState, gBattleSpriteState;
    extern u8 gDemoBattle;
    SetBattleSceneVramBanks();
    Apply3DSpriteLayout(&gBattleSceneLayout);
    if (gDemoBattle) SetDemoBattleDefaults(&gPlayerSettings);
    InitBattleScene(&gBattleSceneState);
    InitBattleSpriteScene(&gBattleSpriteState);
}

/* The battle screen's per-frame callback: advance the battle scene, then draw
 * its unit view. */
void UpdateAndDrawBattleScene(void) {
    M2C_UNK UpdateBattleScene(void *);
    M2C_UNK DrawBattleSceneUnitView(void *);
    extern M2C_UNK gBattleSceneState;
    UpdateBattleScene(&gBattleSceneState);
    DrawBattleSceneUnitView(&gBattleSceneState);
}

/* Let the battle scene's per-frame step end the scene. */
void Ov002_MarkBattleSceneReady(void) {
    extern M2C_UNK gBattleSceneState;
    M2C_FIELD(&gBattleSceneState, s8 *, BATTLE_SCENE_READY) = 1;
}

/* Tear down the battle screen: remove the sprite overlay's per-frame callbacks,
 * destroy the battle's unit views and effect resources, stop its sound and restore
 * the normal screen layout. */
void TeardownBattleScreen(void) {
    void TeardownBattleSpriteScene(void *);
    void TeardownBattleScene(void *);
    extern M2C_UNK gBattleSpriteState, gBattleSceneState;

    TeardownBattleSpriteScene(&gBattleSpriteState);
    TeardownBattleScene(&gBattleSceneState);
    REG_POWCNT1 &= ~POWCNT1_LCD_SWAP;
}

/* Resume the battle screen's sprite scene: restart the animation of the sprite
 * class that drives it. */
void ResumeBattleScreenAnimation(void) {
    M2C_UNK ResumeAnimationOfSpriteClass(M2C_UNK *);
    extern M2C_UNK gBattleScreenSpriteClass;
    ResumeAnimationOfSpriteClass(&gBattleScreenSpriteClass);
}

/* Open the battle screen for a real battle: turn the demo battle off, set the
 * battle scene up and create its sprite with `owner` as the parent sprite. */
void CreateBattleSceneSprite(void *owner) {
    void SetupBattleScene(void);
    void CreateSpriteObject(void *, void *);
    extern u8 gDemoBattle;
    extern M2C_UNK gBattleScreenSpriteClass;
    gDemoBattle=0;
    SetupBattleScene();
    CreateSpriteObject(&gBattleScreenSpriteClass,owner);
}

/* Battle-scene step that reads whether the LCD/2D view is the swapped one (bit 0
 * of the battle sprite state's phase); this step does not use the answer. */
void Ov002_QueryBattleScreenSwapped(void) {
    M2C_UNK IsBattleScreenSwapped(M2C_UNK *);
    extern M2C_UNK gBattleSpriteState;
    IsBattleScreenSwapped(&gBattleSpriteState);
}

/* Clear script playback state and restore the default transform and polygon alpha. */
s32 ResetEffectNodeScriptState(void *node) {
    M2C_FIELD(node, s32 *, FX_NODE_ID) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_FRAME_OFFSETS) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_START) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_NEXT) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_FRAME_COMMAND) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_BLEND_COMMAND) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_GRAPHIC_X) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_GRAPHIC_Y) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_FRAME_TICKS) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_TICKS) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_FRAME_DATA) = 0;
    M2C_FIELD(node, u16 *, FX_NODE_SHAPE) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_KIND) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_PALETTE_ALT) = 0;
    M2C_FIELD(node, u16 *, FX_NODE_X) = 0;
    M2C_FIELD(node, u16 *, FX_NODE_Y) = 0;
    M2C_FIELD(node, u16 *, FX_NODE_Z) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_SCRIPT_INDEX) = 0;
    M2C_FIELD(node, u16 *, FX_NODE_SCRIPT_SCALE) = FX_SCRIPT_SCALE_ONE;
    M2C_FIELD(node, u8 *, FX_NODE_STEP_X) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_STEP_Y) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_FLASH_FRAMES) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_FLASH_PHASE) = 0;
    M2C_FIELD(node, u8 *, 0x4A) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_POLYGON_SLOT) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_POLYGON_ALPHA) = FX_POLYGON_ALPHA_MAX;
    M2C_FIELD(node, u8 *, 0x4F) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_ACTIVE) = 0;
    M2C_FIELD(node, u8 *, FX_NODE_FLAG_51) = 0;
}

/* Reset an effect node's script state, then give it the palette/effect bank and
 * the effect-table row it draws from. */
void InitEffectNodeAppearance(void *node, s8 palette, s8 tableIndex) {
    M2C_UNK ResetEffectNodeScriptState();
    ResetEffectNodeScriptState();
    M2C_FIELD(node, s8 *, FX_NODE_PALETTE) = palette;
    M2C_FIELD(node, s8 *, FX_NODE_TABLE_INDEX) = tableIndex;
}

/* Point an effect node at a resource and one of its scripts: store the resource
 * id, shape and kind, the resource's frame-offset table and the selected script's
 * start/next command, and clear the node's timers, frame data and motion flags. */
void SetEffectNodeResourceCore(void *node,s32 resource,s16 shape,s8 kind,u8 script) {
    s32 command;
    M2C_FIELD(node,s32 *,FX_NODE_ID)=resource;
    M2C_FIELD(node,s16 *,FX_NODE_SHAPE)=shape;
    M2C_FIELD(node,s8 *,FX_NODE_KIND)=kind;
    M2C_FIELD(node,s32 *,FX_NODE_FRAME_OFFSETS)=resource+M2C_FIELD(M2C_FIELD(node,s32 *,FX_NODE_ID),s32 *,0);
    command=resource+M2C_FIELD(M2C_FIELD(node,s32 *,FX_NODE_ID)+script*4,s32 *,4);
    M2C_FIELD(node,s32 *,FX_NODE_SCRIPT_START)=command;
    M2C_FIELD(node,s32 *,FX_NODE_SCRIPT_NEXT)=command;
    M2C_FIELD(node,u8 *,FX_NODE_SCRIPT_INDEX)=script;
    M2C_FIELD(node,s32 *,FX_NODE_FRAME_TICKS)=0;
    M2C_FIELD(node,s32 *,FX_NODE_SCRIPT_TICKS)=0;
    M2C_FIELD(node,u8 *,FX_NODE_POLYGON_SLOT)=0;
    M2C_FIELD(node,s32 *,FX_NODE_FRAME_DATA)=0;
    M2C_FIELD(node,u8 *,0x4F)=0;
    M2C_FIELD(node,u8 *,FX_NODE_FLAG_51)=0;
    M2C_FIELD(node,u8 *,FX_NODE_FLASH_CHILD)=0;
}

/* Point an effect node at script `script` of the resource it already holds: take
 * the script's first command from the resource's offset table, make it the node's
 * current and next command, and reset its timers, polygon slot and flags.  A node
 * with no resource, or a script index of 0xFF, is left alone. */
void SetEffectNodeScript(void *node, s8 script) {
    s32 resourceBase;
    s32 command;

    resourceBase = M2C_FIELD(node, s32 *, FX_NODE_ID);
    if ((resourceBase != 0) && (script != 0xFF)) {
        command = resourceBase + M2C_FIELD((resourceBase + (script * 4)), s32 *, 4);
        M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_START) = command;
        M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_NEXT) = command;
        M2C_FIELD(node, s8 *, FX_NODE_SCRIPT_INDEX) = script;
        M2C_FIELD(node, s32 *, FX_NODE_FRAME_TICKS) = 0;
        M2C_FIELD(node, s32 *, FX_NODE_SCRIPT_TICKS) = 0;
        M2C_FIELD(node, s8 *, FX_NODE_POLYGON_SLOT) = 0;
        M2C_FIELD(node, s8 *, 0x4F) = 0;
        M2C_FIELD(node, s8 *, FX_NODE_FLAG_51) = 0;
    }
}

/* Clear the effect node's resource id and current-frame data pointer. */
void ClearEffectNode(void *node) {
    M2C_FIELD(node, s32 *, FX_NODE_ID) = 0;
    M2C_FIELD(node, s32 *, FX_NODE_FRAME_DATA) = 0;
}

/* Set an effect node's whole-pixel translation in x and y, leaving z unchanged. */
void SetEffectNodeXY(void *node, s16 x, s16 y) {
    M2C_FIELD(node, s16 *, FX_NODE_X) = x;
    M2C_FIELD(node, s16 *, FX_NODE_Y) = y;
}

/* Set an effect node's whole-pixel translation (x, y, z). */
void SetEffectNodeTranslation(void *node, s16 x, s16 y, s16 z) {
    M2C_FIELD(node, s16 *, FX_NODE_X) = x;
    M2C_FIELD(node, s16 *, FX_NODE_Y) = y;
    M2C_FIELD(node, s16 *, FX_NODE_Z) = z;
}

/* Set an effect node's script scale (8.8 fixed point, 0x100 = 1.0). */
void SetEffectScale(void *node, s16 scale) {
    M2C_FIELD(node, s16 *, FX_NODE_SCRIPT_SCALE) = scale;
}

/* Start an effect node's palette flash and pass it on: the node blinks for
 * `frames` ticks (counting the phase it is already in) drawing `palette` as its
 * alternate palette, and so does every child marked FX_NODE_FLASH_CHILD. */
void SetEffectNodeFlash(void *effect, s32 frames, s8 palette) {
    void *link;
    void *child;
    if(M2C_FIELD(effect,u8 *,FX_NODE_FLASH_FRAMES)) {
        if(!M2C_FIELD(effect,u8 *,FX_NODE_FLASH_PHASE)) M2C_FIELD(effect,u8 *,FX_NODE_FLASH_PHASE)=2;
    }
    M2C_FIELD(effect,u8 *,FX_NODE_FLASH_FRAMES)=frames-M2C_FIELD(effect,u8 *,FX_NODE_FLASH_PHASE);
    M2C_FIELD(effect,s8 *,FX_NODE_PALETTE_ALT)=palette;
    link=NULL;
    goto next;
    do {
        child=M2C_FIELD(link,void **,FX_LINK_NODE);
        if(M2C_FIELD(child,u8 *,FX_NODE_FLASH_CHILD)) SetEffectNodeFlash(child,frames,palette);
next:
        if(!link) {
            if(!M2C_FIELD(effect,void **,FX_NODE_CHILD)) link=NULL;
            else link=(u8 *)effect+FX_NODE_CHILD;
        } else link=M2C_FIELD(link,void **,FX_LINK_NEXT);
    } while(link);
}

#pragma optimization_level 3
void func_ov002_021e1844(void *arg0);
#pragma optimization_level reset
/* Effect-node class transform callback (vtable +0x0C): queue the node's
 * translation into the geometry engine's matrix (x negated on the flipped side),
 * then, unless its script scale is exactly 1.0, a uniform scale of it in the
 * GX's 20.12 fixed point. */
void SetEffectNodeMatrix(void *node, s32 flip);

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

