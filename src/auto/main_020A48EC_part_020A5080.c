/* Split from main_020A48EC.c; original range 0x020A5080–0x020A5364. */
#include "common.h"
#include "battle_map.h"
typedef union { struct { u16 a,b,c,d; }; struct { u16 unitId,orderType,x,y; }; } Unk020APosition;
typedef struct { u8 pad[5]; u8 player:3; u8 rest:5; } Unk020APlayer;
typedef struct { u8 x,y; u16 a:3; u16 b:3; u16 type:4; u16 rest:6; u8 value; u8 player:3; u8 enabled:1; u8 mode:4; u8 extra,last; } Unk020ABaseEntry;
typedef struct { u16 first; u16 low:6; u16 type:4; u16 kind:4; u16 top:2; u8 value; u8 flags:4; u8 mode:4; u8 extra; u8 last; } Unk020AEntry;

/* s16 cursor into the selection queue held by an order-effect sprite. */
#define ORDER_SPRITE_QUEUE_CURSOR 0x54

/* Append an order record to the map's order queue (entries at map+0x58A4, the
   first one with type 0 is free): tile (a,b), counts c/d, order type e, player f,
   enabled flag g and value h.  Returns the new record. */
Unk020AEntry *AddMapOrder(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,u8 g,s32 h);

/* Queue a map order and also set its playback fields: mode (which doubles as
 * the initial countdown), kind, top and last.  Returns the new record. */
M2C_UNK AddMapOrderEx(s32 x,s32 y,s32 width,s32 height,s32 type,s32 player,u8 enabled,s32 value,s32 mode,s32 kind,s32 top,s32 last);

/* Remove a map order from the map's order queue (entries from map+MAP_ORDERS): shift
 * every later entry down one slot, stopping at the free entry (type 0) that ends
 * the queue. */
void RemoveMapOrder(Unk020AEntry *order);

/* Return the signed sprite tile offset of a unit facing `facing` (0..3, the top
 * two bits of the unit's facing word): facing right (0) adds 0x2000 tiles to the
 * sprite's base tile, facing left (2) subtracts it, and up/down are centred. */
s32 GetFacingOffset(s32 facing);

/* Queue a 3x3 area attack (MAPORDER_ATTACK_AREA) centred on the tile (x, y) for
 * `player`, with a value of 99 and a last value of 50. */
void AddAreaAttackOrder(s32 x, s32 y, s32 player);

/* Queue a point/column attack (MAPORDER_ATTACK_POINT) on the tile (x, y) for
 * `player`, playing `mode` with `kind`. */
void AddPointAttackOrder(M2C_UNK x, M2C_UNK y, s32 player, s32 mode, s32 kind);

/* Queue the player-facing variant of a point/column attack
 * (MAPORDER_ATTACK_POINT) on the tile (x, y) for `player`, playing `mode` with
 * `kind`. */
void AddFacingPointAttackOrder(M2C_UNK x, M2C_UNK y, s32 player, s32 mode, s32 kind);

/* Queue a line attack (MAPORDER_ATTACK_LINE) on the tile (x, y) for `player`,
 * playing `mode` with `kind`, a value of 99 and a last value of 80. */
void AddLineAttackOrder(s32 x, s32 y, s32 player, s32 mode, s32 kind);

/* Queue a player-facing line attack (MAPORDER_ATTACK_LINE_FACING) on the tile
 * (x, y) for `player`, playing `mode` with `kind`, a value of 99 and a last
 * value of 80. */
void AddFacingLineAttackOrder(s32 x, s32 y, s32 player, s32 mode, s32 kind);

/* Whether an order in the map's order queue is still doing something: attack
 * orders are active only while their value is nonzero, a free slot (type 0) never
 * is, and every other order type is active. */
u8 IsMapOrderActive(Unk020AEntry *order);

/* Report whether the map's order queue holds an active order of type `type`
 * (one of the MAPORDER_* values; 0 ends the queue). */
s32 HasActiveMapOrderOfType(s32 type);

/* Thunk forwarding to ClearMapOrders: empty the map's order queue. */
void ClearMapOrdersThunk(void);

/* Empty the selection queue: it holds no entry, so the order-effect sprite's
 * cursor (ORDER_SPRITE_QUEUE_CURSOR) starts again from the first selection. */
void ClearSelectionQueue(void);

/* Append the cell (x, y) of selected unit `unitId` to the selection queue,
 * tagged with the order type the entry plays for. */
void AppendSelectionEntry(s32 x, s32 y, s32 unitId, s32 orderType);

/* Horizontal offset from an order record's stored tile to the centre of the 3x3
 * area it covers: an area order is recorded one tile up and left of its centre,
 * so the centre is one tile to the right. */
s32 GetOrderCenterOffsetX(void);

/* Vertical offset from an order record's stored tile to the centre of the 3x3
 * area it covers: an area order is recorded one tile up and left of its centre,
 * so the centre is one tile down. */
s32 GetOrderCenterOffsetY(void);

#pragma opt_strength_reduction off
/* Queues up to four enemy units inside the radius-5 diamond around an order's
   centre, highest value-and-health score first, as map selections. */
