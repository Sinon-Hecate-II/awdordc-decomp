/* Split from ov002_021E3210.c; original range 0x021E3210–0x021E3578. */
#include "common.h"
#include "gx.h"
#include "ds3dsprite.h"
#include "ov002_effects.h"
#include "ov002_panel.h"

typedef struct PanelStat {
    s16 value;
    u8 stat : 3;
    u8 order : 3;
    u8 highlighted : 1;
    u8 comparison : 1;
    u8 padding;
} PanelStat;

/* View of the flags byte when walking a panel's source entries. */
typedef struct PanelStatFlags {
    u8 stat : 3;
    u8 order : 3;
    u8 highlighted : 1;
    u8 comparison : 1;
} PanelStatFlags;

extern u8 data_ov002_021f30fd[], gVersusGaugeHp[];
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_ov002_021e3210(void *arg0) {
    s8 CountPanelEntries(void *);
    extern u8 gPlayerSettings;
    register void *panel = arg0;
    register s32 outCount;
    s32 scanned, count, marked;
    s32 i;
    PanelStat *out;
    register s32 slot;
    void *other;
    for (i = 0; i < 5; ++i) M2C_FIELD(panel + i * 4, s16 *, PANEL_STAT_SOURCE) = -1;
    count = CountPanelEntries(M2C_FIELD(panel, void **, PANEL_OTHER) + PANEL_ENTRIES);
    outCount = 0;
    slot = outCount;
    scanned = outCount;
    out = (PanelStat *)(panel + PANEL_STAT_SOURCE);
    if (data_ov002_021f30fd[M2C_FIELD(panel, u8 *, PANEL_PLAYER) * 0x18] != 0 && count != 0) {
        do {
            s32 stat = M2C_FIELD(panel + slot, u8 *, 0x1c);
            if (M2C_FIELD(panel + stat * 2, u8 *, PANEL_STAT_STATE) || M2C_FIELD(panel, u8 *, PANEL_GAUGES_SHOWN)) {
                other = M2C_FIELD(panel, void **, PANEL_OTHER);
                out->value = M2C_FIELD(M2C_FIELD(other, void **, PANEL_STAT_TABLE), u8 *, 1) +
                                           M2C_FIELD(other + outCount * 4, s16 *, PANEL_ENTRIES);
                out->stat = (u8)stat;
                other = M2C_FIELD(panel, void **, PANEL_OTHER);
                out->order = M2C_FIELD(other + outCount, u8 *, PANEL_STAT_ORDER);
                out->highlighted = 1;
                out->comparison = 0;
                ++outCount;
                ++out;
            }
            if (++slot == 5) slot = 0;
            ++scanned;
        } while (outCount != count);
    }
    {
        PanelStat *out;
        PanelStat *entries = (PanelStat *)(panel + PANEL_STAT_SOURCE);
        i = 0;
        if (i < outCount) {
            out = entries;
            do {
            slot = out->stat;
            if (M2C_FIELD(panel + slot * 2, u8 *, PANEL_STAT_STATE + 1) || M2C_FIELD(panel, u8 *, PANEL_GAUGES_SHOWN)) {
                out->highlighted = 0;
            } else {
                s32 j;
                PanelStat *next;
                j = i + 1;
                if (j < outCount) {
                    next = entries + j;
                    do {
                    if (slot == next->stat) {
                        out->highlighted = 0;
                        break;
                    }
                    ++next;
                    } while (++j < outCount);
                }
            }
            ++out;
            } while (++i < outCount);
        }
    }
    if (CountPanelEntries(panel + PANEL_STAT_SOURCE) != 0 &&
        M2C_FIELD(panel, u8 *, PANEL_GAUGES_SHOWN) &&
        gVersusGaugeHp[M2C_FIELD(panel, u8 *, PANEL_PLAYER) * 0x18] == 0) {
        u8 *flags = panel + PANEL_STAT_SOURCE + 2;
        flags[(CountPanelEntries(panel + PANEL_STAT_SOURCE) - 1) * 4] |= 0x40;
        marked = 1;
    } else {
        marked = 0;
    }
    {
    register PanelStat *out;
    s32 stat;
    out = (PanelStat *)(panel + PANEL_STAT_SOURCE) + outCount;
    for (; scanned < 5; ++scanned) {
        stat = M2C_FIELD(panel + scanned, u8 *, 0x1c);
        if (M2C_FIELD(panel + stat * 2, u8 *, PANEL_STAT_STATE) != M2C_FIELD(panel + stat * 2, u8 *, PANEL_STAT_STATE + 1)) {
            u8 *table;
            s32 value;
            if (M2C_FIELD(panel, u8 *, PANEL_PLAYER) == gPlayerSettings) {
                table = M2C_FIELD(panel, u8 **, PANEL_STAT_TABLE);
                other = M2C_FIELD(panel, void **, PANEL_OTHER);
                value = M2C_FIELD(M2C_FIELD(other, void **, PANEL_STAT_TABLE), u8 *, 1) +
                        (table[0] + table[outCount + 8]);
            } else {
                other = M2C_FIELD(panel, void **, PANEL_OTHER);
                table = M2C_FIELD(other, u8 **, PANEL_STAT_TABLE);
                value = table[1] + (table[0] + table[outCount + 3]);
            }
            out->value = value;
            out->stat = (u8)stat;
            other = M2C_FIELD(panel, void **, PANEL_OTHER);
            out->order = M2C_FIELD(other + outCount, u8 *, PANEL_STAT_ORDER);
            if (!M2C_FIELD(panel + stat * 2, u8 *, PANEL_STAT_STATE + 1) && !M2C_FIELD(panel, u8 *, PANEL_GAUGES_SHOWN))
                out->highlighted = 1;
            else
                out->highlighted = 0;
            out->comparison = 1;
            ++outCount;
            ++out;
        }
    }
    }
    if (!marked && M2C_FIELD(panel, u8 *, PANEL_GAUGES_SHOWN) &&
        gVersusGaugeHp[M2C_FIELD(panel, u8 *, PANEL_PLAYER) * 0x18] == 0) {
        u8 *flags = panel + PANEL_STAT_SOURCE + 2;
        flags[(CountPanelEntries(panel + PANEL_STAT_SOURCE) - 1) * 4] |= 0x40;
    }
}
#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Rebuild one versus-screen player panel's list of drawn stat entries from its
 * own source entries: clear the five display entries, then copy each source
 * entry whose value differs from the other player's CO (or that is already
 * highlighted) into the display list, rebased onto the other panel's base stat
 * value.  The display list therefore holds only the differences the gauge
 * between the two players draws. */
