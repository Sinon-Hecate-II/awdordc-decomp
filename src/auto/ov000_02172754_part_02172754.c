/* Split from ov000_02172754.c; original range 0x02172754–0x02172AA0. */
#include "common.h"
#include "battle_map.h"
typedef struct PaletteIndices { u8 values[6]; } PaletteIndices;
typedef struct ArmyInfoCoStatus {
    u32 face : 8;
    u32 : 13;
    u32 power : 11;
} ArmyInfoCoStatus;
static inline u16 *ScenePalette(u32 n) { extern void *gCur3DSpriteEngine; return (u16 *)(M2C_FIELD(gCur3DSpriteEngine,u8 **,0x30)+((n<<5)&~1)); }
extern s32 data_ov000_021b976c, data_ov000_021b9bec, data_ov000_021bb06c, data_ov000_021b9c6c, data_ov000_021b99ec, data_ov000_021bb1ec;
extern void *g3DSpriteEngineSub;
extern void *gCur3DSpriteEngine;
extern void **gCurrentMap;extern M2C_UNK gInfoFrameGfxUnset, gInfoFrameGfxEnglish, gInfoFrameGfxFrench, gInfoFrameGfxGerman, gInfoFrameGfxItalian, gInfoFrameGfxSpanish;
extern M2C_UNK data_ov000_021d841c, data_ov000_021b8f5c;

#pragma opt_strength_reduction off
s32 Ov000_InfoPanel_UpdateData(void *arg0) {
    s32 GetTerrainKindFromInfoId(s32);
    s32 GetPropertyIncome(s32, s32);
    s32 Divide(s32, s32);
    void LoadFacePalette(s32, s32, s32, s32, u8);
    s32 GetPlayerArmyVariantIfSet(s32);
    s32 GetCoPowerMeterCost(M2C_UNK, M2C_UNK);
    s32 _fflt(s32);
    s32 func_020714f0(s32, s32);
    s32 func_02071a1c(u32);
    s32 _fmul(u32, u32);
    s32 _fdiv(s32, s32);
    u32 _ffix(s32);
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern void **gCurrentMap;
    extern s8 gTerrainDefenseStars[32];

    void *context = arg0;
    s32 player;
    s32 playerId;
    s32 changed;
    void *saved;
    s32 off;
    s32 *p18;
    s32 val;
    s32 i;
    u8 *rcd;
    s32 funds;
    s32 r8v;
    int k;
    void *rec;

    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    p18 = *(s32 **)((u8 *)arg0 + 0x18);
    changed = 0;
    val = GetTerrainKindFromInfoId(*p18);
    val = GetPropertyIncome(0, val);
    p18 = *(s32 **)((u8 *)context + 0x18);
    if (val >= 0 && val <= 0x270f && val != p18[2]) {
        s32 q,rem;
        q = Divide(val, 0x3e8);
        p18[6] = q;
        rem = val - q * 0x3e8;
        q = Divide(rem, 0x64);
        p18[5] = q;
        rem = rem - q * 0x64;
        q = Divide(rem, 0xa);
        p18[4] = q;
        p18[3] = rem - q * 0xa;
        p18[2] = val;
    }
    val = GetTerrainKindFromInfoId(**(s32 **)((u8 *)context + 0x18));
    val = gTerrainDefenseStars[val];
    (*(s32 **)((u8 *)context + 0x18))[1] = val;
    i = 0;
    off = 0;
    do {
        u8 *map = *(u8 **)gCurrentMap;
        u8 *info = *(u8 **)((u8 *)context + 0x18);
        playerId = i + 1;
        rec = map + 0x67a4 + playerId * 0x8c;
        rcd = info + 0x3c + off;
        {
            u8 b1e = *((u8 *)rec + 0x1e);
            u8 old34;
            u8 old33;
            old33 = rcd[0x33];
            old34 = rcd[0x34];
            player = playerId;
            if (b1e == 0 || *((u8 *)rec + 0x19) != 0) {
                rcd[0x33] = 0;
            } else {
                rcd[0x33] = 1;
            }
            rcd[0x34] = (*((u8 *)rec + 0x1c) != 0);
            if (rcd[0x33] != old33) changed = 1;
            if (rcd[0x34] != old34) {
                ArmyInfoCoStatus *co = (ArmyInfoCoStatus *)((u8 *)rec + 0x6c);
                changed = 1;
                LoadFacePalette((u8)co->face, 0, 2, (u16)i, (u8)8);
            }
            {
                int j;
                s32 ready;
                ArmyInfoCoStatus *co = (ArmyInfoCoStatus *)((u8 *)rec + 0x6c);
                funds = *(s32 *)rec;
                if (funds >= 0 && funds <= 0xf423f) {
                    if (funds != *(s32 *)(rcd + 0x2c)) {
                        s32 initial = 1;
                        *(s32 *)(rcd + 0x2c) = funds;
                        *(s32 *)(rcd + 0x28) = initial;
                        for (k = 5; k >= 0; k--) {
                            r8v = initial;
                            for (j = 0; j < k; j++) r8v *= 10;
                            {
                                s32 q2 = Divide(funds, r8v);
                                if (*(s32 *)(rcd + 0x28) == 1 && q2 != 0) *(s32 *)(rcd + 0x28) = k + 1;
                                funds = funds - q2 * r8v;
                                *(s32 *)(rcd + 0x10 + k * 4) = q2;
                            }
                        }
                    }
                }
                *(s32 *)(rcd + 0xc) = *((u8 *)rec + 0x18);
                *(s32 *)(rcd + 8) = *((u8 *)rec + 0x31);
                *(u8 *)(rcd + 0x30) = (u8)GetPlayerArmyVariantIfSet(player);
                funds = GetCoPowerMeterCost(player, 2);
                if (0.0f == (float)funds) {
                    *(s32 *)(rcd + 4) = 0;
                    rcd[0x31] = 0;
                    ready = 0;
                } else {
                    u32 power = co->power;
                    *(s32 *)(rcd + 4) = (s32)((12.0f * (float)power) / (float)funds);
                    rcd[0x31] = ((u32)funds == (co->power));
                    ready = 1;
                }
                rcd[0x32] = ready;
            }
        }
        i++;
        off += 0x38;
    } while (i < 4);
    return (gCur3DSpriteEngine = saved, changed);
}
#pragma opt_strength_reduction reset
/* Uploads the info window's frame graphics for the window's language
   (LANGUAGE_*) into the sub screen's tile buffer. */
