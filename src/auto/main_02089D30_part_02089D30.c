/* Split from main_02089D30.c; original range 0x02089D30–0x0208A6B0. */
#include "common.h"
#include "sound.h"
static inline void SetPanelRefresh(void *p) { s32 value=M2C_FIELD(p,s32*,0x58); if(((u32)(value<<18)>>31)&255) M2C_FIELD(p,s32*,0x58)=(value&~0x1fc00000)|0x1000000; }
static inline u32 PanelWidth(void *p) { return (u32)(M2C_FIELD(p,s32 *,0x40)<<23)>>23; }
static inline u32 PanelHeight(void *p) { return (u32)(M2C_FIELD(p,s32 *,0x40)<<14)>>23; }

#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_02089d30(void *arg0) {
    void TextLayer_FreeChildSprites(void *);
    void *Text_FindLineBreakEnd(void *);
    void *Text_GetLineStart(void *,s32);
    s32 RenderTextToTiles(s32,void *);
    s32 GetTextLineAlignment(void *);
    void *CreateUnitSprite(s32);
    void InitUnitSprite(void *,s32,s32,s32,s32);
    void Set3DSpriteSlideTargetAndStart(void *,s16,s32,s16,s32);
    void SpriteCellListSetCellRect(void *,s32,s16,s16,u16,u16);
    s32 GetUnitSpriteWidth(void *);
    s32 GetUnitSpriteHeight(void *);
    void CreateUnitSpriteButtonTask(void *,s32);
    void RefreshUnitSpriteCell(void *);
    void LoadSpriteResource(s32,s32,s32,s32);
    extern s32 gCur3DSpriteEngine,g3DSpriteEngineSub,g3DSpriteEngineMain;
    s32 previousEngine,engineIndex;
    s32 maxLength,offset,index,length,rows,width,height,state,mode;
    u32 flags,packed;
    s32 measuredKind;
    void SetPanelChoice(void *,s32);
    void CreateTextLayerGradientProxy(void *);
    void UpdatePanelLinkedIcons(void *);
    void CreateTextLayerPanelProxy(void *);
    void StartWindowOpen(void *);
    void *end,*entry;
    s32 w1,w2,w3,w4,w5,w6,w7,w8;
    void *sprite4,*sprite1;
    s16 x1,y1;
    s16 sx1,sy1,sx2,sy2,sx3,sy3,sx4,sy4,sx5,sy5,sx6,sy6,sx7,sy7,sx8,sy8;
    s32 boolean1,boolean2,boolean3,boolean4,boolean5,boolean6,boolean7,boolean8;
    TextLayer_FreeChildSprites(arg0);
    previousEngine=gCur3DSpriteEngine;
    for(engineIndex=0;engineIndex<2;engineIndex++){
        gCur3DSpriteEngine=engineIndex==0?g3DSpriteEngineMain:g3DSpriteEngineSub;
        mode=(u32)(M2C_FIELD(arg0,u8 *,0x48)<<28)>>29;
        if(mode==0&&gCur3DSpriteEngine!=g3DSpriteEngineMain)continue;
        if(mode==1&&gCur3DSpriteEngine!=g3DSpriteEngineSub)continue;
        if(mode==3&&gCur3DSpriteEngine!=previousEngine)continue;
        maxLength=0;offset=M2C_FIELD(arg0,u16 *,0x3e)<<5;
        end=Text_FindLineBreakEnd(M2C_FIELD(arg0,void **,0x70));
        M2C_FIELD(arg0,u32 *,0x58)&=~0x3c0000;
        index=0;
        do{
            entry=Text_GetLineStart(M2C_FIELD(arg0,void **,0x70),index);
            if(!entry||entry==end||index==8)break;
            length=RenderTextToTiles(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x1c)+offset,entry);
            measuredKind=GetTextLineAlignment(entry);
            M2C_FIELD(arg0,u8 **,0x68)[index]=length;
            M2C_FIELD(arg0,u8 **,0x6c)[index]=measuredKind;
            rows=(length+7)>>3;
            if(maxLength<length)maxLength=length;
            flags=M2C_FIELD(arg0,u32 *,0x58);
            M2C_FIELD(arg0,u32 *,0x58)=(flags&~0x3c0000)|((u32)((((flags<<10)>>28)+1)<<28)>>10);
            offset+=((rows+3)>>2)<<8;
            index++;
        }while(index<=8);
        flags=M2C_FIELD(arg0,u32 *,0x58);
        width=(maxLength+7)>>3;
        height=(((flags<<10)>>28)+1)<<4;
        state=(u32)((s32)flags<<29)>>29;
        if(state)height+=32;
        width=(width+2)<<3;
        if(state==3){if(width<128)width=128;}else if(width<64)width=64;
        width=(width+15)&~15;height=(height+15)&~15;
        if(width>128&&width<192)width=(width+31)&~31;
        if(width>256)width=256;
        if(height>192)height=192;
        packed=M2C_FIELD(arg0,u32 *,0x40)&~0x1ff;
        packed|=width&0x1ff;packed&=0xfffc01ff;
        M2C_FIELD(arg0,u32 *,0x40)=packed|((u32)(height<<23)>>14);
        switch((u8)((M2C_FIELD(arg0,u32 *,0x58)<<22)>>30)){
        case 0:
            M2C_FIELD(arg0,s16 *,0x34)=(256-(s32)PanelWidth(arg0))/2;
            M2C_FIELD(arg0,s16 *,0x36)=(192-(s32)PanelHeight(arg0))/2-4;break;
        case 1:
            M2C_FIELD(arg0,s16 *,0x34)=(256-(s32)PanelWidth(arg0))/2;
            M2C_FIELD(arg0,s16 *,0x36)=4;break;
        case 2:
            M2C_FIELD(arg0,s16 *,0x34)=(256-(s32)PanelWidth(arg0))/2;
            M2C_FIELD(arg0,s16 *,0x36)=188-PanelHeight(arg0);break;
        }
        sprite4=0;sprite1=0;
        LoadSpriteResource(0,2,0x47,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x30)+0x260);
        flags=M2C_FIELD(arg0,u32 *,0x58);
        switch((u32)((s32)flags<<29)>>29){
case 1:
            sprite1=CreateUnitSprite(6);
            InitUnitSprite(sprite1,31,256,3,0);
            y1=M2C_FIELD(arg0,s16 *,0x36)+PanelHeight(arg0)-32;
            x1=M2C_FIELD(arg0,s16 *,0x34)+((s32)PanelWidth(arg0)-64)/2+0;
            Set3DSpriteSlideTargetAndStart(sprite1,x1,y1,x1,y1);
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean1=1;else boolean1=0;
            if(boolean1&255){
                sy1=M2C_FIELD(sprite1,s16 *,0x52);sx1=M2C_FIELD(sprite1,s16 *,0x50);
                w1=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx1,sy1,(u16)w1,(u16)GetUnitSpriteHeight(sprite1));
            }
            M2C_FIELD(sprite1,s16 *,0x34)=x1;M2C_FIELD(sprite1,s16 *,0x36)=y1;
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean2=1;else boolean2=0;
            if(boolean2&255){
                sy2=M2C_FIELD(sprite1,s16 *,0x52);sx2=M2C_FIELD(sprite1,s16 *,0x50);
                w2=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx2,sy2,(u16)w2,(u16)GetUnitSpriteHeight(sprite1));
            }
            CreateUnitSpriteButtonTask(sprite1,3);
            M2C_FIELD(sprite1,s8 *,0x49)=-100;
            
            RefreshUnitSpriteCell(sprite1);
