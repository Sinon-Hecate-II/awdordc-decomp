/* Split from ov010_02224F94.c; original range 0x0222531C–0x02225538. */
#include "common.h"
extern s16 data_ov010_0222c03c[];
extern s16 data_ov010_0222ddb4[];
extern s32 data_ov010_0222d95c[];
extern s32 data_ov010_0222d944[];
extern s32 data_ov010_0222d920[4];
extern s32 data_ov010_0222d914;
extern s32 gStreamVoiceState;

#pragma opt_strength_reduction off
s32 func_ov010_02224f94(s32 a, u32 b, u8 *c);
#pragma opt_strength_reduction reset
/* Size the voice-activity detector's silence window: a voice packet carries 16
 * payload units of VOICE_CODEC_PAYLOAD_UNIT_BYTES bytes each, so a burst ends
 * after 15 silent units (one unit short of a packet).  Then reset the detector. */
void VoiceActivity_InitWindow(void);

#pragma opt_instruction_scheduling off
s32 func_ov010_0222519c(s16 *a,u32 bytes);
#pragma opt_instruction_scheduling reset
/* Reset the voice codec's filter state: clear the sample history buffer, rewind
 * the two history indices (read at 0x19D, write at 0) and load the initial tap
 * coefficients into the two tap registers. */
void VoiceCodec_ResetState(void);

/* Copy `size` bytes of freshly received voice samples into the codec's shared
 * reference sample buffer. */
void VoiceCodec_LoadSampleBuffer(M2C_UNK samples, M2C_UNK size);

