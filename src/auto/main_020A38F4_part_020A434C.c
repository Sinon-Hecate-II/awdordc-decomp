/* Split from main_020A38F4.c; original range 0x020A434C–0x020A445C. */
#include "common.h"
#include "battle_map.h"
typedef struct MapEffectParticle { u16 x, y, dx, dy, sprite, unkA; } MapEffectParticle;
static inline void DrawMapParticleAtX(u8 x,MapEffectParticle *p,void *map) {
 void DS3D_AddSpriteQuad(s32, s32, u32, u16 *);extern u8 data_021204a4[];
 DS3D_AddSpriteQuad(x,(u8)((p->y>>8)-M2C_FIELD(map,s16 *,0x514a)),0,(u16 *)(data_021204a4+p->sprite*8));
}

typedef struct { u16 first; u16 low:6; u16 type:4; u16 kind:4; u16 top:2; u8 value; u8 flags:4; u8 mode:4; u8 extra; u8 last; } Unk020AEntry;

/* Give the acting player a one-turn weather-change delay when the weather turns
 * adverse (rain, snow or sandstorm). */
void SetWeatherChangeDelay(s32 weather);

#pragma opt_instruction_scheduling off
/* When the weather changes to an adverse one (rain, snow or sandstorm), give
 * every active player `turns` turns of weather-change delay.  (The delay array
 * sits one byte past MAP_WEATHER_RESET, so player 1's entry is at RESET + 1.) */
void SetWeatherChangeDelayForAllPlayers(s32 weather, s32 turns);
#pragma opt_instruction_scheduling reset
/* Give the acting player a weather-change delay for `weather`, unless it is clear
 * weather or the map's weather is already `weather` (so nothing changed). */
void SetWeatherChangeDelayIfChanged(s32 weather);

/* Starts the map's weather transition to `weather`: every active player gets
 * `turns` turns of weather-change delay, then the transition sprite (a normal
 * change, not a reset to the start weather) is created. */
void StartWeatherChange(s32 weather, s32 turns);

/* Decide the weather to announce for the next turn: manual weather (mode != 1)
   falls back to the map's reset weather, random weather picks the next one using
   the transition chances of the current weather. */
s32 RollNextWeather(void);

/* Bring the map back to the weather it started with: if the start weather
 * differs from the current one, first note the change for the acting player,
 * then start a transition sprite towards the start weather. */
void BeginWeatherResetTransition(void);

/* Sets up the clear-weather map effects: the four drifting records get random
 * positions and their drift velocities from data_020f3ba4, and all 32 weather
 * particles are parked so none is drawn. */
void InitClearWeatherEffects(void);

/* Sets up the rain weather effect: loads the particle sprites and palette, then
 * scatters the 32 falling particles at random positions with their drift pattern. */
void InitRainEffects(void);

/* Sets up the snow weather effect: loads the snow particle sprites and scatters
 * the 32 falling particles at random positions with a sideways drift. */
void InitSnowEffects(void);

/* Sets up the sandstorm weather effect: loads the sand particle sprites and scatters
 * the 32 drifting particles at random positions with a fast sideways drift. */
void InitSandstormEffects(void);

/* Install the map effect set for the given weather: clear, rain, snow or
 * sandstorm particles and their drift records. */
void ApplyWeatherEffects(u32 weather);

/* Fixes the map's weather to `weather`: current, start and reset weather all
 * become it, and the automatic weather change is turned off. */
void SetMapWeather(s32 weather);

#pragma push
#pragma opt_instruction_scheduling on
/* Rain pass, drawn through the effect sprite engine: advance the off-screen
 * weather particles (16 of the 32 by turn) and draw them as rain sprites. */
void DrawRainParticles(void);

#pragma push
#pragma opt_instruction_scheduling on
/* Snow pass, drawn through the effect sprite engine: advance the off-screen
 * weather particles (16 of the 32 by turn) and draw them as snow sprites. */