void DrawInfoWindowFrame(void *unused);

/* Draw the selected terrain's banner: its graphic, the tileset-specific tiles
   and its localized name. */
void DrawTerrainInfoBanner(void *entry);

/* Draw the selected terrain's icon into the info window's tile layer 1: the
 * window flag picks the tile base (0x52 or 1) and the icon is drawn in palette
 * bank 4, but only when the terrain has an icon. */
void DrawTerrainInfoIcon(void *window);

void func_ov000_02172dc0(void *p);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_02172e90(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Uploads the selected terrain's name graphic into the sub screen's name tile
 * buffer. The graphic index comes from the terrain definition table; -1 means
 * the terrain has no name graphic. */
void DrawTerrainInfoNameGraphic(void *panel);

#pragma opt_strength_reduction off
/* Draws one row per active player in the map info window: the player's army
 * emblem sprite (its table chosen by the info window's view) followed by the
 * player's army label element. */
void DrawPlayerArmyList(void *info);
#pragma opt_strength_reduction reset
/* Redraw the map info panel's terrain name graphic and, when a terrain is
 * selected, its banner; then flip the panel's two-way display selector for the
 * next redraw. */
void RedrawTerrainInfoPanel(void *panel);

/* Draws the map info window on the lower screen: first the window frame, then
 * either the selected terrain's icon or the map overview (cleared preview area,
 * terrain preview centred with its name drawn below), then one row per player. */
void DrawMapInfoWindow(void *window);

