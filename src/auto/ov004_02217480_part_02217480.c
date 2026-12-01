/* Split from ov004_02217480.c; original range 0x02217480–0x02217514. */
#include "common.h"
extern u32 gMapProgressRecords[];
typedef struct Flags175 { u32 low:3; u32 middle:23; u32 previous:3; u32 current:3; } Flags175;
extern u8 data_ov004_0223c678[], data_ov004_0223c63c[];
static inline void *Entry175(void *base, s32 i) { if(i<0)return 0; if(i>=64)return 0; return (u8 *)base+i*32; }
static inline u8 Flag175(void *p,u32 mask) { return (M2C_FIELD(p,u8 *,4)&mask)?1:0; }
static inline u8 Available175(void *p) { return Flag175(p,4)?0:1; }
static inline void *Child175(void *p) { void *q; s32 i; for(i=0;i<4;i++){q=M2C_FIELD((u8 *)p+i*4,void **,16);if(q && Available175(q))return q;}return 0; }
static inline void *Selected175(void *base) { void *q;u8 *cursor=base;s32 i;for(i=0;i<64;i++,cursor+=32){if(i<0)q=0;else if(i>=64)q=0;else q=cursor;if(Flag175(q,2))return q;}return 0; }

/* Start the map-progress reveal on the first map-grid entry whose progress
 * record has an unacknowledged rating change (its previous rank differs from its
 * current one): reset the phase and timer, remember that entry in the view and
 * aim at its position.  When no map changed, hand over to GotoSpriteAnimationLabel. */
void BeginMapRankReveal(void *state) {
void GotoSpriteAnimationLabel(void *, s32);
void *entry; s32 index, offset; void *base; s16 x,y;
index=0;
M2C_FIELD(state,u8 *,0x36)=0;
M2C_FIELD(state,u8 *,0x35)=0;
base=M2C_FIELD(state,void **,0x5c);
offset=0;
do {
if(index<0) entry=0; else if(index>=64) entry=0; else entry=base+offset;
{ const Flags175 *record = (const Flags175 *)&gMapProgressRecords[M2C_FIELD(entry,u8 *,7)];
if(record->previous!=record->current){
M2C_FIELD(state,u8 *,0x37)=index;
if(entry==0)return;
y=M2C_FIELD(entry,s16 *,2); x=M2C_FIELD(entry,s16 *,0);
M2C_FIELD(state,s16 *,0x48)=x;M2C_FIELD(state,s16 *,0x4a)=y;
return;
}
}
index++;offset+=32;
}while(index<64);
GotoSpriteAnimationLabel(state,1);
}

#pragma opt_strength_reduction off
void func_ov004_02217514(void *state);
#pragma opt_strength_reduction reset
void func_ov004_02217bb8(void *state);

/* Advances the zoom/pan interpolation one step and finalizes the transition. */
void func_ov004_02217e50(void *state);

/* Leave the map view: destroy the map menu, delete the unit sprites, and remove
 * the two frame callbacks that drive the map view's 3D rendering. */
void EndMapView(void);
