/* Split from main_020AB4C0.c; original range 0x020AB4C0–0x020AB598. */
#include "common.h"
#include "list_widget.h"
typedef struct { u32 x:9; u32 y:9; u32 rest:14; } UnkAAFields;

void ListWidgetScrollUp(void *arg0) {
    s32 Divide(s16, s16);
    M2C_UNK ListWidgetScrollBy(void *, s16, M2C_UNK, M2C_UNK);
    M2C_UNK UpdateListScroll(void *);
    s32 var_r4;
    s16 temp_r4;
    s16 temp_r6;
    s32 temp_r0;

    var_r4 = 0;
    if ((s16)Divide(M2C_FIELD(arg0, s16 *, 0xC), M2C_FIELD(arg0, s16 *, 8)) > 0) {
        var_r4 = (M2C_FIELD(arg0, s16 *, 6) <= (s16)Divide((s16)M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, s16 *, 8)));
    }
    if (!(var_r4 & 0xFF)) {
        return;
    }
    M2C_FIELD(arg0, s16 *, 0xC) = (s16)(M2C_FIELD(arg0, s16 *, 0xC) - M2C_FIELD(arg0, s16 *, 8));
    ListWidgetScrollBy(arg0, (s16)(0 - M2C_FIELD(arg0, s16 *, 8)), 0, 0);
    UpdateListScroll(arg0);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xA) * (s16)Divide(M2C_FIELD(arg0, s16 *, 0xC), M2C_FIELD(arg0, s16 *, 8));
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2A) = (s16)(0 - temp_r0);
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x2A);
    temp_r6 = M2C_FIELD(arg0, s16 *, 0x3C);
    M2C_FIELD(arg0, s16 *, 0x3E) = GetSpriteAnimValue(arg0 + 0x30);
    M2C_FIELD(arg0, s16 *, 0x40) = temp_r4;
    M2C_FIELD(arg0, s16 *, 0x3C) = temp_r6;
    M2C_FIELD(arg0, u16 *, 0x32) = (u16)M2C_FIELD(arg0, u16 *, 0x34);
}

/* Move the cursor down one row when another row is visible below it, scroll the
 * window by one row and retarget its slide tween to the new row's pixel offset. */
void ListWidgetScrollDown(void *arg0);

#pragma push
#pragma opt_common_subs off
/* Scroll the list's first-visible index by `delta` items, re-anchoring it to the
 * last row when the move would pass the end of a partial row, then wrap it around
 * [min,max] or clamp it, per the widget's wrap flag.  A move into a new row arms
 * the widget's pending-move flag with `direction`. */
s32 ListWidgetScrollBy(void *widget, s16 delta, s32 force, s32 direction);
#pragma pop
