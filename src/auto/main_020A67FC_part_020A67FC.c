/* Split from main_020A67FC.c; original range 0x020A67FC–0x020A68D4. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u32 value:8; u32 rest:24; } Bits020a8c10;
#include "ov000_unit_entry.h"
#include "unit_sprite.h"
static inline s32 unitHealth7074(UnkStruct_ov000_021A860C *p) { s32 Divide(s32,s32);s32 h=p->unk6;if(h==0)return 0;return Divide(h-1,10)+1; }
extern u8 gUnitKindSpriteVariants[], gUnitKindLoadMask[],gUnitKindCargoCount[],gUnitKindLoadClass[];
extern void **gCurrentMap;

/* Produce a unit for the current player. The retail cost table stores prices
 * in tens of funds. Only successful creation deducts funds and records the
 * production (human players only). The fourth CreateOwnedMapUnit argument
 * is the current player, still held in r3 at the original call site.
 * Retail CodeWarrior implementation; verified against the linked ROM. */
void *ProduceUnit(s32 tileX, s32 tileY, s32 kind) {
    s32 GetUnitBuildCost(u16, s32);
    void *CreateOwnedMapUnit(s32, s32, s32, s32);
    void PayPlayerFunds(u16, s32);
    s32 IsPlayerHuman(u16);
    void AddRecordValue(s32, s32);
    void RefreshMapView(void);
    extern void **gCurrentMap;
    void *unit;
    s32 cost;
    u16 player;
    u8 *map;

    cost = GetUnitBuildCost(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), kind) * 10;
    map = *gCurrentMap;
    player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
    if (M2C_FIELD(map + player * MAP_PLAYER_STRIDE, s32 *, PLAYER_FUNDS_OFF) < cost) {
        return NULL;
    }
    unit = CreateOwnedMapUnit(tileX, tileY, kind, player);
    if (!unit) return NULL;
    PayPlayerFunds(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), cost);
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        AddRecordValue(kind + 0x28, 1);
    }
    RefreshMapView();
    return unit;
}

#pragma peephole off
/* Mark every map unit slot empty (clear its kind bits, keeping the owner bits)
 * and clear the cursor's unit. */
void ResetMapUnits(void);
#pragma peephole on
/* Intentionally empty hook in the turn-start sequence, called after the weather
 * reset and before the turn repair pass; the game has nothing to do here. */
void TurnStartNoOp(void);

/* Mark the unit standing on map cell (x, y) as a repair neighbour by setting the
 * repair scratch bit in its record; cells off the map are ignored. */
void MarkRepairNeighbour(s32 x, s32 y);

#pragma opt_common_subs off
/* Turn-start repair pass: clears the repair-neighbour scratch bit on every unit,
 * then for every unit flagged for repair that the current player owns heals one
 * HP (never below one) and marks its four orthogonal neighbours; finally folds
 * the neighbour marks into the repair flag. */
void ApplyTurnRepairs(void);
#pragma opt_common_subs reset
/* Unit-sprite class update: copy the tile x/y of the map unit the sprite draws
 * (the record it holds at UNIT_SPRITE_UNIT) so the sprite follows its unit. */
void UnitSprite_UpdateTilePosition(void *sprite);

/* Unit-sprite state handler: explode the unit the sprite draws (the BattleMapUnit
 * pointer it holds at +0x54) and mark the units around the tile it sits on
 * (+0x34/+0x38), scanning the range-2 area pattern with no reference unit. */
void UnitSprite_ExplodeUnit(void *sprite);

/* Unit-sprite class update: place the map cursor at the tile of the unit the
 * sprite shows (its tile x/y were set from the unit record at +0x54), then keep
 * the sprite's animation held while a battle effect runs, resuming it when none
 * is active. */
void UnitSprite_PlaceCursorAndResume(void *sprite);

/* Create the sprite that draws map unit `unit` blowing up (the explosion
 * animation script) and remember the unit it draws.  The effect that spawned the
 * sprite is passed as `unused`. */
void SpawnUnitSprite(BattleMapUnitHead *unit, void *unused);

/* Initialise an area-damage battle effect: set its two active flags, allocate
 * one bit per map cell for the cells it has already damaged and clear them. */
void InitAreaDamageEffect(void *effect);

/* Release the area-damage effect's per-cell covered bitmap (allocated by
 * InitAreaDamageEffect and stored at +0x54). */
void FreeAreaDamageEffect(void *effect);

void ApplyAreaDamageEffect(void *effect);

/* Turn start for the current player's units: clear the per-turn action bits on every
 * unit that is not loaded in a transport, and clear bit 1 on the units carried by a
 * carrier so they may act again after unloading. */
void func_020a6eb0(void);

