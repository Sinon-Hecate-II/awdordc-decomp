/* StringStorageAssignRange: independently compiled from the existing reviewed source draft. */
/* 18 functions from 0x0206FC18 to 0x02070B70 (main), found by ds-decomp. */
#include "common.h"
#include "string_storage.h"

typedef StringStorageFlag Flag;
#pragma optimization_level 0
static inline void *AllocateStringElements(u32 count,u32 width) {
void *MemAllocArray(u32);
return MemAllocArray(count*width);
}
static inline void InitStringException(u32 *object,u8 *message,void *vtable) {
u32 StringLength(void *);void StringCopy(void *,void *);
void func_0206f8c4(u32 *,u32,Flag);
extern u8 data_02100888[];
u32 *text=object+1;void *p;Flag zero;
object[0]=(u32)data_02100888;
p=AllocateStringElements(StringLength(message)+1,1);
zero.value=0;
func_0206f8c4(text,(u32)p,zero);
StringCopy((void *)text[0],message);
object[0]=(u32)vtable;
}
#pragma optimization_level reset

#pragma optimization_level 3
void *StringStorageReplace(StringStorage *self, u32 pos, u32 remove, u8 *first, u8 *last, Flag unused);
#pragma optimization_level reset
/* Set a string storage's contents to the byte range [first, last): drop the
 * storage's current length, then insert the range at position 0. */
void StringStorageAssignRange(void *storage, s32 first, s32 last) {
    void StringStorageReplaceRange(void *, s32, u32, s32, s32, s32);
    u32 length;

    if (((StringStorage *)storage)->large.flag == 0) {
        length = ((StringStorage *)storage)->small.length;
    } else length = ((StringStorage *)storage)->large.length;
    StringStorageReplaceRange(storage, 0, length, first, last, 0);
}

/* Replace the contents of `storage` over the byte range [first, last): remove
 * `remove` bytes at `pos` and insert `last - first` bytes from `first` there.
 * The Flag argument StringStorageReplace takes is a throwaway. */
void StringStorageReplaceRange(void *storage, s32 pos, u32 remove, s32 first, s32 last, s32 extraArg);

/* std::exception destructor (the first slot of data_02100888's vtable): release
 * the exception's message string owner and return the exception object. */
s32 ExceptionDestructor(s32 exception);

/* std::exception deleting destructor: release the exception's message string
 * owner, free the exception object and return it. */
s32 DeleteException(s32 exception);

/* std::length_error destructor (the first slot of data_02100874's vtable): release
 * the exception's message string owner and return the exception object. */
s32 LengthErrorDestructor(s32 exception);

/* std::length_error deleting destructor: release the exception's message string
 * owner, free the exception object and return it. */
s32 DeleteLengthError(s32 exception);

/* std::out_of_range destructor (the first slot of data_02100860's vtable):
 * release the exception's message string owner and return the exception object. */
s32 OutOfRangeDestructor(s32 exception);

/* std::out_of_range deleting destructor: release the exception's message string
 * owner, free the exception object and return it. */
s32 DeleteOutOfRange(s32 exception);

#pragma optimization_level 4
void func_020700d8(void *a);
/* Drop one reference to a reference-counted string buffer: when the count at
 * +0x08 reaches zero the buffer is destroyed through the deleting destructor
 * in its vtable slot 1. */
void ReleaseStringBuffer(void *buffer);

double _dadd(double a, double b);

s32 _d2f(u32 r0, u32 r1);

u64 DoubleToU64(u32 lo,u32 hi);

s32 _dflt(s32 arg0);

s32 func_0207061c(s32 arg0);

s32 RuntimeDoubleMultiply(s32 a, s32 b, s32 c, s32 d);

double RuntimeDoubleSqrt(double x);

