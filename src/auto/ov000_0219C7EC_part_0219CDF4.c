/* AI unit-ordering helper. Original range 0x0219CDF4–0x0219CE90. */
#include "common.h"
#include "battle_map.h"

/* Only the unit record array is needed by this routine. The prefix is the
 * original map storage, not padding in a proposed native map format. */
typedef struct AiUnitOrderMapView {
    u8 precedingFields[MAP_UNIT_RECORDS];
    BattleMapUnit units[MAP_UNIT_COUNT];
} AiUnitOrderMapView;

extern AiUnitOrderMapView **gCurrentMap;
extern u8 gAiUnitList[];
extern s32 IsUnitSelected(BattleMapUnit *unit);

/* Move the first selected unit to the end of the zero-terminated AI unit list.
 * Leave the other units in their original relative order. No selection means
 * no change. The list is already valid and terminated; retail does not clamp it. */
void MoveSelectedAiUnitLast(void) {
    s32 index = 0;
    u8 selected;
    u8 *slot;
    s32 found;

    slot = gAiUnitList;
    found = 0;
    selected = 0;
    for (;;) {
        u8 id = *slot;
        if (!id) break;
        if (IsUnitSelected(&(*gCurrentMap)->units[id])) {
            found = index;
            selected = gAiUnitList[index];
            break;
        }
        ++slot;
        ++index;
    }
    if (!selected) return;
    {
        u8 *dst = gAiUnitList + found;
        for (;;) {
            u8 next = dst[1];
            if (!next) break;
            *dst++ = next;
            ++found;
        }
        gAiUnitList[found] = selected;
    }
}
