/* Split from ov003_021FBCF8.c; original range 0x021FC26C–0x021FCA84. */
#include "common.h"
#include "panel.h"
#include "sound.h"
#include "list_widget.h"
typedef struct PanelFlagByte { unsigned char low:3; unsigned char mode:3; unsigned char pending:1; unsigned char high:1; } PanelFlagByte;
static inline void PanelDispatch(void *p, int slot) { ((void (**)(void *))*(void **)p)[slot](p); }

static inline u8 PanelModeIs(void *p, u32 mode) {
    return ((u32)(M2C_FIELD(p,u8 *,0x3b)<<28)>>28)==mode;
}

static inline s32 PanelCategory(u32 kind) {
    switch(kind) {
    case 28: return 7;
    case 6: return 1;
    case 22: case 23: return 3;
    case 12: return 5;
    case 5: case 7: return 0;
    case 24: return 2;
    case 8: return 6;
    case 14: return 9;
    case 15: return 10;
    case 16: return 11;
    case 17: return 12;
    default: return 4;
    }
}

/* Map-list scroll input: scroll the panel's list widget by `delta` and, when the
 * list's first-visible index actually moves, refresh the map preview and play the
 * scroll sound. */
void Ov003_ScrollMapList(void *panel, s32 delta, s32 force);

