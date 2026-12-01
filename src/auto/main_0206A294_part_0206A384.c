/* Split from main_0206A294.c; original range 0x0206A384–0x0206ABD8. */
#include "common.h"

/* strtod: parse a floating-point value from the character stream p, whose
   reader is ScanFloatStreamRead; stops after `count` characters.  end, when
   non-null, receives the stream position just past the parsed text, and an
   underflow/overflow raises errno 34 (ERANGE). */
double StringToDouble(M2C_UNK p,M2C_UNK end);

/* atof: parse the double that begins a null-terminated string, ignoring where parsing stopped. */
void atof(M2C_UNK string);

#pragma opt_peephole off
u32 ScanUint(s32 base, s32 width, s32 (*read)(void *, s32, s32), void *stream, s32 *count, s32 *negative, s32 *overflow)
{
  extern u16 gCharClassTable[];
  extern u8 gAsciiUpper[];
  u32 _u32_div_f(u32, u32);
  register s32 state;
  s32 ch;
  register u32 consumed;
  s32 spaces;
  u32 limit;
  u32 value;
  state = 0;
  spaces = (*overflow = state);
  *negative = state;
  limit = state;
  consumed = 0;
  value = state;
  state = 1;
  if ((((base < 0) || (base == 1)) || (base > 36)) || (width < 1))
  {
    state = 64;
  }
  else
  {
    ch = read(stream, spaces, (consumed = spaces + 1, spaces));
  }
  if (base)
  {
    limit = _u32_div_f(~0U, base);
  }
  while ((((s32)consumed <= width) && (ch != (-1))) && (!(state & 96)))
  {
    switch (state)
    {
      case 1:
        if (((ch < 0) || (ch >= 128)) ? (0) : (gCharClassTable[ch] & 256))
      {
        ch = read(stream, 0, 0);
        ++spaces;
        break;
      }
        if (ch == '+')
      {
        ++consumed;
        ch = read(stream, 0, 0);
      }
      else
        if (ch == '-')
      {
        ++consumed;
        ch = read(stream, 0, 0);
        *negative = 1;
      }
        state = 2;
        break;

      case 2:
        if (((base == 0) || (base == 16)) && (ch == '0'))
      {
        state = 4;
        ++consumed;
        ch = read(stream, 0, 0);
      }
      else
      {
        state = 8;
      }
        break;

      case 4:
        if ((ch == 'X') || (ch == 'x'))
      {
        base = 16;
        state = 8;
        ++consumed;
        ch = read(stream, 0, 0);
      }
      else
      {
        if (!base)
        {
          base = 8;
        }
        state = 16;
      }
        break;

      case 8:

      case 16:
        if (!base)
      {
        base = 10;
      }
        if (!limit)
      {
        limit = _u32_div_f(~0U, base);
      }
        if (((ch < 0) || (ch >= 128)) ? (0) : (gCharClassTable[ch] & 8))
      {
        ch -= '0';
        if (ch >= base)
        {
          state = (state == 16) ? (32) : (64);
          ch += '0';
          break;
        }
      }
      else
      {
        if ((!(((ch < 0) || (ch >= 128)) ? (0) : (gCharClassTable[ch] & 1))) || (((((ch < 0) || (ch >= 128)) ? (ch) : (gAsciiUpper[ch])) - ('A' - 10)) >= base))
        {
          state = (state == 16) ? (32) : (64);
          break;
        }
        ch = ((ch < 0) || (ch >= 128)) ? (ch) : (gAsciiUpper[ch]);
        ch -= 'A' - 10;
      }
        if (value > limit)
      {
        *overflow = 1;
      }
        value *= base;
        if (((u32) ch) > ((~0U) - value))
      {
        *overflow = 1;
      }
        value += ch;
        state = 16;
        ++consumed;
        ch = read(stream, 0, 0);
        break;

    }

  }

  if (!(state & 52))
  {
    value = 0;
    *count = 0;
  }
  else
  {
    *count = (consumed - 1) + spaces;
  }
  read(stream, ch, 1);
  return value;
}
#pragma opt_peephole reset
u64 func_0206a76c(s32 base,s32 width,s32 (*get)(void *,s32,s32),void *ctx,s32 *count,s32 *negative,s32 *overflow) {
extern u16 gCharClassTable[]; extern u8 gAsciiUpper[];
s32 state,c,n,space,d; u64 limit,value;
u64 _ll_udiv(u64,u64);
*overflow=0;value=0;limit=0;*negative=0;state=1;space=0;n=0;
if(base<0 || base==1 || base>36 || width<1)state=64;
else {n++;c=get(ctx,0,0);if(base)limit=_ll_udiv(~(u64)0,(s64)base);}
while(n<=width && c!=-1 && !(state&96)){
switch(state){
case 1:
if(((c<0 || c>=128)?0:(gCharClassTable[c]&256))){c=get(ctx,0,0);space++;break;}
if(c=='+'){n++;c=get(ctx,0,0);}else if(c=='-'){n++;c=get(ctx,0,0);*negative=1;}state=2;break;
case 2:
if((base==0 || base==16)&&c=='0'){state=4;n++;c=get(ctx,0,0);}else state=8;break;
case 4:
if(c=='X'||c=='x'){base=16;state=8;n++;c=get(ctx,0,0);}else {if(!base)base=8;state=16;}break;
case 8: case 16:
if(!base)base=10;if(!limit)limit=_ll_udiv(~(u64)0,(s64)base);
if(((c<0 || c>=128)?0:(gCharClassTable[c]&8))){c-='0';if(c>=base){state=state==16?32:64;c+='0';break;}}
else {
if(!((c<0||c>=128)?0:(gCharClassTable[c]&1)) || (c<0||c>=128?c:gAsciiUpper[c])-55>=base){state=state==16?32:64;break;}
if(c<0){}else if(c<128)c=gAsciiUpper[c];c-=55;
}
if(value>limit)*overflow=1;value*=base;if((u64)(s64)c>~(u64)0-value)*overflow=1;value+=c;state=16;n++;c=get(ctx,0,0);break;
}}
if(!(state&52)){value=0;*count=0;}else *count=n-1+space;
get(ctx,c,1);return value;
}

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

