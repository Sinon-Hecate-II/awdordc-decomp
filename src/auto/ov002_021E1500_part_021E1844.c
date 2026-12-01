/* Split from ov002_021E1500.c; original range 0x021E1844–0x021E1C34. */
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

