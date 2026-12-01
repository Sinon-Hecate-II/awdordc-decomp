/* Split from main_020E24C0.c; original range 0x020E24C0–0x020E2F9C. */
#include "common.h"
#include "gx.h"
typedef struct { u8 low:4; u8 high:4; } MenuNibble;
typedef struct { u32 x:9; u32 y:9; u32 layer:8; u32 rest:6; } MenuSpriteFlags;
extern M2C_UNK data_0212c6a8, gPlayerLabelVTable, gSpriteDesc64x32, data_0212c5c4;
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
static inline void MenuSpriteOrigin(void *p,u16 x,u16 y) { M2C_FIELD(p,MenuSpriteFlags*,0x40).x=x; M2C_FIELD(p,MenuSpriteFlags*,0x40).y=y; }
static inline void MenuSetFrame(void *p,u16 frame) { M2C_FIELD(p,u16*,0x3e)=frame; }
static inline void MenuSetResource(void *p,void *resource) { M2C_FIELD(p,void**,0x44)=resource; }

extern s32 gNameGraphicFiles[];
extern M2C_UNK sBmapDir, sTerrainMojiFile, sUnitMojiFile, sGroundUnitDir, sCgNameNarc, sTerrainNameFile, sUnitNameFile, sWeaponNameFile;

