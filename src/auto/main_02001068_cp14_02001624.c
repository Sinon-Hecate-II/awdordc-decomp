/* MatrixScale44: independently compiled from the existing reviewed source draft. */
/* 15 functions from 0x02001068 to 0x02002060 (main), found by ds-decomp. */
#include "common.h"
#include "hw_div.h"

void Vec3Normalize(s32 *a, s32 *b);

typedef struct UnkVec3 { s32 x,y,z; } UnkVec3;
typedef struct Matrix01148 { s32 m[12]; } Matrix01148;
typedef struct Matrix016 { s32 m[16]; } Matrix016;

/* Append a local translation (x, y, z) to a Q12 4x3 matrix: the rotation part is
 * copied to dst and the translation row becomes src's own plus the delta rotated
 * by the source rotation. */
void MTX_TransApply43(s32 *src,s32 *dst,s32 x,s32 y,s32 z);

#pragma thumb on
void MTX_Scale43(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void MTX_RotZ43(s32 *arg0, s32 arg1, s32 arg2);
#pragma thumb off
void MTX_Concat43(void *arg0,void *arg1,void *arg2);

/* Build the Q12 look-at view matrix `mtx` from eye position `camPos`, up vector
 * `camUp` and the point `target`: normalize the forward (eye - target), right
 * (up x forward) and true-up (forward x right) axes, store them as the rotation
 * columns and set the translation from the eye position against each axis. */
void MTX_LookAt(s32 *camPos, s32 *camUp, s32 *target, s32 *mtx);

void MTX_Copy33From44(void *arg0,UnkVec3 *arg1);

/* Applies a local translation (x, y, z) to a Q12 4x4 matrix: copies the
 * matrix and adds the delta, rotated by the source rotation, to the
 * translation column. */
void MTX_TransApply44(s32 *src, s32 *dst, s32 x, s32 y, s32 z);

/* Scale the three basis columns of a 4x4 Q12 matrix by (x, y, z) -- that is,
   dst = src * diag(x, y, z, 1).  The translation column is copied unchanged. */
void MatrixScale44(s32 *src, s32 *dst, s32 x, s32 y, s32 z) {
    dst[0] = (s32)(((long long)x * src[0]) >> 12);
    dst[1] = (s32)(((long long)x * src[1]) >> 12);
    dst[2] = (s32)(((long long)x * src[2]) >> 12);
    dst[3] = (s32)(((long long)x * src[3]) >> 12);
    dst[4] = (s32)(((long long)y * src[4]) >> 12);
    dst[5] = (s32)(((long long)y * src[5]) >> 12);
    dst[6] = (s32)(((long long)y * src[6]) >> 12);
    dst[7] = (s32)(((long long)y * src[7]) >> 12);
    dst[8] = (s32)(((long long)z * src[8]) >> 12);
    dst[9] = (s32)(((long long)z * src[9]) >> 12);
    dst[10] = (s32)(((long long)z * src[10]) >> 12);
    dst[11] = (s32)(((long long)z * src[11]) >> 12);
    if (src != dst) {
        s32 a = src[13], b = src[12];
        dst[12] = b;
        dst[13] = a;
        a = src[15];
        b = src[14];
        dst[14] = b;
        dst[15] = a;
    }
}

void MTX_Mult4x4(void *arg0, void *arg1, void *arg2);

u64 Div_GetResult64(void);
#pragma push
#pragma opt_strength_reduction off
void GX_BuildOrthoMatrix(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 *p);
#pragma pop
/* Divide `numerator` by `denominator` in 20.12 fixed point: run the ARM9
 * divider on (numerator << 32) / denominator and return the quotient rounded to
 * Q12 (the scaling divisions of the 3D and menu code). */
s32 FX_Div(s32 numerator, s32 denominator);

/* Return the Q12 reciprocal of `value` (1.0 / value in 20.12 fixed point),
 * computed on the ARM9 hardware divider. */
s32 FX_Reciprocal(s32 value);

/* Wait for the ARM9 hardware divider to finish, then return both 32-bit result
 * registers in one 64-bit read: the quotient in one word and the remainder in
 * the other. (Read as a plain 64-bit load, which the hardware latches together.) */
u64 Div_GetResult64(void);

/* Wait for the hardware divider to finish and return its quotient rounded to a
 * 20-fractional-bit fixed-point value: MTX_Inverse33 divides 0x1000 << 32 by the
 * determinant, so the result is the Q12 reciprocal of that determinant. */
s32 Div_GetResultRounded(void);

#pragma opt_common_subs off

#pragma opt_common_subs reset
