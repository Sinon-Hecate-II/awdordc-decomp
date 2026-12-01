/* Split from ov003_02209D0C.c; original range 0x0220AC58–0x0220ACCC. */
#include "common.h"
#include "ov003_menu.h"

/* One row of the map-select entry table (gMapSelectEntries): the byte offset of
 * the entry's title block inside the shared mode-select title CG, then the
 * localized file record of the entry's own graphics. */
typedef struct MapSelectEntry {
    u32 titleBlockOffset;     /* +0x00 offset into the res_mode_select_title_cg buffer */
    const void *graphicsFile; /* +0x04 localized file record of this entry's graphics */
    u32 unknown08;            /* +0x08 */
    u32 unknown0C;            /* +0x0C */
} MapSelectEntry;             /* 0x10 bytes */
static inline void AdvanceLabelX(s32 *x,u16 width) { *x=(u8)(*x+(width+8)); }


static inline void UpdateA9Slider(void *p, s16 value) {
    s32 Divide(s32, s32);
    void ScrollBar_PlaceThumb(void *, s16, s16);
    void *object;
    s16 position, current, limit, base;
    M2C_FIELD(p,s16 *,0x12)=value;
    limit=M2C_FIELD(p,s16 *,0x16);
    current=M2C_FIELD(p,s16 *,0x12);
    if(current<=limit) {
        limit=M2C_FIELD(p,s16 *,0x14);
        if(current>=limit)limit=current;
    }
    M2C_FIELD(p,s16 *,0x12)=limit;
    object=M2C_FIELD(p,void **,0x1c);
    base=M2C_FIELD(p,s16 *,8);
    position=base+Divide(M2C_FIELD(p,s16 *,0x12)*(s16)(M2C_FIELD(object,s16 *,0x14)-M2C_FIELD(object,s16 *,0x12)),M2C_FIELD(p,s16 *,0x16)-M2C_FIELD(p,s16 *,0x14));
    ScrollBar_PlaceThumb(M2C_FIELD(p,void **,0x1c),position,M2C_FIELD(M2C_FIELD(p,void **,0x1c),s16 *,0xa));
}

static inline void UpdateA9Value(void *p,s32 value) {
    s32 current,limit;
    M2C_FIELD(p,s32 *,4)=value;
    if(M2C_FIELD(p,u8 *,0x14)) {
        while(M2C_FIELD(p,s32 *,4)>M2C_FIELD(p,s32 *,8))
            M2C_FIELD(p,s32 *,4)-=M2C_FIELD(p,s32 *,8)-M2C_FIELD(p,s32 *,12)+1;
        while(M2C_FIELD(p,s32 *,4)<M2C_FIELD(p,s32 *,12))
            M2C_FIELD(p,s32 *,4)+=M2C_FIELD(p,s32 *,8)-M2C_FIELD(p,s32 *,12)+1;
    } else {
        limit=M2C_FIELD(p,s32 *,8);
        current=M2C_FIELD(p,s32 *,4);
        if(current<=limit) {
            limit=M2C_FIELD(p,s32 *,12);
            if(current>=limit)limit=current;
        }
        M2C_FIELD(p,s32 *,4)=limit;
    }
}


#pragma opt_strength_reduction off
M2C_UNK func_ov003_02209d0c(void *a,s32 b);
#pragma opt_strength_reduction reset
/* Loads the map-select entry's title block into the sub screen's layer-2 VRAM
   (engine +0x14): the shared mode-select title CG is loaded from the file
   directory, and the block at the entry's offset within it is uploaded. */
void Ov003_LoadMapSelectTitleBlock(void *screen, s32 entry);

/* Upload the selected game mode's background texture (gGameModeTextures[mode])
 * into OBJ VRAM as one GX texture transfer, then free the loaded file. */
void Ov003_LoadModeTexture(void *screen, s32 mode);

/* Store `animation` as the menu selection's current row animation, pause input
 * (clear MENU_FLAG_INPUT) and restart the row-animation object. */
void Ov003_SetRowAnimation(void *menu, s8 animation);

/* Per-frame update of the ov003 map-select screen while its transition timer
 * (screen+0x34) counts down: at 20 it resets the sliding sprite, at 11 it
 * restores the saved display bits and starts the new sprite object, at 10 it
 * reconfigures the list for the chosen entry, and when the timer expires it
 * redraws the label and window for that entry. */
u32 func_ov003_0220a6bc(void *screen);

#pragma push
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void func_ov003_0220a864(M2C_UNK arg0);
#pragma pop
/* Advance the help panel toward its target Y and clamp the final slide step. */
void Ov003_UpdateHelpPanelSlide(void *menu) {
    Ov003HelpPanel *panel = M2C_FIELD(menu, Ov003HelpPanel **, OV003_MENU_HELP_PANEL);
    s16 currentY = panel->y;
    s16 stepY;
    s16 targetY;

    if (currentY == panel->targetY) {
        return;
    }
    panel->y = currentY + panel->stepY;
    panel = M2C_FIELD(menu, Ov003HelpPanel **, OV003_MENU_HELP_PANEL);
    stepY = panel->stepY;
    if ((stepY == OV003_HELP_PANEL_HIDE_STEP && (targetY = panel->targetY, panel->y > targetY)) ||
        (stepY == OV003_HELP_PANEL_SHOW_STEP && (targetY = panel->targetY, panel->y < targetY))) {
        panel->y = targetY;
    }
    panel = M2C_FIELD(menu, Ov003HelpPanel **, OV003_MENU_HELP_PANEL);
    panel->slideFrame += 1;
}