#pragma opt_propagation off
void func_020e24c0(s32 arg0) {
void *CreateSpriteObject(void*,s32); void *MemAlloc(s32);
void *CreateUnitSprite(s32); s32 InitUnitSprite(void*,s32,s32,u8,s32);
s32 Set3DSpriteSlideTargetAndStart(void*,s16,s16,s16,s32); s32 GetUnitSpriteWidth(void*); s32 GetUnitSpriteHeight(void*);
s32 SpriteCellListSetCellRect(void*,s32,s16,s16,s32,s32); s32 RefreshUnitSpriteCell(void*);
void *Create3DSprite(void*); void *CreateScrollingTextSprite(void*); s32 SetSpriteText(void*,void*); s32 Hide3DSprite(void*); void AcquireUsernameFont(void);
void *obj=CreateSpriteObject(&data_0212c6a8,arg0); void *saved; void *p; void *q;
if(!obj)return;
M2C_FIELD(obj,void**,0)=&gPlayerLabelVTable;
M2C_FIELD(obj,s32*,0x34)=2; M2C_FIELD(obj,s32*,0x38)=0;M2C_FIELD(obj,s32*,0x3c)=0;
M2C_FIELD(obj,u8*,0x40)=0;M2C_FIELD(obj,u8*,0x41)=0;M2C_FIELD(obj,u8*,0x42)=0;M2C_FIELD(obj,u8*,0x43)=4;M2C_FIELD(obj,u8*,0x44)=0;
M2C_FIELD(obj,u16*,0x46)=0x3a8;M2C_FIELD(obj,u16*,0x48)=0;M2C_FIELD(obj,u16*,0x4a)=0;M2C_FIELD(obj,u16*,0x4c)=0x708;
M2C_FIELD(obj,void**,0x50)=0;M2C_FIELD(obj,void**,0x54)=0;M2C_FIELD(obj,void**,0x58)=0;M2C_FIELD(obj,void**,0x5c)=0;M2C_FIELD(obj,void**,0x60)=0;M2C_FIELD(obj,void**,0x64)=0;
q=MemAlloc(18);
if(q){M2C_FIELD(q,u8*,0)=4;M2C_FIELD(q,u8*,1)=0;M2C_FIELD(q,u16*,2)=0;M2C_FIELD(q,u16*,4)=0;M2C_FIELD(q,u16*,6)=1;M2C_FIELD(q,u16*,8)=0;M2C_FIELD(q,u16*,10)=1;M2C_FIELD(q,u16*,12)=1;M2C_FIELD(q,u16*,14)=0;M2C_FIELD(q,u16*,16)=0;M2C_FIELD(q,u16*,2)=M2C_FIELD(q,u16*,4);}
M2C_FIELD(obj,void**,0x68)=q;
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;

{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,80)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,80),0,832,3,1);
p=M2C_FIELD(obj,void**,80);Set3DSpriteSlideTargetAndStart(p,192,160,192,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,80);M2C_FIELD(q,s16*,0x34)=192;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,80));
q=M2C_FIELD(obj,void**,80);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|((u32)((u16)(M2C_FIELD(q,MenuNibble*,0x59).low+2)<<24)>>6);M2C_FIELD(q,u8*,0x5a)=0;
}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,84)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,84),1,848,3,0);
p=M2C_FIELD(obj,void**,84);Set3DSpriteSlideTargetAndStart(p,192,160,192,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,84);M2C_FIELD(q,s16*,0x34)=192;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,84));
q=M2C_FIELD(obj,void**,84);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|((u32)((u16)(M2C_FIELD(q,MenuNibble*,0x59).low+2)<<24)>>6);M2C_FIELD(q,u8*,0x5a)=0;
}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,88)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,88),2,864,3,0);
p=M2C_FIELD(obj,void**,88);Set3DSpriteSlideTargetAndStart(p,224,160,224,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,88);M2C_FIELD(q,s16*,0x34)=224;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,88));

}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,92)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,92),42,880,3,0);
p=M2C_FIELD(obj,void**,92);Set3DSpriteSlideTargetAndStart(p,96,164,-159,164);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,92);M2C_FIELD(q,s16*,0x34)=-159;M2C_FIELD(q,s16*,0x36)=164;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,92));

}
M2C_FIELD(obj,void**,0x60)=Create3DSprite(obj);p=M2C_FIELD(obj,void**,0x60);
M2C_FIELD(p,s16*,0x34)=156;M2C_FIELD(p,s16*,0x36)=192;
M2C_FIELD(p,MenuSpriteFlags*,0x40).x=64;
M2C_FIELD(p,MenuSpriteFlags*,0x40).y=32;
Set3DSpriteSlideTargetAndStart(M2C_FIELD(obj,void**,0x60),156,160,156,192);
M2C_FIELD(M2C_FIELD(obj,void**,0x60),u16*,0x3c)=0;
q=M2C_FIELD(obj,void**,0x60);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|0x180000;
M2C_FIELD(M2C_FIELD(obj,void**,0x60),u16*,0x3e)=0x388;M2C_FIELD(M2C_FIELD(obj,void**,0x60),void**,0x44)=&gSpriteDesc64x32;
gCur3DSpriteEngine=g3DSpriteEngineSub;
p=CreateScrollingTextSprite(obj);M2C_FIELD(obj,void**,0x64)=p;M2C_FIELD(p,u16*,0x3e)=0x140;
q=M2C_FIELD(obj,void**,0x64);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|0x180000;
SetSpriteText(M2C_FIELD(obj,void**,0x64),&data_0212c5c4);Hide3DSprite(M2C_FIELD(obj,void**,0x64));
gCur3DSpriteEngine=saved;AcquireUsernameFont();
}
#pragma opt_propagation reset
void func_020e2a2c(s32 arg0) {
void *CreateSpriteObject(void*,s32); void *MemAlloc(s32);
void *CreateUnitSprite(s32); s32 InitUnitSprite(void*,s32,s32,u8,s32);
s32 Set3DSpriteSlideTargetAndStart(void*,s16,s16,s16,s32); s32 GetUnitSpriteWidth(void*); s32 GetUnitSpriteHeight(void*);
s32 SpriteCellListSetCellRect(void*,s32,s16,s16,s32,s32); s32 RefreshUnitSpriteCell(void*);
void *Create3DSprite(void*); void *CreateScrollingTextSprite(void*); s32 SetSpriteText(void*,void*); s32 Hide3DSprite(void*); void AcquireUsernameFont(void);
void *obj=CreateSpriteObject(&data_0212c6a8,arg0); void *p; void *q; void *saved;
if(!obj)return;
M2C_FIELD(obj,void**,0)=&gPlayerLabelVTable;
M2C_FIELD(obj,s32*,0x34)=2; M2C_FIELD(obj,s32*,0x38)=1;M2C_FIELD(obj,s32*,0x3c)=0;
M2C_FIELD(obj,u8*,0x40)=0;M2C_FIELD(obj,u8*,0x41)=0;M2C_FIELD(obj,u8*,0x42)=0;M2C_FIELD(obj,u8*,0x43)=4;M2C_FIELD(obj,u8*,0x44)=0;
M2C_FIELD(obj,u16*,0x46)=0x3a8;M2C_FIELD(obj,u16*,0x48)=0;M2C_FIELD(obj,u16*,0x4a)=0;M2C_FIELD(obj,u16*,0x4c)=0x708;
M2C_FIELD(obj,void**,0x50)=0;M2C_FIELD(obj,void**,0x54)=0;M2C_FIELD(obj,void**,0x58)=0;M2C_FIELD(obj,void**,0x5c)=0;M2C_FIELD(obj,void**,0x60)=0;M2C_FIELD(obj,void**,0x64)=0;
q=MemAlloc(18);
if(q){M2C_FIELD(q,u8*,0)=4;M2C_FIELD(q,u8*,1)=0;M2C_FIELD(q,u16*,2)=0;M2C_FIELD(q,u16*,4)=0;M2C_FIELD(q,u16*,6)=1;M2C_FIELD(q,u16*,8)=0;M2C_FIELD(q,u16*,10)=1;M2C_FIELD(q,u16*,12)=1;M2C_FIELD(q,u16*,14)=0;M2C_FIELD(q,u16*,16)=0;M2C_FIELD(q,u16*,2)=M2C_FIELD(q,u16*,4);}
M2C_FIELD(obj,void**,0x68)=q;
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;

{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,80)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,80),0,832,3,1);
p=M2C_FIELD(obj,void**,80);Set3DSpriteSlideTargetAndStart(p,192,160,192,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,80);M2C_FIELD(q,s16*,0x34)=192;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,80));
q=M2C_FIELD(obj,void**,80);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|((u32)((u16)(M2C_FIELD(q,MenuNibble*,0x59).low+2)<<24)>>6);M2C_FIELD(q,u8*,0x5a)=0;
}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,84)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,84),1,848,3,0);
p=M2C_FIELD(obj,void**,84);Set3DSpriteSlideTargetAndStart(p,192,160,192,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,84);M2C_FIELD(q,s16*,0x34)=192;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,84));
q=M2C_FIELD(obj,void**,84);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|((u32)((u16)(M2C_FIELD(q,MenuNibble*,0x59).low+2)<<24)>>6);M2C_FIELD(q,u8*,0x5a)=0;
}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,88)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,88),2,864,3,0);
p=M2C_FIELD(obj,void**,88);Set3DSpriteSlideTargetAndStart(p,224,160,224,192);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,88);M2C_FIELD(q,s16*,0x34)=224;M2C_FIELD(q,s16*,0x36)=192;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,88));

}
{void *p,*q; s16 y,x; s32 w,v;
M2C_FIELD(obj,void**,92)=CreateUnitSprite((s32)obj);
InitUnitSprite(M2C_FIELD(obj,void**,92),42,880,3,0);
p=M2C_FIELD(obj,void**,92);Set3DSpriteSlideTargetAndStart(p,96,164,-159,164);
if(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12))v=1;else v=0;
if(v&255){ y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);SpriteCellListSetCellRect(M2C_FIELD(p,void**,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));}
q=M2C_FIELD(obj,void**,92);M2C_FIELD(q,s16*,0x34)=-159;M2C_FIELD(q,s16*,0x36)=164;
RefreshUnitSpriteCell(M2C_FIELD(obj,void**,92));

}
p=Create3DSprite(obj);M2C_FIELD(obj,void**,0x60)=p;
{s16 x=156,y=192;M2C_FIELD(p,s16*,0x34)=x;M2C_FIELD(p,s16*,0x36)=y;}
M2C_FIELD(p,MenuSpriteFlags*,0x40).x=64;
M2C_FIELD(p,MenuSpriteFlags*,0x40).y=32;
Set3DSpriteSlideTargetAndStart(M2C_FIELD(obj,void**,0x60),156,160,156,192);
M2C_FIELD(M2C_FIELD(obj,void**,0x60),u16*,0x3c)=0;
q=M2C_FIELD(obj,void**,0x60);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|0x180000;
M2C_FIELD(M2C_FIELD(obj,void**,0x60),u16*,0x3e)=0x388;M2C_FIELD(M2C_FIELD(obj,void**,0x60),void**,0x44)=&gSpriteDesc64x32;
gCur3DSpriteEngine=g3DSpriteEngineSub;
p=CreateScrollingTextSprite(obj);M2C_FIELD(obj,void**,0x64)=p;M2C_FIELD(p,u16*,0x3e)=0x140;
q=M2C_FIELD(obj,void**,0x64);M2C_FIELD(q,u32*,0x40)=(M2C_FIELD(q,u32*,0x40)&~0x3fc0000)|0x180000;
SetSpriteText(M2C_FIELD(obj,void**,0x64),&data_0212c5c4);Hide3DSprite(M2C_FIELD(obj,void**,0x64));
gCur3DSpriteEngine=saved;AcquireUsernameFont();
}

