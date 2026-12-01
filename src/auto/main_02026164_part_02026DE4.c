/* Split from main_02026164.c; original range 0x02026DE4–0x02026FF0. */
#include "common.h"
#include "md5.h"

#pragma scheduling off
void RC4_Init(u8 *state,const u8 *key,s32 keylen);
#pragma scheduling reset
/* Run the RC4 keystream over len bytes: advance both S-box indices, swap the two
 * S-box entries, and XOR each byte with the entry their sum names. */
void RC4_Crypt(u8 *state, u8 *data, s32 len);

/* Return how many of the `len` limbs of big number `limbs` are significant: the
 * top zero limbs are not counted, so a zero big number has length 0. */
s32 BigNumLen(u16 *limbs, s32 len);

/* Return the sign of big number `limbs` of `len` limbs: -1 when the most
 * significant limb's BIGNUM_SIGN_BIT is set (negative, two's complement),
 * otherwise 1 when the number has any nonzero limb and 0 when it is zero. */
s32 BigNumSign(u16 *limbs, s32 len);

/* dst = src1 + src2 over `len` 16-bit limbs: add the significant limbs of both
 * operands plus one extra limb to carry out of the top, then zero the unused
 * high limbs unless dst aliases an operand. */
void BigNumAdd(u16 *dst, u16 *src1, u16 *src2, s32 len);

/* dst = src + carry over `len` 16-bit limbs: add the small carry into the low
 * limbs, stopping as soon as it is absorbed, then copy the untouched higher
 * limbs from src (the copy is skipped when dst aliases src). */
void BigNumAddCarry(u16 *dst, u16 *src, u32 carry, s32 len);

/* Negate a big number of `count` 16-bit limbs in place: two's complement, i.e.
 * invert every limb and then add one with carry propagation. */
void BigNumNeg(u16 *limbs, s32 count);

/* dst = src1 - src2 over `len` 16-bit limbs: subtract the significant limbs of
 * both operands plus one extra limb to absorb the final borrow, then zero the
 * unused high limbs unless dst aliases an operand. */
void BigNumSub(u16 *dst, u16 *src1, u16 *src2, s32 len);

/* dst = src - borrow over `len` 16-bit limbs: subtract the incoming borrow
 * (0 or 1) and propagate its borrow upwards, then copy the untouched high limbs
 * unless dst aliases src. */
void BigNumSubBorrow(u16 *dst, u16 *src, u32 borrow, s32 len);

/* Compare two big numbers of `len` 16-bit limbs from the most significant limb
 * down: 1 when `left` is greater, -1 when it is smaller, 0 when they are equal. */
s32 BigNumCmp(u16 *left, u16 *right, s32 len);

/* Add a 32-bit carry into the big number `limbs`, starting at limb `index` and
 * propagating it upwards; stop at `len` limbs or as soon as the carry is absorbed. */
void BigNumAddCarryAt(u16 *limbs, u32 carry, s32 index, s32 len);

/* dst = src1 * src2 over `len` 16-bit limbs, schoolbook style: each limb of
 * src2 multiplies src1's limbs and the 32-bit product is carried into dst at
 * that limb's offset. */
void BigNumMul(u16 *dst, u16 *src1, u16 *src2, s32 len);

/* dst = src * mult over `len` 16-bit limbs: each limb is multiplied by the
 * scalar and the 32-bit product carries into the next limb; one limb holds the
 * last carry and the limbs after it are cleared. */
void BigNumMulSmall(u16 *dst, u16 *src, s32 mult, s32 len);

#pragma opt_propagation off
/* dst = src * src over `n` 16-bit limbs: the diagonal terms src[k]*src[k] are
 * written first (each 32-bit product straddling limbs 2k and 2k+1), then every
 * off-diagonal term 2*src[i]*src[k] is carry-added at limb i+k. */
void BigNumSquare(u16 *dst, u16 *src, s32 n);
#pragma opt_propagation reset
/* Return the 64-bit divisor estimate for a one-limb big-number divisor: the top
 * limb sits in the high word so it lines up with the dividend window that
 * _ll_udiv reads (see BigNumDivMod). */
u64 BigNumDivisorTop1(u16 *top);

/* Read the two top 16-bit limbs of a big-number divisor for the division
 * estimate.  (The volatile read of `top[0]` is kept; only `top[-1]` is shifted
 * into the returned value's low word.) */
s32 BigNumDivisorTop2(volatile u16 *top);

u64 func_020267cc(volatile u16 *arg0);

u64 func_020267e0(void *arg0);

