/* Split from main_0202E470.c; original range 0x0202E470–0x0202EC98. */
#include "common.h"
#include "sound.h"
#include "fs.h"
#include "wfc.h"
typedef struct { u8 pad[0xd0a];u8 a;u8 b:2;u8 padb:6;u8 c:4;u8 d:2;u8 padd:2; } Config0202ef;
typedef struct { s32 unk_0; s32 unk_4; } Unk0202ed18;
typedef struct {
 void *sp8; s32 spC,sp10;u32 sp14,sp18,sp1C,sp20; s32 sp24;
 u32 sp28; s32 sp2C;u32 sp30;s32 sp34,sp38;void *sp3C;
} AudioWork470;

static inline void Reset470(void *state,void *src) { *(Unk0202ed18 *)state=*(Unk0202ed18 *)src; }
static inline s16 Decode470(void *state,s32 code) {
extern s8 data_020ea780[16];extern s16 data_020ea790[90];
const s16 *steps=data_020ea790;
const s8 *changes=data_020ea780;
s32 delta,step,index,sample;
index=M2C_FIELD(state,u8 *,2);
sample=M2C_FIELD(state,s16 *,0);
step=steps[index];
delta=step>>3;
if(code&4)delta+=step;
if(code&2)delta+=step>>1;
if(code&1)delta+=step>>2;
if(code&8){sample-=delta;if(sample< -32768)sample=-32768;}
else{sample+=delta;if(sample>32767)sample=32767;}
index+=data_020ea780[code];
if(index<0)index=0;else if(index>88)index=88;
M2C_FIELD(state,s16 *,0)=(s16)sample;M2C_FIELD(state,u8 *,2)=index;
return (s16)sample;
}
s32 Sound_OpenFileSource(void *,s32);
void Sound_ReleaseFileSource(void *);
void Sound_ReadFileSource(void *,s32,s32,s32);
void Sound_CloseFileSource(s32);
s32 Sound_OpenMemorySource(void *,s32);
void Sound_ReleaseMemorySource(void);
s32 Sound_ReadMemorySource(void *,s32,s32,s32);
void Sound_CloseMemorySource(void);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void Sound_FillRequestBuffers(void *arg0) {
    void LockMutex(void *);
    void UnlockMutex(void *);
    M2C_UNK DC_FlushRange(s32, u32);
    M2C_UNK MI_CpuFill8(u8 *, s32, u32);
    M2C_UNK Sound_RequestNextSegment(void *);
    u32 _u32_div_f(s32, u32);
    extern s8 data_020ea780[16];
    extern s16 data_020ea790[90];
    extern M2C_UNK gSoundWorkerState;
    extern M2C_UNK gSoundDecodeLock;
    void *sp3C;
    s32 sp38;
    s32 sp34;
    u32 sp30;
    s32 sp2C;
    u32 sp28;
    s32 sp24;
    u32 sp20;
    u32 sp1C;
    u32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    void *sp8;
    M2C_UNK (*temp_r4_2)(s32, s32, void *, u32, s32, s32);
    s16 temp_ip;
    s16 temp_ip_3;
    s16 temp_lr;
    s16 temp_lr_2;
    s16 temp_lr_3;
    s16 temp_r10_2;
    s16 temp_r10_4;
    s16 temp_r1_2;
    s16 temp_r1_3;
    s16 temp_r2_3;
    s16 temp_r2_5;
    s16 temp_r3_4;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r2_2;
    s32 temp_r2_4;
    s32 temp_r2_6;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r5;
    s32 var_ip;
    s32 var_ip_2;
    s32 var_ip_3;
    s32 var_lr;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r1_5;
    s32 var_r1_6;
    s32 var_r2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r4;
    s32 var_r4_3;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r1;
    u32 temp_r2;
    u32 temp_r3_3;
    s32 temp_r4;
    u32 temp_r6;
    u32 var_r1;
    u32 var_r1_2;
    u32 var_r1_4;
    u8 *var_r0;
    u8 *var_r1_3;
    u8 *var_r4_2;
    u8 temp_ip_2;
    u8 temp_r0_5;
    u8 temp_r10;
    u8 temp_r10_3;
    u8 temp_r3_2;
    void *temp_r0;
    void *var_r5;

    sp8 = arg0;
    sp3C = M2C_FIELD(arg0, void **, 8);
    if ((((s32) (M2C_FIELD(sp3C, s32 *, 0x110) << 0x1A) >> 0x1F) != 0) && ((s32) M2C_FIELD(sp3C, volatile s32 *, 0x114) > 0)) {
        M2C_FIELD(sp3C, volatile s32 *, 0x114) = (s32) (M2C_FIELD(sp3C, volatile s32 *, 0x114) - 1);
    }
    temp_r0_2 = M2C_FIELD(sp8, u32 *, 0x2C);
    sp30 = temp_r0_2;
    sp34 = 0;
    if (temp_r0_2 != 0) {
loop_4:
        if (((s32) (M2C_FIELD(sp3C, s32 *, 0x110) << 0x1A) >> 0x1F) != 0) {
            var_r4 = 0;
            if ((s32) M2C_FIELD(sp8, s32 *, 0x10) > 0) {
                do {
                    MI_CpuFill8(M2C_FIELD((sp8 + (var_r4 * 4)), s32 *, 0x14) + sp34, 0, sp30);
                    var_r4 += 1;
                } while (var_r4 < (s32) M2C_FIELD(sp8, s32 *, 0x10));
            }
        } else {
            temp_r4 = M2C_FIELD(sp3C, u32 *, 0xDC);
            temp_r5 = M2C_FIELD(sp3C, s32 *, 0x160);
            temp_r0_3 = _u32_div_f(temp_r5, temp_r4);
            if (temp_r0_3 < (u32) (M2C_FIELD(sp3C, s32 *, 0xD4) - 1)) {
                var_r1 = temp_r4;
                sp2C = M2C_FIELD(sp3C, s32 *, 0xD8);
            } else {
                sp2C = M2C_FIELD(sp3C, s32 *, 0xE0);
                var_r1 = M2C_FIELD(sp3C, u32 *, 0xE4);
            }
            sp20 = sp30;
            sp28 = temp_r5 - (temp_r0_3 * temp_r4);
            if (M2C_FIELD(sp3C, u8 *, 0xC0) != 0) {
                sp20 = sp30 >> 1;
            }
            temp_r3 = M2C_FIELD(sp3C, s32 *, 0x110);
            if (((s32) (temp_r3 << 0x1B) >> 0x1F) != 0) {
                if (sp28 == 0) {
                    M2C_FIELD(sp3C,s32 *,0x110)=temp_r3&~0x10;
                } else {
                    sp20=sp28;
                    sp28=0;
                }
            }
            sp38 = 0;
            if ((u32) (sp28 + sp20) >= var_r1) {
                sp20 = var_r1 - sp28;
                if (temp_r0_3 >= (u32) (M2C_FIELD(sp3C, s32 *, 0xD4) - 1)) {
                    if (M2C_FIELD(sp3C, u8 *, 0xC1) != 0) {
                        sp38 = 1;
                    } else {
                        M2C_FIELD(sp3C, s32 *, 0x110) = (s32) (M2C_FIELD(sp3C, s32 *, 0x110) | 0x20);
                    }
                }
            }
            temp_r3_2 = M2C_FIELD(sp3C, u8 *, 0xC0);
            var_r1_2 = sp28;
            sp1C = sp20;
            switch (temp_r3_2) {                    /* irregular */
            case 0:
                sp18 = sp20;
                break;
            case 1:
                temp_r1 = sp20 * 2;
                sp1C = temp_r1;
                sp18 = temp_r1;
                var_r1_2 = sp28 * 2;
                break;
            case 2:
                temp_r3_3 = var_r1_2 + sp20 + 1;
                var_r1_2 = sp28 >> 1;
                temp_r2 = (temp_r3_3 >> 1) - var_r1_2;
                sp18 = temp_r2;
                if (sp28 == 0) {
                    sp18 = temp_r2 + 4;
                } else {
                    var_r1_2 += 4;
                }
                sp1C *= 2;
                break;
            }
            sp24 = (M2C_FIELD(sp3C, u8 *, 0xC2) * (temp_r0_3 * M2C_FIELD(sp3C, s32 *, 0xD8))) + var_r1_2 + M2C_FIELD(sp3C, s32 *, 0xD0);
            spC = 0;
            if ((s32) M2C_FIELD(sp8, s32 *, 0x10) > 0) {
                var_r5 = sp3C + 0xF8;
                sp14 = sp28 + sp20;
                sp10 = sp28 & 1;
                temp_r6 = sp14 & ~1;
loop_35:
                var_r1_3 = M2C_FIELD((sp8 + (spC * 4)), s32 *, 0x14) + sp34;
                var_r4_2 = var_r1_3;
                if (spC < (s32) M2C_FIELD(sp3C, u8 *, 0xC2)) {
                    if (M2C_FIELD(sp3C, u8 *, 0xC0) == 2) {
                        LockMutex(&gSoundDecodeLock);
                        var_r1_3 = M2C_FIELD(&gSoundWorkerState, u8 **, 8);
                    }
                    if (M2C_FIELD(sp3C, s32 (**)(void *, u8 *, u32, s32), 0x16C)(sp3C, var_r1_3, sp18, (spC * sp2C) + sp24) != sp18) {
                        sp1C = 0;
                        M2C_FIELD(sp3C, s32 *, 0x110) = (s32) (M2C_FIELD(sp3C, s32 *, 0x110) | 0x20);
                        sp20 = 0;
                        sp38 = 0;
                        if (M2C_FIELD(sp3C, u8 *, 0xC0) == 2) {
                            UnlockMutex(&gSoundDecodeLock);
                        }
                    } else {
                        if (M2C_FIELD(sp3C, u8 *, 0xC0) == 2) {
                            var_r1_3 = M2C_FIELD(&gSoundWorkerState, u8 **, 8);
                            var_r0=var_r1_3;
                            if (sp28 == 0) {
                                var_r0 = var_r1_3 + 4;
                                temp_r2_3=M2C_FIELD(var_r1_3,u16 *,0);
                                temp_r1_2=M2C_FIELD(var_r1_3,u16 *,2);
                                M2C_FIELD(var_r5,u16 *,0)=temp_r2_3;
                                M2C_FIELD(var_r5,u16 *,2)=temp_r1_2;
                            }
                            var_r1_4 = sp28;
                            if (sp10 != 0) {
                                M2C_FIELD(var_r4_2,s16 *,0)=Decode470(var_r5,(*var_r0>>4)&15);
                                var_r4_2 += 2;
                                var_r1_4 += 1;
                                var_r0 += 1;
                            }
                            if (var_r1_4 < temp_r6) {
                                do {
                                    M2C_FIELD(var_r4_2,s16 *,0)=Decode470(var_r5,*var_r0&15);
                                    M2C_FIELD(var_r4_2,s16 *,2)=Decode470(var_r5,(*var_r0>>4)&15);
                                    var_r1_4 += 2;
                                    var_r4_2 += 4;
                                    var_r0 += 1;
                                } while (var_r1_4 < temp_r6);
                            }
                            if (var_r1_4 < sp14) {
                                M2C_FIELD(var_r4_2,s16 *,0)=Decode470(var_r5,*var_r0&15);
                            }
                            UnlockMutex(&gSoundDecodeLock);
                        }
                        goto block_118;
                    }
                } else {
                    if (((s32) (M2C_FIELD(sp3C, s32 *, 0x110) << 0x19) >> 0x1F) != 0) {
                        MI_CpuFill8(var_r1_3, 0, sp1C);
                    } else {
                        MI_CpuCopy8(M2C_FIELD(sp8, s32 *, 0x14) + sp34, var_r1_3, sp1C);
                    }
block_118:
                    var_r5 += 4;
                    temp_r0_6 = spC + 1;
                    spC = temp_r0_6;
                    if (temp_r0_6 < (s32) M2C_FIELD(sp8, s32 *, 0x10)) {
                        goto loop_35;
                    }
                }
            }
            temp_r0_7 = M2C_FIELD(sp3C, s32 *, 0x110);
            if (((s32) (temp_r0_7 << 0x1B) >> 0x1F) != 0) {
                M2C_FIELD(sp3C, s32 *, 0x110) = (s32) (temp_r0_7 & ~0x10);
            } else {
                if (sp38 != 0) {
                    var_r1_6 = M2C_FIELD(sp3C, s32 *, 0xC8);
                } else {
                    var_r1_6 = M2C_FIELD(sp3C, s32 *, 0x160) + sp20;
                }
                M2C_FIELD(sp3C, s32 *, 0x160) = var_r1_6;
                sp34 += sp1C;
                sp30 -= sp1C;
                if ((((s32) (M2C_FIELD(sp3C, s32 *, 0x110) << 0x1A) >> 0x1F) != 0) && (M2C_FIELD(sp3C, s32 *, 0x13C) != 0)) {
                    Sound_RequestNextSegment(sp3C);
                }
            }
            if (sp30 != 0) {
                goto loop_4;
            }
        }
    }
    temp_r4_2 = M2C_FIELD(sp3C, M2C_UNK (**)(s32, s32, void *, u32, s32, s32), 0x134);
    if (temp_r4_2 != NULL) {
        if (M2C_FIELD(sp3C, u8 *, 0xC0) == 0) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = 1;
        }
        temp_r4_2(M2C_FIELD(sp8, s32 *, 0xC), M2C_FIELD(sp8, s32 *, 0x10), sp8 + 0x14, M2C_FIELD(sp8, u32 *, 0x2C), var_r0_3, M2C_FIELD(sp3C, s32 *, 0x138));
    }
    var_r4_3 = 0;
    if ((s32) M2C_FIELD(sp8, s32 *, 0x10) > 0) {
        do {
            DC_FlushRange(M2C_FIELD((sp8 + (var_r4_3 * 4)), s32 *, 0x14), M2C_FIELD(sp8, u32 *, 0x2C));
            var_r4_3 += 1;
        } while (var_r4_3 < (s32) M2C_FIELD(sp8, s32 *, 0x10));
    }
    if (M2C_FIELD(sp8, s32 *, 0xC) == 0) {
        M2C_FIELD(sp3C, s32 *, 0x118) = 1;
    }
}

