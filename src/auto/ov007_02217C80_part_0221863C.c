/* Split from ov007_02217C80.c; original range 0x0221863C–0x02218A60. */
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
void MapEditor_ApplyPaletteSelection(void *editor);

#pragma opt_propagation off
void MapEditor_RebuildPaletteLists(void *arg0) {
    s8 *MapEditor_GetPaletteEntries(u8);
    M2C_UNK MapEditor_GetPaletteOwner(M2C_UNK, s32, u8);
    s32 MapEditor_GetPageOwnerColorCount(void *);
    void *MemAlloc(s32);
    M2C_UNK MemFree(void *);
    M2C_UNK AddSpriteCell(M2C_UNK, s16, s16, s32, s32, s32, s32);
    void *HeapAllocBlock(s32);
    void MI_CpuFill8(void *, s32, s32);
    void MI_CpuCopy32(void *, void *, s32);
    void CopyToObjPaletteShadow(M2C_UNK, s32, M2C_UNK);
    M2C_UNK HeapFreeBlock(s32);
    s32 GetTerrainTileBase(s32);
    void *GetTerrainTileData(s32);
    void *GetTerrainPalette(s32, s32);
    s32 GetUnitStatusTileBase(s32);
    void *GetUnitIconTiles(s32, s32);
    void *GetArmyPalette(s32);
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern void **gCurrentMap;

    void *r4;
    MenuList007 *node0;
    MenuList007 *node1;
    u8 mode;
    void *savedEngine;

    r4 = M2C_FIELD(arg0, void **, 0x58);
    if (r4 != NULL) {
        HeapFreeBlock(M2C_FIELD(r4, s32 *, 0x14));
        MemFree(r4);
        M2C_FIELD(arg0, void **, 0x58) = NULL;
    }
    r4 = M2C_FIELD(arg0, void **, 0x5C);
    if (r4 != NULL) {
        HeapFreeBlock(M2C_FIELD(r4, s32 *, 0x14));
        MemFree(r4);
    }
    M2C_FIELD(arg0, void **, 0x5C) = NULL;

    node0 = MemAlloc(0x24);
    if(node0) InitMenuList007(node0,64);
    M2C_FIELD(arg0, void **, 0x58) = node0;

    node1 = MemAlloc(0x24);
    if(node1) InitMenuList007(node1,MapEditor_GetPageOwnerColorCount(arg0));
    M2C_FIELD(arg0, void **, 0x5C) = node1;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;


    {
    s32 tile=0x3dc;
    s8 *table;
    s32 offset, i, selected;
    table = MapEditor_GetPaletteEntries(M2C_FIELD(arg0,u8 *,0x37));
    i=0;
    switch(M2C_FIELD(arg0,u8 *,0x37)) {
    case 0:
        if(table[0]>=0) {
        offset=0x7b80;
        do {
            s32 id=MapEditor_GetPaletteOwner(M2C_FIELD(arg0,u8 *,0x37),i,M2C_FIELD((u8 *)arg0+M2C_FIELD(arg0,u8 *,0x37),u8 *,0x38));
            s32 v0=GetTerrainTileBase(table[0]);
            void *v1=GetTerrainTileData(table[0]);
            void *v2=GetTerrainPalette(table[0],id);
            MI_CpuCopy32(v1,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x1c)+offset,0x100);
            MI_CpuCopy32((void *)v0,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x1c)+(tile+8)*32,0x200);
            offset+=0x300; tile+=0x18;
            CopyToObjPaletteShadow((s32)v2,((u8)table[3]+0x16)*32,0x20);
            AddSpriteCell((s32)M2C_FIELD(arg0,void **,0x58),(s16)((u8)table[1]*36+2),(s16)((u8)table[2]*32+8),36,32,(u16)i,14);
        table+=5;i++;
        } while(table[0]>=0);
        }
        break;
    case 1: {
        s32 v0;
        void *v1;
        u8 variant;
        s32 j=i;
        if(table[0]>=0) {
        offset=0x7b80;
        do {
            i=MapEditor_GetPaletteOwner(M2C_FIELD(arg0,u8 *,0x37),j,M2C_FIELD((u8 *)arg0+M2C_FIELD(arg0,u8 *,0x37),u8 *,0x38));
            variant=M2C_FIELD((u8 *)*gCurrentMap+i*140+0x6000,u8 *,0x7cd);
            v0=GetUnitStatusTileBase(table[0]);
            v1=GetUnitIconTiles(table[0],variant);
            MI_CpuCopy32(v1,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x1c)+offset,0x80);
            MI_CpuCopy32((void *)v0,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x1c)+(tile+4)*32,0x100);
            offset+=0x180; tile+=12;
            AddSpriteCell((s32)M2C_FIELD(arg0,void **,0x58),(s16)((u8)table[1]*36+2),(s16)((u8)table[2]*32+8),36,32,(u16)j,14);
        table+=5;j++;
        } while(table[0]>=0);
        }
        CopyToObjPaletteShadow((s32)GetArmyPalette(i),0x2c0,32);
        break;
    }
    }
    i=0;
    if(MapEditor_GetPageOwnerColorCount(arg0)>0) {
        offset=8;
        do {
        AddSpriteCell((s32)M2C_FIELD(arg0,void **,0x5c),(s16)offset,140,16,16,(u16)i,14);
        i++;offset+=24;
        } while(i<MapEditor_GetPageOwnerColorCount(arg0));
    }
    }
    gCur3DSpriteEngine=savedEngine;
}
#pragma opt_propagation reset
/* Free the palette panel's two list objects (each frees its heap buffer first)
 * and re-apply the map's weather effects behind the closed panel. */
void MapEditor_FreePaletteLists(void *panel);
