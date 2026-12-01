/* Split from ov007_02217C80.c; original range 0x02217C80–0x02217D30. */
#include "common.h"
#include "battle_map.h"
#include "ov007_map_editor.h"
typedef struct MenuPosition { s8 kind; u8 x, y, unk3, unk4; } MenuPosition;
typedef struct MenuList007 { s32 first, second; s8 a,b,c,d,e; u8 alpha, flag, alpha2; u16 count; u8 flag2, pad; void *buffer; u8 rest[12]; } MenuList007;
#pragma push
#pragma opt_propagation on
static inline MenuList007 *InitMenuList007(MenuList007 *p, s32 count) {
 void *HeapAllocBlock(s32); void MI_CpuFill8(void *,s32,s32);
 s32 size=count*12;
 p->count=count;p->flag2=0;p->first=0;p->second=0;
 p->a=-1;p->b=-1;p->c=-1;p->d=-1;p->alpha=255;p->e=-1;p->flag=0;p->alpha2=255;
 p->buffer=HeapAllocBlock(size);MI_CpuFill8(p->buffer,0,size);
 return p;
}
#pragma pop


/* Move the palette panel's current page to the next owner/colour slot, wrapping
 * back to the first one past the page's colour count. */
s32 MapEditor_NextOwnerColor(void *panel) {
    s32 MapEditor_GetPageOwnerColorCount(void *);
    s32 color = M2C_FIELD(panel + M2C_FIELD(panel, u8 *, MAP_EDITOR_PANEL_PAGE), u8 *, MAP_EDITOR_PANEL_OWNER) + 1;
    if (color >= MapEditor_GetPageOwnerColorCount(panel)) color = 0;
    return color;
}

/* Move the palette panel's current page to the previous owner/colour slot,
 * wrapping to the page's last one below zero. */
s32 MapEditor_PrevOwnerColor(void *panel) {
    s32 MapEditor_GetPageOwnerColorCount(void *);
    s32 color = M2C_FIELD(panel + M2C_FIELD(panel, u8 *, MAP_EDITOR_PANEL_PAGE), u8 *, MAP_EDITOR_PANEL_OWNER) - 1;
    if (color < 0) color = MapEditor_GetPageOwnerColorCount(panel) - 1;
    return color;
}

/* Confirm the palette entry the panel cursor points at: arm it so closing the
 * panel applies it and play the confirm animation.  A neutral-owned headquarters
 * entry cannot be picked, so confirming it does nothing. */
void MapEditor_ConfirmPaletteEntry(void *editor) {
    s8 *MapEditor_GetPaletteEntries(u8);
    void GotoSpriteAnimationLabel(void *, s32);
    u8 entry;
    s8 *entries;
    u8 page;
    entry = M2C_FIELD(editor + M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE), u8 *, MAP_EDITOR_PANEL_ENTRY);
    entries = MapEditor_GetPaletteEntries(M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE));
    page = M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE);
    switch (page) {
    case 0:
        if (entries[entry * MAP_EDITOR_PALETTE_ENTRY_SIZE] == MAP_TERRAIN_HQ && M2C_FIELD(editor + page, u8 *, MAP_EDITOR_PANEL_OWNER) == MAP_EDITOR_OWNER_NEUTRAL) return;
        break;
    case 1:
        break;
    }
    M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PENDING) = 1;
    GotoSpriteAnimationLabel(editor, 2);
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
s32 func_ov007_02217d30(void *arg0);
#pragma opt_propagation off
#pragma scheduling off
#pragma opt_strength_reduction off
void MapEditor_InitPalettePanel(void *arg0);
/* Apply the palette entry the cursor picked on the editor's palette page to the
 * active brush: set the terrain kind/owner (terrain page) or the unit kind/owner
 * (unit page) from that entry, reset the tool and refresh the map graphics, with
 * the confirm sound.  With no entry picked, just play the cancel sound.  Either
 * way the palette panel is closed afterwards. */
void MapEditor_ApplyPaletteSelection(void *editor);

#pragma opt_propagation off
void MapEditor_RebuildPaletteLists(void *arg0);
#pragma opt_propagation reset
/* Free the palette panel's two list objects (each frees its heap buffer first)
 * and re-apply the map's weather effects behind the closed panel. */
void MapEditor_FreePaletteLists(void *panel);
