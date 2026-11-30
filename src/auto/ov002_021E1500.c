/* 23 functions from 0x021E1500 to 0x021E24E8 (ov002), found by ds-decomp. */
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
void func_ov002_021e1844(void *arg0) {
    void ClearEffectNode(void *);
    M2C_UNK SetEffectNodePaletteFlash(void *, M2C_UNK);
    M2C_UNK Ov002_StartEffectNodeUnitViewShake(void *);
    M2C_UNK Ov002_CreateSlotEffectDisc(void *, M2C_UNK, M2C_UNK);
    M2C_UNK Ov002_EnableEffectNodes(void *);
    M2C_UNK Ov002_DisableEffectNodes(void *);
    M2C_UNK Ov002_SetEffectNodesFlag51(void *, M2C_UNK);
    void Ov002_CreateEffectNode(void *, s32, s32);
    M2C_UNK Ov002_ClearEffectNodesWithScript(void *, M2C_UNK);
    M2C_UNK PlaySlotVolumeSound(M2C_UNK);
    M2C_UNK PlaySlotVariantSound(M2C_UNK);
    M2C_UNK PlaySlotPhaseSound(M2C_UNK);
    M2C_UNK PlaySlotStopSound(M2C_UNK);
    if (M2C_FIELD(arg0, void **, 4) == NULL) goto recurse;
    M2C_FIELD(arg0, s16 *, 0x3c) = (s16)(M2C_FIELD(arg0, s16 *, 0x3c) + M2C_FIELD(arg0, s8 *, 0x44));
    M2C_FIELD(arg0, s16 *, 0x3e) = (s16)(M2C_FIELD(arg0, s16 *, 0x3e) + M2C_FIELD(arg0, s8 *, 0x45));
    {
        u8 t = M2C_FIELD(arg0, u8 *, 0x49);
        if (t != 0) {
            M2C_FIELD(arg0, u8 *, 0x49) = t - 1;
        } else {
            t = M2C_FIELD(arg0, u8 *, 0x48);
            if (t != 0) M2C_FIELD(arg0, u8 *, 0x48) = t - 1;
            t = M2C_FIELD(arg0, u8 *, 0x48);
            if (t == 0) M2C_FIELD(arg0, u8 *, 0x49) = 2;
        }
    }
    if (M2C_FIELD(arg0, s32 *, 0x30) == 0) {
        void *current;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        current = M2C_FIELD(arg0, void **, 0x1c);
        if (M2C_FIELD(current, u8 *, 0) == 0) do {
        switch (M2C_FIELD(current, u8 *, 1)) {
        case 0:
            goto recurse;
        case 1:
            M2C_FIELD(arg0, void **, 0x1c) = M2C_FIELD(arg0, void **, 0x18);
            goto nextCommand;
        case 2: {
            void **vt = *(void ***)arg0;
            (*(void (*)(void *))vt[0])(arg0);
            ClearEffectNode(arg0);
            goto recurse;
        }
        case 3: {
            void **vt = *(void ***)arg0;
            (*(void (*)(void *))vt[1])(arg0);
            break;
        }
        case 4: {
            void **vt = *(void ***)arg0;
            if (((s32 (*)(void *))vt[2])(arg0) != 1) break;
            goto recurse;
        }
        case 6: {
            void *r2 = (void *)M2C_FIELD(arg0, void **, 0x18);
            if (M2C_FIELD(r2, u8 *, 1) != 0xff) do {
                u8 o = M2C_FIELD(r2, u8 *, 1);
                if (o == 0x05) {
                    s16 a = M2C_FIELD(current, s16 *, 0x8);
                    s16 b = M2C_FIELD(r2, s16 *, 0x8);
                    if (a == b) {
                        M2C_FIELD(arg0, void **, 0x1c) = (void **)r2;
                        break;
                    }
                }
                r2 = (void *)((char *)r2 + 0xc);
            } while (M2C_FIELD(r2, u8 *, 1) != 0xff);
            break;
        }
        case 16:
            SetEffectNodePaletteFlash(arg0, 4);
            break;
        case 17:
            SetEffectNodePaletteFlash(arg0, 6);
            break;
        case 18:
            Ov002_StartEffectNodeUnitViewShake(arg0);
            break;
        case 19:
            M2C_FIELD(arg0, u8 *, 0x4a) = 1;
            break;
        case 20:
            M2C_FIELD(arg0, u8 *, 0x4a) = 0;
            break;
        case 21:
            M2C_FIELD(arg0, u8 *, 0x4d) = (u8)M2C_FIELD(current, s16 *, 0x8);
            M2C_FIELD(arg0, u8 *, 0x4e) = (u8)M2C_FIELD((void *)M2C_FIELD(arg0, void **, 0x1c), s16 *, 0xa);
            break;
        case 22:
            M2C_FIELD(arg0, u8 *, 0x4f) = (u8)M2C_FIELD(current, s16 *, 0x8);
            break;
        case 23:
        case 24:
        case 25:
            M2C_FIELD(arg0, void **, 0x24) = (void **)current;
            M2C_FIELD(arg0, u8 *, 0x4b) = (u8)M2C_FIELD((void *)M2C_FIELD(arg0, void **, 0x1c), u8 *, 1);
            break;
        case 26:
            Ov002_CreateSlotEffectDisc(arg0, (M2C_UNK)M2C_FIELD(current, s16 *, 0x8), (M2C_UNK)M2C_FIELD(current, s16 *, 0xa));
            break;
        case 27:
            Ov002_EnableEffectNodes(arg0);
            break;
        case 28:
            Ov002_DisableEffectNodes(arg0);
            break;
        case 29:
            Ov002_SetEffectNodesFlag51(arg0, (M2C_UNK)M2C_FIELD(current, s16 *, 0x8));
            break;
        case 30:
            M2C_FIELD(arg0, u8 *, 0x52) = 1;
            break;
        case 31:
            Ov002_ClearEffectNodesWithScript(arg0, (M2C_UNK)((s32)M2C_FIELD(current, s16 *, 0x8) & 0xff));
            break;
        case 32:
            PlaySlotVolumeSound(M2C_FIELD(arg0, u8 *, 0x53));
            break;
        case 33:
            PlaySlotVariantSound(M2C_FIELD(arg0, u8 *, 0x53));
            break;
        case 35:
            PlaySlotPhaseSound(M2C_FIELD(arg0, u8 *, 0x53));
            break;
        case 36:
            PlaySlotStopSound(M2C_FIELD(arg0, u8 *, 0x53));
            break;
        }
        {
            u8 op = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1c), u8 *, 1);
            if (op >= 0x41 && op <= 0x4f) {
                Ov002_CreateEffectNode(arg0, (u8)(op - 0x41), -1);
                M2C_FIELD(arg0, void **, 0x24) = NULL;
            }
            op = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1c), u8 *, 1);
            if (op >= 0x51 && op <= 0x5f) {
                Ov002_CreateEffectNode(arg0, (u8)(op - 0x51), 1);
                M2C_FIELD(arg0, void **, 0x24) = NULL;
            }
            current = M2C_FIELD(arg0, void **, 0x1c);
            if (M2C_FIELD(current, u8 *, 1) == 0xff) {
                ClearEffectNode(arg0);
                goto recurse;
            }
            M2C_FIELD(arg0, void **, 0x1c) = (u8 *)current + 0xc;
        }
    nextCommand:
        current = M2C_FIELD(arg0, void **, 0x1c);
        } while (M2C_FIELD(current, u8 *, 0) == 0);
        M2C_FIELD(arg0, s32 *, 0x30) = M2C_FIELD(current, u8 *, 0);
        M2C_FIELD(arg0, void **, 0x14) = (u8 *)M2C_FIELD(arg0, void **, 4) +
            M2C_FIELD(arg0, s32 **, 0x10)[M2C_FIELD(M2C_FIELD(arg0, void **, 0x1c), u8 *, 1)];
        M2C_FIELD(arg0, void **, 0x20) = M2C_FIELD(arg0, void **, 0x1c);
        M2C_FIELD(arg0, void **, 0x1c) = (u8 *)M2C_FIELD(arg0, void **, 0x1c) + 0xc;
    }
    M2C_FIELD(arg0, s32 *, 0x30)--;
    M2C_FIELD(arg0, s32 *, 0x34)++;
