/* Split from ov003_02209D0C.c; original range 0x02209D0C–0x0220A5FC. */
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
M2C_UNK func_ov003_02209d0c(void *a,s32 b) {
void Ov003_LoadMapSelectTitleBlock(void *,s32);void Ov003_LoadModeTexture(void *,s32);
u8 Ov003_GetMenuLayoutField01(u8);void *Ov003_GetMenuRowGroup(u8);
s16 GetSoundEffectVolumeSetting(void);s16 GetMusicVolumeSetting(void);
void Ov003_SetupHelpPanel(void *,u8);void Clear3DSpriteLayer(s32);
s32 GetLanguage(void);s32 GetLocalizedText(void *);s32 MeasureMessageCellWidth(s32);
void DrawLocalizedText(u8,s32,s32,void *,s32,u16);
void func_ov003_0220a864(M2C_UNK);void Show3DSpriteSlide(void *);void Hide3DSpriteSlide(void *);s32 Is3DSpriteHidden(void *);
void SpriteCellListSelectTile(void *,s16);void func_ov003_02207a8c(void *);M2C_UNK Ov003_RefreshListRowAnimations(void *,s32,s32);
extern M2C_UNK gOptionBits;extern u8 data_ov003_02210c80[];extern void *gCur3DSpriteEngine;
void *p;u8 i,total,j,x;s32 tile,k,mode;
M2C_FIELD(a,u8 *,0x38)|=2;
Ov003_LoadMapSelectTitleBlock(a,b);
mode=M2C_FIELD(a,u8 *,0x34);
p=M2C_FIELD(a,void **,0x54);
M2C_FIELD(p,s16 *,0xe)=0;M2C_FIELD(p,s16 *,0x10)=16;
M2C_FIELD(p,s16 *,0xc)=mode;
M2C_FIELD(p,u16 *,2)=M2C_FIELD(p,u16 *,4);
Ov003_LoadModeTexture(a,b);
M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,0x10)=Ov003_GetMenuLayoutField01(b);
M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,15)=b;
M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,17)=16;
if((u8)(M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,15)==8)) {
UpdateA9Slider(M2C_FIELD(a,void **,0x64),GetSoundEffectVolumeSetting());
UpdateA9Slider(M2C_FIELD(a,void **,0x60),GetMusicVolumeSetting());
p=M2C_FIELD(a,void **,0x40);
UpdateA9Value(p,(u32)(M2C_FIELD(&gOptionBits,u16 *,6)<<18)>>30);
UpdateA9Value((u8 *)p+24,(u32)(M2C_FIELD(&gOptionBits,u16 *,6)<<20)>>30);
UpdateA9Value((u8 *)p+48,(u32)(M2C_FIELD(&gOptionBits,u16 *,6)<<17)>>31);
}
M2C_FIELD(a,void **,0x44)=Ov003_GetMenuRowGroup(b);
for(i=0;i<M2C_FIELD(M2C_FIELD(a,void **,0x44),u8 *,0);i++) {
j=0;
total=j;
for(;j!=(u8)b;j++)total+=M2C_FIELD(Ov003_GetMenuRowGroup(j),u8 *,0);
M2C_FIELD(M2C_FIELD(a,void **,0x48),void **,i*36)=data_ov003_02210c80+(total+i)*16;
}
if((u8)(((u32)(M2C_FIELD(a,u8 *,0x36)<<24)>>28)==0)) {
Ov003_SetupHelpPanel(a,b);
Clear3DSpriteLayer(1);
switch(GetLanguage()) {case 1:case 2:case 3:case 4:case 5:mode=1;break;default:mode=0;break;}
x=0;tile=1;
if(mode) {
void *text;u16 width;
text=M2C_FIELD(M2C_FIELD(M2C_FIELD(a,void **,0x58),void **,12),void **,0);
width=MeasureMessageCellWidth(GetLocalizedText(text));
DrawLocalizedText(x,0,1,text,0x2000,(u16)tile);tile+=width*2;
if(M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8)>1) {
x+=width;
DrawLocalizedText(x,0,1,(void *)0x4800000f,0x2000,(u16)tile);x++;tile+=2;
text=M2C_FIELD(M2C_FIELD(M2C_FIELD(a,void **,0x58),void **,16),void **,0);
width=MeasureMessageCellWidth(GetLocalizedText(text));
DrawLocalizedText(x,0,1,text,0x2000,(u16)tile);tile+=width*2;
if(M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8)>2) {
{s32 next=x+width;u16 position=tile;
DrawLocalizedText((u8)next,0,1,(void *)0x4800000f,0x2000,position);}tile+=2;
}}
x=0;
for(k=2;k<M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8);k++) {
text=M2C_FIELD(M2C_FIELD((u8 *)M2C_FIELD(a,void **,0x58)+k*4,void **,12),void **,0);
width=MeasureMessageCellWidth(GetLocalizedText(text));
DrawLocalizedText(x,2,1,text,0x2000,(u16)tile);x+=width;tile+=width*2;
if(k!=M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8)-1) {
DrawLocalizedText(x,2,1,(void *)0x4800000f,0x2000,(u16)tile);x++;tile+=2;
}
}
} else {
void *text;u16 width;
text=M2C_FIELD(M2C_FIELD(M2C_FIELD(a,void **,0x58),void **,12),void **,0);
width=MeasureMessageCellWidth(GetLocalizedText(text));
DrawLocalizedText(x,0,1,text,0x2000,(u16)tile);tile+=width*2;
if(M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8)>1) {
{s32 next=x+width;u16 position=tile;
DrawLocalizedText((u8)next,x,1,(void *)0x4800000f,0x2000,position);}tile+=2;
}
for(k=1;k<M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8);k++) {
text=M2C_FIELD(M2C_FIELD((u8 *)M2C_FIELD(a,void **,0x58)+k*4,void **,12),void **,0);
width=MeasureMessageCellWidth(GetLocalizedText(text));
DrawLocalizedText(x,2,1,text,0x2000,(u16)tile);x+=width;tile+=width*2;
if(k!=M2C_FIELD(M2C_FIELD(a,void **,0x58),u8 *,8)-1) {
DrawLocalizedText(x,2,1,(void *)0x4800000f,0x2000,(u16)tile);x++;tile+=2;
}
}
}
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
}
func_ov003_0220a864((M2C_UNK)a);
if((u8)(M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,15)==8)) {
Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,12));
if((u8)(((u32)(M2C_FIELD(a,u8 *,0x36)<<24)>>28)==0))
Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,20));
} else {
Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,12));
if((u8)(((u32)(M2C_FIELD(a,u8 *,0x36)<<24)>>28)==0))
Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,20));
}
if((u8)(M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,15)==9))
Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,16));
else Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,16));
if((u8)(M2C_FIELD(M2C_FIELD(a,void **,0x3c),u8 *,15)==0))
Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,0));
else if(Is3DSpriteHidden(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,0)))
Show3DSpriteSlide(M2C_FIELD(M2C_FIELD(a,void **,0x68),void **,0));
p=M2C_FIELD(a,void **,0x3c);
SpriteCellListSelectTile(M2C_FIELD(a,void **,0x5c),(s16)((u8)(M2C_FIELD(p,u8 *,M2C_FIELD(p,u8 *,15))+1)+10));
func_ov003_02207a8c(a);
return Ov003_RefreshListRowAnimations(a,10,255);
}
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
void Ov003_UpdateHelpPanelSlide(void *menu);

