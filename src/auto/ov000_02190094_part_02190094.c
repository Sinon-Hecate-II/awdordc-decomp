/* Split from ov000_02190094.c; original range 0x02190094–0x021906A0. */
#include "common.h"
#include "ov000_unit_entry.h"
#include "battle_map.h"
/* The AI target word at MAP_UNIT_TARGET.  It is the layout the other functions
 * in this file still spell Position_021906a0. */
typedef struct {
 u16 x:6;         /* bits 0..5: target tile x, MAP_UNIT_TARGET_NONE when unset */
 u16 y:6;         /* bits 6..11: target tile y */
 u16 needState:2; /* bits 12..13: MAP_UNIT_NEED_STATE (0 none, 1 resupply, 2 repair) */
 u16 action:2;    /* bits 14..15: MAP_UNIT_ACTION_* (0 none, 1 move then act, 2 act in place) */
} MapUnitTarget;
/* The health word at MAP_UNIT_HEALTH: health and ammo below the capture points,
 * which are its top five bits (the layout of Health_021906a0). */
typedef struct { u16 base:11; u16 capture:5; } MapUnitHealthWord;
typedef struct {
 u16 x:6;
 u16 y:6;
 u16 unk:2;
 u16 state:2;
} Position_021906a0;
typedef struct { u16 low:11; u16 high:5; } Health_021906a0;
typedef struct { u8 a[3]; u8 count; u8 b[2]; } Supply_021906a0;

