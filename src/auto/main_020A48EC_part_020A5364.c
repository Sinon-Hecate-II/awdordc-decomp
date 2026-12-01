/* Split from main_020A48EC.c; original range 0x020A5364–0x020A5878. */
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
void SelectLineOrderTargets(Unk020ABaseEntry *a);
#pragma opt_strength_reduction reset
void SelectPointOrderTargets(Unk020ABaseEntry *p);
#pragma opt_lifetimes reset
/* Paints the area an order targets on the map score layer, by order type: a
   radius-5 diamond centred on the order, a line of length top, or a point. */
s32 DrawOrderTargetArea(Unk020AEntry *order,s8 color,u8 extra) {
void func_01ffb734(s32,s32,s32,s8);void FillMapLine(s32,s32,s32,s32);void FillMapColumn(s32,s32,s32,s8,u8);s32 GetOrderCenterOffsetX(void);s32 GetOrderCenterOffsetY(void);extern s32 *gCurrentMap;
Unk020ABaseEntry *base=(Unk020ABaseEntry *)order;
if(!IsMapOrderActive(order))return 0;
switch(order->type) {
case 4: {
s32 centerX=GetOrderCenterOffsetX();s32 centerY=GetOrderCenterOffsetY();
func_01ffb734(base->x+centerX,base->y+centerY,5,color);return 1;
}
case 6:FillMapLine(base->x,base->y,order->top,color);return 1;
case 7: {
s32 dir=order->top;
if(M2C_FIELD(*gCurrentMap,u16 *,0x52a4)>=(s32)base->player) dir=(dir+1)%3;
FillMapLine(base->x,base->y,dir,color);return 1;
}
case 5:FillMapColumn(base->x,base->y,order->top,color,extra);return 1;
default:return 0;
}
}

/* Restart an order-effect sprite's selection-queue cursor from the first selection. */
void ResetOrderEffectCursor(void *sprite) {
    M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR) = 0;
}

/* Delete callback of the order-effect sprite: it removes itself only once every
 * queued selection entry has been played, that is when its queue cursor has
 * caught up with the selection queue's count. */
void DeleteFinishedOrderEffectSprite(void *sprite) {
    void DeleteSpriteObject();
    extern s32 gSelectionQueueCount;
    if (M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR) != gSelectionQueueCount) return;
    DeleteSpriteObject(sprite);
}

/* Step of an order-effect sprite: at each queued order's own cell, play that
 * order's attack visual (area burst, beam or point strike) on the order's tile,
 * then advance to the next queue entry and restart the sprite animation. */
void PlayOrderEffectStep(void *sprite) {
    M2C_UNK GotoSpriteAnimationLabel(void *, s32);
    void *FindMapOrderAtTile(s16, s16);
    M2C_UNK CreateAuroraStrikeEffect(s16, s16, s32, void *);
    M2C_UNK CreateGasStormEffect(s16, s16, s16, s16, s32, void *);
    M2C_UNK SpawnBeamEffect(s16, s16, u32, s32, void *);
    extern Unk020APosition *gSelectionQueue;
    Unk020APosition *queue = gSelectionQueue, *order, *target;
    s32 firstTarget = 0;
    s16 slot, nextSlot;
    void *orderTile;
    while (queue[firstTarget].a == 0) firstTarget++;
    slot = M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR);
    if (queue[slot].a) return;
    order = &queue[slot];
    switch (order->b) {
    default: break;
    case 4: CreateAuroraStrikeEffect((s16)order->c, (s16)order->d, slot + 1, sprite); break;
    case 6: case 7:
        orderTile = FindMapOrderAtTile((s16)order->c, (s16)order->d);
        nextSlot = M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR);
        target = &queue[nextSlot];
        SpawnBeamEffect((s16)target->c, (s16)target->d, (u32)(M2C_FIELD(orderTile, u16 *, 2) << 16) >> 30, nextSlot + 1, sprite); break;
    case 5:
        target = &queue[slot + 1];
        CreateGasStormEffect((s16)order->c, (s16)order->d, (s16)target->c, (s16)target->d, slot + 2, sprite);
        M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR)++; break;
    }
    M2C_FIELD(sprite, s16 *, ORDER_SPRITE_QUEUE_CURSOR)++;
    GotoSpriteAnimationLabel(sprite, 0);
}

