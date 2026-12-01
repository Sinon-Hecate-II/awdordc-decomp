/* Split from main_02066320.c; original range 0x02066320–0x02066444. */
#include "common.h"
typedef struct { u8 a,b,c,d,e,f,g,h; s32 width,precision; } HexFormat;
typedef struct { s8 sign; s8 pad; s16 exp; u8 len; char digits[33]; } DecimalBD;
typedef struct { u8 mode; u8 pad; u16 digits; } DecimalFormBD;
typedef struct { u8 a,b; } HexPair;
extern const u16 gCharClassTable[];
extern u8 data_0210051c[],data_02100524[],data_0210052c[],data_02100530[],data_02100534[],data_0210053c[],data_02100544[],data_02100548[];

/* Rounds the decimal string in an object at the given digit position. */
void func_02066320(void *str, s32 pos) {
    s32 carry;
    s8 *tail;
    s8 *p;
    s8 digit;
    u8 len;
    s8 *start;
    if (pos < 0) {
zero:
        M2C_FIELD(str,s16 *,2)=0;
        M2C_FIELD(str,u8 *,4)=1;
        M2C_FIELD(str,s8 *,5)='0';
        return;
    }
    len=M2C_FIELD(str,u8 *,4);
    if (pos >= len) return;
    start=(s8 *)str+5;
    p=start+pos+1;
    digit=*--p-'0';
    if (digit == 5) {
        tail=start+len;
        do { --tail; } while (tail > p && *tail == '0');
        if (tail == p) carry=p[-1]&1;
        else carry=1;
    } else {
        carry=digit > 5;
    }
    if (pos != 0) {
        do {
            digit=(*--p-'0')+carry;
            carry=digit > 9;
            if (carry != 0 || digit == 0) {
                --pos;
            } else {
                *p=digit+'0';
                break;
            }
        } while (pos != 0);
    }
    if (carry != 0) {
        M2C_FIELD(str,s16 *,2)++;
        M2C_FIELD(str,u8 *,4)=1;
        M2C_FIELD(str,s8 *,5)='1';
        return;
    }
    if (pos == 0) goto zero;
    M2C_FIELD(str,u8 *,4)=pos;
}

#pragma scheduling off
#pragma opt_common_subs on
#pragma opt_propagation on
#pragma opt_strength_reduction on
char *func_02066444(double arg0, char *end, HexFormat fmt);
#pragma scheduling reset
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma optimization_level reset
