/* Split from ov003_021E771C.c; original range 0x021E82F0–0x021E8654. */
#include "common.h"
#include "ov003_menu.h"
extern u8 data_ov003_0220f12c[];
static inline void ov003_refresh_sprite(void *sprite) {
s32 GetUnitSpriteWidth(void *);s32 GetUnitSpriteHeight(void *);
void SpriteCellListSetCellRect(void *,s32,s16,s16,u16,u16);
u8 active=M2C_FIELD(M2C_FIELD(sprite,void **,0x64),u8 *,0x12)!=0;
if(active){s16 y=M2C_FIELD(sprite,s16 *,0x52);s16 x=M2C_FIELD(sprite,s16 *,0x50);s32 w=GetUnitSpriteWidth(sprite);s32 h=GetUnitSpriteHeight(sprite);SpriteCellListSetCellRect(M2C_FIELD(sprite,void **,0x64),1,x,y,(u16)w,(u16)h);}
}

#pragma opt_propagation off
static inline void ov003_normalize_setting(void *p) {
if(M2C_FIELD(p,u8*,0x28)){
while(M2C_FIELD(p,s32*,0x18)>M2C_FIELD(p,s32*,0x1c))
M2C_FIELD(p,s32*,0x18)-=M2C_FIELD(p,s32*,0x1c)-M2C_FIELD(p,s32*,0x20)+1;
while(M2C_FIELD(p,s32*,0x18)<M2C_FIELD(p,s32*,0x20))
M2C_FIELD(p,s32*,0x18)+=M2C_FIELD(p,s32*,0x1c)-M2C_FIELD(p,s32*,0x20)+1;
}else{
s32 x=M2C_FIELD(p,s32*,0x18),hi=M2C_FIELD(p,s32*,0x1c);
if(x<=hi){hi=M2C_FIELD(p,s32*,0x20);if(x>=hi)hi=x;}
M2C_FIELD(p,s32*,0x18)=hi;
}
}
#pragma opt_propagation on
#pragma opt_propagation on
static inline s8 ov003_find_player(void *p,u8 id) {
u8 i;for(i=0;i<M2C_FIELD(p,u8*,4);i++)if(M2C_FIELD(p+i,u8*,0x74)==id)return (s8)i;return -1;
}


static inline s32 ov003_entries_differ(void *arg0) {
 u8 i; s32 entry; s32 count;
 i=0; count=M2C_FIELD(arg0,s8*,4)-1;
 for(;i<count;i++){entry=arg0+i*24; if(M2C_FIELD(entry,s32*,0x18)!=M2C_FIELD(entry,s32*,0x30))return 1;}
 return 0;
}

void func_ov003_021e771c(void *arg0, s32 arg1);

/* Set waypoint-list slot `slot` to CO option `option`. */
void SetWaypointSlotOption(s32 list, s32 slot, s8 option) {
    M2C_FIELD((list + slot), s8 *, WAYPOINT_LIST_SLOT_OPTIONS) = option;
}

/* CO option chosen for waypoint-list slot `slot`. */
u8 GetWaypointSlotOption(s32 list, s32 slot) {
    return M2C_FIELD((list + slot), u8 *, WAYPOINT_LIST_SLOT_OPTIONS);
}

/* Returns nonzero when the waypoint list's per-slot option counters are not all
 * set to the same value: list + i*24 points 0x14 before counter i, so the two
 * loads are counter[i].value and counter[i+1].value. */
s32 WaypointOptionsDiffer(void *list) {
    u8 i;
    s32 entry;
    s32 count;
    i = 0;
    count = M2C_FIELD(list, s8 *, WAYPOINT_LIST_COUNT) - 1;
    for (; i < count; i++) {
        entry = (s32)list + i * sizeof(OptionCounter);
        if (M2C_FIELD(entry, s32 *, 0x18) != M2C_FIELD(entry, s32 *, 0x30)) return 1;
    }
    return 0;
}

s32 InRange(s16,s16,s16);
void StepCounter(s32,s32,s32);
#pragma push
#pragma opt_propagation off
/* Increments option counter `index` by one (wrapping or clamping to its
 * min/max at +0x1c/+0x20 when the wrap byte at +0x28 is set), then keeps
 * stepping the sibling counter +1 and recurses while the entry group keeps
 * changing. */
