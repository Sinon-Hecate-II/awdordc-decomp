/* Split from main_02026164.c; original range 0x020261D8–0x020267CC. */
#include "common.h"
#include "md5.h"

#pragma scheduling off
void RC4_Init(u8 *state,const u8 *key,s32 keylen);
#pragma scheduling reset
/* Run the RC4 keystream over len bytes: advance both S-box indices, swap the two
 * S-box entries, and XOR each byte with the entry their sum names. */
void RC4_Crypt(u8 *state, u8 *data, s32 len) {
    s32 n;
    u8 i;
    u8 j;
    u8 *sbox;

    sbox = state + RC4_SBOX;
    i = state[RC4_INDEX_I];
    j = state[RC4_INDEX_J];
    for (n = 0; n < len; n++) {
        u8 si;
        u8 sj;
        u8 k;
        i = (u8)((i + 1) & 0xff);
        si = sbox[i];
        j = (u8)((j + si) & 0xff);
        sj = sbox[j];
        sbox[i] = sj;
        sbox[j] = si;
        k = (u8)((si + sj) & 0xff);
        data[n] ^= sbox[k];
    }
    state[RC4_INDEX_I] = i;
    state[RC4_INDEX_J] = j;
}

/* Return how many of the `len` limbs of big number `limbs` are significant: the
 * top zero limbs are not counted, so a zero big number has length 0. */
s32 BigNumLen(u16 *limbs, s32 len) {
    s32 significant = len;
    while (significant != 0 && limbs[significant - 1] == 0) {
        significant -= 1;
    }
    return significant;
}

/* Return the sign of big number `limbs` of `len` limbs: -1 when the most
 * significant limb's BIGNUM_SIGN_BIT is set (negative, two's complement),
 * otherwise 1 when the number has any nonzero limb and 0 when it is zero. */
s32 BigNumSign(u16 *limbs, s32 len) {
    if ((limbs[len - 1] & BIGNUM_SIGN_BIT) != 0) {
        return -1;
    }
    return BigNumLen(limbs, len) != 0;
}

/* dst = src1 + src2 over `len` 16-bit limbs: add the significant limbs of both
 * operands plus one extra limb to carry out of the top, then zero the unused
 * high limbs unless dst aliases an operand. */
void BigNumAdd(u16 *dst, u16 *src1, u16 *src2, s32 len) {
    s32 len1;
    s32 len2;
    s32 n;
    s32 i;
    u32 carry;

    len1 = BigNumLen(src1, len);
    len2 = BigNumLen(src2, len);
    n = len1;
    if (len1 < len2) {
        n = len2;
    }
    if (n != len) {
        n++;
    }
    carry = 0;
    i = 0;
    while (i < n) {
        u32 sum = src1[i] + src2[i] + carry;
        dst[i] = (u16)sum;
        carry = sum >> 16;
        i++;
    }
    if (dst != src1 && dst != src2) {
        MI_CpuFill8((u8 *)(dst + i), 0, (u32)((len - i) * 2));
    }
}

/* dst = src + carry over `len` 16-bit limbs: add the small carry into the low
 * limbs, stopping as soon as it is absorbed, then copy the untouched higher
 * limbs from src (the copy is skipped when dst aliases src). */
void BigNumAddCarry(u16 *dst, u16 *src, u32 carry, s32 len) {
    s32 i = 0;
    u32 sum;
    for (; i < len; i++) {
        sum = carry + src[i];
        dst[i] = (u16)sum;
        carry = sum >> 16;
        if (carry == 0) break;
    }
    if (dst == src) return;
    for (i++; i < len; i++) {
        dst[i] = src[i];
    }
}

/* Negate a big number of `count` 16-bit limbs in place: two's complement, i.e.
 * invert every limb and then add one with carry propagation. */
void BigNumNeg(u16 *limbs, s32 count) {
    void BigNumAddCarry(u16 *, u16 *, u32, s32);
    s32 i;

    for (i = 0; i < count; i++) {
        limbs[i] = ~limbs[i];
    }
    BigNumAddCarry(limbs, limbs, 1, count);
}

/* dst = src1 - src2 over `len` 16-bit limbs: subtract the significant limbs of
 * both operands plus one extra limb to absorb the final borrow, then zero the
 * unused high limbs unless dst aliases an operand. */
void BigNumSub(u16 *dst, u16 *src1, u16 *src2, s32 len) {
    s32 BigNumLen(u16 *, s32);
    M2C_UNK MI_CpuFill8(u8 *, s32, u32);
    s32 len1;
    s32 len2;
    s32 n;
    s32 i;
    s32 borrow;

    len1 = BigNumLen(src1, len);
    len2 = BigNumLen(src2, len);
    n = len1;
    if (len1 < len2) {
        n = len2;
    }
    if (n != len) {
        n++;
    }
    borrow = 0;
    i = 0;
    while (i < n || (i < len && borrow != 0)) {
        s32 s = src1[i] - src2[i] + borrow;
        dst[i] = (u16)s;
        borrow = s >> 16;
        i++;
    }
    if (dst != src1 && dst != src2) {
        MI_CpuFill8((u8 *)(dst + i), 0, (u32)((len - i) * 2));
    }
}

/* dst = src - borrow over `len` 16-bit limbs: subtract the incoming borrow
 * (0 or 1) and propagate its borrow upwards, then copy the untouched high limbs
 * unless dst aliases src. */
