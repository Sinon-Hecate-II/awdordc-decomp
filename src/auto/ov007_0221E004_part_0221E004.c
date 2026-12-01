/* Split from ov007_0221E004.c; original range 0x0221E004–0x0221E568. */
#include "common.h"
#include "sound.h"
#include "mapedit.h"
#include "ds3dsprite.h"
extern M2C_UNK gMapEditObjectList;
int Mb_StringCompare(const void *, const void *);
static inline void SetTextIndex(void *p, s8 n) {
    if (n < 0 || n >= 17) return;
    if (n < 17 && ((u32 *)&gMapEditObjectList)[n] != 0) goto valid;
    if (n <= 0) return;
    if (((u32 *)&gMapEditObjectList)[n-1] == 0) return;
valid: M2C_FIELD(p,s8 *,0x3c) = n;
}
static inline int FindTextIndex(void *p) {
    s32 result; u32 *needle; s32 i; u32 *table;
    if (M2C_FIELD(p,s8 *,0x3c) == 0) return -1;
    table=M2C_FIELD(p,u32 **,0x34);
    needle=(u32 *)&gMapEditObjectList + (M2C_FIELD(p,s8 *,0x3c)-1);
    result=-1;
    for(i=0;i<75;i++) if(Mb_StringCompare(needle,(void *)table[i])==0){result=i;break;}
    return result;
}

/* Class-script action thunk: forward the glyph-keyboard object-name label in r0
 * to its per-frame update. */
void MapEditorKeyboard_UpdateObjectLabelEntry(void *label) {
    void MapEdit_UpdateObjectLabel(void *);
    MapEdit_UpdateObjectLabel(label);
}

/* Types one glyph into the map editor's text line. A combining voiced or
 * semi-voiced mark rewrites the previous character to its combined form; a
 * full line or a line wider than 64 pixels is rejected with an error dialog,
 * otherwise the glyph is appended and the cursor advanced. */
