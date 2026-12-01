/* Split from ov003_022048C0.c; original range 0x0220501C–0x02205400. */
#include "common.h"
#include "ov003_scene.h"
typedef struct { u8 pad[28]; u32 a:12,b:1,c:3,d:1,e:4,f:7,g:4; u32 h:17,i:14,j:1; } Input048c0;
static inline void Invoke048c0(void *self,s32 offset){ M2C_FIELD(M2C_FIELD(self,void **,0),void (**)(void *),offset)(self); }

typedef struct {
    u8 pad[0x12c];
    u32 a:12, b:1, c:3, d:1, e:4, f:7, g:4;
    u32 h:17, i:14, j:1;
} UnkOv003Packed;

/* Packs state flags from an object's sub-fields into the packed state at obj+0x44 and initializes its trailing 0x24-byte block. */
M2C_UNK GetLocalNetworkPlayerRecord();
M2C_UNK PlaySoundEffect(s32);
#pragma opt_strength_reduction off
void Ov003_SyncSetupOptionsFromRecord(void *obj);
#pragma opt_strength_reduction reset
void func_ov003_02204ec4(void *obj);

/* Send the setup menu's start request: flag the first word of the menu's
 * 0x24-byte setup packet and send it to the other players. */
void SendSetupMenuStart(void *scene);

/* Tell the other players the host confirmed the setup menu: flag the packet's
 * second request word and send the 0x24-byte setup-state packet. */
void SendSetupMenuConfirm(void *scene);

/* Once the scene display has been up for 12 updates, let its sprite animation
 * play; every update (including that one) advances the delay counter. */
void SceneDisplay_TickSpriteResumeDelay(void *display);

#pragma push
#pragma opt_strength_reduction off
void func_ov003_0220501c(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK AddSprite(u16, u8, u16, M2C_UNK *, s32);
    s32 Divide(u8, M2C_UNK);
    s32 Modulo(u8, M2C_UNK);
    M2C_UNK SpriteCellListSetCellRect(void *, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK Set3DSpriteSlideTargetAndStart(void *, s16, s16, s16, s32);
    M2C_UNK SetTextSpriteValue(void *, s32);
    M2C_UNK DrawTextSprite(void *);
    s32 GetUnitSpriteWidth(void *);
    s32 GetUnitSpriteHeight(void *);
    s32 Ov003_IsValueInRange3(u8, M2C_UNK, M2C_UNK);
    s32 Ov003_GetEntryValueIconTile(u8, u8);
    extern u16 **gCur3DSpriteEngine;
    extern M2C_UNK data_ov003_02210484;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s16 temp_r10;
    s16 temp_r11;
    s16 temp_r11_2;
    s16 temp_r1;
    s16 temp_r5;
    s16 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    u8 temp_r1_3;
    u8 var_r4;
    void *temp_r1_2;
    void *temp_r5_2;
    void *temp_r9;

    spC = arg1 + 4;
    sp8 = arg2 + 0x38;
    var_r4 = 0;
    sp24 = 0x3FF;
    do {
        temp_r6 = spC + (Modulo(var_r4, 4) << 6);
        temp_r5 = (Divide(var_r4, 4) * 0x48) + sp8;
        temp_r10 = temp_r5 - 0x10;
        temp_r9 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x40) + (var_r4 * 4)), void **, 8);
        temp_r11 = temp_r6 + 0xC;
        Set3DSpriteSlideTargetAndStart(temp_r9, temp_r11, temp_r10, temp_r11, (s32) temp_r10);
        if (M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0xFF) {
            sp20 = (s32) M2C_FIELD(temp_r9, s16 *, 0x52);
            sp1C = (s32) M2C_FIELD(temp_r9, s16 *, 0x50);
            temp_r8 = GetUnitSpriteWidth(temp_r9);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r9, void **, 0x64), 1, sp1C, sp20, (u16) temp_r8, (u16) GetUnitSpriteHeight(temp_r9));
        }
        M2C_FIELD(temp_r9, s16 *, 0x34) = temp_r11;
        M2C_FIELD(temp_r9, s16 *, 0x36) = temp_r10;
        if (M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 & 0xFF) {
            sp18 = (s32) M2C_FIELD(temp_r9, s16 *, 0x52);
            temp_r10 = M2C_FIELD(temp_r9, s16 *, 0x50);
            temp_r8_2 = GetUnitSpriteWidth(temp_r9);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r9, void **, 0x64), 1, (s32) temp_r10, sp18, (u16) temp_r8_2, (u16) GetUnitSpriteHeight(temp_r9));
        }
        temp_r10 = temp_r5 + 0x10;
        temp_r9 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x40) + (var_r4 * 4)), void **, 0x28);
        temp_r1 = temp_r6 + 0xC;
        Set3DSpriteSlideTargetAndStart(temp_r9, temp_r1, temp_r10, temp_r1, (s32) temp_r10);
        if (M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        if (var_r0_3 & 0xFF) {
            sp14 = (s32) M2C_FIELD(temp_r9, s16 *, 0x52);
            sp10 = (s32) M2C_FIELD(temp_r9, s16 *, 0x50);
            temp_r8_3 = GetUnitSpriteWidth(temp_r9);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r9, void **, 0x64), 1, sp10, sp14, (u16) temp_r8_3, (u16) GetUnitSpriteHeight(temp_r9));
        }
        M2C_FIELD(temp_r9, s16 *, 0x34) = temp_r11;
        M2C_FIELD(temp_r9, s16 *, 0x36) = temp_r10;
        if (M2C_FIELD(M2C_FIELD(temp_r9, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_4 = 1;
        } else {
            var_r0_4 = 0;
        }
        if (var_r0_4 & 0xFF) {
            temp_r11_2 = M2C_FIELD(temp_r9, s16 *, 0x52);
            temp_r10 = M2C_FIELD(temp_r9, s16 *, 0x50);
            temp_r8_4 = GetUnitSpriteWidth(temp_r9);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r9, void **, 0x64), 1, (s32) temp_r10, (s32) temp_r11_2, (u16) temp_r8_4, (u16) GetUnitSpriteHeight(temp_r9));
        }
        if (Ov003_IsValueInRange3(var_r4, 3, 5) != 0) {
            SetTextSpriteValue(M2C_FIELD(arg0, void **, 0x54), M2C_FIELD(((var_r4 * 0x18) + M2C_FIELD(arg0, s32 *, 0x44)), s32 *, 0xC));
            temp_r1_2 = M2C_FIELD(arg0, void **, 0x54);
            M2C_FIELD(temp_r1_2, s16 *, 6) = (s16) (temp_r6 + 0x1B);
            M2C_FIELD(temp_r1_2, s16 *, 8) = temp_r5;
            if (var_r4 != 3) {
                var_r0_5 = 0;
            } else if (M2C_FIELD(((var_r4 * 0x18) + M2C_FIELD(arg0, s32 *, 0x44)), s32 *, 0xC) != 4) {
                var_r0_5 = 0;
            } else {
                var_r0_5 = 1;
            }
            if (var_r0_5 != 0) {
                temp_r5_2 = M2C_FIELD(arg0, void **, 0x54);
                temp_r1_3 = (M2C_FIELD(temp_r5_2, u8 *, 0x20) & ~1) | 1;
                M2C_FIELD(temp_r5_2, u8 *, 0x20) = temp_r1_3;
                M2C_FIELD(temp_r5_2, u8 *, 0x20) = (u8) ((temp_r1_3 & ~0x1E) | 0x14);
                DrawTextSprite(temp_r5_2);
                M2C_FIELD(temp_r5_2, u8 *, 0x20) = (u8) (M2C_FIELD(temp_r5_2, u8 *, 0x20) & ~1);
            } else {
                DrawTextSprite(M2C_FIELD(arg0, void **, 0x54));
            }
        } else {
            AddSprite((u16) ((temp_r6 - 4) & 0x1FF), (u8) temp_r5, (u16) ((sp24 & ((s32) (Ov003_GetEntryValueIconTile(var_r4, (u8) M2C_FIELD(((var_r4 * 0x18) + M2C_FIELD(arg0, s32 *, 0x44)), s32 *, 0xC)) + 0x200) >> ((u32) (**gCur3DSpriteEngine << 0x11) >> 0x1E))) | 0x8400), &data_ov003_02210484, 0xB);
        }
        var_r4 += 1;
    } while ((u32) var_r4 < 8U);
}
#pragma pop
/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual init method at vtable offset 0xC. */
void Ov003_BattleSetupScene_CallInit(void **scene);

