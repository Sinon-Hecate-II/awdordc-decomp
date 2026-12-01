/* Split from main_0206DF88.c; original range 0x0206EC10–0x0206EEB4. */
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
void func_0206ec10(void *arg0, void *arg1, void *arg2) {
    s32 temp_lr;
    s32 temp_r4_2;
    s32 temp_r6;
    int var_r5;
    u8 temp_r3_2;
    void *var_r1;
    void *var_r6;
    u16 temp_r3;
    u16 temp_r4;
    u8 *temp_r4_3;
    u8 *var_lr;
    u8 *var_r2;
    u8 *var_r3;
    u8 *var_ip;
    u8 *var_r4;
    u8 *var_r5_2;
    u8 *var_r5_3;
    u8 temp_r1_2;
    u8 temp_r1_3;
    u8 temp_r2_3;
    s32 var_r7;
    u8 temp_r5;
    u8 temp_r7;
    s32 var_r1_2;
    u8 *temp_r1;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_4;
    u8 *temp_r2_5;
    u8 *var_r3_2;

    var_r1 = arg1;
    var_r6 = arg0;
    var_r5 = 9;
    do {
        temp_r4 = M2C_FIELD(var_r1, u16 *, 0);
        temp_r3 = M2C_FIELD(var_r1, u16 *, 2);
        var_r1 += 4;
        var_r5--;
        M2C_FIELD(var_r6, u16 *, 0) = temp_r4;
        M2C_FIELD(var_r6, u16 *, 2) = temp_r3;
        var_r6 += 4;
    } while (var_r5 != 0);
    M2C_FIELD(var_r6,u16 *,0) = M2C_FIELD(var_r1,u16 *,0);
    if (M2C_FIELD(arg2, u8 *, 5) == 0) {
        return;
    }
    temp_r7 = M2C_FIELD(arg0, u8 *, 4);
    temp_r3_2 = M2C_FIELD(arg2, u8 *, 4);
    var_r1_2 = temp_r7;
    if ((s32) temp_r7 < (s32) temp_r3_2) {
        var_r1_2 = temp_r3_2;
    }
    temp_r6 = M2C_FIELD(arg0, s16 *, 2) - M2C_FIELD(arg2, s16 *, 2);
    var_r1_2 += temp_r6;
    if (var_r1_2 > 0x20) {
        var_r1_2 = 0x20;
    }
    if ((s32) temp_r7 < var_r1_2) {
        do {
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, volatile u8 *, 4) + 1);
            M2C_FIELD((arg0 + temp_r7), s8 *, 5) = 0;
            temp_r7 = M2C_FIELD(arg0,u8 *,4);
        } while ((s32) M2C_FIELD(arg0, u8 *, 4) < var_r1_2);
    }
    var_r3 = arg0 + 5;
    var_ip = var_r3 + var_r1_2;
    temp_r4_2 = M2C_FIELD(arg2, u8 *, 4) + temp_r6;
    if (temp_r4_2 < var_r1_2) {
        var_ip = var_r3 + temp_r4_2;
    }
    temp_r1 = arg2 + 5;
    var_lr = temp_r1 + ((var_ip - var_r3) - temp_r6);
    temp_r4_3 = var_lr;
    goto test_20;
loop_20:
    {
        var_ip -= 1;
        var_lr -= 1;
        if ((u32) M2C_FIELD(var_ip, u8 *, 0) < (u32) *var_lr) {
            var_r5_2 = var_ip - 1;
            if (M2C_FIELD(var_ip, u8 *, -1) == 0) {
                do {
                    var_r5_2--;
                } while (*var_r5_2 == 0);
            }
            if (var_r5_2 != var_ip) {
                do {
                    *var_r5_2 -= 1;
                    ++var_r5_2;
                    *var_r5_2 += 0xA;
                } while (var_r5_2 != var_ip);
            }
        }
        M2C_FIELD(var_ip, u8 *, 0) = (u8) (M2C_FIELD(var_ip, u8 *, 0) - *var_lr);
    }
test_20:
    if (((u32)var_ip > (u32)var_r3) && ((u32)var_lr > (u32)temp_r1)) goto loop_20;
    temp_r5 = M2C_FIELD(arg2, u8 *, 4);
    temp_lr = temp_r4_3 - temp_r1;
    if (temp_lr < (s32) temp_r5) {
        temp_r1_2 = *temp_r4_3;
        var_r7 = 0;
        if ((u32) temp_r1_2 < 5U) {
            var_r7 = 1;
            goto block_32;
        }
        if (temp_r1_2 == 5) {
            temp_r2 = arg2 + 5 + temp_r5;
            var_r4 = temp_r4_3 + 1;
            if ((u32) var_r4 < (u32) temp_r2) {
loop_28:
                if (*var_r4 == 0) {
                    var_r4 += 1;
                    if ((u32) var_r4 >= (u32) temp_r2) {
                        goto block_30;
                    }
                    goto loop_28;
                }
            } else {
block_30:
                temp_r2_2 = var_r3 + temp_lr + temp_r6;
                var_ip = temp_r2_2 - 1;
                if (M2C_FIELD(temp_r2_2, u8 *, -1) & 1) {
                    var_r7 = 1;
                }
                goto block_32;
            }
        } else {
block_32:
            if (var_r7 != 0) {
                if ((u32) M2C_FIELD(var_ip, u8 *, 0) < 1U) {
                    var_r2 = var_ip - 1;
                    if (M2C_FIELD(var_ip, u8 *, -1) == 0) {
                        do {
                            var_r2 -= 1;
                        } while (*var_r2 == 0);
                    }
                    if (var_r2 != var_ip) {
                        do {
                            *var_r2 -= 1;
                            var_r2 += 1;
                            *var_r2 += 0xA;
                        } while (var_r2 != var_ip);
                    }
                }
                M2C_FIELD(var_ip, u8 *, 0) = (u8) (M2C_FIELD(var_ip, u8 *, 0) - 1);
            }
        }
    }
    var_r5_3 = var_r3;
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        do {
            var_r5_3 += 1;
        } while (*var_r5_3 == 0);
    }
    if ((u32) var_r5_3 > (u32) var_r3) {
        temp_r2_3 = var_r5_3 - var_r3;
        M2C_FIELD(arg0, s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 2) - temp_r2_3);
        temp_r2_4 = var_r3 + M2C_FIELD(arg0, u8 *, 4);
        if ((u32) var_r5_3 < (u32) temp_r2_4) {
            do {
                temp_r1_3 = *var_r5_3;
                var_r5_3 += 1;
                var_r3 += 1;
                *var_r3 = temp_r1_3;
            } while ((u32) var_r5_3 < (u32) temp_r2_4);
        }
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) - temp_r2_3);
    }
    temp_r2_5 = arg0 + 5;
    var_r3_2 = temp_r2_5 + M2C_FIELD(arg0, u8 *, 4);
    if ((u32) var_r3_2 > (u32) temp_r2_5) {
loop_46:
        var_r3_2 -= 1;
        if (*var_r3_2 == 0) {
            if ((u32) var_r3_2 > (u32) temp_r2_5) {
                goto loop_46;
            }
        }
    }
    M2C_FIELD(arg0, u8 *, 4) = (u8) ((var_r3_2 - temp_r2_5) + 1);
}
#pragma optimization_level reset