/* Spawn the area-damage effect sprite on the default layer: it allocates its
 * covered-cell bitmap (InitAreaDamageEffect), applies the area damage each frame
 * and resets the current player's units for the new turn.  Called when a turn
 * ends (EndPlayerTurn) and by the AI weather command. */
void SpawnAreaDamageEffect(void);

#pragma scheduling off
/* Whether the transport unit `unit` can load a unit of kind `kind`: the unit's
 * kind must have a free cargo slot (its capacity is 1 or 2) and the load table
 * must allow a carrier of the unit's load class to carry that kind. */
s32 CanUnitLoadKind(u8 *unit, s32 kind);
#pragma scheduling reset
/* Whether `unit` may join (merge with) `target`: same unit kind and owner, neither
   is already carrying a unit, the target has lost HP (so the merge actually heals)
   and the two are not both the currently selected unit. */
s32 CanUnitsJoin(UnkStruct_ov000_021A860C *unit,UnkStruct_ov000_021A860C *target);

#pragma opt_instruction_scheduling off
void DamageUnitAtTile(s32 x,s32 y,s32 amount);
#pragma opt_instruction_scheduling reset
/* Base address of the shared unit icon tile block, the tile source that the
 * battle map and the unit panels copy into the sprite engine. */
M2C_UNK *GetUnitIconTileTable(void);

/* Base address of the 30-tile supplementary unit icon block that
 * UploadBattleMapGraphics copies in right after the main unit icon tiles. */
M2C_UNK *GetUnitIconAuxTileTable(void);

/* Number of tiles in the shared unit icon tile block (its byte size is this
 * count times the 32 bytes of a 4bpp tile). */
s32 GetUnitIconTileCount(void);

/* Sprite variant (a four-tile block) the unit kind uses in the given cached
 * player sprite state (0 or 1); the kind's record holds one variant byte per state. */
s32 GetUnitVariantIndex(s32 unitKind, u8 spriteState);

/* The sprite tile index (four tiles per sprite variant) that player `player`'s
 * units of `kind` use: the player record's cached sprite state picks the variant. */
s32 GetPlayerUnitSpriteTile(s32 player, s32 kind);

/* The 32-byte, 16-colour OBJ palette of army `armyIndex` (1-based). */
void *Main_GetArmyPalette(s32 armyIndex);

/* Damage-table row a hit on a target of `targetKind` reads: when the target is a
 * submerged submarine (`targetFlags` nonzero) its normal row gives way to the
 * submerged-submarine row. */
s32 GetSubmergedDamageRow(s32 targetKind, s32 targetFlags);

/* Return the 1-based player that owns the unit record at `p`, from its slot in
 * the map's 256-entry unit array (64 slots per player).  A NULL pointer reports
 * player 1.  The K&R header keeps the non-prototype calls in this file valid. */
s32 GetUnitOwner();

/* Extract the unit kind from the low six bits of a map unit's packed kind/owner byte. */
u32 GetMapUnitKind(u8 *unit);

/* Damage-percentage bonus of `unit` attacking from tile (x,y): the owner's
   power bonus, -30 in a sandstorm unless that player's sprite state is 10, then
   the unit's weapon bonus and its stat-block bonus.  0 for excluded kinds. */
s32 GetUnitDamageBonus(u8 *unit,s32 x,s32 y);

/* Attack-power bonus (the part GetUnitAttackPower adds its 100 base to) of
   `unit` at tile (x, y): the owner's power bonus, the unit's rank bonus and the
   stat block's valueA; 0 for the unit kinds the bonus does not apply to. */
s32 GetUnitAttackPowerBonus(u8 *unit, s32 x, s32 y);

/* Return the number of rank levels a unit can gain from its owner. */
s32 GetUnitRank(void);

/* Capture points a unit contributes per turn: its health in HP bars plus its
 * commander's capture-rate bonus (its stat block's capture stat). */
s32 GetUnitCaptureRate(void *unit, s32 x, s32 y);

/* Effective movement of a unit: its kind's base movement plus the stat block's
 * movement bonus, minus one in rain unless its owner's status index is 10. */
s32 GetUnitMovement(void *arg0);

/* How far `unit` can still move this turn: its remaining fuel divided by its
 * owner's fuel rate, capped at its kind's movement range. */
s32 GetUnitRemainingMoveRange(BattleMapUnitHead *unit);

/* Highest attack range of unit `unit`: its kind's base range plus the
 * attack-range bonus from its commander's stat block, which a unit only gets
 * when its base range is 2 or more. */
s32 GetUnitAttackRangeMax(u8 *unit);

/* Radius in tiles of the attack-range scan around battle-map `unit`: a fixed five
 * tiles plus the range bonus its commander grants it. */
s32 GetUnitAttackRangeRadius(void *unit);