#pragma scheduling off
void BigNumDivMod(u16 *out,u16 *a,u16 *b,u16 *rem,s32 n,u16 *work);
#pragma scheduling reset
void func_020269dc(u16 *arg0, u16 *arg1, u16 *arg2, s32 arg3, u16 *arg4);
#pragma scheduling reset
void func_02026b70(u16 *arg0, u16 *arg1, u16 *arg2, s32 arg3, u16 *arg4);
#pragma scheduling reset
/* One Montgomery multiplication step of BigNumModPow: form result = base * op
 * (op is 1 to square base, 0 to keep base, otherwise a pointer to the other
 * factor), then add montConst * modulus so the low t limbs cancel, shift those
 * t limbs out and reduce the result modulo modulus. */
void BigNumMontMul(u16 *result, u16 *base, s32 op, s32 n, s32 t, u16 *modulus, u16 *montConst, u16 *tmp, u16 *prod);

#pragma push
#pragma opt_strength_reduction off
void BigNumModPow(void *arg0, void *arg1, void *arg2, s32 arg3, void *arg4) {
    M2C_UNK MI_CpuFill8(u8 *, s32, u32);
    s32 BigNumLen(u16 *, s32);
    void BigNumSubBorrow(u16 *, u16 *, u32, s32);
    void BigNumMul(u16 *, u16 *, u16 *, s32);
    void BigNumDivMod(u16 *, u16 *, u16 *, u16 *, s32, u16 *);
    void func_02026b70(u16 *, u16 *, u16 *, s32, u16 *);
    void BigNumMontMul(u16 *, u16 *, s32, s32, s32, u16 *, u16 *, u16 *, u16 *);
    extern u16 *(*gAlloc)(s32);
    extern void (*gFree)(void *);

    s32 n = arg3;
    u16 *buf;
    s32 t;
    s32 counter;
    u16 *r6;
    s32 sp20;
    u16 *r7;
    u16 *r8;
    u16 *sp24;
    u16 *r5;
 
    buf = gAlloc(n * 0x16);
    if (buf == 0) {
        return;
    }
    MI_CpuFill8((u8 *)buf, 0, (u32)(n * 0x16));

    r6 = buf + n;
    r5 = r6 + n;
    sp24=r5;
    r7 = sp24 + n;
    r8 = r7 + n;
    r5=r8+n;
    sp20 = (s32)r5;
    r5 = (u16 *)sp20 + n;

    t = BigNumLen((u16 *)arg4, n);
    buf[t] = 1;

    func_02026b70(r6, buf, (u16 *)arg4, n, sp24);
    BigNumMul(r7, buf, r6, n);
    BigNumSubBorrow(r6, r7, 1, n);
    BigNumDivMod(r6, r6, (u16 *)arg4, (u16 *)0, n, r5);
    BigNumMul(sp24, (u16 *)arg1, buf, n);
    BigNumDivMod((u16 *)0, sp24, (u16 *)arg4, sp24, n, r5);
    BigNumDivMod((u16 *)0, buf, (u16 *)arg4, (u16 *)arg0, n, r5);

    counter=0;
    if ((t << 4) != 0) {
        do {
            BigNumMontMul((u16 *)arg0, (u16 *)sp20, 1, n, t, (u16 *)arg4, r6, r7, r8);
            {
                u16 word = ((u16 *)arg2)[t - (counter >> 4) - 1];
                if ((0x8000u >> (counter & 0x0F)) & word) {
                    BigNumMontMul((u16 *)arg0, (u16 *)sp20, (s32)sp24, n, t, (u16 *)arg4, r6, r7, r8);
                }
            }
        counter++;
        } while ((u32)counter < (u32)(t << 4));
    }
    BigNumMontMul((u16 *)arg0, (u16 *)sp20, 0, n, t, (u16 *)arg4, r6, r7, r8);

    gFree(buf);
}
#pragma pop
/* Convert `byteCount` big-endian bytes into the `limbCount`-limb big number
 * `limbs`, zero-filling the top limbs; a leading odd byte goes into the top limb
 * on its own. (Big numbers are arrays of 16-bit limbs, least significant first.) */
void BigNumFromBytes(u16 *limbs, const u8 *bytes, s32 byteCount, s32 limbCount);

/* Store the `byteCount`-byte big-endian form of the big number `limbs` into
 * `bytes`: each limb's high byte lands at the lower address and its low byte at
 * the higher one (big numbers are arrays of 16-bit limbs, least significant
 * first).  The inverse of BigNumFromBytes. */
void BigNumToBytes(u8 *bytes, u16 *limbs, s32 byteCount);

/* Initialise an MD5 context for hashing: set the chaining state and clear the
 * message bit count; forwards to the digest implementation MD5Init. */
void MD5ContextInit(MD5Context *context);

/* MD5 hash step: append `length` bytes at `data` to the MD5 `context`, the
 * context-based entry that forwards to the digest implementation MD5Update. */
void MD5ContextUpdate(void *context, void *data, u32 length);

/* Finish the MD5 digest: write the 16-byte digest of `context` to `digest` and
 * clear the context; forwards to the digest implementation MD5Final. */
void MD5ContextFinal(void *digest, MD5Context *context);

