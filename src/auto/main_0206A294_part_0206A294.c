/* Split from main_0206A294.c; original range 0x0206A294–0x0206A374. */
#include "common.h"

/* strtod: parse a floating-point value from the character stream p, whose
   reader is ScanFloatStreamRead; stops after `count` characters.  end, when
   non-null, receives the stream position just past the parsed text, and an
   underflow/overflow raises errno 34 (ERANGE). */
double StringToDouble(M2C_UNK text, M2C_UNK end) {
    double ScanFloatStrtod();
    double Fabs(double);
    void ScanFloatStreamRead();
    extern s32 gErrno;
    s32 count, overflow;
    M2C_UNK state[2];
    double value, absolute;

    /* The parser's stream state contains the input pointer and its position. */
    state[1] = 0;
    state[0] = text;
    value = ScanFloatStrtod(0x7fffffff, ScanFloatStreamRead, state, &count, &overflow);
    if (end)
        M2C_FIELD(end, s32 *, 0) = text + count;
    absolute = Fabs(value);
    /* Report ERANGE for nonzero values outside the normal finite double range. */
    if (overflow || (value != 0.0 && (absolute < 2.2250738585072014e-308 || absolute > 1.7976931348623157e308)))
        gErrno = 34;
    return value;
}

/* atof: parse the double that begins a null-terminated string, ignoring where parsing stopped. */
void atof(M2C_UNK string);

#pragma opt_peephole off
u32 ScanUint(s32 base, s32 width, s32 (*read)(void *, s32, s32), void *stream, s32 *count, s32 *negative, s32 *overflow);
#pragma opt_peephole reset
u64 func_0206a76c(s32 base,s32 width,s32 (*get)(void *,s32,s32),void *ctx,s32 *count,s32 *negative,s32 *overflow);

#pragma opt_strength_reduction off
#pragma opt_instruction_scheduling off
/* strtoul: parse an unsigned 32-bit integer from the null-terminated string
 * `text` through the ScanFloatStreamRead reader.  `endptr`, when non-null,
 * receives the position just past the parsed text; a value too large for 32
 * bits gives ULONG_MAX and sets errno to ERANGE (34), and a leading '-' negates
 * the parsed magnitude. */
u32 strtoul(s8 *text, s8 **endptr, s32 base);
#pragma opt_strength_reduction reset
#pragma opt_instruction_scheduling reset
/* strtol: parse a signed integer from the character stream text, read through
   ScanFloatStreamRead; base is the radix (0 selects it from a 0/0x prefix).
   endptr, when non-null, receives the stream position just past the parsed
   text.  A value that does not fit in 32 bits is clamped to LONG_MAX/LONG_MIN
   and raises errno 34 (ERANGE). */
s32 strtol(M2C_UNK text,M2C_UNK endptr,M2C_UNK base);

/* Parse a base-10 signed integer from a null-terminated string (the game's atoi). */
s32 ParseInt(s8 *text);

#pragma opt_propagation off
s32 fwide(void *arg0, s32 arg1);
#pragma opt_propagation reset
/* Copy `count` UTF-16 characters from src to dest. */
void CopyWideChars(u16 *dest, const u16 *src, s32 count);

/* Find the first of the len wide characters at text whose value equals value
 * (the wide-character counterpart of FindFirstByte); NULL when none matches. */
u16 *FindFirstWideChar(u16 *text, s32 value, u32 len);

