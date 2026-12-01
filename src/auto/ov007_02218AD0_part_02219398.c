/* Split from ov007_02218AD0.c; original range 0x02219398–0x02219ACC. */
#include "common.h"
#include "ds3dsprite.h"
#include "ov007_map_editor.h"
#include "sound.h"

static inline s32 ov007_item_id(void *p) {
    void *q = M2C_FIELD(p, void **, 0);
    return q ? M2C_FIELD(q, u16 *, 8) : -1;
}


#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov007_02218ad0(void *arg0);
#pragma pop
void func_ov007_02218d8c(void *arg0);

M2C_UNK MapEditor_DrawPalettePanel(void *arg0);

M2C_UNK MapEditor_UpdatePalettePanel(void *arg);

/* Palette-panel class-script action: initialize the panel by forwarding it to
 * MapEditor_InitPalettePanel. */
void MapEditor_InitPalettePanelEntry(void *panel) {
    M2C_UNK MapEditor_InitPalettePanel(void *);
    MapEditor_InitPalettePanel(panel);
}

/* Class-script action thunk: forward the map editor in r0 to applying the
 * palette entry the cursor picked. */
void MapEditor_ApplyPaletteSelectionEntry(void *editor) {
    void MapEditor_ApplyPaletteSelection(void *);
    MapEditor_ApplyPaletteSelection(editor);
}

/* Class-script action thunk: forward the palette panel in r0 to its draw step. */
void MapEditor_DrawPalettePanelEntry(void *panel) {
    M2C_UNK MapEditor_DrawPalettePanel(void *);
    MapEditor_DrawPalettePanel(panel);
}

/* Palette-panel class-script action: rebuild the panel's palette page lists by
 * forwarding the panel to MapEditor_RebuildPaletteLists. */
void MapEditor_RebuildPaletteListsEntry(void *panel) {
    M2C_UNK MapEditor_RebuildPaletteLists(void *);
    MapEditor_RebuildPaletteLists(panel);
}

/* Palette-panel class-script action: free the panel's palette page lists by
 * forwarding the panel to MapEditor_FreePaletteLists. */
void MapEditor_FreePaletteListsEntry(void *panel) {
    M2C_UNK MapEditor_FreePaletteLists(void *);
    MapEditor_FreePaletteLists(panel);
}

/* Palette-panel class-script action: run the panel's per-frame input/update by
 * forwarding the panel to MapEditor_UpdatePalettePanel. */
void MapEditor_UpdatePalettePanelEntry(void *panel) {
    M2C_UNK MapEditor_UpdatePalettePanel(void *);
    MapEditor_UpdatePalettePanel(panel);
}

/* Palette-panel page tab: flip the panel between the unit and terrain palette
 * pages (MAP_EDITOR_PANEL_PAGE) and play the tab-change sound. */
M2C_UNK MapEditor_SwitchPalettePage(void *panel) {
    M2C_UNK PlaySoundEffect(M2C_UNK);
    u8 page;

    page = M2C_FIELD(panel, u8 *, MAP_EDITOR_PANEL_PAGE);
    switch (page) {
    case MAP_EDITOR_PAGE_UNIT:
        M2C_FIELD(panel, u8 *, MAP_EDITOR_PANEL_PAGE) = MAP_EDITOR_PAGE_TERRAIN;
        break;
    case MAP_EDITOR_PAGE_TERRAIN:
        M2C_FIELD(panel, u8 *, MAP_EDITOR_PANEL_PAGE) = MAP_EDITOR_PAGE_UNIT;
        break;
    }
    return PlaySoundEffect((M2C_UNK)SOUND_MENU_TAB);
}

/* Spawn the map editor's palette panel: its sprite class builds the panel's
 * frame and its palette-page lists. */
void MapEditor_SpawnPanel(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapEditorPanelClass;
    CreateSpriteFromClass(&gMapEditorPanelClass, DS3D_SPRITE_DEFAULT_LAYER);
}

