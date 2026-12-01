/* Split from main_0206A294.c; original range 0x0206ABD8–0x0206AD4C. */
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
u32 strtoul(s8 *text, s8 **endptr, s32 base) {
    u32 ScanUint();
    void ScanFloatStreamRead();
    extern s32 gErrno;
    s32 count;
    s32 negative;
    s32 overflow;
    M2C_UNK state[2];
    u32 value;
    state[0] = (M2C_UNK)text;
    state[1] = 0;
    value = ScanUint(base, 0x7fffffff, ScanFloatStreamRead, state, &count, &negative, &overflow);
    if (endptr != 0) {
        *endptr = text + count;
    }
    if (overflow != 0) {
        value = -1;
        gErrno = 34; /* ERANGE */
        goto done;
    }
    if (negative != 0) {
        return -value;
    }
    done: return value;
}
#pragma opt_strength_reduction reset
#pragma opt_instruction_scheduling reset
/* strtol: parse a signed integer from the character stream text, read through
   ScanFloatStreamRead; base is the radix (0 selects it from a 0/0x prefix).
   endptr, when non-null, receives the stream position just past the parsed
   text.  A value that does not fit in 32 bits is clamped to LONG_MAX/LONG_MIN
   and raises errno 34 (ERANGE). */
s32 strtol(M2C_UNK text,M2C_UNK endptr,M2C_UNK base){
u32 ScanUint();void ScanFloatStreamRead();extern s32 gErrno;
s32 count,negative,overflow; M2C_UNK state[2];u32 value;
state[0]=text;state[1]=0;
value=ScanUint(base,0x7fffffff,ScanFloatStreamRead,state,&count,&negative,&overflow);
if(endptr)M2C_FIELD(endptr,s32*,0)=text+count;
if(overflow || (!negative && value>0x7fffffffU) || (negative && value>0x80000000U)){
value=negative?0x80000000:0x7fffffff;gErrno=34;return value;
}
return negative?-value:value;
}

/* Parse a base-10 signed integer from a null-terminated string (the game's atoi). */
s32 ParseInt(s8 *text) {
    return strtol(text, 0, 10);
}

#pragma opt_propagation off
s32 fwide(void *arg0, s32 arg1);
#pragma opt_propagation reset
/* Copy `count` UTF-16 characters from src to dest. */
void CopyWideChars(u16 *dest, const u16 *src, s32 count);

/* Find the first of the len wide characters at text whose value equals value
 * (the wide-character counterpart of FindFirstByte); NULL when none matches. */
u16 *FindFirstWideChar(u16 *text, s32 value, u32 len);

