/* Split from main_0206BD7C.c; original range 0x0206CCB8–0x0206CD20. */
#include "common.h"
typedef struct { s8 sign; s8 pad; s16 exp; u8 len; char digits[33]; } DecimalBD;
typedef struct { u8 a,sign,b,alt; u8 c; u16 conv; s32 d,precision; } FormatBD;
typedef struct { u8 mode; u8 pad; u16 digits; } DecimalFormBD;
extern u16 gWideCharClassTable[];
extern u16 data_02100564[], data_02100570[], data_0210057c[], data_02100584[], data_0210058c[], data_02100598[], data_021005a4[], data_021005ac[];

#pragma scheduling on
u16 *func_0206bd7c(double arg0, u16 *end, FormatBD fmt);
#pragma scheduling off
u16 *StringFindCharWide(u16 *,s32);
s32 StringLengthWide(u16 *);
u16 *ParseFormatSpec(u16 *,char **,FormatBD *);
u16 *FormatInteger(s32,u16 *,FormatBD);
u16 *func_0206b5c0(u64,u16 *,FormatBD);
u16 *func_0206b8c0(double,u16 *,FormatBD);
u16 *FindFirstWideChar(u16 *,s32,s32);
char *FindFirstByte(char *,s32,s32);
s32 StringLength(char *);
s32 StringToWideString(void *,void *,s32);
s32 MultibyteCharToWideChar(void *,void *,s32);
extern u16 data_021005b4[];
extern u8 data_021005b8[];
s32 func_0206c3c8(s32 (*writer)(void *,const u16 *,s32), void *state, u16 *p, char *args, ...);

/* Writer callback for the bounded wide string formatter: append `count`
 * characters of `text` to the WideFormatBuffer, clamped to the space left after
 * the characters already written, and return the copy's result. */
s32 StringFormatWideWrite(WideFormatBuffer *state, const u16 *text, s32 count) {
    s32 CopyWideChars(s32, const u16 *, s32);
    s32 position;
    s32 writeCount;
    u32 size;
    s32 result;

    position = state->count;
    writeCount = count;
    size = state->size;
    if ((u32)(position + writeCount) > size) {
        writeCount = size - position;
    }
    result = CopyWideChars((s32)(state->buffer + position), text, writeCount);
    state->count = state->count + writeCount;
    return result;
}

/* Format a printf-style argument list into the wide (UTF-16) buffer `buffer`
 * (holding `capacity` characters) using the wide format string `format`.
 * Gathers the variadic arguments and hands them to StringFormatWideToBuffer,
 * which returns the characters written, or -1 when the text did not fit. */
s32 StringFormatWide(u16 *buffer, s32 capacity, void *format, ...) {
    void StringFormatWideToBuffer();
    char *args;
    args = (char *)(((u32)&format & ~3U) + 4);
    StringFormatWideToBuffer(buffer, capacity, format, args);
}
