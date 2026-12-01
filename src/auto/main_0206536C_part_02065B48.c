/* Split from main_0206536C.c; original range 0x02065B48–0x02066320. */
#include "common.h"

extern const u16 gCharClassTable[];
static inline int FormatDigit(int ch) {
    return (ch < 0 || ch >= 128) ? 0 : gCharClassTable[ch] & 8;
}

typedef struct { u8 a,b,c,d,e,f,g,h; s32 width,precision; } HexFormat;
typedef struct { u8 v[6]; } HexText6;
typedef struct { u8 v[5]; } HexText5;
typedef struct { u8 v[4]; } HexText4;
typedef struct { u8 a,b; } HexPair;
extern HexText6 data_02100514;
extern HexText5 data_0210051c,data_02100524,data_02100534,data_0210053c;
extern HexText4 data_0210052c,data_02100530,data_02100544,data_02100548;
char *FormatIntegerNarrow(int,char *,HexFormat);
void FormatDoubleAsDecimal();
double Fabs(double);

#pragma opt_common_subs off
char *func_0206536c(char *input, s32 **args, HexFormat *out);

/* Format a 32-bit integer as narrow text for the printf conversions d/i/o/u/x/X,
   applying alternate form, zero padding, precision and sign.  Digits are written
   backwards from `end`; returns their start, or 0 if the result would not fit
   the caller's 512-byte buffer. */
char *FormatIntegerNarrow(int value, char *end, HexFormat fmt);

#pragma opt_scheduling off
char *func_02065b48(u64 n,char *end,HexFormat f) {
char *p=end; int alt,conv,width,sign,precision; u64 base; int negative=0,count=0,digit;
*--p=0;
precision=f.precision;alt=f.d;conv=f.f;width=f.width;sign=f.b;
if(n==0 && precision==0 && (!alt || conv!='o'))return p;
switch(conv) {
case 'd':case 'i':base=10;if((s64)n<0){if(n!=0x8000000000000000ULL)n=-n;negative=1;}break;
case 'o':sign=0;base=8;break;
case 'u':sign=0;base=10;break;
case 'x':case 'X':sign=0;base=16;break;
}
do {digit=n%base;n/=base;if(digit<10)digit+='0';else if(conv=='x')digit+=87;else digit+=55;*--p=digit;count++;}while(n!=0);
if(base==8 && alt && *p!='0'){*--p='0';count++;}
if(f.a==2){precision=width;if(negative || sign)precision--;if(base==16 && alt)precision-=2;}
if(precision+(end-p)>509)return 0;
while(count<precision){*--p='0';count++;}
if(base==16 && alt){p[-1]=conv;p[-2]='0';p-=2;}
if(negative)*--p='-';else if(sign==1)*--p='+';else if(sign==2)*--p=' ';
return p;
}
#pragma opt_scheduling on
char *func_02065e44(double value,char *end,HexFormat fmt) {
 char *p=end;
 int precision=fmt.precision;
 u8 spec=fmt.f,alt=fmt.d,sign=fmt.b;
 HexFormat f;
 u8 decimal[40],conv[4];
 int i,bit,n;
 u8 digit;
 s8 tmp;
 u8 *bytes;
 if(precision>509)return 0;
 conv[0]=0;*(u16 *)(conv+2)=32;
 FormatDoubleAsDecimal(conv,value,decimal);
 if(Fabs(value)==0.0){p=end-6;{ const u8 *src=(const u8 *)&data_02100514;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;a=src[4];b=src[5];p[4]=a;p[5]=b;}return p;}
 if(decimal[5]=='I'){
 if(*(s8 *)decimal){p=end-5;if(spec=='A'){{ const u8 *src=(const u8 *)&data_0210051c;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;a=src[4];p[4]=a;}return p;}else {{ const u8 *src=(const u8 *)&data_02100524;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;a=src[4];p[4]=a;}return p;}}
 p=end-4;if(spec=='A'){{ const u8 *src=(const u8 *)&data_0210052c;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;}return p;}else {{ const u8 *src=(const u8 *)&data_02100530;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;}return p;}
 }
 if(decimal[5]=='N'){
 if(*(s8 *)decimal){p=end-5;if(spec=='A'){{ const u8 *src=(const u8 *)&data_02100534;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;a=src[4];p[4]=a;}return p;}else {{ const u8 *src=(const u8 *)&data_0210053c;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;a=src[4];p[4]=a;}return p;}}
 p=end-4;if(spec=='A'){{ const u8 *src=(const u8 *)&data_02100544;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;}return p;}else {{ const u8 *src=(const u8 *)&data_02100548;u8 a,b;a=src[0];b=src[1];p[0]=a;p[1]=b;a=src[2];b=src[3];p[2]=a;p[3]=b;}return p;}
 }
 bytes=(u8 *)&value;
 f.a=1;f.b=1;f.c=0;f.d=0;f.e=0;f.width=0;f.precision=1;f.f=100;
 for(i=0;i<4;i++){tmp=((s8 *)bytes)[i];((s8 *)bytes)[i]=((s8 *)bytes)[7-i];((s8 *)bytes)[7-i]=tmp;}
 p=FormatIntegerNarrow(((((u32)((u8 *)&value)[1]<<17)|((u32)((u8 *)&value)[0]<<25))>>21&0x7ff)-1023,end,f);
 *--p=spec=='a'?'p':'P';
 bit=precision*4+11;
 n=precision;
 while(n>=1){
 if(bit<64){
 int shift=7-(bit&7);
 digit=bytes[bit>>3]>>shift;
 if((bit&~7)!=((bit-4)&~7))digit=(u8)(digit | (bytes[(bit>>3)-1]<<8)>>shift);
 digit&=15;
 if(digit<10)digit+='0';
 else if(spec=='a')digit+=87;else digit+=55;
 }else digit='0';
 --n;*--p=digit;bit-=4;
 }
 if(precision || alt)*--p='.';
 p[-1]='1';p-=2;*p=spec=='a'?'x':'X';*--p='0';
 if(*(s8 *)decimal)*--p='-';else if(sign==1)*--p='+';else if(sign==2)*--p=' ';
 return p;
}
