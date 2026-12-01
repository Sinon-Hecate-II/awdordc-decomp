/* Split from main_0206EEB4.c; original range 0x0206F034–0x0206F0DC. */
#include "common.h"
#include "string_storage.h"
#include "cpp_exception.h"
extern u8 data_02100894[],data_02100888[],data_02100874[],data_021008b8[];
typedef union {double d;u64 u;} DoubleBits;
typedef struct Decimal38 { s8 sign;u8 pad;s16 exponent;u8 length;u8 digits[33]; } Decimal38;
extern u8 gAsciiLower[128];
extern u32 data_02100734[6];
extern u32 data_0210074c[4];

#pragma opt_strength_reduction off
/* Convert the double `value` to the decimal number in `out`: store its sign,
 * give zero, NaN and infinity their class byte, then take the 53-bit mantissa,
 * scale it to an integer and multiply the decimal forms of the mantissa and of
 * the power of two it was scaled by. */
void DoubleToDecimal(u8 *out,double value);

/* Format the double value (passed through and read by DoubleToDecimal) as the
 * decimal number `number` with the digit count stored at `form`+2: convert it,
 * clamp the count to 32, round and pad the digits out to that count, shift the
 * exponent to match and add '0' to every digit to make it ASCII.  A non-finite
 * value (whose first digit byte is above 9) is left alone. */
void FormatDoubleAsDecimal(void *form, s32 valueLo, s32 valueHi, Decimal38 *number) {
 M2C_UNK RoundDecimalToDigits(void *, s32);
 void DoubleToDecimal();
 s32 n = M2C_FIELD(form,s16 *,2);
 s32 i;
 s32 unused = valueLo + valueHi;
 DoubleToDecimal(number);
 if (number->digits[0]>9U) return;
 if(n>32)n=32;
 RoundDecimalToDigits(number,n);
 while(number->length<n) {
 number->digits[number->length++]=0;
 }
 number->exponent-=number->length-1;
 i=0; if ((s32)number->length>0) do { void *p=(u8 *)number+i; u8 c=M2C_FIELD(p,u8 *,5); i++; M2C_FIELD(p,u8 *,5)=c+0x30; } while(i<number->length);
 (void)unused;
}

double func_0206f0dc(Decimal38 *input);

#pragma opt_strength_reduction reset
/* Returns the number of one bits in `value`, by the classic SWAR popcount
 * (folding the pairs, then the nibbles, then the bytes and halves together). */
s32 CountBits64(unsigned long long value);

/* The sign bit (DOUBLE_SIGN_HI) of the double `x`'s high word: nonzero for a
 * negative value, 0 otherwise. */
u32 DoubleSignBit(double x, ...);

/* Classify the double `x` for the software-float layer: a DOUBLE_CLASS_* value
 * from its exponent and mantissa fields. */
s32 ClassifyDouble(double x, ...);

/* Scale the double `x` by 2^n: split off its exponent with Frexp, add `n` to
 * that exponent, then rebuild the value with ScaleDoubleByExp. */
double Ldexp(double x, s32 n);

#pragma opt_if_conversion off
s32 StringCompareNoCaseImpl(u8 *a,u8 *b);
#pragma opt_if_conversion reset
/* Case-insensitive compare of the strings `a` and `b`; forwards to the
 * case-folding comparator, returning its result. */
s32 StringCompareNoCase(u8 *a, u8 *b);

/* Format a signed integer into `buffer` in the given radix (10 for decimal),
 * returning the buffer.  Forwarding entry point for IntegerToRadixString. */
char *func_0206f8b8(s32 value, char *buffer, s32 radix);

/* Build the exception's message string `string` from the already-allocated
 * `buffer`: wrap the buffer in a 16-byte owner block of its own (so it lives
 * and dies with the exception) and hand a disarmed temporary owner record to
 * the destructor, the string having taken the buffer over. */
void *func_0206f8c4(u32 *string,u32 buffer,u32 firstArg,...);

/* Deleting destructor of the scoped char-array owner (vtable data_02100734):
 * free the object and return it. */
s32 DeleteScopedCharArray(s32 object);

/* Empty function (a bare `bx lr`) sitting among the C++ scoped char-array helpers;
 * nothing in the game calls or references it, so its purpose is not recoverable
 * and it is kept as a placeholder. */
void func_0206f958(void);

/* CodeWarrior dynamic_cast helper for std::detail::default_delete<char[]>: when
 * the object's type_info matches that class, return its subobject at +0xC, else 0. */
s32 DynamicCastDefaultDeleteCharArray(s32 object, TypeInfo *typeInfo);

/* Virtual release method of the scoped char-array owner (the
 * default_delete<char[]> object whose vtable is data_0210074c): free the char
 * array it holds at +0xC, leaving the owner itself to DeleteScopedCharArrayDeleter. */
void FreeScopedCharArrayBuffer(void *owner);

void *func_0206f994(void *self);

void func_0206f9c0(void *arg0);

#pragma frame_pointer reset

/* Free the character array held by the scoped guard record `guard` (when it holds
 * one) and return the guard. */
s32 *ReleaseScopedCharArray(s32 *guard);

/* Deleting destructor of the default_delete<char[]> functor (vtable data_0210074c):
 * free the functor object and return it. */
s32 DeleteScopedCharArrayDeleter(s32 object);

/* Empty function (a bare `bx lr`) between the scoped char-array deleter and the
 * C++ type_info helper; nothing in the game calls or references it, so its
 * purpose is not recoverable and it is kept as a placeholder. */
void func_0206fa08(void);

/* Mangled name of the C++ type_info object `self` (the name string at +0x04). */
char *TypeInfoGetName(TypeInfo *self);

/* Release a StringStorage's heap buffer when the string has outgrown its small
 * inline storage; returns the storage so it can be used as an expression. */
void *StringStorageFree(void *storage);

#pragma use_frame_pointer on
void StringStorageReserve(StringStorage *self,u32 capacity);

