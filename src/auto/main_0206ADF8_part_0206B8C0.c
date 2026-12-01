/* Split from main_0206ADF8.c; original range 0x0206B8C0–0x0206BC58. */
#include "common.h"

extern const u16 gWideCharClassTable[];
static inline int FormatDigit(u16 ch) {
    return (ch >= 128) ? 0 : gWideCharClassTable[ch] & 8;
}

typedef struct {
    u8 pad;         /* +0x00: padding, FORMAT_PAD_* */
    u8 sign;        /* +0x01: sign prefix, FORMAT_SIGN_* */
    u8 unused;      /* +0x02: a '.' precision was given */
    u8 alternate;   /* +0x03: '#' alternate form */
    u8 reserved;    /* +0x04: length modifier, FORMAT_LENGTH_* */
    u8 _pad;        /* +0x05: alignment */
    u16 conversion; /* +0x06: conversion character, FORMAT_CONV_INVALID = bad spec */
    s32 width;      /* +0x08: field width */
    s32 precision;  /* +0x0C: precision */
} FormatFlags;

/* FormatFlags.pad values. */
enum { FORMAT_PAD_LEFT = 0, FORMAT_PAD_SPACE = 1, FORMAT_PAD_ZERO = 2 };
/* FormatFlags.sign values. */
enum { FORMAT_SIGN_NONE = 0, FORMAT_SIGN_PLUS = 1, FORMAT_SIGN_SPACE = 2 };
/* Length-modifier codes in FormatFlags.reserved. */
enum {
    FORMAT_LENGTH_NONE = 0,
    FORMAT_LENGTH_HH   = 1,
    FORMAT_LENGTH_H    = 2,
    FORMAT_LENGTH_L    = 3,
    FORMAT_LENGTH_LL   = 4,
    FORMAT_LENGTH_WIDE = 5, /* l applied to c/s: wide character or string */
    FORMAT_LENGTH_J    = 6,
    FORMAT_LENGTH_Z    = 7,
    FORMAT_LENGTH_T    = 8,
    FORMAT_LENGTH_LD   = 9
};
#define FORMAT_CONV_INVALID 0xFFFF

/* Parses one printf conversion specification (flags, width, precision, length
 * modifier and conversion character) starting just after '%' in `input`, stores
 * it in *out and returns the character after the specification. */
u16 *ParseFormatSpec(u16 *input, s32 **args, FormatFlags *out);

/* Format a 32-bit integer as UTF-16 text for the printf conversions
   d/i/o/u/x/X, applying alternate form, zero padding, precision and sign.
   Digits are written backwards from `end`; returns their start, or 0 if the
   result would not fit the caller's 512-unit buffer. */
u16 *FormatInteger(s32 value, u16 *end, FormatFlags flags);

/* Formats a 64-bit integer into a UTF-16 string buffer according to printf flags */
u16 *func_0206b5c0(s64 value, u16 *end, FormatFlags flags);

u16 *func_0206b8c0(double value, u16 *end, FormatFlags fmt) {
    u16 *StringCopyWide(u16 *, u16 *);
    void FormatDoubleAsDecimal(void *, double, void *);
    u16 *FormatInteger(s32, u16 *, FormatFlags);
    double Fabs(double);
    extern u16 data_02100558[], data_02100564[], data_02100570[], data_0210057c[], data_02100584[], data_0210058c[], data_02100598[], data_021005a4[], data_021005ac[];
    FormatFlags f;
    u16 *p;
    s32 precision;
    u16 spec;
    u8 alt;
    u8 signFlag;
    s8 *bytes;
    u8 *digits;
    int i, n, bit;
    double magnitude = value;

    s8 tmp;
    s32 exp;
    u8 conv[4];
    u8 decimal[40];
    precision = fmt.precision;
    spec = fmt.conversion;
    alt = fmt.alternate;
    signFlag = fmt.sign;
    if (precision > 509) return 0;
    conv[0] = 0; *(u16 *)(conv + 2) = 32;
    FormatDoubleAsDecimal(conv, magnitude, decimal);
    if (Fabs(value) == 0.0) {
        p = end - 6;
        StringCopyWide(p, data_02100558);
        return p;
    }
    if (decimal[5] == 'I') {
        if (*(s8 *)decimal != 0) {
            p = end - 5;
            if (spec == 'A') StringCopyWide(p, data_02100564);
            else StringCopyWide(p, data_02100570);
        } else {
        p = end - 4;
        if (spec == 'A') StringCopyWide(p, data_0210057c);
        else StringCopyWide(p, data_02100584);
        }
        return p;
    }
    if (decimal[5] == 'N') {
        if (*(s8 *)decimal != 0) {
            p = end - 5;
            if (spec == 'A') StringCopyWide(p, data_0210058c);
            else StringCopyWide(p, data_02100598);
        } else {
        p = end - 4;
        if (spec == 'A') StringCopyWide(p, data_021005a4);
        else StringCopyWide(p, data_021005ac);
        }
        return p;
    }
    f.pad = 1; f.sign = 1; f.unused = 0; f.alternate = 0; f.reserved = 0; f.width = 0; f.precision = 1; f.conversion = 'd';
    bytes = (s8 *)&value;
    for (i = 0; i < 4; i++) { tmp = bytes[i]; bytes[i] = bytes[7 - i]; bytes[7 - i] = tmp; }
    exp = (0x7ff & ((((u32)((u8 *)&value)[0] << 25) | ((u32)((u8 *)&value)[1] << 17)) >> 21));
    { FormatFlags exponentFmt = f; p = FormatInteger(exp - 1023, end, exponentFmt); }
    if (spec == 'a') *--p = 'p';
    else *--p = 'P';
    n = precision;
    bit = n * 4 + 11;
    digits = (u8 *)&value;
    while (n >= 1) {
        u8 digit;
        if (bit < 64) {
            int shift = 7 - (bit & 7);
            digit = digits[bit >> 3] >> shift;
            if (((bit & ~7) != ((bit - 4) & ~7)))
                digit = (u8)(digit | (digits[(bit >> 3) - 1] << 8) >> shift);
            digit &= 0x0f;
            if (digit < 10) digit += '0';
            else if (spec == 'a') digit += 87;
            else digit += 55;
        } else {
            digit = '0';
        }
        --n;
        *--p = digit;
        bit -= 4;
    }
    if (precision || alt) *--p = '.';
    *--p = '1';
    if (spec == 'a') *--p = 'x';
    else *--p = 'X';
    *--p = '0';
    if (*(s8 *)decimal != 0) *--p = '-';
    else if (signFlag == 1) *--p = '+';
    else if (signFlag == 2) *--p = ' ';
    return p;
}

void func_0206bc58(void *number, s32 digitPos);