/* The map editor's palette panel object, found by its sprite class (0 until
 * MapEditor_SpawnPanel has spawned it). */
M2C_UNK GetPanelObject(void) {
    M2C_UNK FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gMapEditorPanelClass;
    return FindObjectByClass(&gMapEditorPanelClass);
}

/* Enter callback of the CO-power panel's open-animation driver: when the panel
 * uses its first graphic variant, set the main engine's split state (the bank's
 * OBJ priority, no rows above and the rows-below count the open starts from) and
 * start the three row sprites' slide-in over the eight open frames; then hide the
 * panel's two spare sprites and reset the driver's frame counter. */
void BeginPanelOpen(void *driver) {
M2C_UNK GetPanelObject(void); void Start3DSpriteSlideIn(void *,s32); void Hide3DSprite(void *);
extern u16 **gCur3DSpriteEngine; extern u16 **g3DSpriteEngineMain;
u16 * volatile attrReg; u16 **savedEngine; void *panel;
panel=(void *)GetPanelObject();
if(M2C_FIELD(panel,u8 *,OV007_PANEL_VARIANT_A)!=0) {
savedEngine=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
attrReg=(u16 *)((u8 *)*g3DSpriteEngineMain+DS3D_BANK_OAMATTR);
*attrReg=(*attrReg & ~0xc0)|0x40;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_ABOVE)=0;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_BELOW)=0x10;
gCur3DSpriteEngine=savedEngine;
Start3DSpriteSlideIn(M2C_FIELD(panel,void **,OV007_PANEL_ROW0),8);
Start3DSpriteSlideIn(M2C_FIELD(panel,void **,OV007_PANEL_ROW1),8);
Start3DSpriteSlideIn(M2C_FIELD(panel,void **,OV007_PANEL_ROW2),8);
}
Hide3DSprite(M2C_FIELD(panel,void **,OV007_PANEL_SPRITE_A));
Hide3DSprite(M2C_FIELD(panel,void **,OV007_PANEL_SPRITE_B));
M2C_FIELD(driver,u16 *,OV007_PANEL_ANIM_FRAME)=0;
}

/* Panel-open animation step: ease the CO panel's three values from 0 to 256 over
 * 8 frames, drive the main engine's sprite split while it opens, and delete the
 * animation object once the 8 frames are up. */
void UpdatePanelOpen(void *arg) {
s32 EaseInterpolate(s32,s32,s32,s32,s32); void DeleteSpriteObject(void *);
extern u16 **gCur3DSpriteEngine; extern u16 **g3DSpriteEngineMain;
u16 * volatile attrReg; u16 **old; void *panel; s32 split;
panel=(void *)GetPanelObject();
M2C_FIELD(arg,s16 *,0x54)++;
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM0)=EaseInterpolate(4,0,256,M2C_FIELD(arg,s16 *,0x54),8);
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM1)=EaseInterpolate(4,0,256,M2C_FIELD(arg,s16 *,0x54),8);
if(M2C_FIELD(panel,u8 *,OV007_PANEL_VARIANT_A)) {
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM2)=EaseInterpolate(4,0,256,M2C_FIELD(arg,s16 *,0x54),8);
split=EaseInterpolate(0,16,4,M2C_FIELD(arg,s16 *,0x54),8);
old=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
attrReg=*g3DSpriteEngineMain+9; *attrReg=(*attrReg & ~0xc0)|0x40;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,0x51)=0;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,0x52)=split;
gCur3DSpriteEngine=old;
}
if(M2C_FIELD(arg,s16 *,0x54)>=8) DeleteSpriteObject(arg);
}

/* Show the co-power panel without an animation: clear the main 3D sprite bank's
 * per-layer flags, make the panel's two sprites visible, snap them onto their
 * target position and size, and drop the panel's first graphic variant flag. */