M2C_FIELD(arg0,u32 *,0x58)=(M2C_FIELD(arg0,u32 *,0x58)&~0x38000)|0x8000;break;
case 2:
            sprite1=CreateUnitSprite(6);
            InitUnitSprite(sprite1,32,256,3,0);
            y1=M2C_FIELD(arg0,s16 *,0x36)+PanelHeight(arg0)-32;
            x1=M2C_FIELD(arg0,s16 *,0x34)+((s32)PanelWidth(arg0)-32)/2+0;
            Set3DSpriteSlideTargetAndStart(sprite1,x1,y1,x1,y1);
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean3=1;else boolean3=0;
            if(boolean3&255){
                sy3=M2C_FIELD(sprite1,s16 *,0x52);sx3=M2C_FIELD(sprite1,s16 *,0x50);
                w3=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx3,sy3,(u16)w3,(u16)GetUnitSpriteHeight(sprite1));
            }
            M2C_FIELD(sprite1,s16 *,0x34)=x1;M2C_FIELD(sprite1,s16 *,0x36)=y1;
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean4=1;else boolean4=0;
            if(boolean4&255){
                sy4=M2C_FIELD(sprite1,s16 *,0x52);sx4=M2C_FIELD(sprite1,s16 *,0x50);
                w4=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx4,sy4,(u16)w4,(u16)GetUnitSpriteHeight(sprite1));
            }
            CreateUnitSpriteButtonTask(sprite1,3);
            M2C_FIELD(sprite1,s8 *,0x49)=-100;
            
            RefreshUnitSpriteCell(sprite1);
