/* Split from ov007_02217C80.c; original range 0x02218570–0x0221863C. */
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
s32 MapEditor_NextOwnerColor(void *panel);

/* Move the palette panel's current page to the previous owner/colour slot,
 * wrapping to the page's last one below zero. */
s32 MapEditor_PrevOwnerColor(void *panel);

/* Confirm the palette entry the panel cursor points at: arm it so closing the
 * panel applies it and play the confirm animation.  A neutral-owned headquarters
 * entry cannot be picked, so confirming it does nothing. */
void MapEditor_ConfirmPaletteEntry(void *editor);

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
void MapEditor_ApplyPaletteSelection(void *editor) {
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK SetMapEditorMode(u8);
    M2C_UNK SetMapEditorTool(M2C_UNK);
    M2C_UNK SetMapEditorUnitKind();
    M2C_UNK SetMapEditorUnitOwner();
    M2C_UNK SetMapEditorTerrainKind();
    M2C_UNK SetMapEditorTerrainOwner();
    M2C_UNK MapEditor_GetPaletteKind(M2C_UNK, u8);
    M2C_UNK MapEditor_GetPaletteOwner(M2C_UNK, s32, u8);
    M2C_UNK MapEditor_RefreshGraphics();
    u8 page;
    void *pageState;
    void *pageState2;

    if (M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PENDING) != 0) {
        SetMapEditorMode(M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE));
        SetMapEditorTool(0);
        page = M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE);
        switch (page) {                             /* irregular */
        case 0:
            MapEditor_GetPaletteKind(0, M2C_FIELD((editor + page), u8 *, MAP_EDITOR_PANEL_ENTRY));
            SetMapEditorTerrainKind();
            pageState = editor + M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE);
            MapEditor_GetPaletteOwner(0, M2C_FIELD(pageState, u8 *, MAP_EDITOR_PANEL_ENTRY), M2C_FIELD(pageState, u8 *, MAP_EDITOR_PANEL_OWNER));
            SetMapEditorTerrainOwner();
            break;
        case 1:
            MapEditor_GetPaletteKind(1, M2C_FIELD((editor + page), u8 *, MAP_EDITOR_PANEL_ENTRY));
            SetMapEditorUnitKind();
            pageState2 = editor + M2C_FIELD(editor, u8 *, MAP_EDITOR_PANEL_PAGE);
            MapEditor_GetPaletteOwner(1, M2C_FIELD(pageState2, u8 *, MAP_EDITOR_PANEL_ENTRY), M2C_FIELD(pageState2, u8 *, MAP_EDITOR_PANEL_OWNER));
            SetMapEditorUnitOwner();
            break;
        }
        MapEditor_RefreshGraphics();
        PlaySoundEffect(0x10016); /* palette entry applied */
    } else {
        PlaySoundEffect(0x1000F); /* SOUND_MENU_CANCEL */
    }
    M2C_FIELD(editor, s8 *, MAP_EDITOR_PANEL_CLOSE) = 1;
}

#pragma opt_propagation off
void MapEditor_RebuildPaletteLists(void *arg0);
#pragma opt_propagation reset
/* Free the palette panel's two list objects (each frees its heap buffer first)
 * and re-apply the map's weather effects behind the closed panel. */
void MapEditor_FreePaletteLists(void *panel);
