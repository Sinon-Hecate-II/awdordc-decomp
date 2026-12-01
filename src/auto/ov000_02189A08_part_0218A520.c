/* Split from ov000_02189A08.c; original range 0x0218A520–0x0218A9AC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u16 low:14, high:2; } SelectedUnitFlagsA520;

typedef struct {
    u8 unk0 : 6;
    u8 unk0_6 : 2;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u8 unk6[8];
} UnkStruct_ov000_02189A08;

#pragma opt_strength_reduction off
/* Fallback move choice for the AI's acting unit when it cannot attack: flood-fill
 * its movement range, take the cheapest reachable property tile (kind 19 or 21)
 * that belongs to the other army as the capture target, then rescan the tiles
 * reachable from there and hand the best one to PlanMoveDestination. */
void ChooseCaptureDestination(void);
#pragma opt_strength_reduction reset
/* Final step of the AI's role-5 (transport) action: a transport that is carrying
 * a unit hands the action to that unit (SelectCarriedUnitAction); an empty one
 * instead picks the unit it should load (func_ov000_021895bc). */
void RunAiCargoOrLoadAction(void);

#pragma push
#pragma opt_strength_reduction off
/* Score the property cells the AI's unit could capture: every reachable cell
 * with property terrain whose owner is not on the unit's team counts 1, except
 * headquarters, which count 30. */
s32 CountCapturableProperties(void);

#pragma push
#pragma opt_strength_reduction off
/* Scores the property cells the AI could still capture. It walks every map
 * cell that is reachable (movement grid >= 0) and holds a property terrain
 * kind (15..24), not owned by the unit's team. A cell counts when its property
 * record has not been used yet (MAP_PROPERTY_COUNT == 0) or it is an HQ
 * (kind 15). An HQ is worth 30 points, every other property 1. */
s32 CountUnusedCapturableProperties(void);
#pragma pop

#pragma pop
/* Counts a player's deployed foot units: unloaded infantry/mech records in the
 * player's unit-id group that stand on a cell the movement grid marks passable. */
s32 CountPlayerFootUnits(u8 player);

/* Counts units of an enemy player whose map position is visible (-1 would mark blocked) and whose unit info has nonzero field at +0xC and bit0-2 of +0x13. */
s32 CountPlayerAttackUnits(u8 arg0);

/* Count the deployed foot units (infantry and mech) of every active player on the
 * current player's team. */
s32 CountActiveTeamFootUnits(void);

/* Counts the attack-capable units (CountPlayerAttackUnits) of every active player
   that is on the current player's team. */
s32 CountTeamAttackUnits(void);

/* Counts the units of the other army that the AI can attack: an active player
   whose units are not on the current player's team, of a kind that can attack,
   not loaded in a transport and standing on a passable grid cell. */
s32 CountAiAttackTargetUnits(void);

/* Whether some active player has a movable unit the AI cares about: an enemy
 * non-foot unit (an attack target) or a friendly foot unit (a capture unit). */
s32 AiHasAttackTargetOrFootUnit(void);

#pragma opt_propagation off
s32 IsValidMoveCell(s32 x, s32 y) {
    s32 GetUnitAttackClass(s32);
    s32 IsUnitSelected(void *);
    s32 func_ov000_02178e84(s32, s32);
    s32 GetKindAttackClass(s32);
    s32 IsCellOwnedByOtherArmy(s32, s32, s32);
    s32 func_ov000_02178778(s32, s32);
    s32 IsUnitProductionTerrain(s32);
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];
    extern u8 gAiSafeDirectRangeBitmap[];
    extern u8 gAiSafeIndirectRangeBitmap[];
    extern u8 *gAiUnitTypeTuning;

    if (!GetUnitAttackClass(((UnkStruct_ov000_02189A08 *)*(void **)((u8 *)*gCurrentMap+0x52d0))->unk0) && !IsUnitSelected(*(void **)((u8 *)*gCurrentMap+0x52d0))) {
u8 attr=gUnitKindFlags[((UnkStruct_ov000_02189A08 *)*(void **)((u8 *)*gCurrentMap+0x52d0))->unk0*0x70];
if(attr&7) {u32 idx=y*(*(u16 *)((u8 *)*gCurrentMap+0x5144))+x;
if((u8)((1<<(idx&7)) & gAiSafeDirectRangeBitmap[idx>>3])) goto valid;
}
if(attr&0x10) {u32 idx=y*(*(u16 *)((u8 *)*gCurrentMap+0x5144))+x;
if((u8)((1<<(idx&7)) & gAiSafeIndirectRangeBitmap[idx>>3])) goto valid;
}
}
    {
        s32 cell; u8 *ptr; u8 *map;
        u8 limit;
        u16 rowOffset;
        map=(u8 *)*gCurrentMap; ptr=gAiUnitTypeTuning;
        rowOffset=*(u16 *)(map+y*2+0x3758);
        cell = (s32)(map + (x + rowOffset) + 0x2000);
        limit=ptr[1];
        if (M2C_FIELD(cell,u8 *,0x840) >= limit) {
            return 0;
        }
        if (M2C_FIELD(cell,u8 *,0xd48) >= ptr[2]) {
            return 0;
        }
    }
