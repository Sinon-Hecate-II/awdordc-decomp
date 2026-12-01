/* Split from main_02007EF4.c; original range 0x02007EF4–0x020085AC. */
#include "common.h"
#include "sound.h"

typedef struct { u32 v[8]; } Copy32;
typedef struct { u32 v[1]; } Copy4;
typedef struct { u32 x, y, z; } CopyV3;

void MI_CpuCopy32(u8 *src, u8 *dst, u32 size) {
    u8 *end = dst + size;
    u8 *end32 = dst + ((size >> 5) << 5);
    while (dst < end32) {
        *(Copy32 *)dst = *(Copy32 *)src;
        src += 32;
        dst += 32;
    }
    while (dst < end) {
        *(Copy4 *)dst = *(Copy4 *)src;
        src += 4;
        dst += 4;
    }
}

void MTX_Copy33(CopyV3 *src, CopyV3 *dst) {
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

void MTX_Copy43(CopyV3 *src, CopyV3 *dst) {
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
}

void MI_CpuFill8(u8 *dst, u32 val, u32 size) {
    u32 v16;
    u32 v32;
    u32 n;

    if (size == 0)
        return;
    if ((u32)dst & 1) {
        u16 *q = (u16 *)(dst - 1);
        *q = (u16)((*q & 0xFF) | (val << 8));
        dst++;
        size--;
        if (size == 0)
            return;
    }
    if (size < 2)
        goto tail;
    v16 = val | (val << 8);
    if ((u32)dst & 2) {
        *(u16 *)dst = (u16)v16;
        dst += 2;
        size -= 2;
        if (size == 0)
            return;
    }
    v32 = v16 | (v16 << 16);
    n = size & ~3;
    if (n != 0) {
        u8 *end = dst + n;
        size -= n;
        do {
            *(u32 *)dst = v32;
            dst += 4;
        } while (dst < end);
    }
    if (size & 2) {
        *(u16 *)dst = (u16)v16;
        dst += 2;
    }
tail:
    if (size & 1) {
        u16 *q = (u16 *)dst;
        *q = (u16)((*q & 0xFF00) | (val & 0xFF));
    }
}

s32 func_020081c8(void) {
    return M2C_ERROR(/* unknown instruction: swp $r0, $r0, ($r1) */);
}

void Ov001_DecompressBuffer(u32 *arg0,u8 *dst){
 s32 remaining=*arg0++>>8;u8 *src=(u8*)arg0;
 while(remaining>0){u32 flags=*src++; s32 bits=8;
 while(--bits>=0){if(!(flags&128)){*dst++=*src++;remaining--;}
 else{s32 count=(*src>>4)+3;u32 off=(*src++&15)<<8;off|=*src++;off++;remaining-=count;do{u32 val=dst[-off];*dst++=val;}while(--count>0);}
 if(remaining<=0)break; flags<<=1;}
 }
}

void func_0200826c(u32 *arg0, s16 *arg1) {
    u8 *in = (u8 *)arg0;
    s16 *out = arg1;
    s32 acc = 0;
    s32 bit = 0;
    s32 remaining = (s32)(*arg0 >> 8);
    in += 4;
    while (remaining > 0) {
        u8 code = *in++;
        s32 n = 8;
        for (;;) {
            if (--n < 0) break;
            if (!(code & 0x80)) {
                acc |= (*in++) << bit;
                remaining--;
                bit ^= 8;
                if (bit == 0) *out++ = acc;
                if (bit == 0) acc = 0;
            } else {
                s32 count = 3 + (*in >> 4);
                u32 len = (((*in++ & 0xF) << 8) | *in++) + 1;
                s32 shift = (8 - bit) ^ ((len & 1) << 3);
                remaining -= count;
                do {
                    u32 dist;
                    u32 word;
                    s32 val;
                    shift ^= 8;
                    dist = ((len + ((8 - bit) >> 3)) >> 1) << 1;
                    word = *(u16 *)((u8 *)out - dist);
                    val = (word & (0xFF << shift)) >> shift;
                    acc |= val << bit;
                    bit ^= 8;
                    if (bit == 0) *out++ = acc;
                    if (bit == 0) acc = 0;
                    count--;
                } while (count > 0);
            }
            if (remaining <= 0) break;
            code <<= 1;
        }
    }
}

#pragma push
#pragma optimize_for_size on
void func_0200836c(void *arg0, u32 *arg1) {
    s32 sp0;
    s32 temp_r2;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r9;
    s32 var_lr;
    s32 var_r8;
    u32 *var_r0;
    u32 *var_r1;
    u32 var_ip;
    u32 var_r3;
    u32 var_r5;
    u8 *temp_r7;
    u8 *var_r2;

    var_r1 = arg1;
    temp_r2 = arg0 + 4;
    temp_r7 = temp_r2 + 1;
    temp_r4 = M2C_FIELD(arg0, u8 *, 0) & 0xF;
    var_r3 = 0;
    var_lr = 0;
    sp0 = (temp_r4 & 7) + 4;
    var_ip = M2C_FIELD(arg0, u32 *, 0) >> 8;
    var_r0 = temp_r2 + ((M2C_FIELD(arg0, u8 *, 4) + 1) * 2);
    var_r2 = temp_r7;
loop_1:
    if ((s32) var_ip > 0) {
        var_r8 = 0x20;
        var_r5 = *var_r0;
        var_r0++;
loop_3:
        var_r8 -= 1;
        if ((s32) var_r8 >= 0) {
            temp_r9 = 1 & (var_r5 >> 0x1F);
            temp_r6 = *var_r2 << temp_r9;
            var_r2 = (((u32) var_r2 >> 1) * 2) + (((*var_r2 & 0x3F) + 1) * 2) + temp_r9;
            if (temp_r6 & 0x80) {
                var_r3 = (var_r3 >> temp_r4) | (*var_r2 << (0x20 - temp_r4));
                var_r2 = temp_r7;
                var_lr += 1;
                if (var_lr == sp0) {
                    *var_r1 = var_r3;
                    var_r1++;
                    var_ip -= 4;
                    var_lr = 0;
                }
            }
            if ((s32) var_ip > 0) {
                var_r5 *= 2;
                goto loop_3;
            }
        }
        goto loop_1;
    }
}
#pragma pop
void func_02008464(u32 *arg0) {
    s32 temp_r2;
    s32 var_r2;
    s32 var_r2_2;
    u32 var_r7;
    u8 *var_r0;
    u8 temp_r4;

    var_r0 = arg0 + 4;
    var_r7 = (u32) *arg0 >> 8;
loop_1:
    if ((s32) var_r7 > 0) {
        temp_r4 = *var_r0;
        var_r0 += 1;
        temp_r2 = temp_r4 & 0x7F;
        if (!(temp_r4 & 0x80)) {
            var_r2 = temp_r2 + 1;
            var_r7 -= var_r2;
            do {
                var_r0 += 1;
                M2C_ERROR(/* unknown instruction: swpb $r3, $r3, ($r1) */);
                var_r2 -= 1;
            } while ((s64) var_r2 > 0);
        } else {
            var_r2_2 = temp_r2 + 3;
            var_r7 -= var_r2_2;
            var_r0 += 1;
            do {
                M2C_ERROR(/* unknown instruction: swpb $r4, $r5, ($r1) */);
                var_r2_2 -= 1;
            } while ((s64) var_r2_2 > 0);
        }
        goto loop_1;
    }
}

#pragma thumb on
void func_020084d0(const u8 *src, u16 *out) {
u32 acc=0; s32 remaining=*(const u32 *)src>>8; s32 pos=0;
volatile u32 header; volatile u32 val;
src+=4;
while(remaining>0) {
s32 cnt;
header=*src; ++src;
cnt=(header<<25)>>25;
if((header>>7)==0) {
cnt++; remaining-=cnt;
do { acc|=*src<<pos; ++src; pos^=8; if(!pos) {*out++=acc;acc=0;} }while(--cnt>0);
} else {
cnt+=3; remaining-=cnt;
val=*src; ++src;
do {acc|=val<<pos;pos^=8;if(!pos){*out++=acc;acc=0;}}while(--cnt>0);
}
}
}
#pragma thumb off
void func_02008538(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 DmaCheckChannelConflict(s32, s32);
    void DmaValidateTransfer(s32, s32, s32, s32);
    void DmaStartTransferLocked(s32, s32, s32, s32);

    s32 off;
    volatile u32 *p;

    DmaCheckChannelConflict(arg0, -1);
    DmaValidateTransfer(arg0, arg1, arg3, 0x1000000);

    if (arg3 != 0) {
        off = arg0;
        off = arg0 + (off << 1);
        off += 2;
        off <<= 2;

        p = (volatile u32 *)(off + 0xB0);

        if (p[0x1000000] & 0x80000000) {
            return;
        }

        DmaStartTransferLocked(arg0, arg1, arg2, 0xaf000001);
        return;
    }
}

/* Set up the RLE decoder: store the output pointer, take the uncompressed size
 * from the compressed header word, and clear the flag byte, the flag bits left
 * in it and the 16-bit output accumulator. */
void InitRleDecompress(void *decoder, s32 dest, u32 *header);

/* Initialise an LZ77 decoder state (DecompressState +0x04): record the output
 * address and the decompressed size from the block header, then clear the flag,
 * back-reference and output-accumulator fields. */
void InitLz77Decompress(void *decoder, s32 dest, u32 *header);

#pragma push
#pragma opt_propagation off
/* Initialise the Huffman decoder state (DecompressState +0x04): store the output
 * address and the decompressed size from the block header, take the header's low
 * nibble as the output pixel width, point the node pointer at the decoder's own
 * symbol buffer and clear the accumulators. */
void InitHuffmanDecompress(void *decoder, s32 dest, s32 *header);
#pragma pop
s32 RleDecompress8Bit(void *arg0,u8 *src,s32 size);

#pragma push
#pragma opt_strength_reduction off
s32 RleDecompress16Bit(void *arg0,u8 *src,s32 size);
#pragma pop
s32 Lz77Decompress8Bit(void *arg0, u8 *src, s32 size);

s32 Lz77Decompress16Bit(void *arg0, u8 *arg1, s32 arg2);

s32 HuffmanDecompress(void *arg0, u8 *arg1, s32 arg2);

#pragma peephole reset
#pragma opt_strength_reduction reset
/* Boot helper: split WRAM so the ARM7 owns it (the OS's standard setting) and
 * stop/reset DMA0, which the boot loader may have left running. */
void InitWramAndDma0(void);

/* ARM7 sound command 1: release hardware `channel` after its voice has ramped
 * down, letting the sound driver stop and free it. */
void Sound_ReleaseArm7Channel(u8 channel);

/* Send ARM7 sound command 2 for `channel`: the caller hands over the hardware
 * channel a voice is about to be keyed on, so the two commands reach the ARM7
 * in order.  The remaining three values are passed through unchanged. */
void func_02008bf0(M2C_UNK channel, M2C_UNK arg1, M2C_UNK arg2, s32 arg3);

/* Send ARM7 sound command 3, the channel-stop command, for hardware `channel`;
 * the per-frame voice update sends it once a started voice's stop is pending. */
void Sound_StopArm7Channel(u8 channel);

/* Set sound hardware `channel`'s volume to `volume` (ARM7 channel parameter 6,
 * curve mode 2).  Sound_UpdateVoices and Sound_ReleaseVoice use it. */
void Sound_SendChannelVolume(M2C_UNK channel, M2C_UNK volume);

/* Send ARM7 sound command 6: set hardware `channel`'s pan to `pan`, easing with
 * curve mode 1.  The per-frame voice update uses it to place a starting voice in
 * the stereo field. */
void Sound_SendChannelPan(u8 channel, s32 pan);

/* Send ARM7 sound command 7 for `channel`: move the voice playing on it to
 * pitch `value` over `duration` frames (player parameter 0xC, with mode 2).
 * Sound_SetPlayerPitch and the ov001 scroll-drag tick are its callers. */
void Sound_SendPlayerPitch(u8 channel, s32 value, s32 duration);

/* Set sequence player `player`'s pan to `value`, easing to it over `duration`
 * frames (ARM7 sound player parameter 9, pan). */
void Sound_SendPlayerPan(M2C_UNK player, M2C_UNK value, M2C_UNK duration);

/* Send ARM7 sound command 9 for hardware `channel` with two values and no
 * fourth argument; the only caller sends 0xFFFF and the channel's stored
 * SOUND_CHANNEL_UNK_1C word right after the channel has been prepared to start
 * a sequence. */
void func_02008ca0(M2C_UNK channel, M2C_UNK value, M2C_UNK parameter);

/* Send ARM7 sound command 0xC, the counterpart of Sound_StopChannels: it starts
 * the hardware channels selected by `channelMask` (one bit per channel) and hands
 * the ARM7 the two reserved-channel masks in the first two arguments. */
void Sound_StartChannels(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK channelMask, s32 arg3);

/* Send the ARM7 "stop channels" command (id 0xD) for the channels selected by
 * channelMask, first bumping the in-flight command counter of each selected
 * channel so Sound_WaitForCommand can tell when the ARM7 has processed it. */
void Sound_StopChannels(M2C_UNK arg0, M2C_UNK arg1, u32 channelMask, s32 arg3);

/* Register `callback`/`callbackArg` as the ARM7 timer callback for hardware
 * `channel` and start that channel's timer (ARM7 sound command 0x12) with the
 * timer parameters; the freshly bumped generation is sent as the last argument. */
void Sound_StartChannelTimer(M2C_UNK channel, M2C_UNK period, M2C_UNK reload, M2C_UNK callback, s32 callbackArg);

/* Send ARM7 sound command 8 for `channel` with two values: the sound-slot code
 * uses it to hand a channel level and a duration to the driver. */
void Sound_SetChannelLevel(M2C_UNK channel, M2C_UNK value, M2C_UNK duration);

/* Send ARM7 sound command 0x1A: tell the sound driver to reserve the hardware
 * channels selected by `channelMask` (one bit per channel).  The second command
 * word is passed along as it comes (0 at the only caller, Sound_ReserveChannels). */
void Sound_Arm7ReserveChannels(s32 channelMask, s32 arg1);

/* Send ARM7 sound command 0x1B: tell the sound driver to release the hardware
 * channels selected by `channelMask` (one bit per channel).  The second command
 * word is passed along to the driver (0 at every caller). */
void Sound_Arm7ReleaseChannels(M2C_UNK channelMask, M2C_UNK arg1);

/* Send ARM7 sound command 0x14: write a precomputed hardware volume, given as
 * its low and high bytes, to every channel selected by `channelMask` (one bit per
 * channel). */
void Sound_SetHwChannelVolumes(M2C_UNK channelMask, M2C_UNK volumeLow, M2C_UNK volumeHigh);

/* Send ARM7 sound command 0x15: write `volume` to the single hardware channel
 * selected by `channelMask` (one bit per channel). */
void Sound_SetHwChannelVolume(M2C_UNK channelMask, M2C_UNK volume);

/* Send the ARM7 "start channel" command (id 0xE), which keys one hardware
 * channel on with a sample: the channel number and its timer period (rate << 5)
 * in the first word, the sample address in the second, the length in 32-bit
 * words with the volume and its loop flags in the third, and the loop start
 * point, pan, play mode and channel flags in the last. */
void Sound_StartChannel(s32 channel, s32 playMode, s32 sampleAddr, s32 channelFlags, s32 loopStart, s32 lengthWords, s32 volume, s32 loopFlags, s32 timer, s32 pan);

/* Send ARM7 sound command 0x1E to free the sequence memory between
 * `startAddress` and `endAddress`; the other two words are unused. */
void Sound_FreeSequenceMemory(M2C_UNK startAddress, M2C_UNK endAddress);

/* Send ARM7 sound command 0x1F to free the bank-archive memory between
 * `startAddress` and `endAddress`; the other two words are unused. */
void Sound_FreeBankArchiveMemory(M2C_UNK startAddress, M2C_UNK endAddress);

/* Send ARM7 sound command 0x20 to free the wave-archive memory between
 * `startAddress` and `endAddress`; the other two words are unused. */
void Sound_FreeWaveArchiveMemory(M2C_UNK startAddress, M2C_UNK endAddress);

