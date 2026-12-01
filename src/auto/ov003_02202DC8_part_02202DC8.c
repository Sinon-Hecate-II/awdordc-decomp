/* Split from ov003_02202DC8.c; original range 0x02202DC8–0x02202E94. */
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
void Ov003_IncreaseSelectedEntry(void *arg0, s32 arg1) {
 s32 value,limit;
#define F(o,t) (*(t *)((char *)arg0+(o)+arg1*24))  /* field at byte offset o of the row */
 ((Ov003MenuEntry *)((char *)arg0+12))[arg1].value+=M2C_FIELD((unsigned)arg0+arg1*24,s32 *,24);
 if(F(28,u8)){                                    /* row->wrap */
 if(F(12,s32)>F(16,s32)) { Ov003MenuRow *p=(Ov003MenuRow *)((char *)arg0+arg1*24); do { p->value-=p->maximum-p->minimum+1; } while(p->value>p->maximum); }
 if(F(12,s32)<F(20,s32)) { Ov003MenuRow *q=(Ov003MenuRow *)((char *)arg0+arg1*24); do { q->value+=q->maximum-q->minimum+1; } while(q->value<q->minimum); }
 }else{limit=F(16,s32);value=F(12,s32);if(value<=limit){limit=F(20,s32);if(value>=limit)limit=value;}F(12,s32)=limit;}
 #undef F
}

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
void Ov003_RefreshSelectedEntry(void *scene,u32 entryIndex);
#pragma opt_common_subs on
/* One D-pad press on the selected setup-menu row: subtract the row's step from its
   value, then wrap between min/max if the row wraps, else clamp. */
void Ov003_DecreaseSelectedEntry(void *menu, s32 row);
#pragma opt_common_subs off
/* True when a setup menu's entry was clicked this frame: SETUP_MENU_CLICKED is
 * the clicked entry, or -1 when none was clicked. */
u8 SetupMenuHasClickedEntry(void *menu);

/* The setup menu entry that reported a click this frame, or -1 for none. */
s8 GetSetupMenuClickedEntry(void *menu);

/* Whether the setup menu has an entry showing its pressed frame (its
 * SETUP_MENU_PRESSED entry index is not "none"). */
u8 SetupMenuHasPressedEntry(void *menu);

/* The setup menu entry showing its pressed frame this frame (SETUP_MENU_PRESSED),
 * or -1 for none. */
s8 GetSetupMenuPressedEntry(void *menu);

