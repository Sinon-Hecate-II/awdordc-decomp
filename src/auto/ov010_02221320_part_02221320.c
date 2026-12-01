/* Split from ov010_02221320.c; original range 0x02221320–0x02221474. */
#include "common.h"
extern s16 gAdpcmStepTable[];
extern s8 gAdpcmIndexTable3[];
static inline u8 Encode3(const s16 *input,void *state) {
s32 diff,code,index,step,pred;
pred=M2C_FIELD(state,s16*,0); index=M2C_FIELD(state,u8*,2);
diff=*input-pred; step=gAdpcmStepTable[index];
if(diff<0){code=4;diff=-diff;}else code=0;
if(diff>=step){code|=2;diff-=step;}
if(diff>=(step>>1))code|=1;
diff=step>>2;
if(code&2)diff+=step;
if(code&1)diff+=step>>1;
if(code&4)diff=-diff;
pred+=diff;
if(pred< -32768)pred=-32768;
if(pred>(s32)(-32768U>>17))pred=(s32)(-32768U>>17);
index+=gAdpcmIndexTable3[code];
if(index<0)index=0;else if(index>88)index=88;
M2C_FIELD(state,s16*,0)=pred; M2C_FIELD(state,s8*,2)=index;
return code;
}

static inline s16 DecodeNibble(void *state, s32 code) {
extern s8 gAdpcmIndexTable4[];
s32 pred, index, delta;
s16 step, sample;
index = M2C_FIELD(state, u8 *, 2);
step = gAdpcmStepTable[index];
pred = M2C_FIELD(state, s16 *, 0);
delta = step >> 3;
if (code & 4) delta += step;
if (code & 2) delta += step >> 1;
if (code & 1) delta += step >> 2;
if (code & 8) {
pred -= delta;
if (pred < -32768) pred = -32768;
} else {
pred += delta;
if (pred > 32767) pred = 32767;
}
index += gAdpcmIndexTable4[code];
if (index < 0) index = 0; else if (index > 88) index = 88;
sample = (s16) pred;
M2C_FIELD(state, s16 *, 0) = sample;
M2C_FIELD(state, u8 *, 2) = index;
return sample;
}

/* Decodes count bytes of 4-bit IMA-ADPCM into s16 samples: each byte holds two
 * nibbles, low nibble first, and the codec state carries across them. */
void DecodeAdpcm4Bit(u8 *input, void *output, u32 count, void *state) {
    u32 i;
    s16 *samples = output;
    for (i = 0; i < count; i++) {
        *samples++ = DecodeNibble(state, *input & 0xF);
        *samples++ = DecodeNibble(state, (*input >> 4) & 0xF);
        input++;
    }
}

void EncodeAdpcm4Bit(s8 *arg0, void *arg1, u32 arg2, void *arg3);

#pragma scheduling off
void DecodeAdpcm3Bit(void *arg0,void *arg1,s32 arg2,void *state);
void EncodeAdpcm3Bit(u8 *out,s16 *in,u32 count,void *state);

#pragma scheduling off
void DecodeAdpcm2Bit(u8 *arg0,void *arg1,u32 arg2,void *arg3);
