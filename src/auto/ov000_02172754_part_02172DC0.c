/* Split from ov000_02172754.c; original range 0x02172DC0–0x02173058. */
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
void DrawInfoWindowFrame(void *unused);

/* Draw the selected terrain's banner: its graphic, the tileset-specific tiles
   and its localized name. */
void DrawTerrainInfoBanner(void *entry);

/* Draw the selected terrain's icon into the info window's tile layer 1: the
 * window flag picks the tile base (0x52 or 1) and the icon is drawn in palette
 * bank 4, but only when the terrain has an icon. */
void DrawTerrainInfoIcon(void *window);

void func_ov000_02172dc0(void *p){
M2C_UNK DrawTilemapBlock(s32,s32,u16,s32);
void *ctx,*saved;
if(M2C_FIELD(p,s32*,12)%4==0){
s32 *frames[6]={&data_ov000_021b976c,&data_ov000_021b9bec,&data_ov000_021bb06c,&data_ov000_021b9c6c,&data_ov000_021b99ec,&data_ov000_021bb1ec};
s32 **table=frames;
saved=gCur3DSpriteEngine;
ctx=g3DSpriteEngineSub;
gCur3DSpriteEngine=ctx;
{
s32 index=M2C_FIELD(p,s32*,12)/4;
s32 base=M2C_FIELD(g3DSpriteEngineSub,s32*,0x24);
DrawTilemapBlock((s32)table[index],base+0xc4,(u16)(M2C_FIELD(p,s32*,0)?0x52:1),4);
}
M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=2;
gCur3DSpriteEngine=saved;
}
M2C_FIELD(p,s32*,12)++;
if(24<=M2C_FIELD(p,s32*,12))M2C_FIELD(p,s32*,12)=0;
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_02172e90(void *arg0) {
    M2C_UNK BlendRgb555_16(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern u8 gArmyPaletteIndices[12];

    void *saved;
    u8 buf[6];
    register u8 *p;
    register u8 *bufptr;
    register s32 i;
    register s32 off;
    register s32 stride;
    void *rec;
    u8 mapByte;
    s32 rcd;
    s32 t;
    s32 counter;
    u8 r3v;
    u16 h;
    u8 *tab;
 
    *(PaletteIndices *)buf = *(PaletteIndices *)(gArmyPaletteIndices+6);

    *(s32 *)((s8 *)arg0 + 0x10) = *(s32 *)((s8 *)arg0 + 0x10) + 1;
    if (*(s32 *)((s8 *)arg0 + 0x10) > 0x80) {
        *(s32 *)((s8 *)arg0 + 0x10) = 0;
    }

    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;

    bufptr=buf;
    stride=0x8c;
    i = 0;
    off = 0;
    do {
        rec = (void *)((i + 1) * stride + (s32)*gCurrentMap + 0x6000);
        rcd = *(s32 *)((s8 *)arg0 + 0x18) + 0x3c + off;
        mapByte = *(u8 *)((s8 *)rec + 0x7c1);
        tab = *(u8 * volatile *)((s8 *)gCur3DSpriteEngine + 0x30);
        p = tab + ((bufptr[mapByte] << 5)&~1);
        tab = *(u8 * volatile *)((s8 *)gCur3DSpriteEngine + 0x30);
        tab += ((bufptr[mapByte] << 5)&~1);

        if (*(u8 *)((s8 *)rcd + 0x34) != 0) {
            *(u16 *)((s8 *)p + 0x06) = (u16)BlendRgb555_16(*(u16*)(tab+0x1e), 0, 8, 8);
        } else {
            if (*(u8 *)((s8 *)rcd + 0x30) != 0) {
                counter = *(s32 *)((s8 *)arg0 + 0x10);
                t = counter % 32;
                if (t <= 0x10) {
                    r3v = (u8)((t >> 1) & 0xff);
                } else {
                    t = t - 0x10;
                    t = t >> 1;
                    r3v = (u8)((8 - t) & 0xff);
                }
            } else if (*(u8 *)((s8 *)rcd + 0x31) != 0) {
                counter = *(s32 *)((s8 *)arg0 + 0x10);
                if (counter <= 0x40) {
                    r3v = (u8)((counter >> 3) & 0xff);
                } else {
                    counter = counter - 0x40;
                    counter = counter >> 3;
                    r3v = (u8)((8 - counter) & 0xff);
                }
            } else {
                r3v = 0;
            }
            *(u16 *)((s8 *)p + 0x06) = (u16)BlendRgb555_16(*(u16 *)(tab+0x1e), 0xffff, (16 - r3v) & 0xff, r3v);
        }

        i = i + 1;
        off = off + 0x38;
    } while (i < 4);

    *(u8 *)((s8 *)gCur3DSpriteEngine + 0x46) =
        (u8)(*(u8 *)((s8 *)gCur3DSpriteEngine + 0x46) | 0x10);
    gCur3DSpriteEngine = saved;
}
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