/* Initialise an order-effect sprite to play the map's order queue: point its
 * order cursor at the queue's first record and clear its two playback fields. */
void InitOrderEffectSprite(void *sprite) {
    extern s32 *gCurrentMap;
    M2C_FIELD(sprite, s32 *, 0x34) = (s32) (*gCurrentMap + MAP_ORDERS);
    M2C_FIELD(sprite, s32 *, 0x38) = 0;
    M2C_FIELD(sprite, s8 *, 0x44) = 0;
}

/* Ticks the order countdowns of the current player: every active order of type
 * 4..7 has one frame taken off its timer, so the order's targets play when the
 * timer reaches 0. */
void TickMapOrderTimers(void) {
    extern s32 *gCurrentMap;
    Unk020AEntry *order = (Unk020AEntry *)(*gCurrentMap + MAP_ORDERS);
    while (order->type) {
        if (IsMapOrderActive(order) && ((Unk020APlayer *)order)->player == M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) {
            switch (order->type) {
            case 4: case 5: case 6: case 7: M2C_FIELD(order, s8 *, MAP_ORDER_TIMER) -= 1; break;
            }
        }
        order++;
    }
}

/* Plays back the queued orders: takes the next order of the current player that
   has not started yet, appends the order's own cell to the selection queue, fills
   the queue with that order type's targets and marks the order started; when no
   order is left it starts the sprite animation. */
void SelectNextOrderTargets(void *anim) {
extern s32 *gCurrentMap;
void ClearSelectionQueue(void);s32 GotoSpriteAnimationLabel(void *,s32);
ClearSelectionQueue();
while(M2C_FIELD(anim,Unk020AEntry **,0x34)->type) {
if(IsMapOrderActive(M2C_FIELD(anim,Unk020AEntry **,0x34))) {
s32 orderType; Unk020AEntry *entry=M2C_FIELD(anim,Unk020AEntry **,0x34);
if((s32)((Unk020ABaseEntry *)entry)->player==M2C_FIELD(*gCurrentMap,u16 *,0x52a4) && M2C_FIELD(entry,s8 *,6)==0) {
orderType=entry->type; switch(orderType) {
case 4:
AppendSelectionEntry(((Unk020ABaseEntry *)entry)->x,((Unk020ABaseEntry *)entry)->y,0,orderType);
SelectAreaOrderTargets(M2C_FIELD(anim,Unk020AEntry **,0x34));
M2C_FIELD(M2C_FIELD(anim,Unk020AEntry **,0x34),u8 *,6)=M2C_FIELD(anim,Unk020AEntry **,0x34)->kind;
M2C_FIELD(anim,Unk020AEntry **,0x34)++;
return;
case 6:case 7:
AppendSelectionEntry(((Unk020ABaseEntry *)entry)->x,((Unk020ABaseEntry *)entry)->y,0,orderType);
SelectLineOrderTargets(M2C_FIELD(anim,Unk020ABaseEntry **,0x34));
M2C_FIELD(M2C_FIELD(anim,Unk020AEntry **,0x34),u8 *,6)=M2C_FIELD(anim,Unk020AEntry **,0x34)->kind;
M2C_FIELD(anim,Unk020AEntry **,0x34)++;
return;
case 5:
AppendSelectionEntry(((Unk020ABaseEntry *)entry)->x,((Unk020ABaseEntry *)entry)->y,0,orderType);
SelectPointOrderTargets(M2C_FIELD(anim,Unk020ABaseEntry **,0x34));
M2C_FIELD(M2C_FIELD(anim,Unk020AEntry **,0x34),u8 *,6)=M2C_FIELD(anim,Unk020AEntry **,0x34)->kind;
M2C_FIELD(anim,Unk020AEntry **,0x34)++;
return;
}
}}
M2C_FIELD(anim,Unk020AEntry **,0x34)++;
}
GotoSpriteAnimationLabel(anim,1);
}

