/* Split from ov003_021FBCF8.c; original range 0x021FBD48–0x021FC26C. */
#include "common.h"
#include "panel.h"
#include "sound.h"
#include "list_widget.h"
typedef struct PanelFlagByte { unsigned char low:3; unsigned char mode:3; unsigned char pending:1; unsigned char high:1; } PanelFlagByte;
static inline void PanelDispatch(void *p, int slot) { ((void (**)(void *))*(void **)p)[slot](p); }

static inline u8 PanelModeIs(void *p, u32 mode) {
    return ((u32)(M2C_FIELD(p,u8 *,0x3b)<<28)>>28)==mode;
}

static inline s32 PanelCategory(u32 kind) {
    switch(kind) {
    case 28: return 7;
    case 6: return 1;
    case 22: case 23: return 3;
    case 12: return 5;
    case 5: case 7: return 0;
    case 24: return 2;
    case 8: return 6;
    case 14: return 9;
    case 15: return 10;
    case 16: return 11;
    case 17: return 12;
    default: return 4;
    }
}

/* Map-list scroll input: scroll the panel's list widget by `delta` and, when the
 * list's first-visible index actually moves, refresh the map preview and play the
 * scroll sound. */
void Ov003_ScrollMapList(void *panel, s32 delta, s32 force);

