/* Split from main_0206DF88.c; original range 0x0206E630–0x0206EC10. */
#include "common.h"

/* copysign: return |x| with the sign of y (the soft-float code uses it to
 * put a sign on a magnitude, e.g. Copysign(1.0e300, x) for 1e300 with x's sign). */
double Copysign(double x, double y);

/* Return the magnitude of `x`: same double with its sign bit cleared. */
double Fabs(double x);

/* frexp: split `value` into a mantissa in [0.5, 1) and the exponent `exponent`
 * it is scaled by, so value == mantissa * 2^exponent.  Zero, infinity and NaN
 * come back unchanged with exponent 0; a subnormal is first scaled up by 2^54
 * (18014398509481984.0) and its exponent corrected by -54. */
double Frexp(double value,s32 *exponent);

double _dadd(double,double);
s32 ClassifyDouble(double);
/* scalbn: return x * 2^scale, splitting the scaling into two steps and going
   through the soft-float multiply/copysign helpers at the overflow and
   underflow limits (2^54 steps for subnormals). */
double ScaleDoubleByExp(double x, s32 scale);

/* pow: raise `base` to `exponent` (a thin veneer over the fdlibm RuntimeDoublePow). */
double Pow(double base, double exponent);

/* Decide whether rounding a DecimalNumber at digit `i` rounds up (1) or down
 * (-1): a digit above 5 rounds up and below 5 rounds down, while an exact 5
 * rounds to even (up only when the preceding digit is odd), after checking that
 * every following digit is zero. */
s32 DecimalShouldRoundUp(u8 *p, s32 i);

#pragma optimization_level 3
void DecimalIncrementDigits(u8 *p, s32 n);
#pragma optimization_level reset
/* Empty placeholder among the soft-float coordinate/decimal helpers: its shipped
 * body is a bare `bx lr` and nothing calls or patches it, so its original purpose
 * is not recoverable. */
void func_0206e39c(void);

/* Round a decimal number to its first `digits` digits: leave it alone when it is
 * shorter, otherwise keep those digits and, when the dropped part rounds up
 * (DecimalShouldRoundUp), increment them. */
void RoundDecimalToDigits(DecimalNumber *number, s32 digits);

u64 _ll_udiv(u64,u64);
u64 func_02072094(u64,u64);
/* Stores the unsigned 64-bit `value` in `p` as a decimal number: converts it
 * digit by digit (least significant first, growing the digit count), reverses
 * the digits in place and sets the exponent to the digit count minus one. */
void DecimalFromU64(DecimalNumber *p, u64 value);

#pragma scheduling off
void DecimalMultiply(u8 *arg0, u8 *arg1, u8 *arg2);
#pragma scheduling reset
/* Build a DecimalNumber from the ASCII digit string digitString (at most 32
 * digits): copy the digits and set their count and the decimal exponent, then
 * round the digits that did not fit (past 5 rounds up, exactly 5 rounds to even,
 * below 5 truncates; the dropped digit is compared as the raw character, as the
 * original does). */
void DecimalFromDigitString(u8 *p,s8 *digitString,s16 exponent) {
 DecimalNumber *number=(DecimalNumber *)p;
 s32 n=0;
 number->exponent=exponent; number->sign=0;
 while(n<32 && *digitString) { number->digits[n++]=*digitString++-'0'; }
 number->length=n;
 if(*digitString==0)return;
 if(*digitString<5)return;
 if(*digitString<=5) {
 {s32 c=digitString[1]; digitString++;
 while(c) { if(c!='0')goto round; c=*++digitString; }}
 n--; if(!(number->digits[n]&1))return;
 }
round:
 DecimalIncrementDigits(p,number->length);
}

/* Store 2^exponent as a DecimalNumber.  The small exponents -64, -53, -32,
 * -16 and -8..8 come from precomputed digit strings (2^-64 is the smallest
 * power the soft-float code needs); any other exponent is halved and computed
 * recursively, squared, and for an odd exponent multiplied once more by 2
 * (positive) or by 0.5 (negative). */