void StepCounterUp(s32 counters, s32 index, s32 force) {
    register s32 next = M2C_FIELD(counters + 0x18, s32 *, index * 24) + 1;
    if (InRange((s16)next, (s16)M2C_FIELD(counters + 0x20, s32 *, index * 24), (s16)M2C_FIELD(counters + 0x1c, s32 *, index * 24)) || force) {
        M2C_FIELD(counters + 0x18, s32 *, index * 24) = next;
        if (((u8 (*)[24])counters)[index][0x28]) {
            if (M2C_FIELD(counters + 0x18, s32 *, index * 24) > M2C_FIELD(counters + 0x1c, s32 *, index * 24)) {
                s32 entry = counters + index * 24;
                do { M2C_FIELD(entry, s32 *, 0x18) -= M2C_FIELD(entry, s32 *, 0x1c) - M2C_FIELD(entry, s32 *, 0x20) + 1; } while (M2C_FIELD(entry, s32 *, 0x18) > M2C_FIELD(entry, s32 *, 0x1c));
            }
            if (M2C_FIELD(counters + 0x18, s32 *, index * 24) < M2C_FIELD(counters + 0x20, s32 *, index * 24)) {
                s32 entry = counters + index * 24;
                do { M2C_FIELD(entry, s32 *, 0x18) += M2C_FIELD(entry, s32 *, 0x1c) - M2C_FIELD(entry, s32 *, 0x20) + 1; } while (M2C_FIELD(entry, s32 *, 0x18) < M2C_FIELD(entry, s32 *, 0x20));
            }
        } else {
            M2C_FIELD(counters + 0x18, s32 *, index * 24) = M2C_FIELD(counters + 0x18, s32 *, index * 24) > M2C_FIELD(counters + 0x1c, s32 *, index * 24) ? M2C_FIELD(counters + 0x1c, s32 *, index * 24) : (M2C_FIELD(counters + 0x18, s32 *, index * 24) < M2C_FIELD(counters + 0x20, s32 *, index * 24) ? M2C_FIELD(counters + 0x20, s32 *, index * 24) : M2C_FIELD(counters + 0x18, s32 *, index * 24));
        }
    } else {
        if (next > M2C_FIELD(counters + 0x1c, s32 *, index * 24)) next = M2C_FIELD(counters + 0x1c, s32 *, index * 24); else next = next < M2C_FIELD(counters + 0x20, s32 *, index * 24) ? M2C_FIELD(counters + 0x20, s32 *, index * 24) : next;
        M2C_FIELD(counters + 0x18, s32 *, index * 24) = next;
        if (((u8 (*)[24])counters)[index][0x28]) {
            if (M2C_FIELD(counters + 0x18, s32 *, index * 24) > M2C_FIELD(counters + 0x1c, s32 *, index * 24)) {
                s32 entry = counters + index * 24;
                do { M2C_FIELD(entry, s32 *, 0x18) -= M2C_FIELD(entry, s32 *, 0x1c) - M2C_FIELD(entry, s32 *, 0x20) + 1; } while (M2C_FIELD(entry, s32 *, 0x18) > M2C_FIELD(entry, s32 *, 0x1c));
            }
            if (M2C_FIELD(counters + 0x18, s32 *, index * 24) < M2C_FIELD(counters + 0x20, s32 *, index * 24)) {
                s32 entry = counters + index * 24;
                do { M2C_FIELD(entry, s32 *, 0x18) += M2C_FIELD(entry, s32 *, 0x1c) - M2C_FIELD(entry, s32 *, 0x20) + 1; } while (M2C_FIELD(entry, s32 *, 0x18) < M2C_FIELD(entry, s32 *, 0x20));
            }
        } else {
            M2C_FIELD(counters + 0x18, s32 *, index * 24) = M2C_FIELD(counters + 0x18, s32 *, index * 24) > M2C_FIELD(counters + 0x1c, s32 *, index * 24) ? M2C_FIELD(counters + 0x1c, s32 *, index * 24) : (M2C_FIELD(counters + 0x18, s32 *, index * 24) < M2C_FIELD(counters + 0x20, s32 *, index * 24) ? M2C_FIELD(counters + 0x20, s32 *, index * 24) : M2C_FIELD(counters + 0x18, s32 *, index * 24));
        }
    }
    {
        s32 rowCount;
        u8 i;
        s32 changed;
        i = 0;
        while (i < M2C_FIELD(counters, s8 *, 4) - 1) {
            s32 row = counters + i * 24;
            if (M2C_FIELD(row, s32 *, 0x18) != M2C_FIELD(row, s32 *, 0x30)) {
                changed = 1;
                goto check1;
            }
            ++i;
        }
        changed = 0;
    check1:
        if (changed) return;
    }
    StepCounter(counters + 0x14 + index * 24, 1, force);
    {
        s32 rowCount;
        u8 i;
        s32 changed;
        i = 0;
        while (i < M2C_FIELD(counters, s8 *, 4) - 1) {
            s32 row = counters + i * 24;
            if (M2C_FIELD(row, s32 *, 0x18) != M2C_FIELD(row, s32 *, 0x30)) {
                changed = 1;
                goto check2;
            }
            ++i;
        }
        changed = 0;
    check2:
        if (changed) return;
    }
    StepCounter(counters + 0x14 + index * 24, 1, force);
    if (WaypointOptionsDiffer((void *)counters)) return; StepCounter(counters + 0x14 + index * 24, 1, force);
    if (WaypointOptionsDiffer((void *)counters)) return; StepCounter(counters + 0x14 + index * 24, 1, force);
    if (WaypointOptionsDiffer((void *)counters)) return; StepCounterUp(counters, index, force);
}
#pragma pop
