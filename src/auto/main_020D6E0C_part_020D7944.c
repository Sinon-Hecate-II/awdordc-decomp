/* Split from main_020D6E0C.c; original range 0x020D7944–0x020D7BC8. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
/* The OBJ tile word of one info-panel frame piece: tile 0x150 and tile 0x60,
 * each shifted down by the current engine's tile boundary, with OAM flags
 * 0x9000.  Spelled out so the six calls in DrawUnitInfoFrame share it. */
#define PANEL_FRAME_TILE ((((0x150 >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))&1023)|0x9000)+((0x60 >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))&1023))
static inline s32 Tile6e0c(s32 tile, s32 offset) {
extern void *gCur3DSpriteEngine;
return (((tile >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))&1023)|0x9000)+((offset >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))&1023);
}
static inline void Draw6e0c(s32 x,s32 y,s32 tile,s32 offset,void *data) {
void AddSprite(u16,u16,u16,void *,s32);
AddSprite((u16)x,(u16)y,(u16)Tile6e0c(tile,offset),data,10);
}
static inline void DrawSecond7944(u16 x,u16 y) { extern void *gCur3DSpriteEngine;extern M2C_UNK gSpriteDesc16x16;void AddSprite(u16,u16,u16,void *,s32);AddSprite(x,y,(u16)(((1023&(0x150>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30)))|0x9000)+(1023&(0x60>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30)))),&gSpriteDesc16x16,10); }
static inline s32 SpriteTile7944(s32 tile) { extern void *gCur3DSpriteEngine;return (tile>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))&1023; }
/* X offsets from the info panel's x to the icons of the units it carries:
 * [panel side][carried icon slot].  The icons sit 16 pixels apart and grow
 * away from a left-hand panel; a right-hand panel fills them leftwards. */
typedef struct { s32 v[2][2]; } OffsetTable;
extern OffsetTable gCarriedUnitIconOffsets;
extern s32 *gCurrentMap;
void DrawUnitIcon(s32, s32, s32, s32);

#pragma push
#pragma opt_strength_reduction off
/* Draws the frame around the unit-info panel at screen (x,y) from six sprite
 * pieces: three along the top and three along the bottom.  kind 0 (the terrain
 * panel) uses the short frame, starting 24 pixels down; the unit and
 * carried-unit panels use the tall one.  side is not used here.  The frame is
 * then configured in the current sprite bank: priority 1, eight cell rows above
 * and below the split, and the attribute mode bits cleared. */
void DrawUnitInfoFrame(s32 x,s32 y,s32 side,s32 kind);
#pragma push
#pragma opt_common_subs off
void func_020d759c(s32 panelX, s32 panelY, s32 side);
#pragma pop
/* Draws a unit's icon on the map at screen (x,y): copies the unit's 16x16 icon
 * tile for its kind and the owning player's colour variant into the sprite
 * engine, draws that sprite and a second one below it, and then the unit's
 * health-bar count as a decimal number unless the unit is at full health.
 * iconIndex is the carried-unit icon slot; unit is the unit's BattleMapUnit
 * record, 0 for an empty slot. */
void DrawUnitIcon(s32 x,s32 y,s32 iconIndex,s32 unit){
s32 GetUnitKind(s32);s32 GetUnitHealthBarCount(s32);s32 GetUnitIconTiles(s32,u8);
void QueueMemoryCopy(s32,s32,s32,s32);void AddSprite(u16,u16,u16,void *,s32);void DrawDecimalNumber(s32,u8,s32);
extern void *gCur3DSpriteEngine;extern M2C_UNK gSpriteDesc16x16;
extern s32 *gCurrentMap;
s32 kind=GetUnitKind(unit);s32 unitIndex,variant,healthBars,tile;s32 screenY,screenX;
if(unit==0)unitIndex=0;else unitIndex=(unit-(*gCurrentMap+MAP_UNIT_RECORDS))/MAP_UNIT_STRIDE;
variant=M2C_FIELD(*gCurrentMap+((unitIndex>>6)+1)*MAP_PLAYER_STRIDE,u8 *,0x67cd);
healthBars=GetUnitHealthBarCount(unit);tile=(iconIndex+1)*4+0x218;
QueueMemoryCopy(GetUnitIconTiles(kind,variant),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x1c)+(tile<<5),128,0);
screenY=y&255;screenX=x&511;
AddSprite((u16)screenX,(u16)screenY,(u16)((1023&(tile>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30)))+0x8000),&gSpriteDesc16x16,9);
screenY+=0x400;
AddSprite((u16)screenX,(u16)screenY,(u16)((1023&(0x150>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30))|0x9000)+(1023&(0x60>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<17)>>30)))),&gSpriteDesc16x16,10);
if(healthBars==10)return;
DrawDecimalNumber((x+8)&511,(y+8)&255,healthBars);
}
#pragma opt_common_subs reset
/* Draws the icons of the units `unit` carries, just above the info panel at
 * (x,y): the first carried unit goes in the icon slot of the panel's side,
 * then the next one in the slot beside it.  panelSide is 0 for a left-hand
 * panel and 1 for a right-hand one. */
void DrawCarriedUnits(s32 x, s32 y, s32 panelSide, BattleMapUnit *unit) {
    OffsetTable offsets = gCarriedUnitIconOffsets;
    s32 slot = 0;
    u32 carriedId;

    carriedId = unit->firstCarried;
    if (carriedId) {
        DrawUnitIcon(x + offsets.v[panelSide][0], y - 16, slot,
                     *gCurrentMap + MAP_UNIT_RECORDS + carriedId * MAP_UNIT_STRIDE);
        slot++;
    }
    carriedId = unit->nextCarried;
    if (!carriedId) return;
    DrawUnitIcon(x + offsets.v[panelSide][slot], y - 16, slot,
                 *gCurrentMap + MAP_UNIT_RECORDS + carriedId * MAP_UNIT_STRIDE);
}
static inline s32 SecondTile7944(void) {
extern void *gCur3DSpriteEngine;
u32 b,a;
a=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0);
b=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0);
return (((0x150 >> ((a<<17)>>30))&1023)|0x9000)+((0x60 >> ((b<<17)>>30))&1023);
}