/* Class-script action thunk: run the battle-setup scene's map/player-marker
 * draw for the scene object already in r0 (Ov003_DrawSetupMapPlayers). */
void Ov003_DrawSetupMapPlayersEntry(void *scene);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual show/enter method at vtable offset 0x14. */
void Ov003_BattleSetupScene_CallShow(void **scene);

/* Prepare an ov003 scene object's display: reset its two status sprites to the scene's
 * slide offset, release the previous group and part-sprite handles, and remember that
 * the display is set up (bit 6 of the state byte) unless a link session owns it. */
void SetupSceneObjectDisplay(void *entity);

/* Class-script action thunk: run the battle-setup scene's per-frame
 * update/input handler for the scene object already in r0. */
void Ov003_BattleSetupScene_UpdateEntry(void *scene);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual hide method at vtable offset 0x18, which slides the setup
 * panels out again. */
void Ov003_BattleSetupScene_CallHide(void **scene);

/* Closes an ov003 scene object's display: tweens the two status sprites out (the
 * upper one to the scene's slide offset, the lower one off the top) and hides the
 * shared sprite and, when the scene is sliding, every sprite of the parts array. */
void CloseSceneObjectDisplay(void *entity);

/* Class-script action of the ov003 battle-setup scene: forward to the scene
 * object's virtual resume method at vtable offset 0x10, which restarts the
 * scene's sprite animation. */
void Ov003_BattleSetupScene_CallResume(void **scene);

/* True while the ov003 scene display's upper tween sprite is still sliding:
 * its elapsed-frame counter has not reached the tween's duration. */
u8 IsSceneDisplayTopTweenRunning(void *arg0);

/* Whether this ov003 setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout (OV003_SETUP_LAYOUT_*). */
u8 Ov003_SceneUsesWallpaperLayout(void *scene);

/* Class-script action thunk: broadcast the setup player state for the setup
 * panel object already in r0 (Ov003_SendSetupPlayerState). */
void Ov003_SendSetupPlayerStateEntry(void *panel);

/* Class-script action thunk: hide the battle-setup panel's sprites for the
 * panel object already in r0 (Ov003_HideSetupPanelSprites). */
void Ov003_HideSetupPanelSpritesEntry(void *panel);

/* Class-script action thunk: apply the local network player's shared setup
 * option values to the scene object already in r0. */
void Ov003_SyncSetupOptionsFromRecordEntry(void *scene);

