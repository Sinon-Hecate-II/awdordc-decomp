/* Split from ov003_0220DE5C.c; original range 0x0220EA28–0x0220ED80. */
#include "common.h"
typedef void (*VFn)(void *);
static inline void RestoreByte(void *p,u8 v) { M2C_FIELD(p,u8 *,15)=v; }
static inline void RestoreBits12(u16 x) { extern u8 gOptionBits[8]; M2C_FIELD(gOptionBits,u16 *,6)=(M2C_FIELD(gOptionBits,u16 *,6)&~0x3000)|((x&3)<<12); }
static inline void RestoreBits10(u16 x) { extern u8 gOptionBits[8]; M2C_FIELD(gOptionBits,u16 *,6)=(M2C_FIELD(gOptionBits,u16 *,6)&~0xc00)|((x&3)<<10); }
static inline void RestoreBit14(u16 x) { extern u8 gOptionBits[8]; M2C_FIELD(gOptionBits,u16 *,6)=(M2C_FIELD(gOptionBits,u16 *,6)&~0x4000)|((x&1)<<14); }
typedef struct { u8 low:4, high:4; } Unk0220C6C8Nibbles;
typedef struct { u8 b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1; } Unk0220C6C8Bits;
typedef struct { u8 kind, unk1; u16 unk2, unk4, unk6, unk8, unkA, unkC, unkE, unk10; } Unk0220C6C8Sprite;
typedef struct { Unk0220C6C8Sprite *sprite; u32 *start, *current; u16 index; u8 unkE, unkF; } Unk0220C6C8Anim;
extern u8 data_ov003_02210ac4[], data_ov003_02210b0c[], data_ov003_02210c44[];
extern u8 gOv003HelpPanelLabels[], gScrollBarThumbVTable[], gOv003OptionRowVTable[];
extern u8 gOptionBits[];
typedef struct { void *vtable; u8 unk4,unk5,unk6,unk7; s16 unk8,unkA; u8 unkC,unkD; s16 unkE,unk10,unk12,unk14,unk16; u8 unk18,pad[3]; void *child; } Unk0220C6C8Slider;
static inline void Unk0220C6C8Reset(Unk0220C6C8Anim *p) { p->unkE=0; p->unkF=0; }



void *CreateSpriteObject(void *, void *);
int Ov003_GetMenuRowGroup(int);
void *MemAlloc(int);
extern u8 data_ov003_022109ec[];
extern u8 gMapSelectVTable[];
extern u32 data_02101fd8;
void *MemAllocArray(int);
void *HeapAllocBlock(int);
void MI_CpuFill8(void *, int, int);
void SpriteAnim_SetupFrame(void *);
void SpriteTween_Start(void *, int);
void ScrollBar_SetRange(void *, int, int);
void ScrollBar_PlaceThumb(void *, int, int);
int GetMusicVolumeSetting(void);
int GetSoundEffectVolumeSetting(void);
int Divide(int, int);
extern int gScrollBarVTable;
static inline u8 *Unk0220DE5CCreateSlider(int y,int childY) { u8 *q,*t; q=MemAlloc(0x20);
if(q) {
M2C_FIELD(q,void **,0)=&gScrollBarVTable;
q[6]=0;q[5]=0;q[4]=0;q[13]=0;q[12]=0;
M2C_FIELD(q,s16 *,10)=0; M2C_FIELD(q,s16 *,8)=0;
q[24]=0; M2C_FIELD(q,s16 *,22)=0; M2C_FIELD(q,s16 *,20)=0; M2C_FIELD(q,s16 *,18)=0; M2C_FIELD(q,s16 *,16)=0; M2C_FIELD(q,s16 *,14)=0;
ScrollBar_SetRange(q,0,127);
q[12]=70;q[13]=24;M2C_FIELD(q,s16 *,8)=145;M2C_FIELD(q,s16 *,10)=y;
t=MemAlloc(0x1c);
if(t) {
M2C_FIELD(t,void **,0)=gScrollBarThumbVTable;
t[6]=0;t[5]=0;t[4]=0;t[17]=0;t[16]=0;
M2C_FIELD(t,s16 *,14)=0;M2C_FIELD(t,s16 *,12)=0;M2C_FIELD(t,s16 *,10)=0;M2C_FIELD(t,s16 *,8)=0;
M2C_FIELD(t,s16 *,24)=0;M2C_FIELD(t,s16 *,22)=0;M2C_FIELD(t,s16 *,20)=0;
M2C_FIELD(t,s16 *,18)=145;M2C_FIELD(t,s16 *,20)=215;M2C_FIELD(t,s16 *,22)=childY;M2C_FIELD(t,s16 *,24)=childY;
t[16]=16;t[17]=32;ScrollBar_PlaceThumb(t,180,childY);
}
M2C_FIELD(q,u8 **,28)=t;
}
 return q; }

typedef struct { void *vtable; s32 value, max, min, step; u8 wrap; u8 pad[3]; } Unk0220DE5CBound;
static inline void Unk0220DE5CSet(Unk0220DE5CBound *p, int value) {
p->value=value;
if(p->wrap) { while(p->value>p->max) p->value-=p->max-p->min+1; while(p->value<p->min) p->value+=p->max-p->min+1; }
else if(p->value<=p->max) p->value=p->value<p->min?p->min:p->value;
}



void func_ov003_0220de5c(void *a);

/* Deleting destructor of the ov003 map-select screen: restores the palette
 * entries it patched, releases every widget, animation and buffer it owns,
 * then frees the screen object itself. */