void func_ov003_021fbd48(void *arg0, s32 arg1);
#pragma opt_strength_reduction off
void func_ov003_021fc26c(void *arg0) {
 s32 CountMapPicks(void *,void *);
 void SetMenuPanelState(void *,u32);
 M2C_UNK PlaySoundEffect(s32);
 u32 GetMapCategory(void);
 M2C_UNK Ov003_RefreshMapPreview(void *,s32);
 void Ov003_SetMapConfirmEnabled(void);
 void SetCurrentMapId(u16);
 void EnableMapConfirm(void);
 void RestoreMapPickLists(void *);
 s32 Ov003_IsLinkSessionHost(void);
 void *GetMapRecord(u16);
 void MapSettings_Apply(void *);
 void Ov003_AcknowledgeMapSelection(void *);
 void Ov003_CloseMapPanel(void *);
 u8 value;
 s32 category;
 u16 selected;
 void *sprite;
 s32 index;
 s32 row;
 if(PanelModeIs(arg0,4)) {
  if(!CountMapPicks((u8 *)M2C_FIELD(arg0,void **,0x44)+4,(u8 *)M2C_FIELD(arg0,void **,0x44)+8) &&
     !CountMapPicks((u8 *)M2C_FIELD(arg0,void **,0x44)+4,(u8 *)M2C_FIELD(arg0,void **,0x44)+0x12)) {
   PlaySoundEffect(0x1001d);
   SetMenuPanelState(arg0,6);
   return;
  }
 }
 value=(u8)(s16)M2C_FIELD(M2C_FIELD(arg0,void **,0x4c),s32 *,0x14);
 switch(GetMapCategory()) {
 case 28: category=7;break;
 case 6: category=1;break;
 case 22:case 23:category=3;break;
 case 12:category=5;break;
 case 5:case 7:category=0;break;
 case 24:category=2;break;
 case 8:category=6;break;
 case 14:category=9;break;
 case 15:category=10;break;
 case 16:category=11;break;
 case 17:category=12;break;
 default:category=4;break;
}
 category=(s32)M2C_FIELD(arg0,void **,0x48)+category*12;
 M2C_FIELD(category+(u8)M2C_FIELD(M2C_FIELD(arg0,void **,0x5c),s32 *,4),u8 *,0xa9)=value;
 value=(u8)M2C_FIELD(M2C_FIELD(arg0,void **,0x4c),s16 *,0xc);
 switch(GetMapCategory()) {
 case 28: category=7;break;
 case 6: category=1;break;
 case 22:case 23:category=3;break;
 case 12:category=5;break;
 case 5:case 7:category=0;break;
 case 24:category=2;break;
 case 8:category=6;break;
 case 14:category=9;break;
 case 15:category=10;break;
 case 16:category=11;break;
 case 17:category=12;break;
 default:category=4;break;
}
 category=(s32)M2C_FIELD(arg0,void **,0x48)+category*12;
 M2C_FIELD(category+(u8)M2C_FIELD(M2C_FIELD(arg0,void **,0x5c),s32 *,4),u8 *,0xd)=value;
 value=(u8)M2C_FIELD(M2C_FIELD(arg0,void **,0x5c),s32 *,4);
 switch(GetMapCategory()) {
 case 28: category=7;break;
 case 6: category=1;break;
 case 22:case 23:category=3;break;
 case 12:category=5;break;
 case 5:case 7:category=0;break;
 case 24:category=2;break;
 case 8:category=6;break;
 case 14:category=9;break;
 case 15:category=10;break;
 case 16:category=11;break;
 case 17:category=12;break;
 default:category=4;break;
}
 M2C_FIELD(M2C_FIELD(arg0,void **,0x48),u8 *,category)=value;
 Ov003_RefreshMapPreview(arg0,1);
 if(PanelModeIs(arg0,0)||PanelModeIs(arg0,2)||PanelModeIs(arg0,3)||PanelModeIs(arg0,4)||PanelModeIs(arg0,6)||PanelModeIs(arg0,7)||PanelModeIs(arg0,8)) {
  index=(s16)M2C_FIELD(M2C_FIELD(arg0,void **,0x4c),s32 *,0x14);
  row=M2C_FIELD(M2C_FIELD(arg0,void **,0x5c),s32 *,4);
  row=(u32)M2C_FIELD(arg0,void **,0x44)+((u8)row<<9);
  selected=M2C_FIELD(row+(u16)index*2,u16 *,0x2e);
 } else selected=M2C_FIELD(arg0,u16 *,0x3c);
 sprite=M2C_FIELD(M2C_FIELD(arg0,void **,0x68),void **,0);
 if(M2C_FIELD(sprite,s8 *,0x5a)>=0) {
  M2C_FIELD(sprite,u32 *,0x40)=(M2C_FIELD(sprite,u32 *,0x40)&~0x03fc0000)|((u32)(u16)(((u32)(M2C_FIELD(sprite,u8 *,0x59)<<28)>>28)+1)<<24>>6);
  M2C_FIELD(sprite,s8 *,0x5a)=12;
 }
 Ov003_SetMapConfirmEnabled();
 Ov003_CloseMapPanel(arg0);
 SetCurrentMapId(selected);
 EnableMapConfirm();
 if(PanelModeIs(arg0,4)||PanelModeIs(arg0,2)) PlaySoundEffect(0x1000e);
 else PlaySoundEffect(0x1000d);
 if(PanelModeIs(arg0,4)) RestoreMapPickLists((u8 *)M2C_FIELD(arg0,void **,0x44)+4);
 else if(Ov003_IsLinkSessionHost()) Ov003_AcknowledgeMapSelection(arg0);
 if(PanelModeIs(arg0,0) && selected>=0xe1 && selected<0x1a9) {
  if((u32)(M2C_FIELD(GetMapRecord(selected),u32 *,0x38)<<31)>>31)
   MapSettings_Apply((u8 *)GetMapRecord(selected)+0x30);
 }
}
#pragma opt_strength_reduction reset
/* Host-side link step of the map-select confirm: take the pending 0x24-byte link
 * packet, mark it confirmed in its first word and send it back to the peers. */
void Ov003_AcknowledgeMapSelection(void *unused) {
    s32 Link_ReceivePacket(s32 *, M2C_UNK);
    M2C_UNK Link_SendPacket(s32 *, M2C_UNK);
    M2C_UNK Link_FlushSend();
    s32 packet[9];

    if (Link_ReceivePacket(packet, 0x24) == 0) {
        return;
    }
    packet[0] = 1;
    Link_SendPacket(packet, 0x24);
    Link_FlushSend();
}

/* Back action of the ov003 map-select panel: flash the back button, hide the
 * panel and return to the scene, play the cancel sound unless this is a link
 * map screen (modes 6-8, or mode 4 in an online session) with an active link,
 * then clear the map-confirm flag. */
