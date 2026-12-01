/* Split from main_020785B0.c; original range 0x020785B0–0x02078828. */
#include "common.h"
#include "battle_map.h"
#include "gx.h"
#include "ds3dsprite.h"
#include "sound.h"
static inline s32 ClampRenderCoord(s32 v, u16 *dims, s32 axis) {
 s32 max=dims[axis]-1;
 if(v>max)return max;
 if(v<0)v=0;
 return v;
}
typedef struct { u8 x,y; u16 dx:3,dy:3,kind:4,unused:4,angle:2; u8 value; } MapRenderEntry;

typedef struct { s32 x,y,z; } Vec3;
typedef struct { u8 kind:6; u8 side:2; u8 pad[5]; u16 hp:7; u16 rest:9; } RenderUnit;
typedef struct { Vec3 pos; void *unit; s32 kind,frame,variant,side,hp,flags; u8 color; u8 pad[3]; s32 extra; u8 mode; u8 pad2[3]; } UnitRenderContext;
extern u8 gMapCellCodes[1920], gMapCellShades[1920];
extern s16 gSinCosTable[2048];
extern u32 gTerrainClassFlags[][2];

extern u32 gFrameCounter;
extern u8 gMapHighlightState[24];

/* Decides each frame whether property cells are drawn in their owner's palette
 * band: only in the zoomed-in view, and only for the last 80 frames of every
 * 140-frame pulse. */
void Map_UpdateOwnerColorBands(void) {
    s32 GetViewZoom(s32);
    extern s32 *gCurrentMap;
    s32 cellSize;
    if ((s32)(gFrameCounter % MAP_VIEW_OWNER_BAND_CYCLE) < MAP_VIEW_OWNER_BAND_DELAY) {
        gMapHighlightState[MAP_VIEW_OWNER_BANDS] = 0;
    } else {
        gMapHighlightState[MAP_VIEW_OWNER_BANDS] = 1;
    }
    if (GetViewZoom(*gCurrentMap + MAP_VIEW_ZOOM) <= 0) {
        cellSize = MAP_SPRITE_ZOOM_SMALL;
    } else {
        cellSize = MAP_SPRITE_ZOOM_LARGE;
    }
    if (cellSize == MAP_SPRITE_ZOOM_SMALL) {
        gMapHighlightState[MAP_VIEW_OWNER_BANDS] = 0;
    }
}

/* Advance the highlighted unit's flash colour index: the unit cycles through its
 * four flash colours (MAP_VIEW_FLASH_COLORS), one step every 12 frames. */
void Map_UpdateUnitFlashFrame(void) {
    gMapHighlightState[MAP_VIEW_FLASH_FRAME] = (gFrameCounter / 12) & 3;
}

#pragma scheduling on
/* Draw the tileset's four-colour background quad, then restore the map projection. */
void DrawMapBackground(void) {
    void GX_SetOrthoProjection(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    void ApplyMapViewProjection(s32);
    extern s32 *gCurrentMap;
    extern u16 gMapBackgroundCornerColors[][4];
    u32 tileset = M2C_FIELD(*gCurrentMap, u8 *, MAP_TILESET);
    u16 *cornerColors = gMapBackgroundCornerColors[tileset];
    REG_GX_MTX_MODE = 0;
    REG_GX_MTX_IDENTITY = 0;
    GX_SetOrthoProjection(0, 192, 0, 256, -1000, 0, 4096, 1, 0);
    REG_GX_BEGIN_VTXS = GX_PRIM_QUADS;
    REG_GX_COLOR = cornerColors[0];
    REG_GX_VTX_16 = 0; REG_GX_VTX_16 = 0;
    REG_GX_COLOR = cornerColors[1];
    REG_GX_VTX_16 = 0xC00000; REG_GX_VTX_16 = 0;
    REG_GX_COLOR = cornerColors[2];
    REG_GX_VTX_16 = 0xC00100; REG_GX_VTX_16 = 0;
    REG_GX_COLOR = cornerColors[3];
    REG_GX_VTX_16 = 0x100; REG_GX_VTX_16 = 0;
    REG_GX_END_VTXS = 0;
    ApplyMapViewProjection(*gCurrentMap + MAP_VIEW_ZOOM);
    REG_GX_COLOR = GX_RGB_WHITE;
}

/* Sets one of the map ambience loops (a scripted sound slot) to a volume derived
 * from how many of its cells are on screen: the count is scaled by the view zoom
 * and eased into 0..SOUND_VOLUME_MAX, then the loop is started at that volume.
 * A zero count leaves the slot silent. */
void SetAmbienceSoundVolume(s32 slot, s32 soundId, s32 cellCount) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    s32 GetViewZoom(s32);
    M2C_UNK PlaySlotScriptedSound(s32, s32, s32);
    M2C_UNK PlaySlotScriptedSoundAtVolume(s32, s32, s32, s32);
    extern s32 *gCurrentMap;
    s32 zoom;
    s32 volume;
    s32 count;

    count = cellCount;
    zoom = GetViewZoom(*gCurrentMap + MAP_VIEW_ZOOM);
    volume = 0;
    if (count != 0) {
        if (count < 8) {
            count = 8;
        }
        volume = EaseInterpolate(EASE_LINEAR, 0, SOUND_VOLUME_MAX, count * zoom, 0x1000);
        if (volume > SOUND_VOLUME_MAX) {
            volume = SOUND_VOLUME_MAX;
        } else if (volume < 0) {
            volume = 0;
        }
    }
    if (PlaySlotScriptedSound(slot, volume, 0xA) != 0) {
        return;
    }
    if (volume == 0) {
        return;
    }
    PlaySlotScriptedSoundAtVolume(slot, -1, soundId, volume);
}

#pragma push
#pragma opt_strength_reduction off
void DrawMapEffectEntry(void*);
void RenderUnitAt(s32,s32,s32,u8);
void Map_SubmitTerrainQuads(s32,s32,s32,s32,s32,s32,s32,s32);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma scheduling off
void DrawMap(void);
#pragma pop
void func_02078c60(s32 x,s32 y,s32 angle,s32 kind);

#pragma push
#pragma scheduling on
#pragma opt_common_subs on
/* Draws one map order/effect marker on the 3D layer: kind 3 is a pulsating
   alpha-blended quad, 6/7/8 are sprites (optionally rotated) and 9 calls the
   map's cell callback. */
void DrawMapEffectEntry(void *arg0);
#pragma pop
/* Draws the unit standing on map tile (x,y): finds its record, collects the status
 * bits that select the unit's status icons (fuel/HP warning, cargo, acted,
 * selected, ...), converts the tile to world coordinates and hands it to
 * RenderUnitSprite. */
void RenderUnitAt(s32 x, s32 y, s32 extra, u8 mode);

#pragma scheduling on
/* Draws the 3D unit sprite for `unit` at `origin`: picks the sprite variant from
   the owner's army index plus the acted/selected flags, fills the shared render
   context, draws the body and then the status icons on either side of it. */
void RenderUnitSprite(Vec3 *origin,RenderUnit *unit,s32 player,s32 flags,s32 extra,u8 mode);
/* Submit the terrain quads of one map cell: the terrain class's flags say whether
 * the cell has a visible top (bit 3) and/or a side face (bit 4); a property adds
 * its owner's corner height to the top.  A cell with two facing variants (d)
 * submits both, the first lowered by that height. */
void Map_SubmitTerrainQuads(s32 x,s32 y,s32 terrain,s32 altTerrain,s32 tile,s32 visible,s32 cornerA,s32 cornerB);

