/* Split from ov003_02209D0C.c; original range 0x0220A5FC–0x0220A864. */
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
void Ov003_LoadMapSelectTitleBlock(void *screen, s32 entry) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK LoadGraphicsBlock(s32, s32);
    s32 LoadFileToBuffer(s32, s32);
    s32 GetLocalizedFileName(s32);
    M2C_UNK HeapFreeBlock(s32);
    extern void *g3DSpriteEngineSub;
    extern M2C_UNK sMapSelectDir, sMapSelectTitleCgFile;
    extern MapSelectEntry gMapSelectEntries[];
    s32 titleCg;
    SetFileDirectory(&sMapSelectDir);
    titleCg = LoadFileToBuffer(GetLocalizedFileName((s32)&sMapSelectTitleCgFile), 1);
    LoadGraphicsBlock(titleCg + gMapSelectEntries[entry].titleBlockOffset, M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x14));
    HeapFreeBlock(titleCg);
}

/* Upload the selected game mode's background texture (gGameModeTextures[mode])
 * into OBJ VRAM as one GX texture transfer, then free the loaded file. */
void Ov003_LoadModeTexture(void *screen, s32 mode) {
    M2C_UNK GX_BeginLoadTex();
    M2C_UNK GX_EndLoadTex();
    M2C_UNK LoadGraphicsBlock(s32, s32);
    s32 LoadFileToBuffer(s32, s32);
    s32 GetLocalizedFileName(s32);
    M2C_UNK HeapFreeBlock(s32);
    extern Ov003ModeTexture gGameModeTextures[];
    s32 textureFile;

    textureFile = LoadFileToBuffer(GetLocalizedFileName(M2C_FIELD(gGameModeTextures, s32 *, mode * OV003_MODE_TEXTURE_SIZE)), 1);
    GX_BeginLoadTex();
    LoadGraphicsBlock(textureFile, 0x06800000);
    GX_EndLoadTex();
    HeapFreeBlock(textureFile);
}

/* Store `animation` as the menu selection's current row animation, pause input
 * (clear MENU_FLAG_INPUT) and restart the row-animation object. */
void Ov003_SetRowAnimation(void *menu, s8 animation) {
    M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), s8 *, MENU_SELECTION_ANIMATION) = animation;
    M2C_FIELD(menu, u8 *, MENU_FLAGS) = (u8) (M2C_FIELD(menu, u8 *, MENU_FLAGS) & ~MENU_FLAG_INPUT);
    M2C_FIELD(M2C_FIELD(menu, void **, MENU_ROW_ANIM_OBJECT), s8 *, 1) = 1;
}

/* Per-frame update of the ov003 map-select screen while its transition timer
 * (screen+0x34) counts down: at 20 it resets the sliding sprite, at 11 it
 * restores the saved display bits and starts the new sprite object, at 10 it
 * reconfigures the list for the chosen entry, and when the timer expires it
 * redraws the label and window for that entry. */
u32 func_ov003_0220a6bc(void *screen) {
M2C_UNK func_020c01ec(void *);M2C_UNK DrawMapSelectLabel(void *);u32 UpdateMapSelectLabelTransform(void *);M2C_UNK RequestMenuMode(void *,M2C_UNK);
extern M2C_UNK gOptionBits;
u8 timer;u32 active,isPending; s32 modeIsZero,kindIs8,remaining;void *p;
timer=M2C_FIELD(screen,u8 *,0x34);active=timer!=0?1:0;if(!(active&255))return active;
isPending=(u32)(M2C_FIELD(screen,u8 *,0x38)<<27)>>31;if(isPending)return isPending;
if(timer==20){p=M2C_FIELD(screen,void **,0x54);M2C_FIELD(p,s16 *,14)=16;M2C_FIELD(p,s16 *,16)=0;M2C_FIELD(p,s16 *,12)=10;M2C_FIELD(p,u16 *,2)=M2C_FIELD(p,u16 *,4);}
if(M2C_FIELD(screen,u8 *,0x34)==11) {
modeIsZero=((u32)(M2C_FIELD(screen,u8 *,0x36)<<24)>>28)==0?1:0;
if(modeIsZero&255){
kindIs8=M2C_FIELD(M2C_FIELD(screen,void **,0x3c),u8 *,15)==8?1:0;
if((kindIs8&255)&&((u32)(M2C_FIELD(screen,u8 *,0x38)<<24)>>31)){
p=M2C_FIELD(screen,void **,0x40);
M2C_FIELD(&gOptionBits,u16 *,6)=(M2C_FIELD(&gOptionBits,u16 *,6)&~0x3000)|((u32)((u16)M2C_FIELD(p,s32 *,4)<<30)>>18);
M2C_FIELD(&gOptionBits,u16 *,6)=(M2C_FIELD(&gOptionBits,u16 *,6)&~0xc00)|((u32)((u16)M2C_FIELD(p,s32 *,28)<<30)>>20);
M2C_FIELD(&gOptionBits,u16 *,6)=(M2C_FIELD(&gOptionBits,u16 *,6)&~0x4000)|((u32)((u16)M2C_FIELD(p,s32 *,52)<<31)>>17);
RequestMenuMode(screen,0);func_020c01ec(screen);M2C_FIELD(screen,u8 *,0x38)&=~128;
}}}
if(M2C_FIELD(screen,u8 *,0x34)==10){M2C_FIELD(screen,u8 *,0x38)=(M2C_FIELD(screen,u8 *,0x38)&~1)|1;func_ov003_02209d0c(screen,M2C_FIELD(M2C_FIELD(screen,void **,0x3c),u8 *,17));M2C_FIELD(M2C_FIELD(screen,void **,0x50),u8 *,1)=0;}
remaining=M2C_FIELD(screen,u8 *,0x34)-1;M2C_FIELD(screen,u8 *,0x34)=remaining;active=(remaining&255)?1:0;if(active&255)return active;
DrawMapSelectLabel(screen);return UpdateMapSelectLabelTransform(screen);
}

#pragma push
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void func_ov003_0220a864(M2C_UNK arg0);
#pragma pop
/* Advance the help panel toward its target Y and clamp the final slide step. */
void Ov003_UpdateHelpPanelSlide(void *menu);