#pragma pop
/* Choose a sound player's sample-data source callbacks: file-backed when the
 * sound's archive entry is not loaded in memory, otherwise direct from the
 * already loaded archive data. */
void Sound_SetPlayerCallbacks(void *player,s32 soundId);

/* Reads the sample header and opens a separate file request for streaming its data. */
s32 Sound_OpenFileSource(void *player, s32 fileId);

/* Release the file request a sound player streams its sample data through;
 * installed as SOUND_HANDLE_RELEASE_CB by Sound_SetPlayerCallbacks. */
void Sound_ReleaseFileSource(void *player);

void Sound_ReadFileSource(void *player, M2C_UNK destination, M2C_UNK byteCount, s32 sourceOffset);

/* Close a file-backed sound source: cancel the player's pending sample file
 * request. */
void Sound_CloseFileSource(s32 player);

/* Open a sound player's sample data straight from the loaded archive memory of
 * sound `soundId`: remember the loaded block as the player's sample base and
 * copy the file's 0x40-byte sample header in front of the data.  Always
 * returns 1. */
s32 Sound_OpenMemorySource(void *player, s32 soundId);

/* Release callback for a memory-backed sound source (SOUND_HANDLE_RELEASE_CB):
 * the sample data lives in the already-loaded archive memory, which the player
 * does not own, so there is nothing to release -- a no-op. */