void VoiceCodec_ProcessFrame(M2C_UNK arg0, M2C_UNK *arg1, M2C_UNK arg2, M2C_UNK arg3) {
    extern M2C_UNK data_ov010_0222d930;
    volatile u16 *hw0 = (volatile u16 *) 0x4000280;
    volatile u32 *hw1 = (volatile u32 *) 0x40002a0;
    volatile u32 *hw2 = (volatile u32 *) 0x40002b4;
    M2C_UNK *g;
    M2C_UNK *g2 = arg1;
    s16 *buf = (s16 *) arg0;
    s16 *tab = (s16 *) data_ov010_0222ddb4;
    u32 count = (u32) arg2 >> 1;
    s64 sum = 0;
    u32 idx = 0;
    s32 lr = 0x3fff8000;

    #pragma opt_loop_invariants off
if (count == 0) goto tail1;

    do {
        s32 r4, a,b,c,d,e,r9,r10,r5v; volatile s32 old; u32 r7,sp0;
        s16 r6;

        g = (M2C_UNK *)&data_ov010_0222d930;
        r4 = idx << 1;
        r7 = M2C_FIELD(g, volatile s32 *, 0xc);
        r6 = ((s16 *) g2)[idx];
        tab[r7] = r6;
        r4 = M2C_FIELD(g, volatile s32 *, 0x8);
        sp0 = r4;
        r6 = tab[r4];
        M2C_FIELD(g, volatile s32 *, 0x2c) = r6;

        r9 = M2C_FIELD(g, volatile s32 *, 0x3c);
        r10 = M2C_FIELD(g, volatile s32 *, 0x24);
        r5v = M2C_FIELD(g, volatile s32 *, 0x40);
        r10 = r10 * r9;
        a = M2C_FIELD(g, volatile s32 *, 0x28);
        old = r9; a = r5v * a + r10;
        M2C_FIELD(g, volatile s32 *, 0x40) = old;
        r9 = M2C_FIELD(g, volatile s32 *, 0x38);
        b = M2C_FIELD(g, volatile s32 *, 0x20);
        b = r9 * b + a;
        M2C_FIELD(g, volatile s32 *, 0x3c) = r9;
        r9 = M2C_FIELD(g, volatile s32 *, 0x34);
        c = M2C_FIELD(g, volatile s32 *, 0x1c);
        b = r9 * c + b;
        M2C_FIELD(g, volatile s32 *, 0x38) = r9;
        r9 = M2C_FIELD(g, volatile s32 *, 0x30);
        d = M2C_FIELD(g, volatile s32 *, 0x18);
        b = r9 * d + b;
        M2C_FIELD(g, volatile s32 *, 0x34) = r9;
        e = M2C_FIELD(g, volatile s32 *, 0x14);
        r4 = r6 * e + b;
M2C_FIELD(g,s32 *,0x30)=r6;
        if (r4 > lr) r4 = lr;
        else if (r4 < (s32)0xc0000000) r4 = 0xc0000000u;
        r7 = r7 + 1;
        r7 = r7 & ((u32)lr >> 19);
        M2C_FIELD(g, volatile s32 *, 0xc) = r7;
        sp0 = sp0 + 1;
        sp0 = sp0 & ((u32)lr >> 19);
        M2C_FIELD(g, volatile s32 *, 0x8) = sp0;
        r4 = r4 >> 15;
        ((s16 *) g2)[idx] = (s16) r4;
        {
            s16 q = ((s16 *)g2)[idx];
            ((s16 *)g2)[idx]=buf[idx];
            sum += q*q;
        }
        idx++;
    } while (idx < count);

tail1:
#pragma opt_common_subs off

    hw0[0] = 1;
    *(volatile u32 *) ((char *) hw0 + 0x10) = (u32)sum;
    *(volatile u32 *) ((char *) hw0 + 0x14) = (u32)(sum>>32);
    *(volatile u32 *) ((char *) hw0 + 0x18) = count;
    *(volatile u32 *) ((char *) hw0 + 0x1c) = 0;
    {
        u32 t;
        do {
            t = hw0[0];
        } while (t & 0x8000);
    }
    {
        u32 t0 = hw1[0];
        ((volatile u16 *) hw1)[0x10 >> 1] = 0;
        hw1[0x18 >> 2] = t0;
        {
            u32 t;
            do {
                t = ((volatile u16 *) hw1)[0x10 >> 1];
            } while (t & 0x8000);
        }
    }
    {
        u32 r4v = hw2[0];
        u32 r1v = r4v + (r4v << 1);
        u32 thr = (u32) arg3 << 1;
        if (r1v < thr) {
            *(volatile u16 *) ((M2C_UNK *)&data_ov010_0222d930) = 0;
            return;
        }
        if ((u32) arg3 < r4v) {
            *(volatile u16 *) ((M2C_UNK *)&data_ov010_0222d930) = 4;
        }
        {
            s32 t = *(volatile s16 *) ((M2C_UNK *)&data_ov010_0222d930);
            if (t < 4) {
                t++;
                *(volatile s16 *) ((M2C_UNK *)&data_ov010_0222d930) = (s16) t;
            }
        }
        if (count > 0) {
            u32 r5v = 0;
            do {
                s32 r4b = (s32) *(volatile s16 *) ((M2C_UNK *)&data_ov010_0222d930);
                s32 v = buf[r5v];
                v = v >> r4b;
                buf[r5v] = (s16) v;
                r5v++;
            } while (r5v < count);
        }
    }
#pragma opt_common_subs reset
}

/* Normalize one outgoing voice payload: run the codec's adaptive-gain stage over
 * `payload` (`size` bytes) at the given measured energy level, handing it the
 * shared codec sample buffer as the stage's reference. */
void VoiceCodec_NormalizePayload(void *payload, u32 size, u32 level);

/* Add two signed 16-bit sample buffers into `out`, four samples a turn, clamping
 * every sum to the 16-bit range; `size` is the buffer size in bytes. */
void func_ov010_02225558(s16 *a,s16 *b,s16 *out,u32 size);

s32 func_ov010_02225640(void *arg);

/* Tear down the voice-chat session: clear the attached-context count and the
 * link's context lists and packet pool, then mark the session inactive and its
 * connection kind unknown. */
void VoiceChat_ResetSession(void);

/* Per-frame update of a running voice-chat session: count the frames, check the
 * link for a timed-out exchange every 16 frames, then play the frames queued for
 * the codec and decode the packets that have arrived. */
void VoiceChat_Tick(void);

