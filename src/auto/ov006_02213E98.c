/* 2 functions from 0x02213E98 to 0x022144AC (ov006), found by ds-decomp. */
#include "common.h"
#define OV006_MENU_FRAME_HELPERS_LOCAL
#include "ov006_menu_sprite.h"
static inline void SetMenuFrame_02213e98(MenuSprite_02213e98 *s,u16 frame) {
 s->frame=(u16)frame;s->timer=0;
}
static inline u16 MenuBase_02213e98(MenuSprite_02213e98 *s){return s->base;}
static inline u16 MenuFrame_02213e98(MenuSprite_02213e98 *s){return s->frame;}
static inline u8 IsMenuDisabled_02213e98(MenuSprite_02213e98 *s) {
 return MenuBase_02213e98(s)+2!=MenuFrame_02213e98(s);
}
static inline void EnableMenuSprite_02213e98(MenuSprite_02213e98 *s) {
 u16 frame=MenuBase_02213e98(s);if(!IsMenuDisabled_02213e98(s))SetMenuFrame_02213e98(s,frame);
}
static inline void DisableMenuSprite_02213e98(MenuSprite_02213e98 *s) {
 u16 frame=s->base+2;
 if(IsMenuDisabled_02213e98(s))SetMenuFrame_02213e98(s,frame);
}

void Hide3DSpriteSlide(void *);
u32 GetBattleSlotType(s16);
/* Updates menu state and sprite frames based on selection */
void Ov006_BattleSaveScreen_HideMenu(void *arg0) {
 void *p = M2C_FIELD(arg0, void **, 0x48);
 MenuSprite_02213e98 **sprites;
 M2C_FIELD(p, s16 *, 14) = 0;
 M2C_FIELD(p, s16 *, 16) = -255;
 M2C_FIELD(p, s16 *, 12) = 12;
 M2C_FIELD(p, u16 *, 2) = M2C_FIELD(p, u16 *, 4);
 sprites = M2C_FIELD(arg0, void **, 0x3c);
 Hide3DSpriteSlide(sprites[0]);
 SetMenuFrame_02213e98(sprites[1], (u16)(sprites[1]->base + 2));
 SetMenuFrame_02213e98(sprites[2], (u16)(sprites[2]->base + 2));
 Hide3DSpriteSlide(sprites[3]);
 Hide3DSpriteSlide(sprites[4]);
 Hide3DSpriteSlide(sprites[5]);
 switch (GetBattleSlotType(M2C_FIELD(M2C_FIELD(arg0, void **, 0x4c), s16 *, 8))) {
 case 0:
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[3];
  u32 frame = s->base;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (!disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[4];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[5];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 break;
 case 1:
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[3];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[4];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[5];
  u32 frame = s->base;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (!disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 break;
 case 2:
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[3];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[4];
  u32 frame = s->base;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (!disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[5];
  u32 frame = s->base;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (!disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 break;
 case 3:
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[3];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[4];
  u32 frame = s->base + 2;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 {
  MenuSprite_02213e98 *s = ((MenuSprite_02213e98 **)M2C_FIELD(arg0, void **, 0x3c))[5];
  u32 frame = s->base;
  u8 disabled = (s->base + 2 != (u16)s->frame);
  if (!disabled) {
   s->frame = (u16)frame;
   s->timer = 0;
  }
 }
 break;
 }
}

/* Map-code screen entry: load the selected battle slot's map code into the
 * shared code string (clearing it when the slot has none), detach the screen
 * callback, hide the six slot-list sprites and build the code-entry panel. */
void OpenMapCodeEntryScreen(void *screen) {
 u64 GetBattleSlotMapCode(void);
 extern char gMapCodeString[];
 u64 code;
 void *sprites;
 GetBattleSlotSummary(M2C_FIELD(M2C_FIELD(screen, void **, 0x4c), s16 *, 8));
 code = GetBattleSlotMapCode();
 if (code) FormatMapCodeString(gMapCodeString, (u32)code, (u32)(code >> 32));
 else MI_CpuFill8(gMapCodeString, 0, 13);
 Set3DSpriteDrawCallback(screen, 0);
 sprites = M2C_FIELD(screen, void **, 0x3c);
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 0));
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 4));
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 8));
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 12));
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 16));
 Hide3DSprite(M2C_FIELD(sprites, s32 *, 20));
 CreateMapCodeEntryPanel(gMapCodeString, screen);
}