void Sound_ReleaseMemorySource(void);

/* Copy sample data straight from the loaded archive memory of the sound: the
 * block at SOUND_HANDLE_SOURCE_BASE, shifted by `sourceOffset`, into the
 * caller's buffer.  Returns the number of bytes read. */
s32 Sound_ReadMemorySource(void *player, s32 destination, s32 byteCount, s32 sourceOffset);

/* Close callback for a memory-backed sound source (SOUND_HANDLE_CLOSE_CB): the
 * sample data is the already-loaded archive memory the player does not own, so
 * there is nothing to close -- a no-op. */
void Sound_CloseMemorySource(void);

#pragma opt_common_subs off
/* Body of the sound worker task: sleep on its wait queue, then, while holding
 * the request-queue mutex, fill each pending segment request and free it. */
void Sound_WorkerThread(void *worker);
#pragma opt_common_subs reset
/* Return entry `index` of the loaded sequence-archive file `archive`, or NULL
 * when the index is out of range or the entry is unused. */
void *GetSoundArchiveEntry(void *archive, s32 index);

/* Reset a fade envelope to silence: no ramp (start and target zero) and no
 * elapsed or length ticks. */
void Sound_ResetFade(FadeEnvelope *fade);

/* Start the fade at `fade`: keep the envelope's current value as the new
 * starting point, ramp it to `target` over `length` ticks and reset the elapsed
 * count. */
