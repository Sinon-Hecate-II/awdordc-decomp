/* Split from main_0206A294.c; original range 0x0206AD4C–0x0206ADC0. */
#include "common.h"

/* strtod: parse a floating-point value from the character stream p, whose
   reader is ScanFloatStreamRead; stops after `count` characters.  end, when
   non-null, receives the stream position just past the parsed text, and an
   underflow/overflow raises errno 34 (ERANGE). */
double StringToDouble(M2C_UNK p,M2C_UNK end);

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
s32 fwide(void *arg0, s32 arg1) {
    s32 temp_r3;
    s32 var_r1;
    u32 temp_r2;

    var_r1 = arg1;
    if ((arg0 == NULL) || (temp_r3 = M2C_FIELD(arg0, s32 *, 4), (((u32) (temp_r3 << 0x16) >> 0x1D) == 0))) {
        return 0;
    }
    temp_r2 = (u32) (temp_r3 << 0x14) >> 0x1E;
    switch (temp_r2) {
    case 2:
        var_r1 = 1;
        break;
    case 0:
        if (var_r1 > 0) {
            M2C_FIELD(arg0, s32 *, 4) = (s32) ((temp_r3 & ~0xC00) | 0x800);
        } else if (var_r1 < 0) {
            M2C_FIELD(arg0, s32 *, 4) = (s32) ((temp_r3 & ~0xC00) | 0x400);
        }
        break;
    case 1:
        var_r1 = -1;
        break;
    }
    return var_r1;
}
#pragma opt_propagation reset
/* Copy `count` UTF-16 characters from src to dest. */
void CopyWideChars(u16 *dest, const u16 *src, s32 count);

/* Find the first of the len wide characters at text whose value equals value
 * (the wide-character counterpart of FindFirstByte); NULL when none matches. */
u16 *FindFirstWideChar(u16 *text, s32 value, u32 len);