void ShowCoPowerPanel(void) {
    M2C_UNK GetPanelObject(void);
    void Show3DSprite(void *);
    void Sync3DSpriteToTarget(void *);
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineMain;
    u16 * volatile layer1;
    u16 * volatile layer2;
    u16 * volatile layer3;
    u16 **savedEngine;
    void *panel;

    panel = (void *)GetPanelObject();
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    layer1 = *g3DSpriteEngineMain;
    *layer1 = (*layer1 & ~0x200);
    layer2 = *gCur3DSpriteEngine;
    *layer2 = (*layer2 & ~0x400);
    layer3 = *gCur3DSpriteEngine;
    *layer3 = (*layer3 & ~0x800);
    Show3DSprite(M2C_FIELD(panel, void **, OV007_PANEL_SPRITE_A));
    Show3DSprite(M2C_FIELD(panel, void **, OV007_PANEL_SPRITE_B));
    Sync3DSpriteToTarget(M2C_FIELD(panel, void **, OV007_PANEL_SPRITE_A));
    Sync3DSpriteToTarget(M2C_FIELD(panel, void **, OV007_PANEL_SPRITE_B));
    M2C_FIELD(panel, u8 *, OV007_PANEL_VARIANT_A) = 0;
    gCur3DSpriteEngine = savedEngine;
}

/* Create the CO-power panel's open driver: a sprite object of
 * gCoPowerPanelOpenClass, owned by `owner`, whose child sprites
 * (BeginPanelOpen / ShowCoPowerPanel / UpdatePanelOpen) run the panel's
 * opening animation. */
void CreateCoPowerPanelOpen(void *owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    void (*createObject)(void **, void *) = (void (*)(void **, void *))CreateSpriteObject;
    extern M2C_UNK gCoPowerPanelOpenClass;

    createObject((void **)&gCoPowerPanelOpenClass, owner);
}

/* BeginPanelClose: prepare the CO panel for its close animation — when the
   second panel variant is in use, configure the main 3D sprite bank's split and
   start sliding the panel's three row sprites out, then hide its two small
   sprites and reset the driver's frame counter. */
void BeginPanelClose(void *driver) {
M2C_UNK GetPanelObject(void);
void Start3DSpriteSlideOut(void *, int); void Hide3DSprite(void *);
extern u16 **gCur3DSpriteEngine; extern u16 **g3DSpriteEngineMain;
u16 * volatile bankAttr; u16 **savedEngine; void *panel;
panel=(void *)GetPanelObject();
if (M2C_FIELD(panel,u8 *,OV007_PANEL_VARIANT_B)) {
savedEngine=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
bankAttr=*g3DSpriteEngineMain+9; *bankAttr=(*bankAttr & ~0xc0)|0x40;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_ABOVE)=0; M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_BELOW)=4; gCur3DSpriteEngine=savedEngine;
Start3DSpriteSlideOut(M2C_FIELD(panel,void **,0x44),6);
Start3DSpriteSlideOut(M2C_FIELD(panel,void **,0x48),6);
Start3DSpriteSlideOut(M2C_FIELD(panel,void **,0x4c),6);
}
Hide3DSprite(M2C_FIELD(panel,void **,0x50));
Hide3DSprite(M2C_FIELD(panel,void **,0x54));
M2C_FIELD(driver,u16 *,OV007_PANEL_ANIM_FRAME)=0;
}

/* Per-frame driver of the ov007 CO-power panel's close animation: eases the
 * panel's three row scales from full size down to zero over six frames, glides
 * the 3D sprite bank's split down the sheet, and deletes the driver object once
 * the animation is over. */
