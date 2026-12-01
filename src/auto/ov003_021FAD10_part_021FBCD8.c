/* Split from ov003_021FAD10.c; original range 0x021FBCD8–0x021FBCF8. */
#include "common.h"

typedef struct { u8 low : 4; u8 high : 4; } Ov003DrawNibble;
typedef struct { u8 low : 3; u8 high : 5; } Ov003DrawBits3;
typedef struct { u16 low : 13; u16 mode : 2; u16 high : 1; } Ov003DrawDisplay;
typedef struct { u32 low : 18; u32 frame : 8; u32 high : 6; } Ov003DrawFrame;

static inline u16 Ov003DrawItem(void *object, s32 index) {
    u8 page = (u8)M2C_FIELD(M2C_FIELD(object, void **, 0x5c), s32 *, 4);
    return M2C_FIELD((u8*)M2C_FIELD(object, void **, 0x44) + (page << 9) + index * 2, u16 *, 0x2e);
}

extern void **gCur3DSpriteEngine;
extern u16 data_ov003_0220feac[];
s32 GetSpriteAnimValue(void *);
s32 Modulo(s32,s32);
s32 Divide(s32,s32);
void Clear3DSpriteLayer(s32);
s32 RectsOverlap(s16,s16,s32,s32,s32,s32,s32,s32);
void ClearTileRect(void *,s32,s32);
u8 FindMapPick(void *,void *,u16);
void func_ov003_021fac2c(u16,u16,s16,s16,s32);
s32 Ov003_IsValueInRange2(s16,s32,s32);
void SetTextSpriteValue(void *,s16);
void DrawTextSprite(void *);
s32 GetMapListIconTile(u8,u16);
void AddSprite(u16,u8,u16,void *,s32);
s32 IsCampaignMapHeaderCategory(void);
s32 IsCampaignMapAvailable(u16);
s32 IsCampaignMapRecordValid(u16);
s32 IsCampaignMapRecordPlayable(u16);
s32 IsCampaignMapCleared(u16);
void *GetMapName(u16);
void DrawTextLineCore(s16,s16,s32,void *,s32,u8,u16);
extern u8 gSpriteDesc16x16[];
s32 GetListScrollY(void *);
void DrawScrollBarThumb(s16,s16,s16,u16,s32);
s16 CountMapPicks(void *,void *);
void Set3DSpriteSlideTargetAndStart(void *,s16,s16,s16,s16);
s32 GetUnitSpriteWidth(void *);
s32 GetUnitSpriteHeight(void *);
void SpriteCellListSetCellRect(void *,s32,s16,s16,u16,u16);
void func_ov003_021fad10(void *arg0,s32 arg1,s32 arg2);

/* Tile offset (0x10 tiles per icon) of the map-category icon of map-list entry
 * `entryIndex`: the category byte at +0x22C of the entry, mapped to its icon frame. */
u16 Ov003_GetMapCategoryIconTileOffset(void *entity, s32 entryIndex) {
    s32 GetMapKindIconFrameIndex(u8);
    return (u16) (GetMapKindIconFrameIndex(M2C_FIELD((M2C_FIELD(entity, s32 *, 0x44) + (entryIndex << 9)), u8 *, 0x22C)) * 0x10);
}
