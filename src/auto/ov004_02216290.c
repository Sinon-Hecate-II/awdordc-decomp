/* 1 function from 0x02216290 to 0x02217480 (ov004), found by ds-decomp. */
#include "common.h"
static inline void *RenderEntry(void *entries,s32 index){if(index<0)return 0;if(index>=64)return 0;return (u8 *)entries+index*0x20;}
static inline void *RenderSelection(void *entries){s32 i;for(i=0;i<64;i++){void *p=RenderEntry(entries,i);if((u8)((M2C_FIELD(p,u8 *,4)&2)!=0))return p;}return 0;}

extern const s16 gSinCosTable[2048];
extern const s16 gSinCosTable180Deg[2048];
extern const s16 gSinCosTable90Deg[2048];
extern const s16 gSinCosTable270Deg[2048];
extern u32 gFrameCounter;


#pragma push
#pragma optimization_level 3
void func_ov004_02216290(void *arg0){
void MTX_Identity43(void *);s32 FX_Div(s32,s32);s32 Divide(s32,s32);
void GX_SetOrthoProjection(s32,s32,s32,s32,s32,s32,s32,s32,s32);
void MTX_Scale43(void *,s32,s32,s32);void MTX_TransApply43(void *,void *,s32,s32,s32);
void MTX_Concat43(void *,void *,void *);void MTX_Copy43(void *,void *);void GX_LoadMatrix4x3(void *);
void SetGxPolygonAttr(s32,s32);void func_020870dc(s32,s32,s32,s32,s32,s32,s32,s32);
void DrawTexturedQuadUV(s32,s32,s32,s32,s32,s32,s32,s32,s32);void ResetGxTextureParams(void);
void DrawGxLine(s32,s32,s32,s32,s32,s32);void DrawGxRectFrame(s32,s32,s32,s32,s32,s32);
void DrawTexturedQuadCorners(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
void MTX_RotZ43(void *,s32,s32);void SetGxTextureParams(s32,s32,s32,s32,s32);void GX_MultMatrix4x3(void *);s32 GetDigitCount(s32);
s32 qp[12],qr[12],q2[12],q1[12],qt[12],qs[12],qm[12],q0[12],pivot[12],tr[12],sz[12],rot[12],mat[12],p2[12],p1[12],p0[12],d[12],c[12],b[12],a[12];s32 j,k,n,value,spacing,tex,flags,cx,cy,amount;void *link,*node; s32 scale,i,x,y,h,w,bottom,top;void *entry;
volatile u32 *gx=(volatile u32 *)0x04000440;
MTX_Identity43(a);MTX_Identity43(b);MTX_Identity43(c);
scale=FX_Div(4096,M2C_FIELD(arg0,s32 *,64));
M2C_FIELD(arg0,s16 *,68)=M2C_FIELD(arg0,s16 *,72)-((M2C_FIELD(arg0,s16 *,72)-M2C_FIELD(arg0,s16 *,68))*7)/8;
M2C_FIELD(arg0,s16 *,70)=M2C_FIELD(arg0,s16 *,74)-((M2C_FIELD(arg0,s16 *,74)-M2C_FIELD(arg0,s16 *,70))*7)/8;
switch(M2C_FIELD(arg0,u8 *,56)){
case 0:break;
case 1:M2C_FIELD(arg0,s16 *,76)=48-((48-M2C_FIELD(arg0,s16 *,76))*4)/5;M2C_FIELD(arg0,s16 *,78)=32-((32-M2C_FIELD(arg0,s16 *,78))*4)/5;break;
case 2:M2C_FIELD(arg0,s16 *,76)=-((-M2C_FIELD(arg0,s16 *,76)*7)/8);M2C_FIELD(arg0,s16 *,78)=-((-M2C_FIELD(arg0,s16 *,78)*7)/8);break;
}
if(M2C_FIELD(arg0,s32 *,64)==2048||M2C_FIELD(arg0,s32 *,64)==4096){
if(M2C_FIELD(arg0,s16 *,80)<96-Divide(M2C_FIELD(arg0,s16 *,68)*M2C_FIELD(arg0,s32 *,64),4096))M2C_FIELD(arg0,s16 *,80)=96-Divide(M2C_FIELD(arg0,s16 *,68)*M2C_FIELD(arg0,s32 *,64),4096);
if(M2C_FIELD(arg0,s16 *,82)<57-Divide(M2C_FIELD(arg0,s16 *,70)*M2C_FIELD(arg0,s32 *,64),4096))M2C_FIELD(arg0,s16 *,82)=57-Divide(M2C_FIELD(arg0,s16 *,70)*M2C_FIELD(arg0,s32 *,64),4096);
if(M2C_FIELD(arg0,s16 *,80)>160-Divide(M2C_FIELD(arg0,s16 *,68)*M2C_FIELD(arg0,s32 *,64),4096))M2C_FIELD(arg0,s16 *,80)=160-Divide(M2C_FIELD(arg0,s16 *,68)*M2C_FIELD(arg0,s32 *,64),4096);
if(M2C_FIELD(arg0,s16 *,82)>95-Divide(M2C_FIELD(arg0,s16 *,70)*M2C_FIELD(arg0,s32 *,64),4096))M2C_FIELD(arg0,s16 *,82)=95-Divide(M2C_FIELD(arg0,s16 *,70)*M2C_FIELD(arg0,s32 *,64),4096);
}
if(M2C_FIELD(arg0,s32 *,64)==2048||M2C_FIELD(arg0,s32 *,64)==4096){
if(M2C_FIELD(arg0,s16 *,68)<0)M2C_FIELD(arg0,s16 *,68)=0;
if(M2C_FIELD(arg0,s16 *,70)<0)M2C_FIELD(arg0,s16 *,70)=0;
if(M2C_FIELD(arg0,s16 *,68)>512)M2C_FIELD(arg0,s16 *,68)=512;
if(M2C_FIELD(arg0,s16 *,70)>304)M2C_FIELD(arg0,s16 *,70)=304;
if(M2C_FIELD(arg0,s16 *,80)<256-Divide(M2C_FIELD(arg0,s32 *,64)*512,4096))M2C_FIELD(arg0,s16 *,80)=256-Divide(M2C_FIELD(arg0,s32 *,64)*512,4096);
if(M2C_FIELD(arg0,s16 *,82)<192-Divide(M2C_FIELD(arg0,s32 *,64)*344,4096))M2C_FIELD(arg0,s16 *,82)=192-Divide(M2C_FIELD(arg0,s32 *,64)*344,4096);
if(M2C_FIELD(arg0,s16 *,80)>0)M2C_FIELD(arg0,s16 *,80)=0;
if(M2C_FIELD(arg0,s16 *,82)>0)M2C_FIELD(arg0,s16 *,82)=0;
}
gx[0]=0;GX_SetOrthoProjection(0,192,0,256,-1000,0,4096,1,0);
MTX_Scale43(a,M2C_FIELD(arg0,s32 *,64),M2C_FIELD(arg0,s32 *,64),4096);
y=M2C_FIELD(arg0,s16 *,82);x=M2C_FIELD(arg0,s16 *,80);MTX_Identity43(b);MTX_TransApply43(b,b,x,y,0);
MTX_Identity43(d);MTX_Concat43(a,b,d);MTX_Copy43(d,c);
gx[0]=3;gx[5]=0;gx[0]=2;GX_LoadMatrix4x3(c);
{volatile u32 *cmd=(volatile u32 *)0x04000484;cmd[0]=0x20000000;cmd[-14]=0;cmd[-16]=0;}
SetGxPolygonAttr(0,31);func_020870dc(4,512,512,0,0,0,0,0);
DrawTexturedQuadUV(0,0,0,512,304,0,0,512,304);
SetGxPolygonAttr(0,31);ResetGxTextureParams();
DrawGxLine(0,M2C_FIELD(arg0,s16 *,70),512,M2C_FIELD(arg0,s16 *,70),2,32767);
DrawGxLine(M2C_FIELD(arg0,s16 *,68),0,M2C_FIELD(arg0,s16 *,68),304,2,32767);
x=256;y=152;w=0;h=0;entry=RenderSelection(M2C_FIELD(arg0,void **,92));
if(entry){w=M2C_FIELD(arg0,s16 *,76)/2;h=M2C_FIELD(arg0,s16 *,78)/2;x=M2C_FIELD(entry,s16 *,0);y=M2C_FIELD(entry,s16 *,2);}
if(w>0||h>0){SetGxPolygonAttr(0,31);ResetGxTextureParams();if(M2C_FIELD(arg0,s32 *,64)==4096)DrawGxRectFrame(x-w,y-h,x+w,y+h,1,32767);else DrawGxRectFrame(x-w,y-h,x+w-1,y+h-1,1,32767);}
gx[0]=3;gx[1]=0;{u16 phase=M2C_FIELD(arg0,u16 *,60);gx[5]=0;gx[12]=-((u32)((phase>>2)<<24)>>8);gx[12]=(u32)((phase>>3)<<24)>>8;gx[12]=0;}
if(M2C_FIELD(arg0,u8 *,57)){SetGxPolygonAttr(4,4);func_020870dc(3,256,256,6144,17,1,0,1);top=y-h;
DrawTexturedQuadCorners(0,0,512,0,0,top,512,top,4,0,0,512,top);bottom=y+h+1;
DrawTexturedQuadCorners(0,bottom,512,bottom,0,304,512,304,4,0,bottom,512,304);
DrawTexturedQuadCorners(0,top,x-w,top,0,bottom,x-w,bottom,4,0,top,x-w,bottom);
DrawTexturedQuadCorners(x+w+1,top,512,top,x+w+1,bottom,512,bottom,4,x+w+1,top,512,bottom);
}else{SetGxPolygonAttr(4,16);func_020870dc(3,256,256,5120,16,1,0,0);top=y-h;
DrawTexturedQuadCorners(0,0,512,0,0,top,512,top,4,0,0,512,top);bottom=y+h+1;
DrawTexturedQuadCorners(0,bottom,512,bottom,0,304,512,304,4,0,bottom,512,304);
DrawTexturedQuadCorners(0,top,x-w,top,0,bottom,x-w,bottom,4,0,top,x-w,bottom);
DrawTexturedQuadCorners(x+w+1,top,512,top,x+w+1,bottom,512,bottom,4,x+w+1,top,512,bottom);
}
*(volatile u32 *)0x04000448=1;gx[0]=2;SetGxPolygonAttr(5,12);ResetGxTextureParams();
{
s32 i_0,j_0,k_0,n_0,value_0,spacing_0,tex_0,flags_0,cx_0,cy_0,amount_0;void *link_0,*node_0;
for(i_0=0;i_0<64;i_0++){
node_0=RenderEntry(M2C_FIELD(arg0,void **,92),i_0);
if((u8)((M2C_FIELD(node_0,u8 *,4)&4)!=0))continue;
if(!(u8)((M2C_FIELD(node_0,u8 *,4)&1)!=0))continue;
MTX_Identity43(pivot);MTX_Identity43(tr);MTX_Identity43(sz);MTX_Identity43(rot);MTX_Identity43(mat);
amount_0=M2C_FIELD(node_0,s32 *,12);cx_0=M2C_FIELD(node_0,s16 *,0);cy_0=M2C_FIELD(node_0,s16 *,2);if(!amount_0)continue;
link_0=0;for(j_0=0;j_0<4;j_0++){void *candidate=M2C_FIELD(node_0,void **,16+j_0*4);if(candidate&&(u8)(!(u8)((M2C_FIELD(candidate,u8 *,4)&4)!=0))){link_0=candidate;break;}}
if(!link_0||!(u8)((M2C_FIELD(link_0,u8 *,4)&1)!=0))continue;
if(M2C_FIELD(link_0,s16 *,0)>cx_0){MTX_Identity43(pivot);MTX_TransApply43(pivot,pivot,0,-4,0);MTX_Scale43(sz,(amount_0*64)/8,4096,4096);MTX_RotZ43(rot,gSinCosTable[0],gSinCosTable[1]);MTX_Identity43(tr);MTX_TransApply43(tr,tr,cx_0,cy_0,0);}
if(M2C_FIELD(link_0,s16 *,0)<cx_0){MTX_Identity43(pivot);MTX_TransApply43(pivot,pivot,0,-4,0);MTX_Scale43(sz,(amount_0*64)/8,4096,4096);MTX_RotZ43(rot,gSinCosTable180Deg[0],gSinCosTable180Deg[1]);MTX_Identity43(tr);MTX_TransApply43(tr,tr,cx_0,cy_0,0);}
if(M2C_FIELD(link_0,s16 *,2)>cy_0){MTX_Identity43(pivot);MTX_TransApply43(pivot,pivot,0,-4,0);MTX_Scale43(sz,(amount_0*38)/8,4096,4096);MTX_RotZ43(rot,gSinCosTable90Deg[0],gSinCosTable90Deg[1]);MTX_Identity43(tr);MTX_TransApply43(tr,tr,cx_0,cy_0,0);}
if(M2C_FIELD(link_0,s16 *,2)<cy_0){MTX_Identity43(pivot);MTX_TransApply43(pivot,pivot,0,-4,0);MTX_Scale43(sz,(amount_0*38)/8,4096,4096);MTX_RotZ43(rot,gSinCosTable270Deg[0],gSinCosTable270Deg[1]);MTX_Identity43(tr);MTX_TransApply43(tr,tr,cx_0,cy_0,0);}
MTX_Identity43(p0);MTX_Concat43(pivot,sz,p0);MTX_Identity43(p1);MTX_Concat43(p0,rot,p1);MTX_Identity43(p2);MTX_Concat43(p1,tr,p2);MTX_Copy43(p2,mat);
SetGxTextureParams(3,8,8,7424,24);*(volatile u32 *)0x04000444=0;gx[0]=2;GX_MultMatrix4x3(mat);
DrawTexturedQuadUV(0,0,5,8,8,0,0,8,8);*(volatile u32 *)0x04000448=1;
}
}
{
s32 i_1,j_1,k_1,n_1,value_1,spacing_1,tex_1,flags_1,cx_1,cy_1,amount_1;void *link_1,*node_1;
SetGxPolygonAttr(0,31);
for(i_1=0;i_1<64;i_1++){
node_1=RenderEntry(M2C_FIELD(arg0,void **,92),i_1);
MTX_Identity43(qt);MTX_Identity43(qs);MTX_Identity43(qm);
tex_1=M2C_FIELD(node_1,u8 *,5)*32;if((u8)((M2C_FIELD(node_1,u8 *,4)&2)!=0))tex_1+=16;
cx_1=M2C_FIELD(node_1,s16 *,0);cy_1=M2C_FIELD(node_1,s16 *,2);
if(!(u8)((M2C_FIELD(node_1,u8 *,4)&1)!=0))continue;
amount_1=Divide(scale*M2C_FIELD(node_1,s32 *,8),4096);
MTX_Scale43(qs,amount_1,amount_1,4096);MTX_Identity43(qt);MTX_TransApply43(qt,qt,cx_1,cy_1,0);MTX_Identity43(q0);MTX_Concat43(qs,qt,q0);MTX_Copy43(q0,qm);
*(volatile u32 *)0x04000444=0;gx[0]=2;GX_MultMatrix4x3(qm);
flags_1=0;if(M2C_FIELD(node_1,u8 *,5)!=0)flags_1=2;if((u8)((M2C_FIELD(node_1,u8 *,4)&4)!=0))flags_1++;
SetGxTextureParams(3,256,32,7168,flags_1+18);DrawTexturedQuadUV(-8,-8,6,16,16,tex_1,0,tex_1+16,16);
if(amount_1==4096&&(gFrameCounter&63)<48){SetGxTextureParams(3,256,32,7168,22);
if((u8)((M2C_FIELD(node_1,u8 *,4)&16)!=0))DrawTexturedQuadUV(2,6,6,32,8,224,8,256,16);
if((u8)((M2C_FIELD(node_1,u8 *,4)&8)!=0))DrawTexturedQuadUV(2,6,6,32,8,224,0,256,8);
}
*(volatile u32 *)0x04000444=1;
}
}
{
s32 i_2,j_2,k_2,n_2,value_2,spacing_2,tex_2,flags_2,cx_2,cy_2,amount_2;void *link_2,*node_2;
SetGxPolygonAttr(0,31);
for(i_2=0;i_2<64;i_2++){
node_2=RenderEntry(M2C_FIELD(arg0,void **,92),i_2);
MTX_Identity43(qp);MTX_Identity43(qr);MTX_Identity43(q2);
value_2=M2C_FIELD(node_2,u8 *,6);cx_2=M2C_FIELD(node_2,s16 *,0);cy_2=M2C_FIELD(node_2,s16 *,2);tex_2=0;spacing_2=8;n_2=GetDigitCount(value_2);
if(!(u8)((M2C_FIELD(node_2,u8 *,4)&1)!=0)||scale!=4096)continue;
if((u8)((M2C_FIELD(node_2,u8 *,4)&2)!=0)){spacing_2=12;tex_2=16;}
cx_2-=((n_2+1)*spacing_2)/2;MTX_Identity43(qp);MTX_TransApply43(qp,qp,cx_2,cy_2-20,0);MTX_Identity43(q1);MTX_Concat43(qr,qp,q1);MTX_Copy43(q1,q2);
SetGxTextureParams(3,256,32,7296,23);*(volatile u32 *)0x04000444=0;gx[0]=2;GX_MultMatrix4x3(q2);
flags_2=(u8)((M2C_FIELD(node_2,u8 *,4)&4)!=0)?192:176;
DrawTexturedQuadUV(0,0,8,16,16,flags_2,tex_2,flags_2+16,tex_2+16);
for(j_2=0;j_2<n_2;j_2++){k_2=(value_2%10)*16;DrawTexturedQuadUV((n_2-j_2)*spacing_2,0,8,16,16,k_2,tex_2,k_2+16,tex_2+16);value_2/=10;}
*(volatile u32 *)0x04000448=1;
}
}
*(volatile u32 *)0x04000480=32767;*(volatile u32 *)0x04000448=1;M2C_FIELD(arg0,u16 *,60)++;
}
#pragma pop
