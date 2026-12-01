/* Split from ov002_021E1500.c; original range 0x021E1CAC–0x021E24E8. */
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
void SetEffectNodeMatrix(void *node, s32 flip);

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