void DecimalFromPowerOfTwo(DecimalNumber *out, s32 exponent) {
    extern s8 gPow2Neg64Digits[];
    extern s8 gPow2Neg53Digits[];
    extern s8 gPow2Neg32Digits[];
    extern s8 gPow2Neg16Digits[];
    extern s8 gPow2Neg8Digits[];
    extern s8 gPow2Neg7Digits[];
    extern s8 gPow2Neg6Digits[];
    extern s8 gPow2Neg5Digits[];
    extern s8 gPow2Neg4Digits[];
    extern s8 gPow2Neg3Digits[];
    extern s8 gPow2Neg2Digits[];
    extern s8 gPow2Neg1Digits[];
    extern s8 gPow2ZeroDigits[];
    extern s8 gPow2OneDigits[];
    extern s8 gPow2TwoDigits[];
    extern s8 gPow2ThreeDigits[];
    extern s8 gPow2FourDigits[];
    extern s8 gPow2FiveDigits[];
    extern s8 gPow2SixDigits[];
    extern s8 gPow2SevenDigits[];
    extern s8 gPow2EightDigits[];
    DecimalNumber power;
    DecimalNumber squared;

    switch (exponent) {
    case -64:
        DecimalFromDigitString((u8 *)out, gPow2Neg64Digits, -20);
        return;
    case -53:
        DecimalFromDigitString((u8 *)out, gPow2Neg53Digits, -16);
        return;
    case -32:
        DecimalFromDigitString((u8 *)out, gPow2Neg32Digits, -0xA);
        return;
    case -16:
        DecimalFromDigitString((u8 *)out, gPow2Neg16Digits, -5);
        return;
    case -8:
        DecimalFromDigitString((u8 *)out, gPow2Neg8Digits, -3);
        return;
    case -7:
        DecimalFromDigitString((u8 *)out, gPow2Neg7Digits, -3);
        return;
    case -6:
        DecimalFromDigitString((u8 *)out, gPow2Neg6Digits, -2);
        return;
    case -5:
        DecimalFromDigitString((u8 *)out, gPow2Neg5Digits, -2);
        return;
    case -4:
        DecimalFromDigitString((u8 *)out, gPow2Neg4Digits, -2);
        return;
    case -3:
        DecimalFromDigitString((u8 *)out, gPow2Neg3Digits, -1);
        return;
    case -2:
        DecimalFromDigitString((u8 *)out, gPow2Neg2Digits, -1);
        return;
    case -1:
        DecimalFromDigitString((u8 *)out, gPow2Neg1Digits, -1);
        return;
    case 0:
        DecimalFromDigitString((u8 *)out, gPow2ZeroDigits, 0);
        return;
    case 1:
        DecimalFromDigitString((u8 *)out, gPow2OneDigits, 0);
        return;
    case 2:
        DecimalFromDigitString((u8 *)out, gPow2TwoDigits, 0);
        return;
    case 3:
        DecimalFromDigitString((u8 *)out, gPow2ThreeDigits, 0);
        return;
    case 4:
        DecimalFromDigitString((u8 *)out, gPow2FourDigits, 1);
        return;
    case 5:
        DecimalFromDigitString((u8 *)out, gPow2FiveDigits, 1);
        return;
    case 6:
        DecimalFromDigitString((u8 *)out, gPow2SixDigits, 1);
        return;
    case 7:
        DecimalFromDigitString((u8 *)out, gPow2SevenDigits, 2);
        return;
    case 8:
        DecimalFromDigitString((u8 *)out, gPow2EightDigits, 2);
        return;
    default:
        break;
    }

    DecimalFromPowerOfTwo(&power, (s32)(exponent + (((u32)exponent & 0x80000000U) >> 31)) >> 1);
    DecimalMultiply((u8 *)out, (u8 *)&power, (u8 *)&power);
    if (!(exponent & 1))
        return;
    squared = *out;
    if (exponent > 0)
        DecimalFromDigitString((u8 *)&power, gPow2OneDigits, 0);
    else
        DecimalFromDigitString((u8 *)&power, gPow2Neg1Digits, -1);
    DecimalMultiply((u8 *)out, (u8 *)&squared, (u8 *)&power);
}

/* Compare two digits BCD values: header byte +0 is the sign, +2 the exponent,
 * +4 the digit count and +5.. the most significant first digits. Equal when
 * both are zero, or the sign, exponent and digits (after trailing zeros are
 * dropped) agree. */
s32 Bcd_IsEqual(void *a,void *b){
s32 i,n;u8 x,y,z;
x=M2C_FIELD(a,u8*,5);
if(x==0)return M2C_FIELD(b,u8*,5)==0;
if(M2C_FIELD(b,u8*,5)==0)return x==0;
if(M2C_FIELD(a,s16*,2)==M2C_FIELD(b,s16*,2)){
y=M2C_FIELD(a,u8*,4);z=M2C_FIELD(b,u8*,4);i=0;n=y;
if((s32)y>(s32)z)n=z;
for(;i<n;i++){if(M2C_FIELD(a+i,u8*,5)!=M2C_FIELD(b+i,u8*,5))return 0;}
if(n==y)a=b;
for(;i<M2C_FIELD(a,volatile u8*,4);i++){if(M2C_FIELD(a+i,u8*,5)!=0)return 0;}
return 1;
}
return 0;
}

/* Orders two BCD digit strings (sign at +0, exponent at +2, digit count at +4,
 * most significant digit first at +5): a zero value sorts first, then the
 * smaller exponent, then the smaller digit sequence. Returns 1 when a < b. */
s32 func_0206eb30(void *a, void *b) {
    s16 expA, expB;
    s32 i, count;
    s32 countB;
    u32 countA;
    u8 digitA, digitB;

    if (!M2C_FIELD(a, u8 *, 5)) return M2C_FIELD(b, u8 *, 5) != 0;
    if (!M2C_FIELD(b, u8 *, 5)) return 0;
    expB = M2C_FIELD(b, s16 *, 2);
    expA = M2C_FIELD(a, s16 *, 2);
    if (expA == expB) {
        countA = M2C_FIELD(a, u8 *, 4);
        countB = M2C_FIELD(b, u8 *, 4);
        i = 0;
        count = countA;
        if ((s32)countA > (s32)countB) count = countB;
        if (count > 0) do {
            digitB = M2C_FIELD(b + i, u8 *, 5);
            digitA = M2C_FIELD(a + i, u8 *, 5);
            if (digitA < digitB) return 1;
            if (digitB < digitA) return 0;
            i++;
        } while (i < count);
        if (count == countA && i < countB) {
            do {
                if (M2C_FIELD(b + i, u8 *, 5) != 0) return 1;
                i++;
            } while (i < M2C_FIELD(b, volatile u8 *, 4));
        }
        return 0;
    }
    return expA < expB;
}

#pragma optimization_level 2
void func_0206ec10(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
