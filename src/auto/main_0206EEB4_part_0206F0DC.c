/* Split from main_0206EEB4.c; original range 0x0206F0DC–0x0206F700. */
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
void FormatDoubleAsDecimal(void *form, s32 valueLo, s32 valueHi, Decimal38 *number);

double func_0206f0dc(Decimal38 *input){
s32 ClassifyDouble(double,...);
double Copysign(double,double);
double _f2d(u32);
double Pow(double,double);
double ScaleDoubleByExp(double,s32);
void DecimalFromDigitString(void*,void*,s32);
int func_0206eb30(void*,void*);
int Bcd_IsEqual(void*,void*);
void func_0206ec10(void*,void*,void*);
extern u32 data_021002e8;
extern u8 data_021006d0[];
extern double data_021005bc[];
Decimal38 value,a,b,c,d,e;DoubleBits nan;double x,y,tmp,scaled;volatile u64 *yp;u8 *cursor,*end;s32 exp,n,i,digits;int above,below;
if(input->length==0)return Copysign(0.0,input->sign==0?1.0:-1.0);
switch(input->digits[0]){
case '0':return Copysign(0.0,input->sign==0?1.0:-1.0);
case 'I':return Copysign(_f2d(data_021002e8),input->sign==0?1.0:-1.0);
case 'N':{DoubleBits *nanp;nanp=&nan;
#pragma scheduling off
nanp->u=0x7ff0000000000000ULL;if(input->sign)nanp->u|=0x8000000000000000ULL;nanp->u|=0x0008000000000000ULL;return nanp->d;
#pragma scheduling reset
}
}
value=*input;cursor=value.digits;end=cursor+value.length;
if(cursor<end)do{*cursor=(u8)(*cursor-'0');cursor++;}while(cursor<end);
value.exponent+=value.length-1;exp=value.exponent;
DecimalFromDigitString(&a,data_021006d0,0x134);
if(func_0206eb30(&a,&value))return Copysign(_f2d(data_021002e8),input->sign==0?1.0:-1.0);
cursor=value.digits;x=*cursor++;
while(cursor<end){
n=(end-cursor)%8;if(n==0)n=8;
digits=0;for(i=0;i<n;i++)digits=10*digits+*cursor++;
scaled=x*data_021005bc[n-1];tmp=scaled+(double)digits;
if(digits!=0 && scaled==tmp)break;
x=tmp;exp-=n;
}
if(exp<0)x/=Pow(5.0,(double)-exp);
else x*=Pow(5.0,(double)exp);
x=ScaleDoubleByExp(x,exp);
if(ClassifyDouble(x)==2){(*(u64*)&x)=0x7fefffffffffffffULL;}
yp=(u64*)&y;DoubleToDecimal((u8*)&b,x);
above=0;if(!Bcd_IsEqual(&b,&value)){
above=0;if(func_0206eb30(&b,&value))above=1;
for(;;){
below=above==0;y=x;
if(!below){(*(u64*)&y)++;if(ClassifyDouble(y)==2)break;}else (*yp)--;DoubleToDecimal((u8*)&c,y);
if(above){if(!func_0206eb30(&c,&value))break;}
if(!above && !func_0206eb30(&value,&c)){d=b;b=c;c=d;tmp=x;x=y;y=tmp;break;}
b=c;x=y;
}
func_0206ec10(&d,&value,&b);func_0206ec10(&e,&c,&value);
if(Bcd_IsEqual(&d,&e)){if((*(u64*)&x)&1)x=y;}
else if(!func_0206eb30(&d,&e))x=y;
}
if(value.sign)x=-x;return x;
}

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