void UpdatePanelClose(void *driver) {
s32 EaseInterpolate(s32,s32,s32,s32,s32); void DeleteSpriteObject(void *);
extern u16 **gCur3DSpriteEngine; extern u16 **g3DSpriteEngineMain;
u16 * volatile bankAttr; u16 **savedEngine; void *panel; s32 rowsBelow;
panel=(void *)GetPanelObject();
M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME)++;
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM0)=EaseInterpolate(EASE_OUT_QUAD,256,0,M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME),6);
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM1)=EaseInterpolate(EASE_OUT_QUAD,256,0,M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME),6);
if(M2C_FIELD(panel,u8 *,OV007_PANEL_VARIANT_B)) {
M2C_FIELD(panel,u16 *,OV007_PANEL_ANIM2)=EaseInterpolate(EASE_OUT_QUAD,256,0,M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME),6);
rowsBelow=EaseInterpolate(EASE_LINEAR,4,16,M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME),6);
savedEngine=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
bankAttr=*g3DSpriteEngineMain+9; *bankAttr=(*bankAttr & ~0xc0)|0x40;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_ABOVE)=0;
M2C_FIELD(*gCur3DSpriteEngine,u8 *,DS3D_BANK_ROWS_BELOW)=rowsBelow;
gCur3DSpriteEngine=savedEngine;
}
if(M2C_FIELD(driver,s16 *,OV007_PANEL_ANIM_FRAME)>=6) DeleteSpriteObject(driver);
}

/* Applies the panel's 3D-sprite setup to the main engine: when the panel is visible
 * it enables sprite layers 1 and 2 and clears the split/blend state and the bank's
 * control bits; when it is hidden it marks the panel's two sprites dirty and clears
 * the bank's control bits. */
void UpdatePanelDisplay(void) {
    M2C_UNK GetPanelObject(void);
    void Clear3DSpriteLayer(s32);
    void Show3DSprite(void *);
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineMain;
    u16 * volatile attrReg;
    u16 * volatile bankA;
    u16 * volatile bankB;
    u16 * volatile bankC;
    u16 * volatile bankD;
    u16 * volatile bankE;
    u16 * volatile bankF;
    u16 **savedEngine;
    void *panel;

    panel = (void *)GetPanelObject();
    if (M2C_FIELD(panel, u8 *, 0x35) != 0) {
        savedEngine = gCur3DSpriteEngine;
        gCur3DSpriteEngine = g3DSpriteEngineMain;
        Clear3DSpriteLayer(1);
        Clear3DSpriteLayer(2);
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 4);
        attrReg = (u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) + 0x12);
        *attrReg = *attrReg & ~0xc0;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x51) = 0;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x52) = 0;
        M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x53) = 0;
        bankA = (u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        *bankA = *bankA & ~0x200;
        bankB = (u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        *bankB = *bankB & ~0x400;
        bankC = (u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        *bankC = *bankC & ~0x800;
        gCur3DSpriteEngine = savedEngine;
    } else {
        savedEngine = gCur3DSpriteEngine;
        gCur3DSpriteEngine = g3DSpriteEngineMain;
        Show3DSprite(M2C_FIELD(panel, void **, 0x50));
        Show3DSprite(M2C_FIELD(panel, void **, 0x54));
        bankD = *gCur3DSpriteEngine;
        *bankD = *bankD & ~0x200;
        bankE = *gCur3DSpriteEngine;
        *bankE = *bankE & ~0x400;
        bankF = *gCur3DSpriteEngine;
        *bankF = *bankF & ~0x800;
        gCur3DSpriteEngine = savedEngine;
    }
}

/* Create the CO-power panel's close driver: a sprite object of
 * gCoPowerPanelCloseClass, owned by `owner`, whose child sprites
 * (BeginPanelClose / UpdatePanelDisplay / UpdatePanelClose) run the panel's
 * closing animation. */
void CreateCoPowerPanelClose(void *owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    void (*createObject)(void **, void *) = (void (*)(void **, void *))CreateSpriteObject;
    extern M2C_UNK gCoPowerPanelCloseClass;

    createObject((void **)&gCoPowerPanelCloseClass, owner);
}