M2C_FIELD(arg0,u32 *,0x58)=(M2C_FIELD(arg0,u32 *,0x58)&~0x38000)|0x8000;break;
case 3:
            sprite1=CreateUnitSprite(6);
            InitUnitSprite(sprite1,33,256,3,0);
            y1=M2C_FIELD(arg0,s16 *,0x36)+PanelHeight(arg0)-32;
            x1=M2C_FIELD(arg0,s16 *,0x34)+((s32)PanelWidth(arg0)-32)/2+-32;
            Set3DSpriteSlideTargetAndStart(sprite1,x1,y1,x1,y1);
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean5=1;else boolean5=0;
            if(boolean5&255){
                sy5=M2C_FIELD(sprite1,s16 *,0x52);sx5=M2C_FIELD(sprite1,s16 *,0x50);
                w5=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx5,sy5,(u16)w5,(u16)GetUnitSpriteHeight(sprite1));
            }
            M2C_FIELD(sprite1,s16 *,0x34)=x1;M2C_FIELD(sprite1,s16 *,0x36)=y1;
            if(M2C_FIELD(M2C_FIELD(sprite1,void **,0x64),u8 *,0x12))boolean6=1;else boolean6=0;
            if(boolean6&255){
                sy6=M2C_FIELD(sprite1,s16 *,0x52);sx6=M2C_FIELD(sprite1,s16 *,0x50);
                w6=GetUnitSpriteWidth(sprite1);
                SpriteCellListSetCellRect(M2C_FIELD(sprite1,void **,0x64),1,sx6,sy6,(u16)w6,(u16)GetUnitSpriteHeight(sprite1));
            }
            CreateUnitSpriteButtonTask(sprite1,1);
            M2C_FIELD(sprite1,s8 *,0x49)=-100;
            M2C_FIELD(sprite1,s8 *,0x5a)=0;
            RefreshUnitSpriteCell(sprite1);

            sprite4=CreateUnitSprite(6);
            InitUnitSprite(sprite4,34,268,3,0);
            y1=M2C_FIELD(arg0,s16 *,0x36)+PanelHeight(arg0)-32;
            x1=M2C_FIELD(arg0,s16 *,0x34)+((s32)PanelWidth(arg0)-32)/2+32;
            Set3DSpriteSlideTargetAndStart(sprite4,x1,y1,x1,y1);
            if(M2C_FIELD(M2C_FIELD(sprite4,void **,0x64),u8 *,0x12))boolean7=1;else boolean7=0;
            if(boolean7&255){
                sy7=M2C_FIELD(sprite4,s16 *,0x52);sx7=M2C_FIELD(sprite4,s16 *,0x50);
                w7=GetUnitSpriteWidth(sprite4);
                SpriteCellListSetCellRect(M2C_FIELD(sprite4,void **,0x64),1,sx7,sy7,(u16)w7,(u16)GetUnitSpriteHeight(sprite4));
            }
            M2C_FIELD(sprite4,s16 *,0x34)=x1;M2C_FIELD(sprite4,s16 *,0x36)=y1;
            if(M2C_FIELD(M2C_FIELD(sprite4,void **,0x64),u8 *,0x12))boolean8=1;else boolean8=0;
            if(boolean8&255){
                sy8=M2C_FIELD(sprite4,s16 *,0x52);sx8=M2C_FIELD(sprite4,s16 *,0x50);
                w8=GetUnitSpriteWidth(sprite4);
                SpriteCellListSetCellRect(M2C_FIELD(sprite4,void **,0x64),1,sx8,sy8,(u16)w8,(u16)GetUnitSpriteHeight(sprite4));
            }
            M2C_FIELD(sprite4,s8 *,0x49)=-100;
            CreateUnitSpriteButtonTask(sprite4,2);
            M2C_FIELD(sprite4,s8 *,0x5a)=-1;
            
            RefreshUnitSpriteCell(sprite4);
flags=(M2C_FIELD(arg0,u32 *,0x58)&~0x38000)|0x10000;
M2C_FIELD(arg0,u32 *,0x58)=flags;
if((s32)(flags<<24)>>30 < 0)SetPanelChoice(arg0,1);

break;
case 0:M2C_FIELD(arg0,u32 *,0x58)=flags&~0x38000;break;
}
M2C_FIELD(arg0,void **,0x5c)=sprite1;
M2C_FIELD(arg0,void **,0x60)=sprite4;
}
gCur3DSpriteEngine=previousEngine;
if((u8)((M2C_FIELD(arg0,u32 *,0x58)<<20)>>31))CreateTextLayerGradientProxy(arg0);
UpdatePanelLinkedIcons(arg0);CreateTextLayerPanelProxy(arg0);StartWindowOpen(arg0);
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Text-layer window-open notification: play the window's open sound (unless one
 * just played), and, when the panel is a plain one inside an active link session,
 * queue the link-session sound on sound slot 0 and flag the panel so the close
 * step (NotifyWindowClosed) stops that slot again.  Returns the panel kind when set. */
u32 NotifyWindowOpened(void *window);

/* Text-layer window-close notification: when the panel queued its link-session
 * sound (TEXT_LAYER_PANEL_LINK_SOUND), stop sound slot 0 and play the window
 * close sound unless one just played.  Returns the sound/session result. */
u32 NotifyWindowClosed(void *window);

#pragma push
#pragma scheduling off
void AcquireWindowResources(void *arg0);
#pragma pop
/* Release what a text-layer panel claimed when it was shown: reset the 3D sprite
 * engine's screen window when the panel had one (state bit 10, the window mask),
 * drop its map-view and sprite-slot holds (state bit 12), then play the window's
 * close sound. */
void ReleaseWindowResources(void *window);

