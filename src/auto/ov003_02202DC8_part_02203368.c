/* Split from ov003_02202DC8.c; original range 0x02203368–0x02203710. */
#include "common.h"
static inline void SetVisible3368(u8 flag,void *p) { M2C_FIELD(p,u8 *,0x59)=flag?0:1; }
typedef struct { u8 pad[0x34]; s16 x,y; u8 pad38[8]; u32 width:9; u32 height:9; u32 flags:14; } SpriteFields3368;

/* One row of the setup menu's value table: the table starts 12 bytes into the
   menu context, each row is 0x18 bytes, and a D-pad press adds the row's step. */
typedef struct {
    s32 value;   /* current value */
    s32 maximum; /* clamp/wrap upper bound */
    s32 minimum; /* clamp/wrap lower bound */
    s32 step;    /* amount one press adds */
    u8  wrap;    /* wrap around at the ends instead of clamping */
    u8  pad[7];
} Ov003MenuEntry; /* size 0x18 */

/* The same row seen from the menu context: the value table starts 12 bytes in,
   so value/maximum/minimum/step/wrap sit at +0x0C/+0x10/+0x14/+0x18/+0x1C. */
typedef struct {
    s32 pad[3];
    s32 value;
    s32 maximum;
    s32 minimum;
    s32 step;
    u8  wrap;
} Ov003MenuRow;

/* One D-pad press on the selected setup-menu row: add the row's step to its
   value, then wrap between min/max if the row wraps, else clamp. */
void Ov003_IncreaseSelectedEntry(void *arg0, s32 arg1);

#pragma opt_common_subs off
u8 func_ov003_02202e94(s32 arg0, s32 arg1);
#pragma scheduling off
void func_ov003_02202ec0(void *arg0, u32 arg1);
#pragma scheduling reset
void func_ov003_02203280(void *arg0);

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Applies a setup-menu entry change on the battle-setup scene `scene`: selects
 * entry `entryIndex` in the scene's setup menu, and when the shown entry changed
 * resizes its panel sprite to the entry sprite and rewrites the entry's value
 * text, then hides the option-description panel. */
void Ov003_RefreshSelectedEntry(void *scene,u32 entryIndex) {
 s32 Divide(u8, M2C_UNK);
 s32 Modulo(u8, M2C_UNK);
 M2C_UNK SetTileRectPalette(s32, M2C_UNK, M2C_UNK, M2C_UNK);
 M2C_UNK SetTextById(s32, s32);
 M2C_UNK PlaySoundEffect(s32);
 s32 GetUnitSpriteWidth(void *);
 s32 GetUnitSpriteHeight(void *);
 s32 Ov003_GetEntryValueTextId(u8, u8);
 M2C_UNK Ov003_SelectSetupMenuEntry(void *,u32);
 extern void *gCur3DSpriteEngine;
 void *self = scene;
 u8 oldEntry;
 s32 entryHeight;
 s32 entryWidth;
 void *entry;
 void *panelSprite;
 void *menu;
 u8 entryId;
 s32 entryValue;
 s32 stateIsOne;
 s32 panelFlag;
 s32 panelFlag2;
 u16 entryId2;
 s32 tileX;
oldEntry = (u8) M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x44), void **, SETUP_MENU_CURRENT), u16 *, 0x2E);
Ov003_SelectSetupMenuEntry(M2C_FIELD(self,void **,0x44),entryIndex);
if (oldEntry != (u8) M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x44), void **, SETUP_MENU_CURRENT), u16 *, 0x2E)) {
PlaySoundEffect(0x10019);
entry = M2C_FIELD(M2C_FIELD(self, void **, 0x44), void **, SETUP_MENU_CURRENT);
entryHeight = GetUnitSpriteHeight(entry);
entryWidth=GetUnitSpriteWidth(entry);
panelSprite=M2C_FIELD(self,void **,0x4c);
{
s16 y=M2C_FIELD(entry,s16 *,0x36);s16 x=M2C_FIELD(entry,s16 *,0x34);
((SpriteFields3368 *)panelSprite)->x=x;((SpriteFields3368 *)panelSprite)->y=y;
((SpriteFields3368 *)panelSprite)->width=entryWidth;
((SpriteFields3368 *)panelSprite)->height=entryHeight;
}
if (((u32)(M2C_FIELD(self, u8 *, 0x3A) << 0x1A) >> 0x1A) == 1) {
stateIsOne = 1;
} else {
stateIsOne = 0;
}
if (!(stateIsOne & 0xFF)) {
menu = M2C_FIELD(self, void **, 0x44);
entryId = (u8) M2C_FIELD(M2C_FIELD(menu, void **, SETUP_MENU_CURRENT), u16 *, 0x2E);
entryValue = M2C_FIELD((((u8) entryId * 0x18) + (s32) menu), s32 *, 0xC);
switch (entryId) {
default: break;
case 0: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x47000000); break;
case 1: SetTextById(M2C_FIELD(self, s32 *, 0x58), Ov003_GetEntryValueTextId(entryId, (u8) entryValue)); break;
case 2: SetTextById(M2C_FIELD(self, s32 *, 0x58), Ov003_GetEntryValueTextId(entryId, (u8) entryValue)); break;
case 3: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x4700000B); break;
case 4: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x47000014); break;
case 5: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x4700000A); break;
case 6: SetTextById(M2C_FIELD(self, s32 *, 0x58), Ov003_GetEntryValueTextId(entryId, (u8) entryValue)); break;
case 7: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x47000015); break;
case 8: SetTextById(M2C_FIELD(self, s32 *, 0x58), 0x47000018); break;
}
}
}
panelFlag = 0;
M2C_FIELD(self, u8 *, 0x39) = 0U;
if (M2C_FIELD(self,u8 *,0x39) == 1) panelFlag = 1;
if (panelFlag & 0xff) M2C_FIELD(M2C_FIELD(self, void **, 0x4c), s8 *, MENU_SPRITE_BASE) = 0;
else M2C_FIELD(M2C_FIELD(self, void **, 0x4c), s8 *, MENU_SPRITE_BASE) = 1;
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C), 0x20, 0x20, 0);
if (M2C_FIELD(self, u8 *, 0x39) == 1) panelFlag2 = 1; else panelFlag2 = 0;
if (panelFlag2 & 0xFF) {
entryId2 = (u8) M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x44), void **, SETUP_MENU_CURRENT), u16 *, 0x2E);
tileX = Modulo(entryId2, 4);
entryValue=Divide(entryId2,4);
tileX=tileX*8+0x60;
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x2c)+((u32)((entryValue*0x120+tileX)<<16)>>15),8,8,1);
}
M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 8);
}
#pragma opt_common_subs on
/* One D-pad press on the selected setup-menu row: subtract the row's step from its
   value, then wrap between min/max if the row wraps, else clamp. */