void SelectAreaOrderTargets(Unk020AEntry *order);
#pragma opt_strength_reduction off
void SelectLineOrderTargets(Unk020ABaseEntry *a) {
    extern s32 *gCurrentMap;
    void SelectMapLayer(s32);
    void FillMapLayer(s32);
    void FillMapLine(s32,s32,s32,s32);
    s32 found = 0, x, y, p;
    s32 start = found;
    u8 id;
    SelectMapLayer(*gCurrentMap + 0x1e30);
    FillMapLayer(-1);
    FillMapLine(a->x,a->y,(u32)(M2C_FIELD(a,u16 *,2)<<16)>>30,found);
    p = *gCurrentMap;
    for (y = found; y < M2C_FIELD(p,u16 *,0x5146); y++) {
        x = start;
        if (x < M2C_FIELD(p,u16 *,0x5144)) do {
            if (M2C_FIELD(M2C_FIELD(p + (y << 2) + 0x5000, s8 **, 0x2e8), s8 *, x) >= 0) {
                id = M2C_FIELD(M2C_FIELD(p + (y << 1) + 0x3700,u16 *,0x58) + (p + x), u8 *, 0x508);
                if (id) {
                    AppendSelectionEntry((u16)x,(u16)y,id,M2C_FIELD(a,s8 *,7));
                    found = 1;
                }
            }
            p = *gCurrentMap;
        } while (++x < M2C_FIELD(p,u16 *,0x5144));
    }
    if (!found) ClearSelectionQueue();
}
#pragma opt_strength_reduction reset
void SelectPointOrderTargets(Unk020ABaseEntry *p) {
extern s32 *gCurrentMap; void SelectMapLayer(s32);void FillMapLayer(s32);void FillMapColumn(s32,s32,s32,s8,u8);s32 SelectAreaEffectTargetOnGrid(void *,s32,s32,s32,s32,s32);void ClearSelectionQueue(void);
s16 pos[2];s32 map; s32 centerY;register s32 right;register s32 yy;register s32 xx;register s32 zero;register u32 cy;register s32 bottom;s32 left,top,dist;
SelectMapLayer(*gCurrentMap+0x1e30);FillMapLayer(-1);
FillMapColumn(p->x,p->y,(u32)(M2C_FIELD(p,u16 *,2)<<16)>>30,0,0);
if(!SelectAreaEffectTargetOnGrid(pos,p->player,0,6,2,M2C_FIELD(p,s8 *,7))){ClearSelectionQueue();return;}
AppendSelectionEntry((u16)pos[0],(u16)pos[1],0,0);
left=pos[0]-2;if(left<0)left=0;
centerY=pos[1];top=centerY-2;if(top<0)top=0;
right=M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1;if(pos[0]+2<right)right=pos[0]+2;
bottom=M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1;if(centerY+2<bottom)bottom=centerY+2;
for(yy=top;yy<=bottom;yy++){xx=left;if(xx<=right){cy=(u16)yy;zero=0;do{
dist=0;if(pos[0]-xx>0)dist+=pos[0]-xx;else dist+=xx-pos[0];
if(pos[1]-yy>0)dist+=pos[1]-yy;else dist+=yy-pos[1];
if(dist>=0 && dist<=2){u8 c;s32 mm=*gCurrentMap;c=M2C_FIELD(((u16 *)mm)[yy+0x1bac]+(mm+xx),u8 *,0x508);if(c)AppendSelectionEntry((u16)xx,cy,c,M2C_FIELD(p,s8 *,7));}
xx++;}while(xx<=right);}}
}
#pragma opt_lifetimes reset
/* Paints the area an order targets on the map score layer, by order type: a
   radius-5 diamond centred on the order, a line of length top, or a point. */
s32 DrawOrderTargetArea(Unk020AEntry *order,s8 color,u8 extra);

/* Restart an order-effect sprite's selection-queue cursor from the first selection. */
void ResetOrderEffectCursor(void *sprite);

/* Delete callback of the order-effect sprite: it removes itself only once every
 * queued selection entry has been played, that is when its queue cursor has
 * caught up with the selection queue's count. */
void DeleteFinishedOrderEffectSprite(void *sprite);

/* Step of an order-effect sprite: at each queued order's own cell, play that
 * order's attack visual (area burst, beam or point strike) on the order's tile,
 * then advance to the next queue entry and restart the sprite animation. */
void PlayOrderEffectStep(void *sprite);

/* Initialise an order-effect sprite to play the map's order queue: point its
 * order cursor at the queue's first record and clear its two playback fields. */
void InitOrderEffectSprite(void *sprite);

/* Ticks the order countdowns of the current player: every active order of type
 * 4..7 has one frame taken off its timer, so the order's targets play when the
 * timer reaches 0. */
void TickMapOrderTimers(void);

/* Plays back the queued orders: takes the next order of the current player that
   has not started yet, appends the order's own cell to the selection queue, fills
   the queue with that order type's targets and marks the order started; when no
   order is left it starts the sprite animation. */
void SelectNextOrderTargets(void *anim);