void Ov003_LeaveMapPanel(void *panelObj) {
    void Ov003_SetMapConfirmDisabled(void);
    void Ov003_CloseMapPanel(void *);
    s32 GetActiveOverlay(void);
    s32 IsLinkSessionActive(void);
    M2C_UNK PlaySoundEffect(s32);
    void DisableMapConfirm(void);

    Panel *panel;
    PanelSprite *backButton;
    s8 timer;
    u8 step;
    u32 mode;
    s32 linkBack;

    panel = panelObj;
    backButton = panel->buttons[3];
    timer = backButton->timer;
    if (timer >= 0) {
        step = backButton->colorStep;
        backButton->color = (backButton->color & ~0x03FC0000) | ((u32) ((u16) (((u32) (step << 0x1C) >> 0x1C) + 1) << 0x18) >> 6);
        backButton->timer = 0xC;
    }
    Ov003_SetMapConfirmDisabled();
    Ov003_CloseMapPanel(panel);

    mode = (u32) (panel->modeBits << 0x1C) >> 0x1C;
    if (((mode == 6 ? 1 : 0) & 0xff) ||
        ((mode == 7 ? 1 : 0) & 0xff) ||
        ((mode == 8 ? 1 : 0) & 0xff)) {
        linkBack = 1;
    } else {
        if (((mode == 4 ? 1 : 0) & 0xff) && GetActiveOverlay() == 2) {
            linkBack = 1;
        } else {
            linkBack = 0;
        }
    }
    if (linkBack == 0 || IsLinkSessionActive() == 0) {
        PlaySoundEffect(SOUND_MENU_CANCEL);
    }
    DisableMapConfirm();
}

/* Close the ov003 map-select panel: hide its sliding panel body, put the scene
 * back into state 2, clear the panel's mode and resume its sprite animation. */
void Ov003_CloseMapPanel(void *panelObj) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK SetOv003SceneState(M2C_UNK);
    Panel *panel = panelObj;
    Hide3DSprite((s32) panel->sprites[0]);
    SetOv003SceneState(2);
    panel->mode = 0;
    Sprite_ResumeAnimation(panelObj);
}

#pragma scheduling off
void SetMenuPanelState(void *panel, u32 state) {
void *CreateTextLayer(void *);
void RenderTextLayerMessage(void *, s32, s32, u32);
u8 byte;
u32 stateByte;
u32 stateBits;
u32 merged;
u32 flags;
void *textLayer;
byte = M2C_FIELD(panel, u8 *, 0x3E);
stateByte = (u8)state;
stateBits = stateByte << 0x1D;
M2C_FIELD(panel, u8 *, 0x3E) = byte | 0x40u;
merged = M2C_FIELD(panel, u8 *, 0x3E);
flags = merged & ~0x38u;
M2C_FIELD(panel, u8 *, 0x3E) = (u8)(flags | (stateBits >> 0x1Au));
switch (state) {
case 3:
    textLayer = CreateTextLayer(panel);
    RenderTextLayerMessage(textLayer, 3, 0xDC00, 0x4200001D);
    M2C_FIELD(textLayer, s32 *, 0x58) = M2C_FIELD(textLayer, s32 *, 0x58) | 0x400;
    return;
case 4:
    textLayer = CreateTextLayer(panel);
    RenderTextLayerMessage(textLayer, 2, 0xDC00, 0x4700001E);
    M2C_FIELD(textLayer, s32 *, 0x58) = M2C_FIELD(textLayer, s32 *, 0x58) | 0x400;
    return;
case 5:
    textLayer = CreateTextLayer(panel);
    RenderTextLayerMessage(textLayer, 2, 0xDC00, 0x47000020);
    M2C_FIELD(textLayer, s32 *, 0x58) = M2C_FIELD(textLayer, s32 *, 0x58) | 0x400;
    return;
case 6:
    textLayer = CreateTextLayer(panel);
    RenderTextLayerMessage(textLayer, 2, 0xDC00, 0x47000021);
    M2C_FIELD(textLayer, s32 *, 0x58) = M2C_FIELD(textLayer, s32 *, 0x58) | 0x400;
    return;
default:
    return;
}
}
void func_ov003_021fca84(void *arg0);
#pragma opt_instruction_scheduling reset
