/* func_02072a3c: independently compiled from the existing reviewed source draft. */
/* 10 functions from 0x02071A64 to 0x02072A54 (main), found by ds-decomp. */
#include "common.h"

s32 _fmul(u32 arg0, u32 arg1);

f32 _fsub(f32 a, f32 b);

long long func_02071ec8(long long a, long long b);

u64 _ll_udiv(u64 a,u64 b);

u64 RuntimeMultiply64(u64 a,u64 b);

u64 _u32_div_f(u32 n, u32 d);

M2C_UNK RuntimeDoubleDivide(M2C_UNK arg0, M2C_UNK arg1);

/* Empty function (a bare `bx lr`) among the C runtime's floating-point and
 * division helpers; nothing in the game calls or references it, so its purpose is
 * not recoverable and it is kept as a placeholder. */
void func_02072a3c(void) {

}

s32 func_02072a40(void *a);