void BuildPanelDisplayEntries(void *panel);
#pragma opt_strength_reduction on
#pragma opt_common_subs on
/* Reset a versus-screen player panel for its gauge animation: record how many of
 * the five stat entries are filled, then, when the player's CO gauge is shown,
 * clear the icon index of every entry in the stat, source and display lists and
 * empty stat entries 1..4. */
void ResetPanelEntries(void *panel);

s32 GetPanelGaugeLength(void *arg0);

/* Give each of the two versus screen panels its player index, a link to the
 * other player's panel, and whether that player's CO gauge entries are drawn
 * (read from the other player's CO stat table). */
void PlayerPanels_Setup(s32 panels);

/* Rebuild both players' status panels: the two 0x68-byte panel objects at p
   and p+0x68 take their value and thresholds from the versus player settings,
   then have their icons, positions and gauges refreshed. */
void PlayerPanels_Init(void *p);

/* Swap the battle screen between the 3D and 2D views: for an odd phase swap the
 * LCDs and capture the 3D engine, for an even phase capture the 2D engine,
 * moving the extended-palette VRAM bank with the view.  Returns the next
 * phase. */
M2C_UNK SwapBattleScreenCapture(s32 *phase);

#pragma opt_strength_reduction off
M2C_UNK ConfigureBattleSpriteLayers(s32 *p);
#pragma opt_strength_reduction off
void DrawBattleSpriteGridTiles(M2C_UNK *p);
#pragma opt_strength_reduction on
/* Per-frame callback: swap the battle screen's 3D and 2D views and advance the
 * capture phase kept in gBattleSpriteState. */
void SwapBattleScreen(void);

/* Per-frame callback: reconfigure the battle overlay's 3D sprite layers for the
 * currently shown screen half. */
void UpdateBattleSpriteLayers(void);

/* Per-frame callback: redraw the battle sprite overlay's tile grid for the
 * currently shown screen half. */
void DrawBattleSpriteGrid(void);

/* Prepare the battle screen's 3D-sprite overlay: clear the two shared VRAM banks,
 * put the sub screen's sprite bank into mode 3, reset its layer tile fields and
 * palettes, then install the three per-frame callbacks that swap the two screen
 * halves, reconfigure the layers and draw the sprite grid.  `phase` is the half
 * currently shown. */
void InitBattleSpriteScene(s32 *phase);

/* Remove the battle sprite overlay's three per-frame callbacks that
 * InitBattleSpriteScene installed (the screen swap, the layer update and the
 * sprite-grid draw).  Callers hand it the battle sprite state, which the
 * original does not use. */
void TeardownBattleSpriteScene(void);

/* True while the battle scene is showing its swapped screen half (bit 0 of the
 * battle sprite phase that SwapBattleScreenCapture alternates each frame). */
s32 IsBattleScreenSwapped(s32 *phase);

/* Fill in one unit-model disc effect: its centre, the colour, radius and duration
 * it animates over, the polygon attributes it draws with, and the effect record
 * and variant it belongs to; the disc starts at frame 0. */
void InitEffectDisc(void *arg0, s16 x, s16 y, s16 z, u16 radiusFrom, u16 radiusTo, u16 color, u16 duration, u8 polygonAttr, u8 alphaTo, u8 mirror, u8 unk13);

/* Advance one frame of a unit-model disc effect: run its elapsed frame counter
 * up to the disc's duration. */
void AdvanceEffectDisc(EffectDisc *disc);

/* Draws one frame of a unit model's disc effect: eases the polygon alpha and the
   radius over the disc's lifetime, draws the filled circle in 3D and restores
   the default polygon attribute. */
void DrawModelEffectDisc(void *p);

/* No-op sibling of FreeModelNode used when tearing down a model node whose child
 * model has no separate data to release; the node pointer is ignored and nothing
 * is freed here (intentionally empty in this build). */
void FreeModelNodeNoOp(void *node);

/* Initialise a battle unit view's gauge layer: flag the view's side, take its
   gauge length from that side's panel, reset the gauge frame, screenshake, y offset
   and animation nibble, then pick the character expression from the gauge
   comparison and the CO's expression row. */
void InitUnitViewGauge(void *view, s32 side);

/* Compares the two versus-screen gauges. The low nibble of the state's byte 3
   picks which 24-byte gauge record is "this" side; returns 2 when the other
   side's gauge is far enough ahead (or both are low), 0 otherwise. */
s32 ComparePlayerGauges(void *arg0);

