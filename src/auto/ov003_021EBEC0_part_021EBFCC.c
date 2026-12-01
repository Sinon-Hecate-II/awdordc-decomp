/* Split from ov003_021EBEC0.c; original range 0x021EBFCC–0x021EC4E4. */
#include "common.h"
#include "waypoint_panel.h"
typedef struct { u32 x:9; u32 y:9; u32 rest:14; } SpritePosC57C;
#pragma opt_propagation off
static inline s32 ov003_entries_differ(s32 arg0) {
 s32 count; s32 entry; u8 i;
 i=0; count=M2C_FIELD(arg0,s8*,4)-1;
 for(;i<count;i++){entry=arg0+i*24; if(M2C_FIELD(entry,s32*,0x18)!=M2C_FIELD(entry,s32*,0x30))return 1;}
 return 0;
}

void RestoreWaypointOption(u8 *);
#pragma inline off
/* Cancel the selected panel action, restoring an option edit before returning to its player slot. */
void HandleWaypointPanelCancel(void *panel, u32 selection);

#pragma push
#pragma opt_propagation on
void ToggleWaypointPanelMode(void *p) {
 void PlaySoundEffect(u32); s32 IsLinkSessionActive(void); s32 Link_ReceivePacket(void*,s32); void Link_SendPacket(void*,s32);
 s32 IsSessionHost(void); s32 IsSessionGuest(void);
 void Show3DSprite(void*); void Hide3DSprite(void*); void Show3DSpriteSlide(s32); void Hide3DSpriteSlide(s32);
 s16 GetSpriteAnimValue(void*); void SetWaypointListLayout(void*,s32); s32 GetUnitSpriteHeight(void*); s32 GetUnitSpriteWidth(void*); s16 GetWaypointSlotX(u8); s32 SetTextById(s32,s32); s32 InRange(u8,s32,s32);
 u8 buf[36]; u32 mode; u8 flag,i,j; u32 n; s32 *entries,*entries2; s32 count; void *s,*unit,*dst; s32 y,x; u8 state;
 PlaySoundEffect(0x1000f);
 if(IsLinkSessionActive()){
  if(!Link_ReceivePacket(buf,0x24))return;
  mode=(u32)(M2C_FIELD(p,u8*,0x39)<<28)>>30;
  flag=mode==0;
  if(flag){
   if(M2C_FIELD(buf,s32*,24)){M2C_FIELD(buf,s32*,24)=0;M2C_FIELD(M2C_FIELD(p,void**,0x58),u8*,0x59)=1;Link_SendPacket(buf,0x24);return;}
   if(!IsSessionHost())return;
   M2C_FIELD(buf,s32*,24)=0;M2C_FIELD(M2C_FIELD(p,void**,0x58),u8*,0x59)=1;Link_SendPacket(buf,0x24);
   {void *self=p;M2C_FIELD(M2C_FIELD(self,void**,0),void(**)(void*),0x20)(self);}return;
  }
  flag=mode==1;if(!flag)return;
  if(!IsSessionHost())return;
  buf[8]=0;M2C_FIELD(buf,s32*,24)=0;M2C_FIELD(M2C_FIELD(p,void**,0x58),u8*,0x59)=1;Link_SendPacket(buf,0x24);return;
 }
 if(((u32)(M2C_FIELD(p,u8*,0x39)<<28)>>30)==1){
 {u8 v=M2C_FIELD(p,u8*,0x39)&~12;flag=((u32)(v<<28)>>30)==0;M2C_FIELD(p,u8*,0x39)=v;}
 if(flag && IsSessionGuest()){Show3DSprite(M2C_FIELD(p,void**,0x58));Show3DSpriteSlide(*M2C_FIELD(p,s32**,0x64));}
 entries=M2C_FIELD(p,s32**,0x64);count=M2C_FIELD(M2C_FIELD(p,void**,0x6c),s8*,4);n=count&255;
 if(!IsLinkSessionActive()){for(i=0;i<4;i++){if(i<n){Show3DSprite((void*)entries[i+2]);Show3DSprite((void*)entries[i+6]);}}}
 s=M2C_FIELD(p,void**,0x48);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=0;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
 s=M2C_FIELD(p,void**,0x50);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=256;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
 s=M2C_FIELD(p,void**,0x4c);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=192;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
 flag=((u32)(M2C_FIELD(p,u8*,0x39)<<28)>>30)==1;
 if(flag){
  if(IsSessionGuest()){Hide3DSprite(M2C_FIELD(p,void**,0x58));Hide3DSpriteSlide(*M2C_FIELD(p,s32**,0x64));}
  entries2=M2C_FIELD(p,s32**,0x64);for(j=0;j<4;j++){Hide3DSprite((void*)entries2[j+2]);Hide3DSprite((void*)entries2[j+6]);}
  s=M2C_FIELD(p,void**,0x48);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=-256;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
  s=M2C_FIELD(p,void**,0x50);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=0;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
  s=M2C_FIELD(p,void**,0x4c);M2C_FIELD(s,s16*,14)=GetSpriteAnimValue(s);M2C_FIELD(s,s16*,16)=94;M2C_FIELD(s,s16*,12)=12;M2C_FIELD(s,u16*,2)=M2C_FIELD(s,u16*,4);
 }
 SetWaypointListLayout(M2C_FIELD(p,void**,0x6c),0);
 unit=M2C_FIELD(M2C_FIELD(p,void**,0x6c),void**,0xe0);y=GetUnitSpriteHeight(unit);x=GetUnitSpriteWidth(unit);
 {s16 yy=M2C_FIELD(unit,s16*,0x36),xx=M2C_FIELD(unit,s16*,0x34);dst=M2C_FIELD(p,void**,0x58);M2C_FIELD(dst,s16*,0x34)=xx;M2C_FIELD(dst,s16*,0x36)=yy;}
 ((SpritePosC57C*)((u8*)dst+0x40))->x=x;((SpritePosC57C*)((u8*)dst+0x40))->y=y;
 M2C_FIELD(M2C_FIELD(p,void**,0x5c),s16*,0x34)=GetWaypointSlotX(M2C_FIELD(M2C_FIELD(p,void**,0x6c),u8*,7));
 if(!((u32)(M2C_FIELD(p,u8*,0x3a)<<31)>>31))return;
 state=M2C_FIELD(M2C_FIELD(M2C_FIELD(p,void**,0x6c),void**,0xe0),u16*,0x2e);
 if(InRange(state,0,3)){SetTextById(M2C_FIELD(p,s32*,0x54),0x47000011);return;}
 if(InRange(state,4,7)){SetTextById(M2C_FIELD(p,s32*,0x54),0x47000012);return;}
 if(InRange(state,8,20)){SetTextById(M2C_FIELD(p,s32*,0x54),0x47000011);return;}
 if(InRange(state,21,24)){SetTextById(M2C_FIELD(p,s32*,0x54),0x47000010);return;}
 if(state!=25)return;
 mode=(u32)(M2C_FIELD(p,u8*,0x39)<<28)>>30;flag=mode==0;
 if(flag){SetTextById(M2C_FIELD(p,s32*,0x54),0x47000016);return;}
 flag=mode==1;if(flag)SetTextById(M2C_FIELD(p,s32*,0x54),0x47000017);
} else {void *self=p;M2C_FIELD(M2C_FIELD(self,void**,0),void(**)(void*),0x20)(self);}
}
#pragma pop