void Ov003_DecreaseSelectedEntry(void *menu, s32 row) {
 s32 value,limit;
#define F(o,t) (*(t *)((char *)menu+(o)+row*24))  /* field at byte offset o of the row */
 ((Ov003MenuEntry *)((char *)menu+12))[row].value-=M2C_FIELD((unsigned)menu+row*24,s32 *,24);
 if(F(28,u8)){                                    /* row->wrap */
 if(F(12,s32)>F(16,s32)) { Ov003MenuRow *p=(Ov003MenuRow *)((char *)menu+row*24); do { p->value-=p->maximum-p->minimum+1; } while(p->value>p->maximum); }
 if(F(12,s32)<F(20,s32)) { Ov003MenuRow *q=(Ov003MenuRow *)((char *)menu+row*24); do { q->value+=q->maximum-q->minimum+1; } while(q->value<q->minimum); }
 }else{limit=F(16,s32);value=F(12,s32);if(value<=limit){limit=F(20,s32);if(value>=limit)limit=value;}F(12,s32)=limit;}
 #undef F
}
#pragma opt_common_subs off
/* True when a setup menu's entry was clicked this frame: SETUP_MENU_CLICKED is
 * the clicked entry, or -1 when none was clicked. */
u8 SetupMenuHasClickedEntry(void *menu) {
    u8 clicked;

    if (M2C_FIELD(menu, s8 *, SETUP_MENU_CLICKED) != -1) {
        clicked = 1;
    } else {
        clicked = 0;
    }
    return clicked;
}

/* The setup menu entry that reported a click this frame, or -1 for none. */
s8 GetSetupMenuClickedEntry(void *menu) {
    return M2C_FIELD(menu, s8 *, SETUP_MENU_CLICKED);
}

/* Whether the setup menu has an entry showing its pressed frame (its
 * SETUP_MENU_PRESSED entry index is not "none"). */
u8 SetupMenuHasPressedEntry(void *menu) {
    u8 hasPressed;

    if (M2C_FIELD(menu, s8 *, SETUP_MENU_PRESSED) != -1) {
        hasPressed = 1;
    } else {
        hasPressed = 0;
    }
    return hasPressed;
}

/* The setup menu entry showing its pressed frame this frame (SETUP_MENU_PRESSED),
 * or -1 for none. */
s8 GetSetupMenuPressedEntry(void *menu) {
    return M2C_FIELD(menu, s8 *, SETUP_MENU_PRESSED);
}

