/* Split from ov002_021E3210.c; original range 0x021E3578–0x021E377C. */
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
void func_ov002_021e3210(void *arg0);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Rebuild one versus-screen player panel's list of drawn stat entries from its
 * own source entries: clear the five display entries, then copy each source
 * entry whose value differs from the other player's CO (or that is already
 * highlighted) into the display list, rebased onto the other panel's base stat
 * value.  The display list therefore holds only the differences the gauge
 * between the two players draws. */
void BuildPanelDisplayEntries(void *panel) {
    s8 CountPanelEntries(void *);
    extern u8 gPlayerSettings;
    s32 count, i;
    PanelStat *out;
    PanelStatFlags *src;

    for (i = 0; i < 5; ++i) {
        M2C_FIELD(panel + i * 4, s16 *, PANEL_STAT_DISPLAY) = -1;
    }
    count = CountPanelEntries(panel + PANEL_STAT_SOURCE);
    i = 0;
    out = (PanelStat *)(panel + PANEL_STAT_DISPLAY);
    if (count > 0) {
        src = (PanelStatFlags *)(panel + PANEL_STAT_SOURCE + 2);
        do {
            if (!src->comparison || src->highlighted) {
                u8 player = M2C_FIELD(panel, u8 *, PANEL_PLAYER);
                s32 other = player == 0 ? 1 : 0;
                s32 otherTable = player == 0 ? 1 : 0;
                u8 *entry = &gPlayerSettings + other * VERSUS_DATA_STRIDE;
                void *table = M2C_FIELD(&gPlayerSettings + otherTable * VERSUS_DATA_STRIDE, void **, 4);
                if (M2C_FIELD(table + entry[0x13] * 4, void **, 0x1c) || src->highlighted) {
                    out->value = M2C_FIELD(M2C_FIELD(M2C_FIELD(panel, void **, PANEL_OTHER), void **, PANEL_STAT_TABLE), u8 *, 2)
                               + M2C_FIELD(panel + i * 4, s16 *, PANEL_STAT_SOURCE);
                    out->stat = src->stat;
                    out->order = src->order;
                    out->highlighted = src->highlighted;
                    ++out;
                }
            }
            ++i;
            src = (PanelStatFlags *)((u8 *)src + sizeof(PanelStat));
        } while (i < count);
    }
}
#pragma opt_strength_reduction on
#pragma opt_common_subs on
/* Reset a versus-screen player panel for its gauge animation: record how many of
 * the five stat entries are filled, then, when the player's CO gauge is shown,
 * clear the icon index of every entry in the stat, source and display lists and
 * empty stat entries 1..4. */
void ResetPanelEntries(void *panel) {
s8 CountPanelEntries(void *);void *entry;s32 i;
M2C_FIELD(panel,s8 *,PANEL_ENTRY_COUNT)=CountPanelEntries(panel+PANEL_ENTRIES);if(!M2C_FIELD(panel,u8 *,PANEL_GAUGES_SHOWN))return;
for(entry=panel+PANEL_ENTRIES,i=0;i<5;i++,entry+=4)M2C_FIELD(entry,u8 *,2)&=~7;
{void *q; s32 j;for(q=panel+PANEL_STAT_SOURCE,j=0;j<5;j++,q+=4)M2C_FIELD(q,u8 *,2)&=~7;}
{void *q; s32 j;for(q=panel+PANEL_STAT_DISPLAY,j=0;j<5;j++,q+=4)M2C_FIELD(q,u8 *,2)&=~7;}
{void *q; s32 j;for(q=panel+PANEL_ENTRIES+4,j=1;j<5;j++,q+=4)M2C_FIELD(q,s16 *,0)=-1;}
}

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