/* Apply the option the player-option menu was editing to the selected waypoint
 * slot (and to the list's current option), unless the link rules reserve the
 * slot for another player, or the option itself is not a usable CO choice. */
void RestoreWaypointOption(u8 *list);

#pragma push
#pragma opt_propagation on
/* Applies a waypoint-input action to the option panel's waypoint list and, if
 * the selection changed, refreshes the option cursor, its info text and the
 * saved cursor position. */
void UpdateWaypointSelection(void *panel, s32 action);
#pragma pop
/* Toggle a waypoint slot's two-state variant byte (WAYPOINT_LIST_SLOT_VARIANTS
 * + slot) between 1 and 2; the slot draws its alternate option-cell tile when
 * the variant is 2. */
void ToggleWaypointSlotVariant(u8 *list, s32 slot);

s32 InRange(u8,s32,s32);
void StepCounter(s32,s32,s32);
s32 WaypointOptionsDiffer(void*);
#pragma inline on
#pragma opt_propagation on
/* Decrements counter entry `index` by one (wrapping or clamping to its min/max at
 * +0x1c/+0x20 when the wrap byte at +0x28 is set), then steps the sibling counter
 * -1 and recurses while the entry group keeps changing. */
void StepCounterDown(void *counters, s32 index, s32 force);
/* Applies the waypoint option panel action the player picked (direction group 0-3,
 * slot group 4-7, option group 8-20, group 21-24, or 25 = confirm): updates the
 * panel's selection and state, and plays the select or error sound. */
void ApplyWaypointMenuAction(void *arg0, u32 arg1);

/* Whether the waypoint panel may run `action`: every action is allowed without a
 * link session; in one, the groups 0-3, 8-20 and 25 are open to everyone, 21-24
 * only to the session host, and 4-7 to nobody. */
s32 CanUseWaypointAction(M2C_UNK panel,M2C_UNK action);

