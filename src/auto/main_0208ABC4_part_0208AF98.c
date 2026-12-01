/* Split from main_0208ABC4.c; original range 0x0208AF98–0x0208B4E4. */
#include "common.h"
#include "ds3dsprite.h"
#include "sound.h"
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;

/* Text layer panel state word (+0x58, TEXT_LAYER_PANEL_STATE) as a bitfield: the
 * low six bits hold the panel kind and animation mode, bits 6..7 the selected
 * two-option choice (0 = left/accept, 1 = right/cancel). */
typedef struct {
    u8 unk_0x00[0x58];
    s32 kindAndAnim : 6;
    s32 choice : 2;
    s32 rest : 24;
} TextLayerPanelState;

typedef struct { u32 width:9; u32 height:9; u32 rest:14; } WindowSize0208;
typedef struct { u16 low:6; u16 window:2; u16 high:8; } WindowControl0208;
u8 IsTextLayerActive(void);

/* Per-frame input of a text-layer panel.  Ignore input while the panel is
 * animating open or closed.  A panel showing text (kind 1 or 2) is dismissed by
 * A or B with the confirm sound; the two-option panel (kind 3) switches its
 * highlighted choice with left/right, accepts with A (setting the map-confirm
 * flag) and cancels with B, then closes with the matching menu sound. */
void UpdateTextLayerPanel(M2C_UNK arg0);

void UpdatePanelLinkedIcons(void *entity);

/* Set the two-option panel's highlighted choice (bits 6..7 of the panel state
 * word, TEXT_LAYER_PANEL_CHOICE_MASK) and return nonzero when it changed. */
u8 SetPanelChoice(TextLayerPanelState *panel, s32 choice);

/* Start a window opening: enter the opening animation mode, hide its two child
 * sprites, and hand off to the opened-window notification. */
void StartWindowOpen(void *window);

/* Start closing a window sprite: a sprite with no animation state is deleted
 * outright; otherwise it enters its closing mode, hides its two child sprites
 * and starts an eight-frame close, which NotifyWindowClosed then plays out. */
void StartWindowClose(void *window);

void func_0208af98(void *p) {
 s32 EaseInterpolate(s32,s32,s32,s32,s32); void Show3DSprite(void*);void TextLayer_AdvancePageOrClose(void*);s32 Is3DSpriteAnimating();void DrawTileRow(u16,u16,u16,u16,s32);void func_0208e18c(s16,s16,s16,s16,u16,s32);
 s32 bottom,right,tx,ty,j,maxw,i,depth,y,x,height,width; u8 alpha;u32 tile,mode,count;u16 frame;void *old,*engine; WindowControl0208 *volatile control;u8 *widths,*aligns;s32 w; u16 kind;
 frame=(u16)(0x1000|(0x3ff&(0xa0>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,0)<<17)>>30))));
 tile=M2C_FIELD(p,u16*,0x3e)<<5;
 width=((WindowSize0208*)((u8*)p+0x40))->width;height=((WindowSize0208*)((u8*)p+0x40))->height;
 x=M2C_FIELD(p,s16*,0x34);y=M2C_FIELD(p,s16*,0x36);depth=M2C_FIELD(p,s8*,0x49);alpha=4;
 mode=(u32)(M2C_FIELD(p,u8*,0x48)<<26)>>30;
 switch(mode){
 case 1:
  M2C_FIELD(p,u8*,0x4b)++;
  if(M2C_FIELD(p,u8*,0x4b)>=M2C_FIELD(p,u8*,0x4a)){
   M2C_FIELD(p,u32*,0x58)=(M2C_FIELD(p,u32*,0x58)&~0x38)|0x10;
   M2C_FIELD(p,u8*,0x48)&=~0x30;
   if(M2C_FIELD(p,void**,0x5c))Show3DSprite(M2C_FIELD(p,void**,0x5c));
   if(M2C_FIELD(p,void**,0x60))Show3DSprite(M2C_FIELD(p,void**,0x60));
  }
  width=(EaseInterpolate(4,0,width,M2C_FIELD(p,u8*,0x4b),M2C_FIELD(p,u8*,0x4a))+4)&~7;
  x+=((s32)(((WindowSize0208*)((u8*)p+0x40))->width)-width)/2;
  if(!((u32)(M2C_FIELD(p,u32*,0x58)<<18)>>31))alpha=(u8)EaseInterpolate(0,0,4,M2C_FIELD(p,u8*,0x4b),M2C_FIELD(p,u8*,0x4a));
  break;
 case 2:
  M2C_FIELD(p,u8*,0x4b)++;
  if(M2C_FIELD(p,u8*,0x4b)>=M2C_FIELD(p,u8*,0x4a))TextLayer_AdvancePageOrClose(p);
  width=(EaseInterpolate(4,width,0,M2C_FIELD(p,u8*,0x4b),M2C_FIELD(p,u8*,0x4a))+4)&~7;
  x+=((s32)(((WindowSize0208*)((u8*)p+0x40))->width)-width)/2;
  alpha=(u8)EaseInterpolate(0,4,0,M2C_FIELD(p,u8*,0x4b),M2C_FIELD(p,u8*,0x4a));
  break;
 }
 right=x+width;bottom=y+height;old=gCur3DSpriteEngine;
 for(i=0;i<2;i++){
  engine=i==0?g3DSpriteEngineMain:g3DSpriteEngineSub;gCur3DSpriteEngine=engine;
  mode=(u32)(M2C_FIELD(p,u8*,0x48)<<28)>>29;
  if((mode!=0||engine==g3DSpriteEngineMain)&&(mode!=1||engine==g3DSpriteEngineSub)&&(mode!=3||engine==old)){
   if((u8)((u32)(M2C_FIELD(p,u32*,0x58)<<21)>>31)){
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x48)=x;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x4a)=y;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x49)=right;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x4b)=bottom;
    control=(WindowControl0208*)((u8*)M2C_FIELD(gCur3DSpriteEngine,void**,0)+0x12);control->window=3;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x51)=0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x52)=0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u8*,0x53)=alpha;
   }
   if(!Is3DSpriteAnimating(p)){
    maxw=0;count=(u32)(M2C_FIELD(p,u32*,0x58)<<10)>>28;
    if(count){widths=M2C_FIELD(p,u8**,0x68);for(j=0;j<count;j++)if(maxw<*widths++)maxw=M2C_FIELD(p,u8**,0x68)[j];}
    j=0;if(j<count){ty=y+8;tx=x+(width-maxw)/2;
    do {
     w=M2C_FIELD(p,u8**,0x68)[j];
     kind=(u16)(0x2000|(0x3ff&((tile>>5)>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,0)<<17)>>30))));
     switch(M2C_FIELD(p,u8**,0x6c)[j]){
      case 2:DrawTileRow((u16)tx,(u16)ty,(u16)((w+31)&~31),kind,depth);break;
      case 3:DrawTileRow((u16)(tx+maxw-w),(u16)ty,(u16)((w+31)&~31),kind,depth);break;
      default:DrawTileRow((u16)(x+(width-(s32)w)/2),(u16)ty,(u16)((w+31)&~31),kind,depth);break;
     }
     tile+=((((s32)w+7)>>3)+3>>2)<<8;
     ty+=16;j++;
    }while(j<((u32)(M2C_FIELD(p,u32*,0x58)<<10)>>28));
   }}
   if(width>=8&&height>=8)func_0208e18c((s16)x,(s16)y,(s16)width,(s16)height,frame,depth);
  }
 }
 gCur3DSpriteEngine=old;
}

