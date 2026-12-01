/* Split from ov000_02175FB0.c; original range 0x021769DC–0x02176E28. */
#include "common.h"
#include "ds3dsprite.h"

#pragma opt_strength_reduction off
void func_ov000_02175fb0(void *a);
#pragma opt_strength_reduction reset
/* Apply the unit panel's staged army/CO choice and redraw its theme: copy the
 * panel's pending index (+0x08) into the one on show (+0x04), re-upload that CO's
 * name graphics, reload the panel's graphics block and palette, then toggle the
 * window's colour-theme flag used by the next redraw. */
void Ov000_StatsWindow_RedrawPanelTheme(void *arg0) {
    Ov000StatsWindow *window = (Ov000StatsWindow *)arg0;
    M2C_UNK func_ov000_02175878(void *);
    M2C_UNK func_ov000_02175ed8(void *);
    void *panel;

    panel = window->panel;
    M2C_FIELD(panel, s32 *, 4) = M2C_FIELD(panel, s32 *, 8);
    func_ov000_02175ed8(arg0);
    func_ov000_02175878(arg0);
    window->toggle = 1 - window->toggle;
}

/* Full redraw of the ov000 unit info panel on the sub engine: offset layer 0
 * of its 3D sprite by (2,1), draw the backdrop, the tile frame around the unit
 * and the unit's stats, then mark layers 0..2 dirty. */
void Ov000Info_DrawFullPanel(M2C_UNK arg0) {
    M2C_UNK DrawInfoPanelBackdrop(M2C_UNK);
    M2C_UNK DrawInfoPanelUnitFrame(M2C_UNK);
    M2C_UNK Ov000Info_DrawUnitPanel(M2C_UNK);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    DS3D_BANK(gCur3DSpriteEngine)->corner[0] = 2;
    DS3D_BANK(gCur3DSpriteEngine)->corner[4] = 1;
    DrawInfoPanelBackdrop(arg0);
    DrawInfoPanelUnitFrame(arg0);
    Ov000Info_DrawUnitPanel(arg0);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER2;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER1;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER0;
    gCur3DSpriteEngine = savedEngine;
}

/* Blink refresh of the ov000 unit info panel on the sub engine: draw the
 * backdrop and the unit's stats (but not the tile frame), then mark layers 2
 * and 0 dirty. */
void Ov000Info_DrawBlinkPanel(M2C_UNK entry) {
    M2C_UNK DrawInfoPanelBackdrop();
    M2C_UNK Ov000Info_DrawUnitPanel(M2C_UNK);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    DrawInfoPanelBackdrop();
    Ov000Info_DrawUnitPanel(entry);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER0);
    gCur3DSpriteEngine = savedEngine;
}

#pragma opt_strength_reduction off
/* Fills a unit info entry's recommendation lists: six stat words from the
 * per-kind stats table, then up to eight unit kinds this kind is strong
 * against (score >= 90) and eight it is good against (score >= 70), each list
 * sorted by score, plus the two totals at +0x58/+0x5c. */
void BuildUnitRecommendations(s32 entry, s32 unitKind) {
extern s32 data_ov000_021ae40c[];extern u8 data_ov000_021ae2c8[];extern u8 data_ov000_021ae2cc[];
s32 GetBestWeaponDamagePercent(s32,s32,s32);
s32 otherKind,compare,score,tier,temp; s32 *statTable=(s32 *)((u8 *)data_ov000_021ae40c+unitKind*48);void *panel;
for(otherKind=0;otherKind<6;otherKind++){panel=M2C_FIELD(entry,void **,16);M2C_FIELD((u8 *)panel+otherKind*4,s32 *,0x64)=statTable[otherKind+(M2C_FIELD(panel,s32 *,16)>0?0:6)];}
for(otherKind=0;otherKind<8;otherKind++){M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0x7c)=0;M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0x9c)=0;}
M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)=0;
M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)=0;
for(otherKind=1;otherKind<27;otherKind++){
score=GetBestWeaponDamagePercent(otherKind,unitKind,0);
if(score>=90)tier=3;else if(score>=70)tier=2;else if(score>0)tier=1;else tier=0;
switch(tier){
case 3:
if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)<8){
M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)*4,s32 *,0x7c)=otherKind;
M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)*4,s32 *,0xbc)=score;
M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)++;
}break;
case 2:
if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)<8){
M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)*4,s32 *,0x9c)=otherKind;
M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)*4,s32 *,0xdc)=score;
M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)++;
}break;
}
}
for(otherKind=0;otherKind<M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc)-1;otherKind++)for(compare=otherKind+1;compare<M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0xfc);compare++){void *left=(u8 *)M2C_FIELD(entry,void **,16)+otherKind*4;void *right=(u8 *)M2C_FIELD(entry,void **,16)+compare*4;if(M2C_FIELD(left,s32 *,0xbc)<M2C_FIELD(right,s32 *,0xbc)){temp=M2C_FIELD(left,s32 *,0x7c);M2C_FIELD(left,s32 *,0x7c)=M2C_FIELD(right,s32 *,0x7c);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0x7c)=temp;temp=M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0xbc);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0xbc)=M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0xbc);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0xbc)=temp;}}
for(otherKind=0;otherKind<M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100)-1;otherKind++)for(compare=otherKind+1;compare<M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x100);compare++){void *left=(u8 *)M2C_FIELD(entry,void **,16)+otherKind*4;void *right=(u8 *)M2C_FIELD(entry,void **,16)+compare*4;if(M2C_FIELD(left,s32 *,0xdc)<M2C_FIELD(right,s32 *,0xdc)){temp=M2C_FIELD(left,s32 *,0x9c);M2C_FIELD(left,s32 *,0x9c)=M2C_FIELD(right,s32 *,0x9c);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0x9c)=temp;temp=M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0xdc);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+otherKind*4,s32 *,0xdc)=M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0xdc);M2C_FIELD((u8 *)M2C_FIELD(entry,void **,16)+compare*4,s32 *,0xdc)=temp;}}
{s32 offset=unitKind*12; s32 a,b; a=*(volatile s32 *)(data_ov000_021ae2c8+offset);b=*(volatile s32 *)(data_ov000_021ae2cc+offset);M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x58)=a;M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x5c)=b;}
}
/* Whether the ov000 unit-statistics panel should draw its button hints: a unit
 * is shown, nothing holds the map view, and the map is in cursor mode. */
u8 Ov000_StatsWindow_ShouldShowHints(void *arg0) {
    Ov000StatsWindow *entry = (Ov000StatsWindow *)arg0;
    s32 GetMapViewHoldCount();
    s32 GetMapInputState();
    u8 show;

    if (entry->hasUnit == 0) {
        return 0U;
    }
    if (GetMapViewHoldCount() != 0) {
        return 0U;
    }
    if (GetMapInputState() == 0) {
        show = 1;
    } else {
        show = 0;
    }
    return show;
}

/* True for the unit kinds that receive the AI's special combat-value adjustment. */
s32 IsAiCombatSpecialUnitKind(s32 unitKind) {
    switch (unitKind) {
    case 0xE:
    case 0x10:
    case 0x11:
        return 1;
    default:
        return 0;
    }
}

