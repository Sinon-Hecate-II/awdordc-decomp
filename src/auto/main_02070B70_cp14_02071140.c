/* SoftFloat_MaxInt: independently compiled from the existing reviewed source draft. */
/* 16 functions from 0x02070B70 to 0x02071A64 (main), found by ds-decomp. */
#include "common.h"

double _dsub(double arg0, double arg1);

float _fadd(float a, float b);

/* Soft-float runtime helper: returns the largest signed 32-bit integer, the
 * sentinel the float comparison helpers use for an unordered (NaN) result. */
s32 SoftFloat_MaxInt(void) {
    return 0x7FFFFFFF;
}

s32 _fgr(s32 arg0, s32 arg1);

float _fdiv(float a, float b);

s32 _f2d(u32 arg0);

#pragma opt_common_subs off
u32 _ffix(s32 x);
#pragma opt_common_subs reset
s32 _fflt(s32 arg0);

u32 func_02071a1c(u32 a);