void *MapSelectScreen_Delete(void *arg0) {
    void *self = arg0;
    u32 mode;
    u8 isMode1;
    s32 i;
    void *obj;

    M2C_FIELD(self, M2C_UNK **, 0) = (M2C_UNK *)&gMapSelectVTable;

    mode = (((u32)M2C_FIELD(self, u8 *, 0x36) << 24) >> 28);
    isMode1 = (mode == 1);
    if (isMode1) {
        void *bounds = M2C_FIELD(self, void **, 0x40);
RestoreBits12(M2C_FIELD(bounds,u32 *,4)); RestoreBits10(M2C_FIELD(bounds,u32 *,0x1c)); RestoreBit14(M2C_FIELD(bounds,u32 *,0x34));
    }

    mode = (((u32)M2C_FIELD(self, u8 *, 0x36) << 24) >> 28);
    isMode1 = (mode == 1);
    if (isMode1 || (u8)(mode == 2)) {
            void *palette = M2C_FIELD(self, void **, 0x3C);
            u8 index;
            M2C_FIELD(M2C_FIELD(self,void **,0x3c),u8 *,15)=M2C_FIELD(self,u8 *,0x39);
            palette = M2C_FIELD(self, void **, 0x3C);
            index = M2C_FIELD(palette, u8 *, 0xF);
            M2C_FIELD(palette, u8 *, index) = M2C_FIELD(self, u8 *, 0x3A);
    }

{void *child=M2C_FIELD(M2C_FIELD(self,void **,0x4c),void **,0x18); if(child) { if(M2C_FIELD(child,void **,0)) MemFree(M2C_FIELD(child,void **,0)); MemFree(child); } }
{void *child=M2C_FIELD(M2C_FIELD(self,void **,0x4c),void **,0x1c); if(child) { if(M2C_FIELD(child,void **,0)) MemFree(M2C_FIELD(child,void **,0)); MemFree(child); } }
obj=M2C_FIELD(self,void **,0x4c); if(obj) MemFree(obj);
for(i=0;i<6;i++) {
{void *child=M2C_FIELD((u8 *)M2C_FIELD(self,void **,0x48)+i*0x24,void **,24); if(child) { if(M2C_FIELD(child,void **,0)) MemFree(M2C_FIELD(child,void **,0)); MemFree(child); } }
{void *child=M2C_FIELD((u8 *)M2C_FIELD(self,void **,0x48)+i*0x24,void **,28); if(child) { if(M2C_FIELD(child,void **,0)) MemFree(M2C_FIELD(child,void **,0)); MemFree(child); } }
{void *child=M2C_FIELD((u8 *)M2C_FIELD(self,void **,0x48)+i*0x24,void **,32); if(child) { if(M2C_FIELD(child,void **,0)) MemFree(M2C_FIELD(child,void **,0)); MemFree(child); } }
} MemFreeArray(M2C_FIELD(self,void **,0x48));
    obj = M2C_FIELD(self, void **, 0x50);
    if (obj != NULL) MemFree(obj);

    obj = M2C_FIELD(self, void **, 0x54);
    if (obj != NULL) MemFree(obj);

    obj = M2C_FIELD(self, void **, 0x58);
    if (obj != NULL) MemFree(obj);

    obj = M2C_FIELD(self, void **, 0x5C);
    if (obj != NULL) {
        void *buffer = M2C_FIELD(obj, void **, 0x14);
        HeapFreeBlock(buffer);
        MemFree(obj);
    }

    obj = M2C_FIELD(self, void **, 0x60);
    if (obj != NULL) {
        VFn *vt = M2C_FIELD(obj, VFn **, 0);
        vt[1](obj);
    }

    obj = M2C_FIELD(self, void **, 0x64);
    if (obj != NULL) {
        VFn *vt = M2C_FIELD(obj, VFn **, 0);
        vt[1](obj);
    }

    obj = M2C_FIELD(self, void **, 0x68);
    if (obj != NULL) {
{void *child=M2C_FIELD(obj,void **,0);if(child)DeleteSpriteObject(child);}
{void *child=M2C_FIELD(obj,void **,4);if(child)DeleteSpriteObject(child);}
{void *child=M2C_FIELD(obj,void **,8);if(child)DeleteSpriteObject(child);}
{void *child=M2C_FIELD(obj,void **,12);if(child)DeleteSpriteObject(child);}
{void *child=M2C_FIELD(obj,void **,16);if(child)DeleteSpriteObject(child);}
{void *child=M2C_FIELD(obj,void **,20);if(child)DeleteSpriteObject(child);}
        MemFree(obj);
    }

    obj = M2C_FIELD(self, void **, 0x40);
    if (obj != NULL) MemFree(obj);

    DeleteMapSelectScrollSprites();
    MemFree(self);
    return self;
}

/* Deleting destructor of a generic scroll bar: restore the bar's vtable, delete
 * the thumb it owns through the thumb's own deleting destructor (vtable[1]), then
 * free the bar itself. */
void *ScrollBar_Delete(void *bar) {
    extern M2C_UNK gScrollBarVTable;
    M2C_UNK MemFree();
    void **thumb;

    M2C_FIELD(bar, M2C_UNK **, 0) = &gScrollBarVTable;
    thumb = M2C_FIELD(bar, void ***, SCROLLBAR_THUMB);
    if (thumb != NULL) {
        M2C_FIELD(*thumb, void (**)(void *), 4)(thumb);
    }
    MemFree(bar);
    return bar;
}

/* Deleting destructor of a scroll bar's draggable thumb (slot 1 of
 * gScrollBarThumbVTable, reached through the bar's SCROLLBAR_THUMB): the thumb
 * owns nothing, so just free it and hand the pointer back. */
s32 ScrollBarThumb_Delete(s32 thumb) {
    M2C_UNK MemFree();
    MemFree();
    return thumb;
}