/* Thunk forwarding to AcquireWindowResources: claim `window`'s sprite-engine and
 * map-view resources as its state flags allow (the counterpart of
 * ReleaseWindowResourcesThunk). */
void AcquireWindowResourcesThunk(void *window);

/* Thunk forwarding to ReleaseWindowResources: release `window`'s sprite-engine
 * and map-view resources as its state flags allow. */
void ReleaseWindowResourcesThunk(void *window);

/* Thunk forwarding to UpdateTextLayerRefreshTimer: tick `layer`'s refresh timer
 * down, returning non-zero while it still has time left. */
s32 UpdateTextLayerRefreshTimerThunk(void *layer);

/* UI-mode dispatch thunk: rebuild the text-layer panel, forwarded to
 * func_02089d30, which frees the panel's child sprites, re-measures its text,
 * sizes the window and recreates its choice sprites. */
void RebuildTextLayerPanelThunk(void);

/* Text-layer update thunk: forward `window` to UpdateTextLayerPanel, which
 * advances the panel's open/close and scrolling animations. */
void UpdateTextLayerPanelThunk(M2C_UNK window);

/* Create a text-layer sprite under `owner` on the current 3D-sprite engine and
 * mark it TEXT_LAYER_PANEL_NESTED when another text layer was already up, so it
 * knows it is drawn over one. */
void CreateTextLayerChild(s32 owner);

/* Create a text-layer sprite owned by `owner` and mark it TEXT_LAYER_PANEL_NESTED
 * when another text layer was already up, so it knows it is drawn over one. */
void CreateTextLayer(s32 owner);

/* True when a text-layer sprite is currently on screen. */
u8 IsTextLayerActive(void);

/* True when a text-layer panel is on screen and still animating: FindTextLayer's
 * layer pointer stays in the argument register and doubles as the sprite that
 * Is3DSpriteAnimating inspects (it reports fading or sliding in progress, so
 * input should wait). */
s32 IsTextLayerAnimating(void);

/* The first object of the text-layer sprite class, or NULL when no text-layer
 * panel is on screen. */
s32 FindTextLayer(void);

/* Per-frame step of a scrolling-text render-proxy sprite: draw the owner
 * scrolling-text sprite it keeps at SCROLLING_TEXT_RENDER_OWNER. */
void ScrollingTextRenderStep(void *sprite);

/* Create the draw-proxy child sprite for a scrolling-text sprite: its per-frame
 * step draws `owner`'s text, which it keeps at +0x34. */
void *CreateScrollingTextRenderSprite(s32 owner);

/* Constructor of the scrolling text sprite: run the sprite actor's shared base
   initialiser, install the scrolling text class, reset the rendered width, the
   scroll position and timer (one pixel every 60 frames), then start the sprite
   just below the screen and slide it up to y = 0xA0. */
void *InitScrollingTextSprite(void *sprite);

/* Render `text` into a sprite actor's text texture on every display engine the
   actor's screen mode selects, storing the rendered width and resetting the
   actor's text animation. */
void SetSpriteText(M2C_UNK arg0, M2C_UNK arg1);

/* Draw the localized message `textId` into a text sprite's text texture. */
void SetTextById(M2C_UNK sprite, M2C_UNK textId);

/* Refresh the display banks selected by the entity's mode, then allocate and link a handle for it. */
void SetupScrollingTextRender(void *entity);

/* Delete the render-handle sprite owned by a scrolling-text sprite. */
void DeleteScrollingTextRenderSprite(void *scrollingTextSprite);

/* UI-mode dispatch thunk: advance every sprite slide, forwarded to
 * UpdateSpriteSlide. */
void UpdateSpriteSlideThunk(void);

