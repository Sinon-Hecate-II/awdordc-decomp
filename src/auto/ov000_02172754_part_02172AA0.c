/* Split from ov000_02172754.c; original range 0x02172AA0–0x02172DC0. */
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
s32 Ov000_InfoPanel_UpdateData(void *arg0);
#pragma opt_strength_reduction reset
/* Uploads the info window's frame graphics for the window's language
   (LANGUAGE_*) into the sub screen's tile buffer. */
void DrawInfoWindowFrame(void *unused) {
 M2C_UNK LoadGraphicsBlock(M2C_UNK *,s32); u32 GetInfoWindowLanguage();
 void *savedEngine; s32 tiles; M2C_UNK *gfx;
 tiles=M2C_FIELD(g3DSpriteEngineSub,s32 *,0x28); savedEngine=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineSub;
 switch(GetInfoWindowLanguage()) {
 case LANGUAGE_UNSET:gfx=&gInfoFrameGfxUnset;break;
 case LANGUAGE_ENGLISH:gfx=&gInfoFrameGfxEnglish;break;
 case LANGUAGE_FRENCH:gfx=&gInfoFrameGfxFrench;break;
 case LANGUAGE_GERMAN:gfx=&gInfoFrameGfxGerman;break;
 case LANGUAGE_ITALIAN:gfx=&gInfoFrameGfxItalian;break;
 case LANGUAGE_SPANISH:gfx=&gInfoFrameGfxSpanish;break;
 default:gfx=&gInfoFrameGfxUnset;break;
 }
 LoadGraphicsBlock(gfx,tiles);gCur3DSpriteEngine=savedEngine;
}

/* Draw the selected terrain's banner: its graphic, the tileset-specific tiles
   and its localized name. */
void DrawTerrainInfoBanner(void *entry) {
    M2C_UNK LoadGraphicsBlock(M2C_UNK *, s32);
    void CopyToObjPaletteShadow(M2C_UNK, s32, s32);
    void DrawLocalizedText(s32, s32, s32, s32, s32, u16);
    s32 GetTerrainInfoContext();
    s32 GetTerrainGraphic(s32, s32);
    s32 GetTerrainNamePalette(s32, s32);
    s32 GetTerrainPaletteAlt(s32, s32);
    s32 GetTerrainNamePaletteTileset1(s32, s32);
    s32 GetTerrainNamePaletteTileset2(s32, s32);
    s32 GetTerrainNameId(s32, s32);
    s32 context; void *savedEngine; s32 drawY; s32 palette;
    context = GetTerrainInfoContext();
    palette = M2C_FIELD(entry, s32 *, 0) ? 0xa3 : 0x103;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    drawY = M2C_FIELD(entry, s32 *, 0) ? M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x10) + 0x20 : M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x10) + 0xa40;
    if (GetTerrainGraphic(context, *M2C_FIELD(entry, s32 **, 0x18))) {
        LoadGraphicsBlock((M2C_UNK *)GetTerrainGraphic(context, *M2C_FIELD(entry, s32 **, 0x18)), drawY);
    } else {
        LoadGraphicsBlock(&data_ov000_021d841c, drawY);
    }
    if (GetTerrainGraphic(context, *M2C_FIELD(entry, s32 **, 0x18))) {
        switch (M2C_FIELD(M2C_FIELD(gCurrentMap, s32 *, 0) + 0x5000, u8 *, 0x157)) {
        case 0: case 5: case 7: case 8: case 9:
            CopyToObjPaletteShadow(GetTerrainNamePalette(context, *M2C_FIELD(entry, s32 **, 0x18)), 0x80, 0xc0); break;
        case 1:
            CopyToObjPaletteShadow(GetTerrainNamePaletteTileset1(context, *M2C_FIELD(entry, s32 **, 0x18)), 0x80, 0xc0); break;
        case 2:
            CopyToObjPaletteShadow(GetTerrainNamePaletteTileset2(context, *M2C_FIELD(entry, s32 **, 0x18)), 0x80, 0xc0); break;
        case 3: case 4: case 6:
            CopyToObjPaletteShadow(GetTerrainPaletteAlt(context, *M2C_FIELD(entry, s32 **, 0x18)), 0x80, 0xc0); break;
        }
    } else {
        CopyToObjPaletteShadow((s32)&data_ov000_021b8f5c, 0x80, 0xc0);
    }
    DrawLocalizedText(2, 0xa, 1, GetTerrainNameId(context, *M2C_FIELD(entry, s32 **, 0x18)), 0xf000, (u16)palette);
    gCur3DSpriteEngine = savedEngine;
}

/* Draw the selected terrain's icon into the info window's tile layer 1: the
 * window flag picks the tile base (0x52 or 1) and the icon is drawn in palette
 * bank 4, but only when the terrain has an icon. */
void DrawTerrainInfoIcon(void *window) {
 M2C_UNK DrawTilemapBlock(s32,s32,u16,s32);
 s32 GetTerrainInfoContext(); s32 GetTerrainIcon(s32,s32);
 s32 tiles; void *saved; s32 context,icon; s32 tileBase;
 saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
 context=GetTerrainInfoContext();
 tiles=M2C_FIELD(g3DSpriteEngineSub,s32 *,0x24);
 tileBase=M2C_FIELD(window,s32 *,0)?0x52:1;
 icon=GetTerrainIcon(context,*M2C_FIELD(window,s32 **,0x18));
 if(GetTerrainIcon(context,*M2C_FIELD(window,s32 **,0x18))) DrawTilemapBlock(icon,tiles+0xc4,(u16)tileBase,4);
 gCur3DSpriteEngine=saved;
}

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