extern void **gCurrentMap;
void BuildUnitMoveRange(void *);
int IsCurrentPlayerUnit(int);
int IsMidActionStep(int);
int CanUnitAttackKind(void *,int);
int UnitCanReachPropertyCell(void *);
void ClearUnitMoveTarget(void);
int func_ov000_0217de64(s16,s16,int,u8,void *);
void SetMapCursor(s16,s16,int,int,int);
#pragma opt_strength_reduction off
void func_ov000_021906a0(int);
extern u8 *gAiCommandState;
extern u16 gPlayerUnitIdBase[];
void BuildUnitMoveRangeBlockingUnits(void *);
s32 GetAiUnitRange(void);
void func_ov000_0217a59c(s32,s32,s32,s32);
s32 IsPropertyCell(s32,s32);
s32 GetUnitRemainingMoveRange(void *);
void AbortAiUnitAction(void);
void PlanMoveDestination(s32,s32);
s32 IsRepairPropertyKind(s32);
void SelectAttackingUnitFallback(void);
#pragma push
#pragma opt_common_subs off
#pragma scheduling off
void func_ov000_02190094(void)
{
  u8 *new_var[2];
  s32 best;
  s32 score;
  s32 i;
  s32 cost;
  s32 d;
  s32 y;
  s32 x;
  s32 sx;
  s32 sy;
  s32 a;
  s32 b;
  s32 index;
  s32 kind;
  s32 scan;
  u8 *u;
  u8 tile;
  if (((((u32) (*((u16 *) (gAiCommandState + 10)))) << 26) >> 29) & 4)
  {
    new_var[0] = *((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0));
    if (((UnkStruct_ov000_021A860C *) new_var[0])->unkB_4 == 1)
    {
      BuildUnitMoveRangeBlockingUnits(new_var[0]);
      new_var[1] = *gCurrentMap;
      scan = gPlayerUnitIdBase[*((u16 *) (new_var[1] + 0x52a4))] + 1;
      if (scan < (gPlayerUnitIdBase[*((u16 *) (new_var[1] + 0x52a4))] + 51))
      {
        u = (u8 *) (((UnkStruct_ov000_021A860C *) (new_var[1] + 0x59a4)) + scan);
        do
        {
          kind = ((UnkStruct_ov000_021A860C *) u)->unk0;
          if (kind)
          {
            switch (kind)
            {
              case 24:

              case 25:
                if ((*((s8 **) ((((u8 *) (*gCurrentMap)) + 0x52e8) + (u[2] * 4))))[u[1]] >= 0)
              {
                ((UnkStruct_ov000_021A860C *) (*((u8 **) (new_var[1] + 0x52d0))))->unkB_4 = 0;
                goto scan_done;
              }
                break;

              default:
                break;

            }

          }
          scan++;
          u += 14;
        }
        while (scan < (gPlayerUnitIdBase[*((u16 *) (((u8 *) (*gCurrentMap)) + 0x52a4))] + 51));
      }
    }
  }
  scan_done:
  new_var[0] = *((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0));

  func_ov000_0217a59c(new_var[0][1], new_var[0][2], ((UnkStruct_ov000_021A860C *) new_var[0])->unk0, GetAiUnitRange());
  new_var[1] = *gCurrentMap;
  new_var[0] = *((u8 **) (new_var[1] + 0x52d0));
  a = ((Position_021906a0 *) (new_var[0] + 8))->x;
  if ((a != 63) && (((UnkStruct_ov000_021A860C *) new_var[0])->unk6 >= 61))
  {
    b = ((Position_021906a0 *) (new_var[0] + 8))->y;
    if (((*((s8 **) ((new_var[1] + 0x52e8) + (b * 4))))[a] >= 0) && IsPropertyCell(a, b))
    {
      new_var[1] = *gCurrentMap;
      index = a + (*((u16 *) ((new_var[1] + 0x3758) + (b * 2))));
      if ((!((Supply_021906a0 *) (new_var[1] + 0x6c60))[*((s8 *) ((new_var[1] + 0x1928) + index))].count) && ((!new_var[1][index]) || ((((u32) gAiCommandState[7]) << 28) >> 31)))
      {
        d = GetUnitRemainingMoveRange(*((u8 **) (new_var[1] + 0x52d0)));
        if ((*((s8 **) ((((u8 *) (*gCurrentMap)) + 0x52e8) + (b * 4))))[a] < d)
        {
          AbortAiUnitAction();
          new_var[1] = *gCurrentMap;
          ((Supply_021906a0 *) (new_var[1] + 0x6c60))[*((s8 *) ((new_var[1] + 0x1928) + (a + (*((u16 *) ((new_var[1] + 0x3758) + (b * 2)))))))].count++;
          new_var[1] = *gCurrentMap;
          d = *((s8 *) ((new_var[1] + 0x2338) + (a + (*((u16 *) ((new_var[1] + 0x3758) + (b * 2)))))));
          if (d > 2)
          {
            func_ov000_021906a0(d);
          }
          PlanMoveDestination(a, b);
        }
      }
    }
  }
  sx = -1;
  sy = -1;
  best = 32767;
  score = 32767;
  ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->x = 63;
  ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->y = 63;
  new_var[1] = *gCurrentMap;
  for (y = 0; y < (*((u16 *) (new_var[1] + 0x5146))); y++)
  {
    for (x = 2 * 0; x < (*((u16 *) (new_var[1] + 0x5144))); x++, new_var[1] = *gCurrentMap)
    {
      if (((*((s8 **) ((new_var[1] + 0x52e8) + (y * 4))))[x] < 0) || (!IsPropertyCell(x, y)))
      {
        continue;
      }
      new_var[1] = *gCurrentMap;
      if (((Supply_021906a0 *) (new_var[1] + 0x6c60))[*((s8 *) (((*((u16 *) ((new_var[1] + 0x3758) + (y * 2)))) + (new_var[1] + x)) + 0x1928))].count && (!((*((u16 *) (gAiCommandState + 8))) & 32)))
      {
        continue;
      }
      tile = new_var[1][(0x1420 + x) + (*((u16 *) ((new_var[1] + 0x3758) + (y * 2))))];
      cost = 2 * (*((s8 *) (((new_var[1] + 0x2338) + x) + (*((u16 *) ((new_var[1] + 0x3758) + (y * 2)))))));
      i = (*((s8 **) ((new_var[1] + 0x52e8) + (y * 4))))[x];
      if (IsRepairPropertyKind(tile & 31) == 1)
      {
        cost--;
      }
      if ((cost > score) || ((cost == score) && (best > i)))
      {
        continue;
      }
      sx = x;
      sy = y;
      best = i;
      score = cost;
    }

  }

  if (best != 32767)
  {
    new_var[0] = *((u8 **) (new_var[1] + 0x52d0));
    if (((UnkStruct_ov000_021A860C *) new_var[0])->unk6 >= 61)
    {
      ((Supply_021906a0 *) (new_var[1] + 0x6c60))[*((s8 *) ((new_var[1] + 0x1928) + (sx + (*((u16 *) ((new_var[1] + 0x3758) + (sy * 2)))))))].count++;
    }
    ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->x = (u16) sx;
    ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->y = (u16) sy;
    cost = score >> 1;
    if (cost > 2)
    {
      new_var[0] = *((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0));
      if ((((UnkStruct_ov000_021A860C *) new_var[0])->unk6 >= 61) && (!((((u32) new_var[0][11]) << 24) >> 31)))
      {
        func_ov000_021906a0(cost);
      }
    }
    ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->state = 1;
    PlanMoveDestination(sx, sy);
  }
  else
  {
    new_var[0] = *((u8 **) (new_var[1] + 0x52d0));
    if ((((UnkStruct_ov000_021A860C *) new_var[0])->unk6 < 61) || ((((u32) new_var[0][11]) << 24) >> 31))
    {
      return;
    }
    SelectAttackingUnitFallback();
    ((Position_021906a0 *) ((*((u8 **) (((u8 *) (*gCurrentMap)) + 0x52d0))) + 8))->state = 2;
  }
}
#pragma pop
/* Scans map cells for valid target units and executes actions */
void func_ov000_021906a0(int arg0);
int func_ov000_0217d86c(void);
/* Fallback of the AI capture planner (func_ov000_02190094): when no reachable
 * property can be captured, choose a reachable friendly unit that can attack a
 * unit of the acting unit's kind (kind 25 first, then 24, then 13), have it act
 * from where it stands, clear the acting unit's action and move the cursor onto
 * it.  A transport (kind 19) also gets the drop tile the candidate scan picks. */
void SelectAttackingUnitFallback(void);