/* Deleting destructor of a scene player label: restore the class vtable, free
 * the label's heap block, release the shared username font and free the object.
 * (PlayerLabel_Destroy is the non-deleting twin.) */
void *PlayerLabel_DestroyAndFree(void *label);

/* Non-deleting destructor of a scene player label: restore the class vtable,
 * free the label's heap block and release the shared username font. */
void *PlayerLabel_Destroy(void *label);

/* Point the file loader at the shogun (CO) info archive's directory,
 * "/info/syogun_info", before its localized NARC is opened. */
void SetShogunInfoFileDirectory(void);

/* Returns the name-graphic file (.cg) of the CO whose face id is `faceId`, or
 * NULL when no CO has that face. */
s32 GetNameFileForFace(s32 faceId);

/* Return the file name ("shogun_name.cl") of the CO (shogun) name graphic. */
M2C_UNK *GetShogunNameFileName(void);

/* Creates one menu text sprite for `owner` at (x, y), configures its tile and
 * style, clips and draws it, and stores it in *outSprite.  When `value` is not
 * -1 the sprite is also given that value to display. */
void CreateMenuTextSprite(void **outSprite, s32 x, s32 y, M2C_UNK kind, s32 resourceId, u8 style, s32 value, s32 owner, u8 secondLayer);