M2C_UNK MapEditorTypeCharacter(void *arg0) {
extern u32 gGlyphDakuten, gGlyphHandakuten;
extern u16 **gCur3DSpriteEngine, **g3DSpriteEngineMain;
void MI_CpuCopy32(const void*,void*,u32);
void Mb_StringCopy(void*,u32);
int IsLeadByte(void*); int MeasureStringWidth(s32*);
void PauseSpriteUpdate(void);
void *CreateTextLayer(void*);
void RenderTextLayerMessage(void*,s32,s32,u32);
void GotoSpriteAnimationLabel(void*,s32);
M2C_UNK PlaySoundEffect(s32);
void *editor; s32 oldIndex; u32 glyph,line[17],*glyphPtr; s32 found; u32 width; void *savedEngine,*dialog;
editor=M2C_FIELD(arg0,void **,0x10);
glyph=M2C_FIELD(editor,u32 **,MAPEDIT_TEXT_LAYOUT)[M2C_FIELD(arg0,u8 *,0)];
oldIndex=M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX);
if(Mb_StringCompare((void*)glyph,&gGlyphDakuten)==0){
found=FindTextIndex(editor);
if(found>=0){
SetTextIndex(editor,M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX)-1);
if(Mb_StringCompare((u32*)&gMapEditObjectList+M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX),(void*)M2C_FIELD(M2C_FIELD(editor,u32 **,MAPEDIT_TEXT_LAYOUT)+found,u32 *,MAPEDIT_DAKUTEN_VARIANTS))==0){SetTextIndex(editor,oldIndex);return PlaySoundEffect(0x1001d);}
glyph=M2C_FIELD(M2C_FIELD(editor,u32 **,MAPEDIT_TEXT_LAYOUT)+found,u32 *,MAPEDIT_DAKUTEN_VARIANTS);
}else{return PlaySoundEffect(0x1001d);}
}else if(Mb_StringCompare((void*)glyph,&gGlyphHandakuten)==0){
found=FindTextIndex(editor);
if(found>=0){
SetTextIndex(editor,M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX)-1);
if(Mb_StringCompare((u32*)&gMapEditObjectList+M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX),(void*)M2C_FIELD(M2C_FIELD(editor,u32 **,MAPEDIT_TEXT_LAYOUT)+found,u32 *,MAPEDIT_HANDAKUTEN_VARIANTS))==0){SetTextIndex(editor,oldIndex);return PlaySoundEffect(0x1001d);}
glyph=M2C_FIELD(M2C_FIELD(editor,u32 **,MAPEDIT_TEXT_LAYOUT)+found,u32 *,MAPEDIT_HANDAKUTEN_VARIANTS);
}else{return PlaySoundEffect(0x1001d);}
}
if(M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX)>=16){
SetTextIndex(editor,oldIndex);PauseSpriteUpdate();
savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
dialog=CreateTextLayer(editor);RenderTextLayerMessage(dialog,2,0x2800,0x46000012);
M2C_FIELD(dialog,u32 *,0x58)|=0x1000;
gCur3DSpriteEngine=savedEngine;GotoSpriteAnimationLabel(editor,5);return PlaySoundEffect(0x1001d);
}
MI_CpuCopy32(&gMapEditObjectList,line,0x44);
line[M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX)]=0;
Mb_StringCopy(line+M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX),glyph);
width=0;glyphPtr=line;
if(*glyphPtr){do{if(!IsLeadByte(glyphPtr)&&width)width++;width+=MeasureStringWidth((s32*)glyphPtr);glyphPtr++;}while(*glyphPtr);}
if(width>64){
SetTextIndex(editor,oldIndex);PauseSpriteUpdate();
savedEngine=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
dialog=CreateTextLayer(editor);RenderTextLayerMessage(dialog,2,0x2800,0x46000013);
M2C_FIELD(dialog,u32 *,0x58)|=0x1000;
gCur3DSpriteEngine=savedEngine;GotoSpriteAnimationLabel(editor,5);return PlaySoundEffect(0x1001d);
}
MI_CpuCopy32(line,&gMapEditObjectList,0x44);
SetTextIndex(editor,M2C_FIELD(editor,s8 *,MAPEDIT_TEXT_INDEX)+1);
return PlaySoundEffect(0x1000d);
}

void MapEditorKeyboard_HandleGridInput(u8 *arg0);

/* Map editor glyph-keyboard callback: play the sound for a changed or chosen key. */
void MapEditorKeyboardPlaySelectSound(void);

/* Creates the sprite slots of the map editor's glyph keyboard: a 15x5 grid of
 * glyph keys (ids 0..74) followed by three groups of wider key cells (ids
 * 100..106), each tagged with the editor object.  Finally draws the 17-cell
 * text line that sits above the keyboard. */
void MapEditorInitGlyphKeyboard(void *editor);

/* Tear down the map editor's glyph keyboard: hide its sprite slots, clear the
 * 17-cell text line's sprite cell list and drop the focused slot. */
void MapEditorFreeGlyphKeyboard(void *editor);

/* Set up the map editor's entry-list screen: style the panel's text sprite, put
 * the 3D sprite engine on the shared screen layout, load the softkey CG, the
 * softkey_<region>.sc graphics named by the list's layout (looked up in
 * gSoftKeyLayouts), the softkey palette and tiles, the wallpaper, panel palettes
 * and the glyph pattern, then restore the engine that was current on entry. */
void MapEditorInitScreen(void *arg0);

/* Class-script action thunk: forward to deleting the main-screen wallpaper
 * sprites. */
void DeleteMainWallpaperSpritesEntry(void);

extern u16 **g3DSpriteEngineMain;
extern u16 **data_027e01d8;
extern u16 **gCur3DSpriteEngine;
/* Draw the map editor's entry list onto the main 3D sprite engine: a pulsing
 * highlight frame at the list's scroll position and then every object-name entry
 * of gMapEditObjectList as a centred tile row, eight pixels apart. */
void DrawMapEditList(MapEditList *list);