recurse:
    {
        void **node = NULL;
        while ((node = node ? M2C_FIELD(node, void ***, 4) :
                (M2C_FIELD(arg0, void **, 8) == NULL ? NULL : (void **)((u8 *)arg0 + 8))) != NULL) {
            func_ov002_021e1844(*node);
        }
    }
}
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
void func_ov002_021e1cac(void *obj, s32 flip, s32 orient, void *ptr, void *ptr2, u8 kind, volatile s32 diff, volatile s32 temp) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    M2C_UNK GX_MatrixRotateZ(s16, s16);
    extern M2C_UNK gSinCosTable;
    s16 var_r4;
    s16 var_r5;
    u16 var_r6;
    u16 var_r8;
    u16 var_r1;
    s32 var_r7;

    if (ptr == NULL) {
        return;
    }
    if ((ptr2 != NULL) && (temp != 0)) {
        switch (kind) {
        default:
        case 23:
            var_r7 = 0;
            break;
        case 24:
            var_r7 = 1;
            break;
        case 25:
            var_r7 = 4;
            break;
        }
        { s32 duration=temp; s32 elapsed=diff;
        var_r4 = (s16) EaseInterpolate(var_r7, M2C_FIELD(ptr, s16 *, 8), M2C_FIELD(ptr, s16 *, 8) + M2C_FIELD(ptr2, s16 *, 8), elapsed, duration);
        var_r5 = (s16) EaseInterpolate(var_r7, M2C_FIELD(ptr, s16 *, 0xA), M2C_FIELD(ptr, s16 *, 0xA) + M2C_FIELD(ptr2, s16 *, 0xA), elapsed, duration);
        var_r6 = (u16) EaseInterpolate(var_r7, (s32) M2C_FIELD(ptr, u16 *, 4), (s32) (M2C_FIELD(ptr, u16 *, 4) * M2C_FIELD(ptr2, u16 *, 4)) >> 8, elapsed, duration);
        var_r8 = (u16) EaseInterpolate(var_r7, (s32) M2C_FIELD(ptr, u16 *, 6), (s32) (M2C_FIELD(ptr, u16 *, 6) * M2C_FIELD(ptr2, u16 *, 6)) >> 8, elapsed, duration);
        var_r1 = (u16) EaseInterpolate(var_r7, (s32) M2C_FIELD(ptr, u16 *, 2), M2C_FIELD(ptr, u16 *, 2) + M2C_FIELD(ptr2, u16 *, 2), elapsed, duration);
        }
    } else {
        var_r4 = M2C_FIELD(ptr, s16 *, 8);
        var_r5 = M2C_FIELD(ptr, s16 *, 0xA);
        var_r6 = M2C_FIELD(ptr, u16 *, 4);
        var_r8 = M2C_FIELD(ptr, u16 *, 6);
        var_r1 = M2C_FIELD(ptr, u16 *, 2);
    }
    if (flip != 0) {
        var_r4 = -var_r4;
        var_r1 = (u16)(0 - var_r1);
    }
    if (orient != 0) {
        s32 idx = ((s32) (u16) (var_r1 << 8) >> 4) * 2;
        s16 sn = ((s16 *)&gSinCosTable)[idx];
        s16 cs = ((s16 *)&gSinCosTable)[idx + 1];
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = (s32) ((s32) (var_r6 << 0xC) >> 8);
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = (s32) ((s32) (var_r8 << 0xC) >> 8);
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = 0x1000;
        GX_MatrixRotateZ(sn, cs);
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 4) = (s32) var_r4;
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 4) = (s32) var_r5;
        M2C_FIELD((void *) 0x0400046C, volatile s32 *, 4) = 0;
    } else {
        *(volatile s32 *) 0x04000470 = (s32) var_r4;
        {
            s32 idx = ((s32) (u16) (var_r1 << 8) >> 4) * 2;
        s16 sn = ((s16 *)&gSinCosTable)[idx];
        s16 cs = ((s16 *)&gSinCosTable)[idx + 1];
            *(volatile s32 *) 0x04000470 = (s32) var_r5;
            *(volatile s32 *) 0x04000470 = 0;
            M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = (s32) ((s32) (var_r6 << 0xC) >> 8);
            M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = (s32) ((s32) (var_r8 << 0xC) >> 8);
            M2C_FIELD((void *) 0x0400046C, volatile s32 *, 0) = 0x1000;
            GX_MatrixRotateZ(sn, cs);
        }
    }
}
#pragma push
#pragma optimization_level 3
void func_ov002_021e1ef8(void *arg0, s32 arg1) {
    M2C_UNK SetGxPolygonAttr(s32, s32);
    void func_ov002_021e1cac(void *, M2C_UNK, M2C_UNK, void *, void *, u8, M2C_UNK, M2C_UNK);
    void func_ov002_021e2204(void *);
    void func_ov002_021e2364(void *);
    s32 Ov002_GetEffectScriptDuration(void *);
    M2C_UNK var_r1;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s8 temp_r2_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r2;
    void **var_r7;
    s32 sameSide;

    temp_r2 = M2C_FIELD(arg0, u8 *, 0x4D);
    if (temp_r2 != 0) {
        SetGxPolygonAttr((s32) (u8) (temp_r2 + ((M2C_FIELD(arg0, u8 *, 0x47) * 3) + 9)), (s32) M2C_FIELD(arg0, u8 *, 0x4E));
    }
    sameSide = 0;
    M2C_FIELD((void *)0x04000444, volatile s32 *, 0) = 0;
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x53);
    if (arg1 == 0) {
        if (temp_r0 == 0) {
            sameSide = 1;
        }
    } else if (temp_r0 != 0) {
        sameSide = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x2C) == 0) {
        var_r0 = 0;
    } else {
        var_r0 = Ov002_GetEffectScriptDuration(arg0);
    }
    func_ov002_021e1cac(arg0, sameSide, 0, M2C_FIELD(arg0, s32 *, 0x28), M2C_FIELD(arg0, s32 *, 0x2C), (s32) M2C_FIELD(arg0, u8 *, 0x4C), M2C_FIELD(arg0, s32 *, 0x34), var_r0);
    temp_r2_2 = M2C_FIELD(arg0, s8 *, 0x4F);
    if (temp_r2_2 != 0) {
        *(volatile s32 *)0x04000470 = 0;
        *(volatile s32 *)0x04000470 = 0;
        *(volatile s32 *)0x04000470 = (s32) temp_r2_2;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x53);
    var_r1 = arg1 == 0 ? temp_r0_2 == 0 : temp_r0_2 != 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(void *, M2C_UNK), 0xC)(arg0, var_r1);
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x53);
    var_r0_2 = arg1 == 0 ? temp_r0_3 == 0 : temp_r0_3 != 0;
    if (var_r0_2 != 0) {
        func_ov002_021e2364(arg0);
    } else {
        func_ov002_021e2204(arg0);
    }
    if ((M2C_FIELD(arg0, u8 *, 0x50) != 0) && (M2C_FIELD(arg0, u8 *, 0x4D) == 0)) {
        M2C_FIELD((void *)0x04000444, volatile s32 *, 0) = 0;
        if (M2C_FIELD(arg0, u8 *, 0x53) == 0) {
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = 1;
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = 0;
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = -1;
        } else {
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = -1;
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = 0;
            M2C_FIELD((void *)0x04000444, volatile s32 *, 0x2C) = -1;
        }
        SetGxPolygonAttr(0x1E, 0xB);
        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x53);
        var_r0_3 = arg1 == 0 ? temp_r0_4 == 0 : temp_r0_4 != 0;
        if (var_r0_3 != 0) {
            func_ov002_021e2364(arg0);
        } else {
            func_ov002_021e2204(arg0);
        }
        M2C_FIELD((void *)0x04000448, volatile s32 *, 0) = 1;
        M2C_FIELD((void *)0x04000448, volatile s32 *, -4) = 0;
        if (M2C_FIELD(arg0, u8 *, 0x53) == 0) {
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = -1;
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = 0;
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = -1;
        } else {
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = 1;
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = 0;
            M2C_FIELD((void *)0x04000448, volatile s32 *, 0x28) = -1;
        }
        SetGxPolygonAttr(0x1D, 8);
        temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x53);
        var_r0_4 = arg1 == 0 ? temp_r0_5 == 0 : temp_r0_5 != 0;
        if (var_r0_4 != 0) {
            func_ov002_021e2364(arg0);
        } else {
            func_ov002_021e2204(arg0);
        }
        SetGxPolygonAttr(0, 0x1F);
        M2C_FIELD((void *)0x04000448, volatile s32 *, 0) = 1;
    }
    var_r7 = NULL;
    sameSide = 0;
    goto next_child;
    do {
        func_ov002_021e1ef8(*var_r7, arg1);
next_child:
    if (var_r7 == NULL) {
        if (M2C_FIELD(arg0, s32 *, 8) == 0) {
            var_r7 = (void **)sameSide;
        } else {
            var_r7 = (void **) (arg0 + 8);
        }
    } else {
        var_r7 = M2C_FIELD(var_r7, void ***, 4);
    }
    } while (var_r7 != NULL);
    M2C_FIELD((void *)0x04000448, volatile s32 *, 0) = 1;
    if (M2C_FIELD(arg0, u8 *, 0x4D) == 0) {
        return;
    }
    SetGxPolygonAttr(0, 0x1F);
}
#pragma opt_common_subs off
void func_ov002_021e2204(void *arg0) {
    M2C_UNK SetGxTextureParams(M2C_UNK, u16, u16, s32, s32);
    M2C_UNK DrawTexturedQuadUVFlip(s16, s16, u32, u16, s32, s32, s32, s32, s32, u32, u32);
    void func_ov002_021e1cac(void *, M2C_UNK, M2C_UNK, void *, void *, u8, M2C_UNK, M2C_UNK);
    void *var_r5;
    u8 *p20;
    u8 temp_r5;
    u16 temp_r6_2;
    u16 temp_r7;
    u16 var_r3;
    u32 temp_r8;
    u32 temp_r9;
    u8 temp_r0;
    u8 temp_r6;
    s32 var_r2;

    if (M2C_FIELD(arg0, void **, 0x14) == NULL) {
        return;
    }
    *(s32 *)0x04000444 = 0;
    p20 = M2C_FIELD(arg0, u8 **, 0x20);
    temp_r5 = *p20;
    func_ov002_021e1cac(arg0, 0, 1, (void *) p20, (void *) M2C_FIELD(arg0, s32 *, 0x24), (M2C_UNK) M2C_FIELD(arg0, u8 *, 0x4B), (M2C_UNK) (temp_r5 - M2C_FIELD(arg0, s32 *, 0x30)), (M2C_UNK) temp_r5);
    var_r5 = M2C_FIELD(arg0, void **, 0x14);
    var_r3 = M2C_FIELD(var_r5, u16 *, 4);
    if (var_r3 != 0xFFFF) {
        do {
            temp_r0 = M2C_FIELD(var_r5, u8 *, 6);
            temp_r6 = M2C_FIELD(var_r5, u8 *, 7);
            temp_r7 = ((u32) (temp_r0 << 0x18) >> 0x1C) * 8;
            temp_r8 = (u32) (temp_r6 << 0x1B) >> 0x1F;
            temp_r9 = (u32) (temp_r6 << 0x1A) >> 0x1F;
            temp_r6_2 = ((u32) (temp_r0 << 0x1C) >> 0x1C) * 8;
            if (M2C_FIELD(arg0, u8 *, 0x48) && !M2C_FIELD(arg0, u8 *, 0x49)) {
                var_r2 = M2C_FIELD(arg0, u8 *, 0x3B);
            } else {
                var_r2 = M2C_FIELD(arg0, u8 *, 0x3A);
            }
            SetGxTextureParams(3, temp_r6_2, temp_r7, M2C_FIELD(arg0, u16 *, 0x38) + var_r3, M2C_FIELD(arg0, u8 *, 0x51) + (var_r2 + ((u32) (M2C_FIELD(var_r5, u8 *, 7) << 0x1C) >> 0x1C)));
            DrawTexturedQuadUVFlip(M2C_FIELD(var_r5, s16 *, 0), M2C_FIELD(var_r5, s16 *, 2), (u32) (M2C_FIELD(var_r5, u8 *, 7) << 0x18) >> 0x1E, temp_r6_2, (s32) temp_r7, 0, 0, (s32) temp_r6_2, (s32) temp_r7, temp_r8, temp_r9);
            var_r5 = (u8 *) var_r5 + 8;
            var_r3 = M2C_FIELD(var_r5, u16 *, 4);
        } while (var_r3 != 0xFFFF);
    }
    *(s32 *)0x04000448 = 1;
}
#pragma opt_common_subs reset
void func_ov002_021e2364(void *arg0) {
    M2C_UNK SetGxTextureParams(M2C_UNK, u16, u16, s32, s32);
    M2C_UNK DrawTexturedQuadUVFlip(s16, s16, u32, u16, s32, s32, s32, s32, s32, u32, u32);
    void func_ov002_021e1cac(void *, M2C_UNK, M2C_UNK, void *, void *, u8, M2C_UNK, M2C_UNK);
    register void *var_r4;
    register s16 temp_r5_3;
    register u16 temp_r6;
    register u8 var_r1;
    register u16 temp_r9;
    u16 var_r3;
    u32 temp_r0;
    u8 temp_r2;
    u8 temp_r5;
    u32 temp_r5_2;
    u8 var_ip;


    if (M2C_FIELD(arg0, void **, 0x14) == NULL) {
        return;
    }
    *(s32 *)0x04000444 = 0;
    temp_r5 = *M2C_FIELD(arg0, u8 **, 0x20);
    func_ov002_021e1cac(arg0, 1, 1, M2C_FIELD(arg0, void **, 0x20), M2C_FIELD(arg0, void **, 0x24), M2C_FIELD(arg0,u8 *,0x4b), temp_r5-M2C_FIELD(arg0,s32 *,0x30), temp_r5);
    var_r4 = M2C_FIELD(arg0, void **, 0x14);
    var_r3 = M2C_FIELD(var_r4, u16 *, 4);
    if (var_r3 != 0xFFFF) {
        do {
            temp_r2 = M2C_FIELD(var_r4, u8 *, 6);
            temp_r5_2 = M2C_FIELD(var_r4, u8 *, 7);
            temp_r0 = (u32) (temp_r2 << 0x1C) >> 0x1C;
            temp_r9 = temp_r0 * 8;
            temp_r5_3 = 0 - (M2C_FIELD(var_r4, s16 *, 0) + temp_r9);
            temp_r6 = (u16)(((u32)temp_r2 << 24 >> 28) << 3);
            if (((u32) (temp_r5_2 << 0x1B) >> 0x1F) == 0) {
                var_r1 = 1;
            } else {
                var_r1 = 0;
            }

            if (M2C_FIELD(arg0, u8 *, 0x48) != 0 && M2C_FIELD(arg0, u8 *, 0x49) == 0) {
                    var_ip = M2C_FIELD(arg0, u8 *, 0x3B);
                } else {
                    var_ip = M2C_FIELD(arg0, u8 *, 0x3A);
                }
                SetGxTextureParams(3, temp_r9, temp_r6, M2C_FIELD(arg0, u16 *, 0x38) + var_r3, M2C_FIELD(arg0, u8 *, 0x51) + (var_ip + ((u32) (M2C_FIELD(var_r4, u8 *, 7) << 0x1C) >> 0x1C)));
            DrawTexturedQuadUVFlip(temp_r5_3, M2C_FIELD(var_r4, s16 *, 2), (u32) (M2C_FIELD(var_r4, u8 *, 7) << 0x18) >> 0x1E, temp_r9, (s32) temp_r6, 0, 0, (s32) temp_r9, (s32) temp_r6, (s32) var_r1, (u32) (temp_r5_2 << 0x1A) >> 0x1F);
            var_r4 += 8;
            var_r3 = M2C_FIELD(var_r4, u16 *, 4);
        } while (var_r3 != 0xFFFF);
    }
    *(s32 *)0x04000448 = 1;
}

