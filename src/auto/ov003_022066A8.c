/* 2 functions from 0x022066A8 to 0x022066D8 (ov003), found by ds-decomp. */
#include "common.h"
#include "ov003_menu.h"

extern MenuLayout gUnitListLayouts[];
extern MenuRowGroup gUnitListRowGroups[];
/* The rows of unit-list menu `menu`: the row group its layout record points at. */
MenuRowGroup *Ov003_GetMenuRowGroup(s32 menu) {
    return &gUnitListRowGroups[gUnitListLayouts[menu].rowGroup];
}

/* The menu layout's field01 byte (+0x1) for menu `menu`; the caller copies it
 * into the menu selection context when the mode is selected. */
u8 Ov003_GetMenuLayoutField01(s32 menu) {
    extern u8 gMenuLayoutField01s;
    return (&gMenuLayoutField01s)[menu * 0x10];
}
