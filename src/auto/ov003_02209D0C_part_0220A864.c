/* Split from ov003_02209D0C.c; original range 0x0220A864–0x0220AC58. */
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
void func_ov003_0220a864(M2C_UNK arg0) {
  void AddSpriteCell(void *,s32,s32,s32,u16,u16,u16);
  void SpriteCellListClear(void *);
  void SpriteCellListSelectTile(void *,s16);
  s32 ScaleFixed8(s32,s32);
  s32 GetCenteredMargin(s32,s32);
  s32 GetLanguage(void);
  s32 GetLocalizedText(void *);
  s32 MeasureStringWidth(s32);
  void ScrollBar_EnableTouch(void *);
  void ScrollBar_DisableTouch(void *);
  s32 minus=-1;
  s32 constant=0xcd;
  void *inner;
  void *cur;
  u16 selected;
  s32 i,k,mode;
  s32 xpre,x;
  s32 width,rawWidth;
  void *text;
  inner=M2C_FIELD(arg0,void **,0x5c);
  cur=M2C_FIELD(inner,void **,0);
  selected=cur?M2C_FIELD(cur,u16 *,8):minus;
  SpriteCellListClear(inner);
  xpre=GetCenteredMargin(M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,1),constant)+16;
  i=11;
if(i<M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0)+11){s16 selectionX=(s16)xpre;
 do {
  rawWidth=M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,1);
width=ScaleFixed8(rawWidth,constant);
  if(i==selected) {
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),16,(s16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,4)*(i-11)+6),(u16)rawWidth,(u16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,2)-8),(u16)i,14);
  SpriteCellListSelectTile(M2C_FIELD(arg0,void **,0x5c),(s16)i);
  } else {
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),selectionX,(s16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,4)*(i-11)+6),(u16)width,(u16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x44),u8 *,2)-8),(u16)i,14);
  }}while(++i<M2C_FIELD(M2C_FIELD(arg0,void**,0x44),u8*,0)+11);}
  if(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),u8 *,0)) {
  switch(GetLanguage()){case 1:case 2:case 3:case 4:case 5:mode=1;break;default:mode=0;break;}
  x=0;
  if(mode) {
  text=M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),void **,12),void **,0);
  width=MeasureStringWidth(GetLocalizedText(text));
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),x,M2C_FIELD(M2C_FIELD(arg0,void **,0x58),s16 *,4),(u16)width,16,3,2);
  if(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),u8 *,8)>2) {
  x=(u8)(x+((u16)width+8));
  text=M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),void **,16),void **,0);
  width=MeasureStringWidth(GetLocalizedText(text));
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),x,M2C_FIELD(M2C_FIELD(arg0,void **,0x58),s16 *,4),(u8)width,16,4,2);
  x=0;
  }
  for(k=2;k<M2C_FIELD(M2C_FIELD(arg0,void **,0x58),u8 *,8)-1;k++) {
  text=M2C_FIELD((u8*)M2C_FIELD(arg0,void **,0x58)+k*4,void **,0xc);
  width=MeasureStringWidth(GetLocalizedText(M2C_FIELD(text,void **,0)));
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),x,(s16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),s16 *,4)+16),(u8)width,16,(u16)(k+3),2);
  x=(u8)(x+((u8)width+8));
  }
  } else {
  text=M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),void **,12),void **,0);
  width=MeasureStringWidth(GetLocalizedText(text));
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),x,M2C_FIELD(M2C_FIELD(arg0,void **,0x58),s16 *,4),(u16)width,16,3,2);
  for(k=1;k<M2C_FIELD(M2C_FIELD(arg0,void **,0x58),u8 *,8)-1;k++) {
  text=M2C_FIELD((u8*)M2C_FIELD(arg0,void **,0x58)+k*4,void **,0xc);
  width=MeasureStringWidth(GetLocalizedText(M2C_FIELD(text,void **,0)));
  AddSpriteCell(M2C_FIELD(arg0,void **,0x5c),x,(s16)(M2C_FIELD(M2C_FIELD(arg0,void **,0x58),s16 *,4)+16),(u8)width,16,(u16)(k+3),2);
  x=(u8)(x+((u8)width+8));
  }
  }
  }
  if((u8)(M2C_FIELD(M2C_FIELD(arg0,void **,0x3c),u8 *,15)==8)) {
  ScrollBar_EnableTouch(M2C_FIELD(arg0,void **,0x60));
  ScrollBar_EnableTouch(M2C_FIELD(arg0,void **,0x64));
  } else {
  ScrollBar_DisableTouch(M2C_FIELD(arg0,void **,0x60));
  ScrollBar_DisableTouch(M2C_FIELD(arg0,void **,0x64));
  }
}
#pragma pop
/* Advance the help panel toward its target Y and clamp the final slide step. */
void Ov003_UpdateHelpPanelSlide(void *menu);

