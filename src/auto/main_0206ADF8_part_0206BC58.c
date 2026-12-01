/* Split from main_0206ADF8.c; original range 0x0206BC58–0x0206BD7C. */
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

u16 *func_0206b8c0(double value, u16 *end, FormatFlags fmt);

void func_0206bc58(void *number, s32 digitPos) {
    s32 carry;
    s8 *tail;
    s8 *p;
    s8 digit;
    u8 len;
    s8 *start;
    if (digitPos < 0) {
zero:
        M2C_FIELD(number,s16 *,2)=0;
        M2C_FIELD(number,u8 *,4)=1;
        M2C_FIELD(number,s8 *,5)='0';
        return;
    }
    len=M2C_FIELD(number,u8 *,4);
    if (digitPos >= len) return;
    start=(s8 *)number+5;
    p=start+digitPos+1;
    digit=*--p-'0';
    if (digit == 5) {
        tail=start+len;
        do { --tail; } while (tail > p && *tail == '0');
        if (tail == p) carry=p[-1]&1;
        else carry=1;
    } else {
        carry=digit > 5;
    }
    if (digitPos != 0) {
        do {
            digit=(*--p-'0')+carry;
            carry=digit > 9;
            if (carry != 0 || digit == 0) {
                --digitPos;
            } else {
                *p=digit+'0';
                break;
            }
        } while (digitPos != 0);
    }
    if (carry != 0) {
        M2C_FIELD(number,s16 *,2)++;
        M2C_FIELD(number,u8 *,4)=1;
        M2C_FIELD(number,s8 *,5)='1';
        return;
    }
    if (digitPos == 0) goto zero;
    M2C_FIELD(number,u8 *,4)=digitPos;
}
