/* Split from main_02097C50.c; original range 0x020985F0–0x0209871C. */
#include "common.h"
#include "ds3dsprite.h"

/* Offset scene panel `panelIndex` by a vertical cursor motion: motion variant 2
 * moves the panel's y offset to (offsetX, offsetY). */
void SetScenePanelCursorVertical(u32 panelIndex, M2C_UNK offsetX, M2C_UNK offsetY);

/* Move the scene panel's cursor horizontally: find the panel with the given id
 * and, when it exists, give it the horizontal motion variant and the x/y offset. */
void SetScenePanelCursorHorizontal(u32 panelId, M2C_UNK x, M2C_UNK y);

/* Hide the cursor of the scene panel with the given id: a panel with the hidden
 * motion variant is drawn without its bobbing cursor (UpdateScenePanel's motion
 * switch has no case for it). */
void HideMenuCursor(u32 cursorPanel);

/* Returns the tile row (5 or 6) at which the given character's face graphics
 * start in the 32-tile-wide face tile buffer. */
s32 GetFaceTileRow(u32 character);

/* Maps a unit index (0..32) to one of the four sound ids 0x10026..0x10029 used
   as that unit's voice/effect group. */
s32 func_02097e84(u32 unitIndex);

/* Returns the file path (as s32) of the character face texture for the given unit index, or 0 if that unit has no face. Indices map to /face/<name> strings: 0 null, 1 edo, 2 brown, 3 rin, 4 cat, 5 atory, 6 trak, 7 carlyle, 8 dita, 9 jig, 10 agat, 11 eriza, 12 mengel, 13 cole, 14 loot, 15 cat_nazo, 16 morit, 17 geral, 18 belie, 19 mayor, 20-24 sol_1..sol_5, 25-27 boy_1..boy_3, 28-30 man_1..man_3, 31-32 girl_1/girl_2, 33 system, 34 nazo. */
s32 GetFaceTexturePath(u32 unit);

/* Name of the face layout graphics file to load for a face layout type, or 0
 * for an unknown type.  The types are, in order: info.cg (0), select.cg (1),
 * btl_n.cg (2), btl_s.cg (3), btl_a.cg (4), talk_n.cg (5), talk_s.cg (6),
 * talk_a.cg (7), body_n.cg (8), body_s.cg (9), body_a.cg (10) and break.cg (11). */
s32 GetFaceLayoutFile(s32 layout);

/* Returns a filename string from one of the face/skin filename tables based on a transformed index and type. */
s32 GetFacePaletteFile(s32 index, s32 type);

/* Returns the pixel width of a face layout's texture (0 for an unknown
 * layout); the layout types are FACE_LAYOUT_*. */
s32 GetFaceLayoutWidth(s32 layout);

/* Returns the pixel height of a face layout's texture (0 for an unknown
 * layout); the layout types are FACE_LAYOUT_*. */
s32 GetFaceLayoutHeight(s32 layout);

/* Size in bytes of the graphics for face layout `layout` (0 for an unknown
 * layout): its texture's width times its height, plus one extra row of width for
 * the select layout (FACE_LAYOUT_SELECT). */
s32 GetFaceLayoutSize(s32 layout);

/* Load the graphics file for a face in the given layout into `dst`: look up the
 * character's face directory and the layout's file, and when the character has a
 * face, load that file decompressed into the destination. */
void LoadFaceTexture(s32 faceId, s32 layout, s32 dst);

#pragma opt_strength_reduction off
void CopyFaceTiles(s32 src,s32 dst,u32 w,u32 h,u8 half){
void MI_CpuCopy32(s32,s32,u32);
s32 y0,col0,tile0,row0,width0,height0,x0;
s32 tile1,width1,height1,y1,x1,row1;
if(w<=1){MI_CpuCopy32(src,dst,(half?32:64)*(w*h));return;}
if(half){
height0=(u16)(h*8);
y0=0;if(height0<=0)return;
width0=(u16)(w*4);row0=0;
do{
x0=0;if(width0>0){tile0=(y0>>3)*w;col0=0;do{
*(u32 *)(dst+x0+row0)=*(u32 *)(src+((col0+tile0)<<5)+(x0&3)+((y0&7)<<2));
col0++;x0+=4;}while(x0<width0);}
y0++;row0+=width0;
}while(y0<height0);
}else{
height1=(u16)(h*8);
y1=0;if(height1<=0)return;
width1=(u16)(w*8);row1=0;
do{
x1=0;if(width1>0){tile1=(y1>>3)*w;do{
*(u32 *)(dst+x1+row1)=*(u32 *)(src+((tile1+(x1>>3))<<6)+(x1&7)+((y1&7)<<3));
x1+=4;}while(x1<width1);}
y1++;row1+=width1;
}while(y1<height1);
}
}
/* Loads a character's compressed face graphics and copies the tiles into the
 * destination buffer as 2x2 blocks (plain face) or 1x4 blocks (the other layout
 * types).  Returns the loaded size in bytes, or 0 when the character has no face. */
s32 LoadFaceGraphics(s32 character, s32 type, s32 dst);
/* Fills a tile-map rectangle for the given layout index, optionally mirroring it. */
void FillFaceTileMap(u32 layout, s32 col, s32 row, s32 vramBase, u16 startTile, u16 palette, u8 mirror);

/* Applies the selected face palette effects in place to `palette`: `effects` holds
 * FACE_EFFECT_* bits (dim levels, sepia, grayscale) and `length` is the palette's
 * size in bytes. */
void ApplyPaletteEffects(u16 *palette, u32 effects, s32 length);

/* Loads a character's face palette file for the given layout, applies the
 * FACE_EFFECT_* tints, and queues the 512-byte palette for upload into an
 * extended palette slot at `paletteOffset` pages within it. */
void LoadFacePalette(s32 faceId,s32 layout,s32 paletteSlot,s32 paletteOffset,u8 effects);

/* Loads a character's face palette file for the given layout, applies the
 * FACE_EFFECT_* tints, and queues the 512-byte palette for upload into OBJ
 * extended palette page `palettePage`. */
void LoadFacePaletteAt(s32 faceId, s32 layout, s32 palettePage, s32 effects);

/* Load a character's face palette file for the given layout straight into the
 * destination address. */
void LoadFacePaletteToAddress(s32 faceId, s32 layout, s32 dst);

/* Load a character's face texture into the current 3D sprite engine's texture
 * area at byte offset `textureOffset`, and queue its palette for upload into OBJ
 * extended palette page `palettePage` with no tints. */
void LoadFaceTextureAndPaletteAt(s32 faceId, s32 layout, s32 textureOffset, s32 palettePage);