valid:
    if (!func_ov000_02178e84(x, y)) {
        return 0;
    }
    {
u32 unitKind2=((UnkStruct_ov000_02189A08 *)*(void **)((u8 *)*gCurrentMap+0x52d0))->unk0;
if(gUnitKindFlags[unitKind2*0x70]!=0x20 && GetKindAttackClass(unitKind2)!=2) {
u8 *m=(u8 *)*gCurrentMap;
u16 rowOffset=*(u16 *)(m+y*2+0x3758);
u8 terrain=(m+(x+rowOffset)+0x1000)[0x420]&0x1f;
if(terrain==0x13 || terrain==0x15) {
if(!IsCellOwnedByOtherArmy(m[0x52d4],x,y))return 0;
}
}
}
    if (func_ov000_02178778(x, y) == 1) {
        return 0;
    }
    if((((SelectedUnitFlagsA520 *)((u8 *)*(void **)((u8 *)*gCurrentMap+0x52d0)+8))->high)==2) {
        u16 rowOffset = *(u16 *)((u8 *)*gCurrentMap + y * 2 + 0x3758);
        u8 finalByte = ((u8 *)*gCurrentMap + (x + rowOffset) + 0x1000)[0x420];
        if (IsUnitProductionTerrain(finalByte) != 0) {
            return 0;
        }
    }
    return 1;
}
#pragma opt_propagation reset
s32 DestinationScore(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 AxisDistanceDifference(s32, s32, s32, s32);
    s32 ManhattanDistance(s32, s32, s32, s32);
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    s32 val;
    s32 d1;
    u32 type;
    UnkStruct_ov000_02189A08 *entry;
    s32 y;
    u32 x;
    s32 end;
    s32 i;
    s32 bestOther = 0x7FFFFFFF;
    s32 bestVisible = 0x7FFFFFFF;
    s32 savedAttr;
    void *selected;
    void *map;

    map = *gCurrentMap;
    selected = M2C_FIELD(map, void **, 0x52D0);
    savedAttr = gUnitKindFlags[((UnkStruct_ov000_02189A08 *)selected)->unk0 * 0x70];
    if (savedAttr & 0x7) { savedAttr = 0x7; }

    map = *gCurrentMap;
    i = gPlayerUnitIdBase[M2C_FIELD(map, u16 *, 0x52A4)] + 1;
    end = gPlayerUnitIdBase[M2C_FIELD(map, u16 *, 0x52A4)] + 0x33;
    if (i < end) {
        x = (s16)arg0;
        y = (s16)arg1;
        do {
            entry = &((UnkStruct_ov000_02189A08 *)((u8 *)map + 0x59A4))[i];
            type = entry->unk0;
            if (type != 0 && entry != (UnkStruct_ov000_02189A08 *)M2C_FIELD(map, void **, 0x52D0) && !(entry->unk4 & 0x8)) {
                u8 *info = gUnitKindStats + type * 0x70;
                u8 attr = info[0x13];
                if ((savedAttr & attr) && !(entry->unk4 & 0x1)) {
                    d1 = ManhattanDistance(x, y, entry->unk1, entry->unk2);
                    val = AxisDistanceDifference(x, y, entry->unk1, entry->unk2) + (d1 << 8);
                    if (bestVisible >= val) { bestVisible = val; }
                } else {
                    d1 = ManhattanDistance(x, y, entry->unk1, entry->unk2);
                    val = AxisDistanceDifference(x, y, entry->unk1, entry->unk2) + (d1 << 8);
                    if (bestOther >= val) { bestOther = val; }
                }
            }
            i += 1;
            map = *gCurrentMap;
            end = gPlayerUnitIdBase[M2C_FIELD(map, u16 *, 0x52A4)] + 0x33;
        } while (i < end);
    }

    if (bestVisible != 0x7FFFFFFF) {
        return bestVisible;
    }
    if (bestOther != 0x7FFFFFFF) {
        return bestOther;
    }
    return AxisDistanceDifference((s16)arg0, (s16)arg1, (s16)arg2, (s16)arg3);
}