void Sound_StartFade(FadeEnvelope *fade, s32 target, s32 length);

/* The fade envelope's current value: `start` plus the elapsed fraction of the
 * ramp to `target`, or `target` once the fade's full length has elapsed. */
s32 GetFadeValue(FadeEnvelope *fade);

/* Advance a fade envelope by one tick, saturating at the fade's length. */
void AdvanceFade(FadeEnvelope *fade);

/* Has the fade envelope reached (or passed) its length, so the fade is over? */
s32 IsFadeDone(FadeEnvelope *fade);

/* Initializes the networked voice-stream session: allocates its state block and
 * working buffers through the caller-supplied allocator callback, clears them,
 * copies the caller's settings into the global session and starts the WFC
 * session. Returns 1 on success, or 0 after tearing the resources down again
 * when the session cannot start. */
s32 WFC_Init(void *params);

/* Drive the WFC connection one step: dispatch on the current session state,
 * publish the state the step moved to, and finish the session when the state
 * reaches 16 (returning the friend-connection result) or 18 (returning -1). */
s32 Wfc_ProcessStep(void);

/* Turn the current WFC session state into the connection-progress code the UI
 * shows: 0 idle, 1 connecting, 2 searching, 3 connected, 4 linking, 5 finished;
 * a session that is already over reports the matching WFC error code instead. */
s32 GetWfcSessionProgress(void);

/* The friend slot the current WFC session is match-making with, or
 * WFC_FRIEND_SLOT_NONE when there is no control block or the session is not in a
 * match-making state. */
u8 GetWfcFriendSlot(void);

/* Ends the WFC session: when the session has not started or is already over,
 * release its work blocks and report that it is done; otherwise advance its
 * state machine one step and publish the new state.  Returns 1 once the session
 * is over (0 while it is still winding down). */
s32 Wfc_EndSession(void);

/* Store one save slot's 0xF0-byte image in the friend roster's copy of it, at
 * slot * WFC_STATE_SLOT_STRIDE of the WFC friends work block. */
void Wfc_SetSlotImage(s32 slotIndex, M2C_UNK slotImage);

/* Claim an owned WFC work block: set `tag`'s bit in the control block's ownership
 * mask and hand the block to the session's allocator callback.  Returns 0 when the
 * bit was already set, otherwise the callback's result. */
s32 Wfc_AcquireWorkBlock(s32 tag, M2C_UNK size);

/* Release an owned WFC work block: clear its bit in the control block's ownership
 * mask and hand the block back to the session's free-block callback. */
void Wfc_ReleaseWorkBlock(s32 tag, void *block, s32 size);

