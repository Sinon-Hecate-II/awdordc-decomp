/* Split from main_02007EF4.c; original range 0x020085AC–0x0200864C. */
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
void InitRleDecompress(void *decoder, s32 dest, u32 *header) {
    M2C_FIELD(decoder, s32 *, DECOMP_OUT) = dest;
    M2C_FIELD(decoder, u32 *, DECOMP_REMAINING) = (u32) ((u32) *header >> 8);
    M2C_FIELD(decoder, s8 *, DECOMP_HDR) = 0;
    M2C_FIELD(decoder, s16 *, DECOMP_CNT) = 0;
    M2C_FIELD(decoder, s16 *, DECOMP_ACC) = 0;
    M2C_FIELD(decoder, s8 *, DECOMP_POS) = 0;
}

/* Initialise an LZ77 decoder state (DecompressState +0x04): record the output
 * address and the decompressed size from the block header, then clear the flag,
 * back-reference and output-accumulator fields. */
void InitLz77Decompress(void *decoder, s32 dest, u32 *header) {
    M2C_FIELD(decoder, s32 *, DECOMP_OUT) = dest;
    M2C_FIELD(decoder, u32 *, DECOMP_REMAINING) = (u32) ((u32) *header >> 8);
    M2C_FIELD(decoder, s8 *, DECOMP_HDR) = 0;
    M2C_FIELD(decoder, s8 *, DECOMP_CNT) = 0;
    M2C_FIELD(decoder, s8 *, DECOMP_PREV) = 0;
    M2C_FIELD(decoder, s8 *, DECOMP_HAVE) = 0;
    M2C_FIELD(decoder, s16 *, DECOMP_ACC) = 0;
    M2C_FIELD(decoder, s8 *, DECOMP_POS) = 0;
}

#pragma push
#pragma opt_propagation off
/* Initialise the Huffman decoder state (DecompressState +0x04): store the output
 * address and the decompressed size from the block header, take the header's low
 * nibble as the output pixel width, point the node pointer at the decoder's own
 * symbol buffer and clear the accumulators. */
void InitHuffmanDecompress(void *decoder, s32 dest, s32 *header) {
M2C_FIELD(decoder,s32 *,HUFFMAN_OUTPUT)=dest;
M2C_FIELD(decoder,u32 *,HUFFMAN_REMAINING)=(u32)*header>>8;
M2C_FIELD(decoder,s8 *,HUFFMAN_WORD_SHIFT)=(u32)(*header<<28)>>28;
M2C_FIELD(decoder,s16 *,HUFFMAN_NODE_COUNT)=-1;
M2C_FIELD(decoder,void **,HUFFMAN_NODE)=(u8 *)decoder+HUFFMAN_BUFFER;
M2C_FIELD(decoder,s32 *,HUFFMAN_OUT_WORD)=0;
M2C_FIELD(decoder,s8 *,HUFFMAN_WORD_BITS)=0;
M2C_FIELD(decoder,s32 *,HUFFMAN_BITS)=0;
M2C_FIELD(decoder,s8 *,HUFFMAN_BIT_COUNT)=0;
}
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

