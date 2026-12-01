/* 31 functions from 0x02000000 to 0x02001068 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 a; s32 b; } Pair_100c;

#pragma opt_strength_reduction off
void Boot_FillWords(s32 value, s32 *dest, s32 size) {
    s32 end = (s32)dest + size;
    while ((s32)dest < end) {
        *dest++ = value;
    }
}
#pragma opt_strength_reduction reset
/* Empty autoload callback. Mb_LoadProgramImage patches this function's address in
 * a loaded multiboot image with the ARM `bx lr` opcode, so the image's autoload
 * list entry does nothing and control returns to the caller. */
void AutoloadCallback(void) {

}

/* Empty function (a bare `bx lr`); no caller or patch site references it, so its
 * purpose is not recoverable -- kept as a placeholder. */
void Boot_NoopHook(void) {

}

/* Empty boot-region stub: its shipped body is a single `bx lr`. Callers hand it
 * a code address that the no-op ignores. */
void Main_Noop(void) {
}

extern void InitGameEngine(void);
extern void StartDisplay(void);
extern void Init3DSpriteScene(void);
extern void NitroMain(void);
/* Program entry point: turn on the displays and create the 3D sprite scene, then
 * run the game engine's startup in a loop. */
void main(void)
{
  void InitGameEngine(void);
  void StartDisplay(void);
  void Init3DSpriteScene(void);
  void NitroMain(void);
  StartDisplay();
  Init3DSpriteScene();
  NitroMain();
  for (;;)
  {
    InitGameEngine();
  }

}

#pragma push
#pragma opt_strength_reduction off
s32 MTX_Inverse33(void *arg0,void *arg1){
void Div_StartReciprocal(s32,s32);
s32 Div_GetResultRounded(void);
void MTX_Copy33(void *,void *);
s32 *m=arg0,*d=arg1; s32 temp[9];
s64 c0,c1,c2; s32 det,inv,a,b,c,e;
if(arg0==arg1)d=temp;
c0=(s32)(((s64)m[3]*m[8]-(s64)m[5]*m[6]+0x800)>>12);
c1=(s32)(((s64)m[4]*m[8]-(s64)m[5]*m[7]+0x800)>>12);
c2=(s32)(((s64)m[3]*m[7]-(s64)m[4]*m[6]+0x800)>>12);
det=(s32)(((s64)m[0]*c1-(s64)m[1]*c0+(s64)m[2]*c2+0x800)>>12);
if(det==0)return -1;
Div_StartReciprocal(det,0);
a=(s32)(((s64)m[1]*m[8]-(s64)m[7]*m[2])>>12);
b=(s32)(((s64)m[1]*m[5]-(s64)m[4]*m[2])>>12);
c=(s32)(((s64)m[0]*m[8]-(s64)m[6]*m[2])>>12);
e=(s32)(((s64)m[0]*m[5]-(s64)m[3]*m[2])>>12);
inv=Div_GetResultRounded();
d[0]=(s32)((inv*c1)>>12);
d[1]=-(s32)(((s64)inv*a)>>12);
d[2]=(s32)(((s64)inv*b)>>12);
d[3]=-(s32)((inv*c0)>>12);
d[4]=(s32)(((s64)inv*c)>>12);
d[5]=-(s32)(((s64)inv*e)>>12);
d[6]=(s32)((inv*c2)>>12);
a=(s32)(((s64)m[0]*m[7]-(s64)m[6]*m[1])>>12);
d[7]=-(s32)(((s64)inv*a)>>12);
c0=(s32)(((s64)m[0]*m[4]-(s64)m[3]*m[1])>>12);
d[8]=(s32)((inv*c0)>>12);
if(d==temp)MTX_Copy33(temp,arg1);
return 0;
}
#pragma pop
void MTX_Apply33(void *arg0, void *arg1, void *arg2) {
s32 *a=arg0,*m=arg1,*o=arg2;
s32 x=a[0],y=a[1],z=a[2]; u64 t;
t=(s64)y*m[3]; t-=-((s64)x*m[0]); t+=(s64)z*m[6]; o[0]=t>>12;
t=(s64)y*m[4]; t-=-((s64)x*m[1]); t+=(s64)z*m[7]; o[1]=t>>12;
t=(s64)y*m[5]; t-=-((s64)x*m[2]); t+=(s64)z*m[8]; o[2]=t>>12;
}

#pragma push
#pragma opt_propagation off
void MTX_Identity43(Pair_100c *p) { Pair_100c a={4096,0}, b={0,0}; *p++=a; *p++=b; *p++=a; *p++=b; *p++=a; *p++=b; }
#pragma pop