/* Returns the console's current menu language (a LANGUAGE_* value). */
u8 GetLanguage(void);

/* Set the game's language from `language`: only English, French and Spanish
 * ship with this version, so any other value keeps the default, English. */
void SetLanguage(s32 language);

/* Format `fileName` into the shared name buffer with the prefix of the console's
 * current language ("e_%s", "f_%s", ...), or the plain name while no language is
 * set.  Returns the buffer, or NULL for a null name. */
M2C_UNK *GetLocalizedFileName(s32 fileName);

/* Format the file name with the console's language prefix; while no language is
 * set yet (LANGUAGE_UNSET) the English prefix is used, then the old language is
 * restored. */
M2C_UNK *GetLocalizedFileNameDefault(s32 fileName);

/* Clear the name/character graphic buffer slots; the buffers themselves are
 * released by FreeNameGraphicFiles. */
void ClearNameGraphicFiles(void);

/* Reload the name/character graphics: the two standalone .cg files
   "ter_moji.cg" and "unit_moji.cg", then the terrain, unit and weapon name
   tables held in cg_name.narc. */
void LoadNameGraphicFiles(void);

/* Frees the five name/character graphics buffers loaded by LoadNameGraphicFiles
 * (the two standalone .cg files and the terrain, unit and weapon name tables)
 * and clears their slots. */
void FreeNameGraphicFiles(void);

/* The loaded buffer of the name-graphic file at index `file` (0..4, in the order
 * NAME_GRAPHIC_FILE_COUNT describes), or NULL when it is not loaded. */
s32 GetNameGraphicFile(s32 file);

/* Creates the game's main heap: hand the whole arena (its low to high bound,
 * 8-byte aligned) to CreateExpHeapInRange, store the resulting expanded heap in
 * gGameHeap and clear its allocation flags. */
void InitGameHeap(void);

/* Temporarily clear the interrupt master enable (REG_IME), read its value back
 * while cleared, restore the saved value and return the value read while
 * interrupts were disabled.  Called after resource loads/unloads and at the end
 * of boot init. */
u16 ClearAndRestoreInterrupts(void);