/* Feed one incoming voice-chat packet to the dispatcher; when it carried audio
 * (dispatcher result 1) hand the decoded left/right samples to the registered
 * stream callback.  Returns 0 for a packet with the wrong magic, 1 otherwise. */
s32 VoiceChat_ReceivePacket(s32 peer, s32 packet, s32 length);

#pragma opt_instruction_scheduling off
s32 VoiceChat_DispatchPacket(s32 a,s32 b,s32 c,s32 *out);
#pragma opt_instruction_scheduling reset
/* ARM7 transfer-end callback of DisableVoiceStream: mark the streaming voice paused
 * (read back by IsVoiceStreamPaused). */
void PauseVoiceStream(void);

/* ARM7 transfer-end callback of the streamed voice (posted by
 * DisableVoiceStream): restart the voice-activity detector and clear the voice's
 * pause flag. */
void StreamedVoice_TransferEnded(void);

/* Segment callback of the streaming voice player (installed by
 * StartStreamedVoice).  On the voice's very first segment it only silences every
 * note's sample buffer.  On each later segment it flips between the two sample
 * buffers of the voice, fills the one being played with the next received link
 * packet, sends the finished buffer back over the link, and flushes the written
 * buffers and invalidates the one it hands to the link.  `altBuffer` is the
 * callback's SOUND_PLAYER_CB_ARG, the voice's alternate sample buffer. */
void RefillStreamedVoiceSegment(s32 mode, s32 noteCount, s32 *noteOffsets, s32 segmentBytes, s32 playMode, s32 altBuffer);

#pragma push
#pragma optimization_level 2
/* Allocates the two sample buffers of the streaming voice, configures its sound
 * player and starts the voice, letting the given refill callback feed the
 * buffers; the length is in milliseconds. */
s32 StartStreamedVoice(M2C_UNK *refillCallback, M2C_UNK lengthMs);
#pragma pop
/* Start the streamed voice the voice chat talks over, letting
 * RefillStreamedVoiceSegment feed its sample buffers in 0x44-ms segments. */
void StartVoiceChatStream(void);

/* Nonzero once the stream's segment callback has received a voice packet: set on
 * every buffer refill from the received-audio result (STREAM_VOICE_DATA_READY). */
s32 IsVoiceDataReady(void);

/* Start the streamed voice's sound player channels and let the sound driver run
 * for four frames, each waiting for the VBlank event, so the ARM7 has applied
 * the channel start before the voice is used. */
void StartStreamSoundChannels(void);

/* Stop the streamed voice's sound output: wait for the ARM7 audio transfer to
 * finish, then stop the stream's sound player if it is playing. */
void VoiceChat_StopStreamSound(void);

/* Turn the streaming voice on; DisableVoiceStream turns it off again. */
void EnableVoiceStream(void);

/* Turn the streaming voice off: finish the ARM7 audio transfer with the callback
 * that clears the voice's pause flag, and mark the voice inactive. */
void DisableVoiceStream(void);

/* Whether the streaming voice is paused (STREAM_VOICE_PAUSED, set when the
 * stream was disabled). */
s32 IsVoiceStreamPaused(void);

/* Whether the voice-activity detector currently hears a voice burst (the
 * snapshot's VOICE_ACTIVITY_SPEAKING flag). */
s32 VoiceActivity_IsSpeaking(void);

/* Stop the streaming voice, free its two sample buffers and switch the sound
 * amplifier back off. */
void StopStreamedVoice(void);

/* Detach a voice exchange's context from the voice-chat link: when it is the one
 * currently attached, close its channel first; then release it either way. */
void VoiceChat_DetachContext(s32 context);

/* Voice link event callback: event 1 is a peer asking to open an exchange
 * (start one unless another is already attached), events 7/8 attach the
 * exchange's channel, and the remaining events detach and release its context. */
void VoiceLink_HandleEvent(s32 unused, u32 event, VoiceLinkContext *context);

/* Voice-chat receive callback (OV010_SESSION_VOICE_CALLBACK): forward one received
 * voice-chat packet to VoiceChat_ReceivePacket (tail-call thunk). */
void VoiceChat_ReceivePacketCallback(s32 peer, void *packet, s32 length);