void DrawSnowParticles(void);
#pragma scheduling on
void DrawSandstormParticles(void) {
    void DS3D_AddSpriteQuad(s32, s32, u32, u16 *);
    extern u8 data_0212049c[];
    extern s32 *gCurrentMap;
    extern s32 gVBlankCount;
    s16 i;
    s32 offset;
    void *p;
    void *q;
    s32 drawOffset;
    s32 end;
    u32 j;
    s16 next;
    i = 0;
    offset = 0;
    do {
        p = M2C_FIELD(gCurrentMap, void **, 0xC);
        i++;
        M2C_FIELD(p, u16 *, offset) += M2C_FIELD((u8 *)p + offset, u16 *, 4);
        q = (u8 *)M2C_FIELD(gCurrentMap, void **, 0xC) + offset;
        offset += 12;
        M2C_FIELD(q, u16 *, 2) += M2C_FIELD(q, u16 *, 6);
    } while (i < 32);
    j = (u32)(gVBlankCount << 31) >> 27;
    end = j + 16;
    if (end <= (s32)j) return;
    drawOffset = (s16)j * 12;
    do {
        p = (u8 *)M2C_FIELD(gCurrentMap, void **, 0xC) + drawOffset;
        q = M2C_FIELD(gCurrentMap, void **, 0);
        {
            u16 x = M2C_FIELD(p, volatile u16 *, 0);
            s16 mx = M2C_FIELD(q, volatile s16 *, 0x5148);
            u16 y = M2C_FIELD(p, u16 *, 2);
            s16 my = M2C_FIELD(q, s16 *, 0x514a);
            u8 relativeX = (x >> 8) - mx;
            u8 relativeY = (y >> 8) - my;
            DS3D_AddSpriteQuad((u32)((u16)((relativeX - 16) & 0x1ff)), relativeY,
                              0, (u16 *)data_0212049c);
        }
        next = j + 1;
        drawOffset += 12;
        j = next;
    } while (end > (s32)j);
}
#pragma scheduling reset
/* Draws the map's current weather particles on the main 3D sprite engine: the
 * engine is switched to the main screen for the draw and restored afterwards,
 * then the drawer chosen by MAP_WEATHER runs (nothing in clear weather). */
void DrawWeatherEffects(void);

#pragma scheduling reset
/* Create the sprite that draws the current map's weather (rain, snow or sandstorm
 * particles) over the battlefield: one sprite of gWeatherEffectSpriteClass, placed
 * on sprite layer 1 of the active 3D-sprite engine. */
void CreateWeatherEffectSprite(void);

/* Remove the battlefield weather effect: delete the sprite CreateWeatherEffectSprite
 * created (every object of gWeatherEffectSpriteClass). */
void DeleteWeatherEffectSprites(void);

/* Store the 8-byte map order `record` into the map's order queue at `index`
 * (used when a saved battle restores the queue). */
void SetMapOrderRecord(void *record, s32 index);

/* Empties the map's order queue: every one of its 32 records is cleared, with the
 * record's rectangle, type, value and countdown all set to 0. */
void ClearMapOrders(void);

/* Reset the map's order queue: clear the type of the order at the head of the
 * queue, then clear every order record. */
void ResetMapOrders(void);

/* Returns the first map order whose tile rectangle covers (x, y), whatever its type, or NULL. */
MapOrder *FindMapOrderAtTile(s32 x, s32 y);

/* Finds the first map order of the given type whose rectangle contains the
 * tile (x, y), or NULL. */
void *FindMapOrderOfTypeAt(s32 x,s32 y,s32 type);

/* Returns 1 when the map order covering tile (x, y) has its effect position
 * marked in the current cell layer: the tile lies in the order effect area
 * (a commander power, a missile...) being shown on the map. */
u8 IsCellInOrderEffectArea(s32 x, s32 y);

/* The destructible map feature anchored exactly at tile (x, y), or NULL: the map
 * order covering the tile must resolve to this tile and still have hit points left. */
s32 FindMapFeatureAtTile(s32 x,s32 y);

/* The destructible map feature anchored at tile (x, y), or NULL: only a tile
 * whose terrain kind is a feature tile can hold one. */
s32 FindDestructibleFeatureAtTile(s32 x,s32 y);

#pragma scheduling off
/* The battle-preview target kind of tile (x, y): 1 when the tile has destructible
 * terrain hit points left, otherwise the type of the attack order anchored on it,
 * or 0 when the tile holds neither. */
s32 GetTileTargetKind(s32 x, s32 y);
#pragma scheduling reset
/* Writes the tile a map order's effect plays at into out: a line attack (or a
 * player-facing line) plays on the order's own tile, a radius-5 area attack one
 * tile right and two rows below its rectangle origin.  Returns 0 for an order
 * with no fixed effect tile. */
s32 GetMapOrderEffectPosition(MapOrder *order, s16 *out);
typedef struct { u8 x,y; u16 width:3; u16 height:3; u16 type:4; u16 kind:4; u16 top:2; u8 value; u8 flags:4; u8 mode:4; u8 extra; u8 last; } Unk020ADimEntry;
