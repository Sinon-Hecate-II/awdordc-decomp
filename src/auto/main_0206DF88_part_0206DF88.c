/* Split from main_0206DF88.c; original range 0x0206DF88–0x0206E08C. */
#include "common.h"

/* copysign: return |x| with the sign of y (the soft-float code uses it to
 * put a sign on a magnitude, e.g. Copysign(1.0e300, x) for 1e300 with x's sign). */
double Copysign(double x, double y) {
    ((u32 *)&x)[1] = (((u32 *)&x)[1] & 0x7fffffff) | (((u32 *)&y)[1] & 0x80000000);
    return x;
}

/* Return the magnitude of `x`: same double with its sign bit cleared. */
double Fabs(double x) { ((u32 *)&x)[1] &= 0x7fffffff; return x; }

/* frexp: split `value` into a mantissa in [0.5, 1) and the exponent `exponent`
 * it is scaled by, so value == mantissa * 2^exponent.  Zero, infinity and NaN
 * come back unchanged with exponent 0; a subnormal is first scaled up by 2^54
 * (18014398509481984.0) and its exponent corrected by -54. */
double Frexp(double value,s32 *exponent) {
 double RuntimeDoubleMultiply(double,double);
 s32 absHigh,highWord,lowWord;
 highWord=((s32 *)&value)[1]; absHigh=highWord & 0x7fffffff; *exponent=0; lowWord=((s32 *)&value)[0];
 if(absHigh>=0x7ff00000 || (absHigh|lowWord)==0) return value;
 if(absHigh<0x100000) { value=RuntimeDoubleMultiply(value,18014398509481984.0); *exponent=-54; highWord=((s32 *)&value)[1]; absHigh=highWord & 0x7fffffff; }
 *exponent += (absHigh>>20)-1022;
 ((u32 *)&value)[1]=(highWord & 0x800fffff) | 0x3fe00000;
 return value;
}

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
void DecimalFromDigitString(u8 *p,s8 *digitString,s16 exponent);

/* Store 2^exponent as a DecimalNumber.  The small exponents -64, -53, -32,
 * -16 and -8..8 come from precomputed digit strings (2^-64 is the smallest
 * power the soft-float code needs); any other exponent is halved and computed
 * recursively, squared, and for an odd exponent multiplied once more by 2
 * (positive) or by 0.5 (negative). */
void DecimalFromPowerOfTwo(DecimalNumber *out, s32 exponent);

/* Compare two digits BCD values: header byte +0 is the sign, +2 the exponent,
 * +4 the digit count and +5.. the most significant first digits. Equal when
 * both are zero, or the sign, exponent and digits (after trailing zeros are
 * dropped) agree. */
s32 Bcd_IsEqual(void *a,void *b);

/* Orders two BCD digit strings (sign at +0, exponent at +2, digit count at +4,
 * most significant digit first at +5): a zero value sorts first, then the
 * smaller exponent, then the smaller digit sequence. Returns 1 when a < b. */
s32 func_0206eb30(void *a, void *b);

#pragma optimization_level 2
void func_0206ec10(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
