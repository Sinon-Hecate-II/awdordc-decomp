/* Split from ov000_0218E584.c; original range 0x0218EDD8–0x0218F0EC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitKind18e584 { u8 kind:6; u8 flags:2; } UnitKind18e584;


#pragma opt_strength_reduction off
void SelectAiActionTargetInPlace(void);
#pragma opt_strength_reduction off
void SelectAiActionTargetAfterMove(void);
#pragma opt_strength_reduction reset
/* Choose what the AI's acting unit does: fall back to joining a unit when the
 * unit has no action yet, then find the attack or capture target for the action
 * state in its target word (move-then-act, or act from where it stands). */
void SelectAiActionTarget(void) {
    M2C_UNK func_ov000_0218dda4();
    M2C_UNK SelectJoinTarget();
    void SelectAiActionTargetAfterMove();
    void SelectAiActionTargetInPlace();
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsFootUnitKind(u32);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    void *unit;
    void *acting;

    unit = M2C_FIELD(*gCurrentMap, void **, 0x52D0);
    if (IsCaptureTargetAtAlt(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2)) == 0) {
        SelectJoinTarget();
    }
    acting = M2C_FIELD(*gCurrentMap, void **, 0x52D0);
    if (((u32)(M2C_FIELD(acting, u16 *, 8) << 0x12) >> 0x1E) == 0) return;
    if (IsFootUnitKind((u32)(M2C_FIELD(acting, u8 *, 0) << 0x1A) >> 0x1A) != 0) func_ov000_0218dda4();
    M2C_FIELD(gAiCommandState, u8 *, 7) = (u8)(M2C_FIELD(gAiCommandState, u8 *, 7) | 2);
    switch ((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52D0), u16 *, 8) << 0x12) >> 0x1E) {
    case MAP_UNIT_ACTION_MOVE: SelectAiActionTargetAfterMove(); break;
    case MAP_UNIT_ACTION_STAY: SelectAiActionTargetInPlace(); break;
    }
}

/* Move-only counterpart of SelectAiActionTarget: when the acting unit has no
 * target yet, fall back to joining a neighbour; then, for units the AI ordered
 * to move, choose the tile the move ends on (an attack or capture target). */
void SelectAiMoveActionTarget(void) {
    M2C_UNK func_ov000_0218dda4();
    M2C_UNK SelectJoinTarget();
    void SelectAiActionTargetAfterMove();
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsFootUnitKind(u32);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    u8 *unit;
    u8 *acting;

    unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
    if (IsCaptureTargetAtAlt(unit, M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y)) == 0) {
        SelectJoinTarget();
    }
    acting = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
    if (((u32) (M2C_FIELD(acting, u16 *, MAP_UNIT_ACTION) << 0x12) >> 0x1E) != MAP_UNIT_ACTION_MOVE) {
        return;
    }
    if (IsFootUnitKind((u32) (M2C_FIELD(acting, u8 *, MAP_UNIT_KIND) << 0x1A) >> 0x1A) != 0) {
        func_ov000_0218dda4();
    }
    M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) = (u8) (M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) | 2);
    SelectAiActionTargetAfterMove();
}

/* AI: builds the cursor unit's move range, scans the map for the reachable
 * enemy it should attack (validated by IsSupplyTargetAt, target flag set, lowest
 * health), resolves a firing tile with FindBestAdjacentTile, then clears the
 * target flag and moves the cursor onto that tile (mode 6). */
void func_ov000_0218ef40(void) {
    s32 IsSupplyTargetAt(s32, s32);
    s32 FindBestAdjacentTile(s32, s32, s16 *);
    void SetMapCursor(u32, u32, u32, u32, u32);
    void BuildUnitMoveRange(void *);
    void MarkAdjacentCells(s8);
    extern void **gCurrentMap;

    s8 *gridRow;
    void *map;
    void *unit;
    void *bestUnit = 0;
    s32 cursorX = (s32)bestUnit - 1;
    s32 cursorY = cursorX;
    s32 bestHealth = 0x64;
    s32 x;
    s32 y;
    s16 pos[2];
    u16 rowOffset;
    u8 unitId;
    u32 kind;
    u16 flags;
    u8 health;
    s32 ok;

    map=*gCurrentMap;
    BuildUnitMoveRange(*(void **)((u8 *)map + 0x52D0));
    MarkAdjacentCells(0x6f);

    map=*gCurrentMap;
    y=0;
    if ((s32)*(u16 *)((u8 *)map + 0x5146) <= 0) goto outer_done;
outer_top:
    x = 0;
    if ((s32)*(u16 *)((u8 *)map + 0x5144) <= 0) goto width_done;
inner_top:
    gridRow = *(s8 **)((void **)((u8 *)map + 0x52E8) + y);
    if (gridRow[x] < 0) goto next_cell;
    rowOffset = *(u16 *)((u8 *)map + 0x3758 + y * 2);
    unitId = *((u8 *)map + x + rowOffset);
    unit = (void *)((u8 *)map + 0x59A4 + unitId * 14);
    kind = (u32)(*((u8 *)unit)<<26)>>26;
    if (kind == 0) goto next_cell;
    if (unit == *(void **)((u8 *)map + 0x52D0)) goto next_cell;
    ok = IsSupplyTargetAt(x, y);
    if (ok == 0) goto next_cell;
    flags = *(u16 *)((u8 *)unit + 8);
    if ((((u32)flags << 18) >> 30) != 1) goto next_cell;
    health = *((u8 *)unit + 10);
    if (bestHealth < (s32)((u32)(health<<25)>>25)) goto next_cell;
    ok = FindBestAdjacentTile(x, y, pos);
    if (ok == 0) goto next_cell;
    cursorX = pos[0];
    cursorY = pos[1];
    bestUnit = unit;
    bestHealth = (u32)(*((u8 *)unit+10)<<25)>>25;
next_cell:
    map=*gCurrentMap;
    x++;
    if (x < *(u16 *)((u8 *)map + 0x5144)) goto inner_top;
width_done:
    y++;
    if (y < *(u16 *)((u8 *)map + 0x5146)) goto outer_top;
outer_done:
    if (cursorX == -1) return;
    {
        u16 tmp = *(u16 *)((u8 *)bestUnit + 8);
        tmp = tmp & ~0x3000;
        *(u16 *)((u8 *)bestUnit + 8) = tmp;
        SetMapCursor((s16)cursorX, (s16)cursorY, 6, 0, 0);
    }
}

void func_ov000_0218f0ec(void);

/* Keeps a capturing unit on its property: when the unit under the AI cursor is
 * a foot unit that is already capturing, mark the property as taken while the
 * capture needs two or more turns, clear the unit's move target and put the
 * cursor on the unit so the capture action runs. */
void SelectCaptureStayDestination(void);