void func_ov003_021fbd48(void *arg0, s32 arg1) {
    s32 GetSpriteAnimValue(void *);
    u32 GetMapCategory();
    s32 WrapValueToRangeOnce(s32, M2C_UNK, s16);
    M2C_UNK func_ov003_021f9b30(void *);
    s32 animValue;
    s16 temp_r1_3;
    s16 temp_r2;
    s16 temp_r3;
    s16 var_r5;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r0;
    s16 var_r0_2;
    s32 var_r1;
    s32 var_r1_2;
    s16 var_r1_3;
    s32 var_r2;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 var_r6;
    u32 temp_r0;
    u32 temp_r0_2;
    u8 temp_r4;
    u8 temp_r4_2;
    void *temp_r0_3;
    void *temp_r4_3;

    temp_r4 = (u8) (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s32 *, 0x14);
    temp_r0 = GetMapCategory();
    switch (temp_r0) {                              /* switch 1 */
    case 28:                                        /* switch 1 */
        var_r2 = 7;
        break;
    case 6:                                         /* switch 1 */
        var_r2 = 1;
        break;
    case 22:                                        /* switch 1 */
    case 23:                                        /* switch 1 */
        var_r2 = 3;
        break;
    case 12:                                        /* switch 1 */
        var_r2 = 5;
        break;
    case 5:                                         /* switch 1 */
    case 7:                                         /* switch 1 */
        var_r2 = 0;
        break;
    case 24:                                        /* switch 1 */
        var_r2 = 2;
        break;
    case 8:                                         /* switch 1 */
        var_r2 = 6;
        break;
    case 14:                                        /* switch 1 */
        var_r2 = 9;
        break;
    case 15:                                        /* switch 1 */
        var_r2 = 0xA;
        break;
    case 16:                                        /* switch 1 */
        var_r2 = 0xB;
        break;
    case 17:                                        /* switch 1 */
        var_r2 = 0xC;
        break;
    default: var_r2=4;break;
    }
    M2C_FIELD(((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s32 *, 4)+((var_r2 * 0xC) + M2C_FIELD(arg0, s32 *, 0x48))), u8 *, 0xA9) = temp_r4;
    temp_r4_2 = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s16 *, 0xC);
    temp_r0_2 = GetMapCategory();
    switch (temp_r0_2) {                            /* switch 2 */
    case 28:                                        /* switch 2 */
        var_r2_2 = 7;
        break;
    case 6:                                         /* switch 2 */
        var_r2_2 = 1;
        break;
    case 22:                                        /* switch 2 */
    case 23:                                        /* switch 2 */
        var_r2_2 = 3;
        break;
    case 12:                                        /* switch 2 */
        var_r2_2 = 5;
        break;
    case 5:                                         /* switch 2 */
    case 7:                                         /* switch 2 */
        var_r2_2 = 0;
        break;
    case 24:                                        /* switch 2 */
        var_r2_2 = 2;
        break;
    case 8:                                         /* switch 2 */
        var_r2_2 = 6;
        break;
    case 14:                                        /* switch 2 */
        var_r2_2 = 9;
        break;
    case 15:                                        /* switch 2 */
        var_r2_2 = 0xA;
        break;
    case 16:                                        /* switch 2 */
        var_r2_2 = 0xB;
        break;
    case 17:                                        /* switch 2 */
        var_r2_2 = 0xC;
        break;
    default: var_r2_2=4;break;
    }
    M2C_FIELD(((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s32 *, 4)+((var_r2_2 * 0xC) + M2C_FIELD(arg0, s32 *, 0x48))), u8 *, 0xD) = temp_r4_2;
    temp_r0_3 = M2C_FIELD(arg0, void **, 0x5C);
    M2C_FIELD(temp_r0_3, s32 *, 4) = (s32) (M2C_FIELD(temp_r0_3, s32 *, 4) + arg1);
    if (M2C_FIELD(temp_r0_3, u8 *, 0x14) != 0) {
        var_r1 = M2C_FIELD(temp_r0_3, s32 *, 4);
        if (var_r1 > (s32) M2C_FIELD(temp_r0_3, s32 *, 8)) {
            do {
                var_r1 = M2C_FIELD(temp_r0_3, s32 *, 4) - ((M2C_FIELD(temp_r0_3, s32 *, 8) - M2C_FIELD(temp_r0_3, s32 *, 0xC)) + 1);
                M2C_FIELD(temp_r0_3, s32 *, 4) = var_r1;
            } while (var_r1 > (s32) M2C_FIELD(temp_r0_3, s32 *, 8));
        }
        if (var_r1 < (s32) M2C_FIELD(temp_r0_3, s32 *, 0xC)) {
            do {
                temp_r1 = M2C_FIELD(temp_r0_3, s32 *, 4) + ((M2C_FIELD(temp_r0_3, s32 *, 8) - M2C_FIELD(temp_r0_3, s32 *, 0xC)) + 1);
                M2C_FIELD(temp_r0_3, s32 *, 4) = temp_r1;
            } while (temp_r1 < (s32) M2C_FIELD(temp_r0_3, s32 *, 0xC));
        }
    } else {
        temp_r1_2 = M2C_FIELD(temp_r0_3, s32 *, 4);
        var_r2_3 = M2C_FIELD(temp_r0_3, s32 *, 8);
        if (temp_r1_2 <= var_r2_3) {
            var_r2_3 = M2C_FIELD(temp_r0_3, s32 *, 0xC);
            if (temp_r1_2 >= var_r2_3) {
                var_r2_3 = temp_r1_2;
            }
        }
        M2C_FIELD(temp_r0_3, s32 *, 4) = var_r2_3;
    }
    func_ov003_021f9b30(arg0);
    temp_r4_3 = M2C_FIELD(arg0, void **, 0x60);
    M2C_FIELD(temp_r4_3, s32 *, 0xC) = (s32) (s16) (arg1 + (s16) M2C_FIELD(temp_r4_3, s32 *, 0xC));
    if (M2C_FIELD(temp_r4_3, u8 *, 0x1C) != 0) {
        var_r0 = M2C_FIELD(temp_r4_3, s32 *, 0xC);
        if (var_r0 > (s32) M2C_FIELD(temp_r4_3, s32 *, 0x10)) {
            do {
                var_r0 = M2C_FIELD(temp_r4_3, s32 *, 0xC) - ((M2C_FIELD(temp_r4_3, s32 *, 0x10) - M2C_FIELD(temp_r4_3, s32 *, 0x14)) + 1);
                M2C_FIELD(temp_r4_3, s32 *, 0xC) = var_r0;
            } while (var_r0 > (s32) M2C_FIELD(temp_r4_3, s32 *, 0x10));
        }
        if (var_r0 < (s32) M2C_FIELD(temp_r4_3, s32 *, 0x14)) {
            do {
                temp_r0_4 = M2C_FIELD(temp_r4_3, s32 *, 0xC) + ((M2C_FIELD(temp_r4_3, s32 *, 0x10) - M2C_FIELD(temp_r4_3, s32 *, 0x14)) + 1);
                M2C_FIELD(temp_r4_3, s32 *, 0xC) = temp_r0_4;
            } while (temp_r0_4 < (s32) M2C_FIELD(temp_r4_3, s32 *, 0x14));
        }
    } else {
        var_r1_2 = M2C_FIELD(temp_r4_3, s32 *, 0x10);
        temp_r0_5 = M2C_FIELD(temp_r4_3, s32 *, 0xC);
        if (temp_r0_5 <= var_r1_2) {
            var_r1_2 = M2C_FIELD(temp_r4_3, s32 *, 0x14);
            if (temp_r0_5 >= var_r1_2) {
                var_r1_2 = temp_r0_5;
            }
        }
        M2C_FIELD(temp_r4_3, s32 *, 0xC) = var_r1_2;
    }
    temp_r0_6 = WrapValueToRangeOnce(GetSpriteAnimValue(temp_r4_3 + 0x20), 0, (s16) ((s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * M2C_FIELD(temp_r4_3, s16 *, 4)));
    temp_r2 = M2C_FIELD(temp_r4_3, s16 *, 4);
    temp_r1_3 = (s16) M2C_FIELD(temp_r4_3, s32 *, 0xC) * temp_r2;
    if (temp_r0_6 <= (s32) temp_r1_3) {
        var_r0_2 = (temp_r1_3 - temp_r0_6);
        var_r1_3 = (temp_r0_6 + ((s16) ((s16) (s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * temp_r2) - temp_r1_3));
    } else {
        var_r0_2 = (((s16) ((s16) (s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * temp_r2) - temp_r0_6) + temp_r1_3);
        var_r1_3 = (temp_r0_6 - temp_r1_3);
    }
    var_r6=0;
    if(var_r0_2>var_r1_3)var_r6=1;
    animValue=GetSpriteAnimValue(temp_r4_3+0x20);
    temp_r3 = M2C_FIELD(temp_r4_3, s16 *, 4);
    var_r5 = (s16) M2C_FIELD(temp_r4_3, s32 *, 0xC) * temp_r3;
    temp_r0_7 = WrapValueToRangeOnce(animValue, 0, (s16) ((s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * temp_r3));
    if ((s8)var_r6 == 0) {
        if (temp_r0_7 > (s32) var_r5) {
            var_r5 += (s16) ((s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * M2C_FIELD(temp_r4_3, s16 *, 4));
        }
    } else if (temp_r0_7 < (s32) var_r5) {
        var_r5 -= (s16) ((s16)((s16) M2C_FIELD(temp_r4_3, s32 *, 0x10) + 1) * M2C_FIELD(temp_r4_3, s16 *, 4));
    }
    temp_r1_3=M2C_FIELD(temp_r4_3,s16 *,0x2C);
    M2C_FIELD(temp_r4_3, s16 *, 0x2E) = (s16) temp_r0_7;
    M2C_FIELD(temp_r4_3, s16 *, 0x30) = var_r5;
    M2C_FIELD(temp_r4_3, s16 *, 0x2C) = temp_r1_3;
    M2C_FIELD(temp_r4_3, u16 *, 0x22) = (u16) M2C_FIELD(temp_r4_3, u16 *, 0x24);
    PlaySoundEffect(0x10020);
}
#pragma opt_strength_reduction off
void func_ov003_021fc26c(void *arg0);
#pragma opt_strength_reduction reset
/* Host-side link step of the map-select confirm: take the pending 0x24-byte link
 * packet, mark it confirmed in its first word and send it back to the peers. */
void Ov003_AcknowledgeMapSelection(void *unused);

/* Back action of the ov003 map-select panel: flash the back button, hide the
 * panel and return to the scene, play the cancel sound unless this is a link
 * map screen (modes 6-8, or mode 4 in an online session) with an active link,
 * then clear the map-confirm flag. */
void Ov003_LeaveMapPanel(void *panelObj);

/* Close the ov003 map-select panel: hide its sliding panel body, put the scene
 * back into state 2, clear the panel's mode and resume its sprite animation. */
void Ov003_CloseMapPanel(void *panelObj);

#pragma scheduling off
void SetMenuPanelState(void *panel, u32 state);
void func_ov003_021fca84(void *arg0);
#pragma opt_instruction_scheduling reset