void BigNumSubBorrow(u16 *dst, u16 *src, u32 borrow, s32 len) {
    s32 i = 0;
    u32 s;
    for (; i < len; i++) {
        s = src[i] - borrow;
        dst[i] = (u16)s;
        borrow = s >> 16;
        borrow &= 1;
        if (borrow == 0) break;
    }
    if (dst == src) return;
    for (i++; i < len; i++) {
        dst[i] = src[i];
    }
}

/* Compare two big numbers of `len` 16-bit limbs from the most significant limb
 * down: 1 when `left` is greater, -1 when it is smaller, 0 when they are equal. */
s32 BigNumCmp(u16 *left, u16 *right, s32 len) {
    s32 i = len - 1;
    for (; i >= 0; i--) {
        if (left[i] > right[i]) return 1;
        if (left[i] < right[i]) return -1;
    }
    return 0;
}

/* Add a 32-bit carry into the big number `limbs`, starting at limb `index` and
 * propagating it upwards; stop at `len` limbs or as soon as the carry is absorbed. */
void BigNumAddCarryAt(u16 *limbs, u32 carry, s32 index, s32 len) {
    u32 sum;
    while (carry != 0 && index < len) {
        sum = carry + limbs[index];
        limbs[index] = (u16)sum;
        index++;
        carry = sum >> 16;
    }
}

/* dst = src1 * src2 over `len` 16-bit limbs, schoolbook style: each limb of
 * src2 multiplies src1's limbs and the 32-bit product is carried into dst at
 * that limb's offset. */
void BigNumMul(u16 *dst, u16 *src1, u16 *src2, s32 len) {
    M2C_UNK MI_CpuFill8(u8 *, s32, u32);
    s32 BigNumLen(u16 *, s32);
    void BigNumAddCarryAt(u16 *, u32, s32, s32);
    s32 len1, len2;
    s32 i, j;

    MI_CpuFill8((u8 *)dst, 0, (u32)(len * 2));
    len1 = BigNumLen(src1, len);
    len2 = BigNumLen(src2, len);
    for (i = 0; i < len2; i++) {
        j = 0;
        while (j < len1 && j < len - i) {
            BigNumAddCarryAt(dst, (u32)src1[j] * (u32)src2[i], i + j, len);
            j++;
        }
    }
}

/* dst = src * mult over `len` 16-bit limbs: each limb is multiplied by the
 * scalar and the 32-bit product carries into the next limb; one limb holds the
 * last carry and the limbs after it are cleared. */
void BigNumMulSmall(u16 *dst, u16 *src, s32 mult, s32 len) {
    M2C_UNK MI_CpuFill8(u8 *, s32, u32);
    s32 BigNumLen(u16 *, s32);
    s32 srcLen;
    u32 carry;
    s32 i;

    srcLen = BigNumLen(src, len);
    carry = 0;
    i = 0;
    while (i < srcLen) {
        u32 product = (u32)mult * src[i] + carry;
        dst[i] = (u16)product;
        carry = product >> 16;
        i++;
    }
    if (i < len) {
        dst[i] = (u16)carry;
        i++;
    }
    MI_CpuFill8((u8 *)(dst + i), 0, (u32)((len - i) * 2));
}

#pragma opt_propagation off
/* dst = src * src over `n` 16-bit limbs: the diagonal terms src[k]*src[k] are
 * written first (each 32-bit product straddling limbs 2k and 2k+1), then every
 * off-diagonal term 2*src[i]*src[k] is carry-added at limb i+k. */
void BigNumSquare(u16 *dst, u16 *src, s32 n) {
    s32 srcLen = BigNumLen(src, n);
    s32 i, k, j;
    u32 product;

    if (n > srcLen * 2) {
        MI_CpuFill8((u8 *)(dst + srcLen * 2), 0, (n - srcLen * 2) * 2);
    }
    k = 0;
    if (srcLen > 0) {
        j = 0;
        do {
            if (j >= n) break;
            product = (u32)src[k] * src[k];
            dst[j] = product;
            if (j == n - 1) break;
            k++;
            dst[j + 1] = product >> 16;
            j += 2;
        } while (k < srcLen);
    }
    for (k = 0; k < srcLen; k++) {
        for (i = k + 1; i < srcLen && k + i < n; i++) {
            j = k + i;
            product = (u32)src[i] * src[k];
            if (product <= BIGNUM_DOUBLE_PRODUCT_MAX) {
                BigNumAddCarryAt(dst, product << 1, j, n);
            } else {
                BigNumAddCarryAt(dst, product, j, n);
                BigNumAddCarryAt(dst, product, j, n);
            }
        }
    }
}
#pragma opt_propagation reset
/* Return the 64-bit divisor estimate for a one-limb big-number divisor: the top
 * limb sits in the high word so it lines up with the dividend window that
 * _ll_udiv reads (see BigNumDivMod). */
u64 BigNumDivisorTop1(u16 *top) {
    return (u64)*top << 32;
}

/* Read the two top 16-bit limbs of a big-number divisor for the division
 * estimate.  (The volatile read of `top[0]` is kept; only `top[-1]` is shifted
 * into the returned value's low word.) */
s32 BigNumDivisorTop2(volatile u16 *top) {
    (void)top[0];
    return top[-1] << 0x10;
}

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
void BigNumModPow(void *arg0, void *arg1, void *arg2, s32 arg3, void *arg4);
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

