/* Split from ov003_021E3500.c; original range 0x021E3500–0x021E36CC. */
#include "common.h"
#include "ov003_scene.h"

typedef struct { u32 low:8; u32 middle:6; u32 high:6; u32 rest:12; } PreviewItemFields;
typedef struct { u32 enabled:1; u32 rest:31; } PreviewItemStatus;

typedef struct PreviewBits { u8 low:2; u8 bank:2; u8 high:4; } PreviewBits;

typedef struct MenuBits3ff8 { u8 bank:2; u8 other:6; } MenuBits3ff8;
typedef struct EngineBits3ff8 { u16 low:13; u16 shift:2; u16 high:1; } EngineBits3ff8;

void func_ov003_021e3500(void *arg0) {
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK RenderTextLayerMessage(void *, M2C_UNK, s32, s32);
    M2C_UNK SetPanelChoice(void *, M2C_UNK);
    void *CreateTextLayer(void *);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK CreateCampaignMapLoadQueue(void *);
    M2C_UNK AppendCampaignMapLoadEntry(u16, s32);
    M2C_UNK GetOv003SceneTextY();
    u32 CountDownloadedMapIds();
    M2C_UNK SetOv003SceneState(M2C_UNK);
    M2C_UNK Ov003_SetMapConfirmEnabled();
    void Sprite_ResumeAnimation(void *);

    register void *r5 asm("r5");
    register s32 r6 asm("r6");
    u8 r4;

    u32 x;
    u8 cnt;
    u8 count2;
    register u8 i;
    u8 j;
    register unsigned long base;
    void *temp_r6;
    u8 temp_r1;

    r5 = arg0;
    x = CountDownloadedMapIds();
    cnt = 0;
    i = 0;
    base = M2C_FIELD(r5, s32 *, 0x6C);
    r4 = 0;
    do {
        if (M2C_FIELD(base + ((s32)r4 * 0x6F8), u8 *, 0x27) != 0) {
            cnt = (u8)(cnt + 1);
        }
        r4 = (u8)(r4 + 1);
    } while (r4 < 5);
    if (x >= (u32)cnt) {
        x = (u32)cnt;
    }
    if (x != 0) {
        CreateCampaignMapLoadQueue(r5);
        i = 0;
        goto loop_test;
        do {
            AppendCampaignMapLoadEntry(
                M2C_FIELD(M2C_FIELD(r5, s32 *, 0x5C) + ((s32)i * 2), u16 *, 0x12),
                base + ((s32)i * 0x6F8));
            temp_r1 = (u8)(((M2C_FIELD(r5, u8 *, 0x60) | 0x40) & ~0x30) | 0x20);
            M2C_FIELD(r5, u8 *, 0x60) = temp_r1;
            switch ((u32)((u32)temp_r1 << 0x1A) >> 0x1E) {
            case 0:
                temp_r6 = CreateTextLayer(r5);
                RenderTextLayerMessage(temp_r6, 3, GetOv003SceneTextY() << 5, 0x47000023);
                M2C_FIELD(temp_r6, s32 *, 0x58) = M2C_FIELD(temp_r6, s32 *, 0x58) | 0x400;
                SetPanelChoice(temp_r6, 0);
                break;
            case 1:
                temp_r6 = CreateTextLayer(r5);
                RenderTextLayerMessage(temp_r6, 3, GetOv003SceneTextY() << 5, 0x47000024);
                M2C_FIELD(temp_r6, s32 *, 0x58) = M2C_FIELD(temp_r6, s32 *, 0x58) | 0x400;
                SetPanelChoice(temp_r6, 1);
                break;
            }
            i = (u8)(i + 1);
        loop_test:
            x = CountDownloadedMapIds();
            count2 = 0;
            j = 0;
            base = M2C_FIELD(r5, s32 *, 0x6C);
            j = 0;
            do {
                if (M2C_FIELD(base + ((s32)j * 0x6F8), u8 *, 0x27) != 0) {
                    count2 = (u8)(count2 + 1);
                }
                j = (u8)(j + 1);
            } while (j < 5);
            if (x >= (u32)count2) {
                x = (u32)count2;
            }
        } while (i < x);
        return;
    }
    PlaySoundEffect(0x1000E);
    if (M2C_FIELD(r5, u8 *, 0x39) != 0) {
        Hide3DSprite(M2C_FIELD(r5, s32 *, 0x4C));
    }
    SetOv003SceneState(2);
    M2C_FIELD(r5, s8 *, 0x38) = 0;
    Sprite_ResumeAnimation(r5);
    Ov003_SetMapConfirmEnabled();
}

/* Leave the link map-select screen without starting a battle: keep map
 * confirming enabled, hide the view's sprite if it is on screen, reset the
 * scene phase and the view state, then show the view's sprites again. */
void Ov003SceneView_CancelMapSelect(Ov003SceneView *view);

/* Tail-call thunk: resume the animation of the sprite already in r0
 * (Sprite_ResumeAnimation). */
void Sprite_ResumeAnimationEntry(void *sprite);

#pragma push
#pragma opt_common_subs off
void func_ov003_021e3714(void *arg0);
#pragma pop
/* Draws the map-preview panel's unit-category grid: eight cells in a
 * three-column layout, each showing a category icon and, when that category has
 * units on the map, how many.  `originX`/`originY` slide the panel into place. */
void Ov003_DrawPreviewUnitCategoryGrid(void *panel, s16 originX, s16 originY);

#pragma opt_common_subs off
#pragma opt_propagation on
#pragma opt_strength_reduction on
void func_ov003_021e3aec(void *arg0, s32 arg1);

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
void func_ov003_021e3ff8(void *arg0,s32 arg1,s32 arg2);
#pragma pop
