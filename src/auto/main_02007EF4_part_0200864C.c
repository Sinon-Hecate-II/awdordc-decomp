/* Split from main_02007EF4.c; original range 0x0200864C–0x02008BB8. */
#include "common.h"
#include "sound.h"

typedef struct { u32 v[8]; } Copy32;
typedef struct { u32 v[1]; } Copy4;
typedef struct { u32 x, y, z; } CopyV3;

void MI_CpuCopy32(u8 *src, u8 *dst, u32 size);

void MTX_Copy33(CopyV3 *src, CopyV3 *dst);

void MTX_Copy43(CopyV3 *src, CopyV3 *dst);

void MI_CpuFill8(u8 *dst, u32 val, u32 size);

s32 func_020081c8(void);

void Ov001_DecompressBuffer(u32 *arg0,u8 *dst);

void func_0200826c(u32 *arg0, s16 *arg1);

#pragma push
#pragma optimize_for_size on
void func_0200836c(void *arg0, u32 *arg1);
#pragma pop
void func_02008464(u32 *arg0);

#pragma thumb on
void func_020084d0(const u8 *src, u16 *out);
#pragma thumb off
void func_02008538(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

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
s32 RleDecompress8Bit(void *arg0,u8 *src,s32 size){
 u8 *dst=M2C_FIELD(arg0,u8**,0);s32 remaining=M2C_FIELD(arg0,s32*,4);u32 hdr=M2C_FIELD(arg0,u8*,11);s32 cnt=M2C_FIELD(arg0,u16*,12);
 for(;;){
 if(!(hdr&128)){while(cnt>0){u8 val;cnt--;val=*src++;remaining--;*dst++=val;if(--size==0)goto done;}}
 else if(cnt>0){u8 val=*src++;do{remaining--;*dst++=val;}while(--cnt>0);if(--size==0)goto done;}
 hdr=*src++;cnt=hdr&127;if(hdr&128)cnt+=2;cnt++;if(--size==0)break;
 }
done:M2C_FIELD(arg0,u8**,0)=dst;M2C_FIELD(arg0,s32*,4)=remaining;M2C_FIELD(arg0,u8*,11)=hdr;M2C_FIELD(arg0,u16*,12)=cnt;return remaining;
}

#pragma push
#pragma opt_strength_reduction off
s32 RleDecompress16Bit(void *arg0,u8 *src,s32 size){
 struct S { u16 *out; s32 remain; u16 acc; u8 pos; u8 hdr; u16 cnt; };
 volatile struct S *s=arg0;
 u32 out;s32 remaining;u32 hdr;s32 cnt;u32 acc;s32 pos;u32 val;
 out=(u32)s->out;remaining=s->remain;hdr=s->hdr;cnt=s->cnt;acc=s->acc;pos=s->pos;
loop:
 if(remaining<=0)goto done;
 if(!(hdr&128)){
lit:
  if(cnt<=0)goto next;
  val=*src++;cnt--;acc|=val<<pos;pos+=8;if(pos==16){*(u16*)out=acc;out+=2;acc=0;pos=0;remaining-=2;}size--;
  if (size) goto lit;
  goto done;
 }
 else if(cnt>0){val=*src++;do{acc|=val<<pos;pos+=8;if(pos==16){*(u16*)out=acc;out+=2;acc=0;pos=0;remaining-=2;}}while(--cnt>0);if(--size==0)goto done;}
next:
 hdr=*src++;cnt=hdr&127; if ((hdr&128)==0) goto increment; cnt+=2;
increment: cnt++;if(--size!=0)goto loop;
done:s->out=(u16*)out;s->remain=remaining;s->hdr=hdr;s->cnt=cnt;s->acc=acc;s->pos=pos;return remaining;
}
#pragma pop
s32 Lz77Decompress8Bit(void *arg0, u8 *src, s32 size) {
    struct S { u8 *out; s32 remain; u16 unk8; u8 unkA; u8 hdr; u8 cnt; u8 prev; u8 have; };
    volatile struct S *s = (volatile struct S *)arg0;
    u8 *out = s->out;
    s32 remain = s->remain;
    u32 hdr = s->hdr;
    s32 cnt = s->cnt;
    u32 prev = s->prev;
    u32 have = s->have;

    if (remain <= 0) goto done;
    if (cnt == 0) goto reload;
loop:
    if (size == 0) goto done;
    if (!(hdr & 0x80)) {
        *out++ = *src++;
        remain--;
        size--;
    } else {
        if (have == 0) {
            prev = *src++;
            have = 1;
            size--;
        }
        if (size == 0) goto done;
        {
            u32 dist = (((prev & 0xF) << 8) | *src++) + 1;
            s32 count = 3 + ((s32)prev >> 4);
            have = 0;
            size--;
            if (count != 0) {
                do {
                    *out = out[-(s32)dist];
                    out++;
                    remain--;
                } while (--count > 0);
            }
        }
    }
    if (remain == 0) goto done;
    hdr <<= 1;
    if (--cnt != 0) goto loop;
reload:
    if (size == 0) goto done;
    hdr = *src++;
    cnt = 8;
    size--;
    goto loop;
done:
    s->out = out;
    s->remain = remain;
    s->hdr = hdr;
    s->cnt = cnt;
    s->prev = prev;
    s->have = have;
    return remain;
}

s32 Lz77Decompress16Bit(void *arg0, u8 *arg1, s32 arg2) {
    s32 temp_ip;
    s32 temp_r11_3;
    s32 var_r2;
    s32 var_r4;
    u16 *var_r3;
    u32 var_lr;
    u32 var_r9;
    u8 *var_r1;
    u8 temp_r11;
    u8 temp_r11_2;
    s32 var_r10;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r1 = arg1;
    var_r2 = arg2;
    var_r3 = M2C_FIELD(arg0, u16 **, 0);
    var_r4 = M2C_FIELD(arg0, s32 *, 4);
    var_r5 = M2C_FIELD(arg0, u8 *, 0xB);
    var_r6 = M2C_FIELD(arg0, u8 *, 0xC);
    var_r7 = M2C_FIELD(arg0, u8 *, 0xD);
    var_r8 = M2C_FIELD(arg0, u8 *, 0xE);
    var_r9 = M2C_FIELD(arg0, u16 *, 8);
    var_r10 = M2C_FIELD(arg0, u8 *, 0xA);
loop_1:
    if (var_r4 > 0) {
        if (var_r6 != 0) {
loop_3:
            if (var_r2 != 0) {
                if (!(var_r5 & 0x80)) {
                    temp_r11 = *var_r1;
                    var_r1 += 1;
                    var_r2 -= 1;
                    var_r9 |= temp_r11 << var_r10;
                    var_r10 += 8;
                    if (var_r10 == 0x10) {
                        *var_r3 = var_r9;
                        var_r3 += 1;
                        var_r4 -= 2;
                        var_r9 = 0;
                        var_r10 = 0;
                    }
                    goto block_23;
                }
                if (var_r8 == 0) {
                    var_r7 = *var_r1;
                    var_r1 += 1;
                    var_r8 = 1;
                    var_r2 -= 1;
                }
                if (var_r2 != 0) {
                    temp_r11_2 = *var_r1;
                    var_r1 += 1;
                    var_r8 = 0;
                    var_r2 -= 1;
                    temp_r11_3 = (temp_r11_2 | ((var_r7 & 0xF) << 8)) + 1;
                    var_r7 = ((s32) var_r7 >> 4) + 3;
                    if (var_r7 != 0) {
                        do {
                            temp_ip = temp_r11_3 - (var_r10 >> 3);
                            if (temp_ip == 0) {
                                var_r9 |= (var_r9 & 0xF) << 8;
                            } else {
                                var_lr = *(var_r3 - ((u32) (temp_ip + 1) >> 1));
                                if (!(temp_ip & 1)) {

                                } else {
                                    var_lr = (var_lr >> 8);
                                }
                                if (temp_ip & 1) {

                                } else {
                                    var_lr = var_lr & 255;
                                }
                                var_r9 |= var_lr << var_r10;
                            }
                            var_r10 += 8;
                            if (var_r10 == 0x10) {
                                *var_r3 = var_r9;
                                var_r3 += 1;
                                var_r4 -= 2;
                                var_r9 = 0;
                                var_r10 = 0;
                            }
                            var_r7 -= 1;
                        } while ((s64) (s32) var_r7 > 0);
                    }
block_23:
                    if (var_r4 != 0) {
                        var_r5 *= 2;
                        var_r6 -= 1;
                        if (var_r6 == 0) {
                            goto block_25;
                        }
                        goto loop_3;
                    }
                }
            }
        } else {
block_25:
            if (var_r2 != 0) {
                var_r5 = *var_r1;
                var_r1 += 1;
                var_r6 = 8;
                var_r2 -= 1;
                goto loop_1;
            }
        }
    }
    M2C_FIELD(arg0, u16 **, 0) = var_r3;
    M2C_FIELD(arg0, s32 *, 4) = var_r4;
    M2C_FIELD(arg0, u8 *, 0xB) = var_r5;
    M2C_FIELD(arg0, u8 *, 0xC) = var_r6;
    M2C_FIELD(arg0, u8 *, 0xD) = var_r7;
    M2C_FIELD(arg0, u8 *, 0xE) = var_r8;
    M2C_FIELD(arg0, u16 *, 8) = var_r9;
    M2C_FIELD(arg0, u8 *, 0xA) = var_r10;
    return var_r4;
}

s32 HuffmanDecompress(void *arg0, u8 *arg1, s32 arg2) {
    s16 var_r8;
    s32 temp_gt;
    s32 temp_ip_2;
    s32 var_r2;
    s32 var_r4;
    u32 *var_r3;
    u32 temp_ip_3;
    u32 var_r6;
    u32 var_r7;
    u8 *var_r1;
    u8 *var_r5;
    u8 temp_ip;
    u8 temp_lr;
    u8 temp_r11;
    u8 temp_r8;
    u8 var_r10;
    u8 var_r9;

    var_r1 = arg1;
    var_r2 = arg2;
    var_r3 = M2C_FIELD(arg0, u32 **, 0);
    var_r4 = M2C_FIELD(arg0, s32 *, 4);
    var_r5 = M2C_FIELD(arg0, u8 **, 8);
    var_r6 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r7 = M2C_FIELD(arg0, u32 *, 0x10);
    var_r8 = M2C_FIELD(arg0, s16 *, 0x14);
    var_r9 = M2C_FIELD(arg0, u8 *, 0x16);
    var_r10 = M2C_FIELD(arg0, u8 *, 0x17);
    temp_r11 = M2C_FIELD(arg0, u8 *, 0x18);
    if (var_r8 != 0) {
        if ((s32) var_r8 <= 0) {
            temp_r8 = *var_r1;
            var_r1 += 1;
            var_r2 -= 1;
            *var_r5 = temp_r8;
            var_r5 += 1;
            var_r8 = ((temp_r8 + 1) * 2) - 1;
        }
loop_3:
        if (var_r2 != 0) {
            temp_ip = *var_r1;
            var_r1 += 1;
            var_r2 -= 1;
            *var_r5 = temp_ip;
            var_r5 += 1;
            var_r8 -= 1;
            if (var_r8 != 0) {

            } else {
                var_r5 = arg0 + 0x1D;
            }
            if ((s64) (s32) var_r8 <= 0) {
                goto block_8;
            }
            goto loop_3;
        }
    } else {
block_8:
        if (var_r4 > 0) {
loop_9:
            if ((s32) var_r9 < 0x20) {
loop_10:
                if (var_r2 != 0) {
                    temp_ip_2 = *var_r1;
                    var_r1 += 1;
                    var_r2 -= 1;
                    var_r6 |= temp_ip_2 << var_r9;
                    var_r9 += 8;
                    if ((s32) var_r9 >= 0x20) {
                        goto loop_12;
                    }
                    goto loop_10;
                }
            } else {
loop_12:
                temp_ip_3 = var_r6 >> 0x1F;
                temp_lr = *var_r5;
                var_r5 = (((u32) var_r5 >> 1) * 2) + (((temp_lr & 0x3F) + 1) * 2) + temp_ip_3;
                var_r8 = 0;
                var_r6 *= 2;
                var_r9 -= 1;
                if (((temp_lr << temp_ip_3) & 0x80) && (var_r7 = (var_r7 >> temp_r11) | (*var_r5 << (0x20 - temp_r11)), var_r5 = arg0 + 0x1D, var_r10 += temp_r11, (var_r10 == 0x20))) {
                    *var_r3 = var_r7;
                    var_r3 += 4;
                    var_r10 = 0;
                    var_r4 -= 4;
                    temp_gt = (s64) var_r4 > 0;
                    if ((s64) var_r4 > 0) {

                    } else {
                        var_r4 = 0;
                    }
                    if (temp_gt) {
                        goto block_18;
                    }
                } else {
block_18:
                    if ((s32) var_r9 <= 0) {
                        if (var_r4 > 0) {
                            goto loop_9;
                        }
                    } else {
                        goto loop_12;
                    }
                }
            }
        }
    }
    M2C_FIELD(arg0, u32 **, 0) = var_r3;
    M2C_FIELD(arg0, s32 *, 4) = var_r4;
    M2C_FIELD(arg0, u8 **, 8) = var_r5;
    M2C_FIELD(arg0, u32 *, 0xC) = var_r6;
    M2C_FIELD(arg0, u32 *, 0x10) = var_r7;
    M2C_FIELD(arg0, s16 *, 0x14) = var_r8;
    M2C_FIELD(arg0, u8 *, 0x16) = var_r9;
    M2C_FIELD(arg0, u8 *, 0x17) = var_r10;
    M2C_FIELD(arg0, u8 *, 0x18) = temp_r11;
    return var_r4;
}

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

