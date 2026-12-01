/* Split from main_0206536C.c; original range 0x0206536C–0x02065B48. */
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
char *func_0206536c(char *input, s32 **args, HexFormat *out) {
 char *format;
 HexFormat f;
 int ch;
 int active;
 int modifier;
 f.a=1; f.b=0; f.c=0; f.d=0; f.e=0; f.width=0; f.precision=0;
 format=input+1; ch=*format;
 if(ch=='%') { f.f=ch; *out=f; return format+1; }
 do {
 active=1;
  switch(ch) {
   case '-': f.a=0;break;
   case '+': f.b=1;break;
   case ' ': if(f.b!=1) f.b=2;break;
   case '#': f.d=1;break;
   case '0': if(f.a) f.a=2;break;
   default: active=0;break;
  }
  if(!active) break;
  ch=*++format;
 } while(1);
 if(ch=='*') {
  *args+=1; f.width=(*args)[-1];
  if(f.width<0) { f.a=0; f.width=-f.width; }
  ch=*++format;
 } else {
  while(FormatDigit(ch)) { f.width=f.width*10+(ch-'0'); ch=*++format; }
 }
 if(f.width>509) { f.f=255; *out=f; return format+1; }
 if(ch=='.') {
  ch=*++format;f.c=1;
  if(ch=='*') {
   *args+=1; f.precision=(*args)[-1];
   ch=*++format;
   if(f.precision<0) f.c=0;
  } else {
   while(FormatDigit(ch)) { f.precision=f.precision*10+(ch-'0'); ch=*++format; }
  }
 }
 modifier=1;
 switch(ch) {
 case 'h': f.e=2;if(format[1]=='h') { f.e=1;ch=*++format; }break;
 case 'l': f.e=3;if(format[1]=='l') { f.e=4;ch=*++format; }break;
 case 'L': f.e=9;break;
 case 'j': f.e=6;break;
 case 't': f.e=8;break;
 case 'z': f.e=7;break;
 default: modifier=0;break;
 }
 if(modifier) ch=*++format;
 f.f=ch;
 switch(ch) {
 case 'd':case 'i':case 'o':case 'u':case 'x':case 'X':
  if(f.e==9) f.f=255;
  else if(!f.c) f.precision=1;
  else if(f.a==2) f.a=1;
  break;
 case 'f':case 'F':
  if(f.e==2||f.e==6||f.e==7||f.e==8||f.e==4) f.f=255;
  else if(!f.c) f.precision=6;
  break;
 case 'a':case 'A':
  if(!f.c) f.precision=13;
  if(f.e==2||f.e==6||f.e==7||f.e==8||f.e==4||f.e==1) f.f=255;
  break;
 case 'g':case 'G':
  if(f.precision==0) f.precision=1;
 case 'e':case 'E':
  if(f.e==2||f.e==6||f.e==7||f.e==8||f.e==4||f.e==1) f.f=255;
  else if(!f.c) f.precision=6;
  break;
 case 'p': f.f='x'; f.d=1; f.e=3; f.precision=8;break;
 case 'c':
  if(f.e==3) f.e=5;
  else if(f.c || f.e!=0) f.f=255;
  break;
 case 's':
  if(f.e==3) f.e=5;
  else if(f.e) f.f=255;
  break;
 case 'n': if(f.e==9) f.f=255;break;
 default: f.f=255;break;
 }
 *out=f;
 return format+1;
}

/* Format a 32-bit integer as narrow text for the printf conversions d/i/o/u/x/X,
   applying alternate form, zero padding, precision and sign.  Digits are written
   backwards from `end`; returns their start, or 0 if the result would not fit
   the caller's 512-byte buffer. */
char *FormatIntegerNarrow(int value, char *end, HexFormat fmt) {
    s32 width;
    s32 negative = 0;
    u32 base;
    char *cursor = end;
    s32 digits = 0;
    s32 precision = fmt.precision;
    s32 digit;
    s32 sign;
    u8 conversion;
    u8 alternate;

    *--cursor = 0;
    alternate = fmt.d;
    conversion = fmt.f;
    width = fmt.width;
    sign = fmt.b;
    if (value == 0 && precision == 0) {
        if (!alternate || conversion != 'o') {
            return cursor;
        }
    }
    switch (conversion) {
    case 'd':
    case 'i':
        base = 10;
        if (value < 0) {
            if (value != (s32)0x80000000) {
                value = -value;
            }
            negative = 1;
        }
        break;
    case 'o':
        base = 8;
        sign = 0;
        break;
    case 'u':
        base = 10;
        sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        sign = 0;
        break;
    }
    do {
        digit = (u32)value % base;
        value = (u32)value / base;
        if (digit < 10) {
            digit += '0';
        } else if (conversion == 'x') {
            digit += 87;
        } else {
            digit += 55;
        }
        *--cursor = digit;
        ++digits;
    } while (value != 0);
    if (base == 8 && alternate && *cursor != '0') {
        *--cursor = '0';
        ++digits;
    }
    if (fmt.a == 2) {
        precision = width;
        if (negative || sign) {
            --precision;
        }
        if (base == 16 && alternate) {
            precision -= 2;
        }
    }
    if (precision + (end - cursor) > 509) {
        return 0;
    }
    while (digits < precision) {
        *--cursor = '0';
        ++digits;
    }
    if (base == 16 && alternate) {
        *--cursor = conversion;
        *--cursor = '0';
    }
    if (negative) {
        *--cursor = '-';
    } else if (sign == 1) {
        *--cursor = '+';
    } else if (sign == 2) {
        *--cursor = ' ';
    }
    return cursor;
}

#pragma opt_scheduling off
char *func_02065b48(u64 n,char *end,HexFormat f);
#pragma opt_scheduling on
char *func_02065e44(double value,char *end,HexFormat fmt);
