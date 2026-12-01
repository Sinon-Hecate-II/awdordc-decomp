/* Split from main_0202E470.c; original range 0x0202F10C–0x0202F37C. */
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
void Sound_FillRequestBuffers(void *arg0);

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
s32 Wfc_ProcessStep(void) {
    u32 Wfc_GetSessionState();
    u32 Wfc_StepConnect(); u32 Wfc_StepSession(); u32 Wfc_StepFriends();
    u32 Wfc_StepLink(); u32 Wfc_StepMatch(); u32 Wfc_StepWait();
    s32 OS_DisableInterrupts(); void OS_RestoreInterrupts(s32);
    void Wfc_PublishState(u32); s32 Wfc_GetFriendConnectResult(); void Wfc_ClearWorkFlags();
    u32 state = Wfc_GetSessionState(); s32 irq;
    if (state == 1) state = Wfc_StepConnect();
    else if (state < 7) { irq = OS_DisableInterrupts(); state = Wfc_StepSession(); Wfc_PublishState(state); OS_RestoreInterrupts(irq); }
    else if (state < 9) state = Wfc_StepFriends();
    else if (state < 10) state = Wfc_StepLink();
    else if (state < 16) state = Wfc_StepMatch();
    else if (state == 17) state = Wfc_StepWait();
    Wfc_PublishState(state);
    if (state == 16) { irq = Wfc_GetFriendConnectResult(); Wfc_ClearWorkFlags(); return irq; }
    if (state == 18) { Wfc_ClearWorkFlags(); return -1; }
    return 0;
}

/* Turn the current WFC session state into the connection-progress code the UI
 * shows: 0 idle, 1 connecting, 2 searching, 3 connected, 4 linking, 5 finished;
 * a session that is already over reports the matching WFC error code instead. */
s32 GetWfcSessionProgress(void) {
 u32 Wfc_GetSessionState();
 s32 Wfc_GetConnectionErrorCode(u32);
 u32 state=Wfc_GetSessionState();
 if(state<=1)return 0;
 if(state<7)return 1;
 if(state==9)return 4;
 if(state<10)return 2;
 if(state==11)return 4;
 if(state<16)return 3;
 if(state==16)return 5;
 if(state==17)return 4;
 return Wfc_GetConnectionErrorCode(state);
}

/* The friend slot the current WFC session is match-making with, or
 * WFC_FRIEND_SLOT_NONE when there is no control block or the session is not in a
 * match-making state. */
u8 GetWfcFriendSlot(void) {
    u32 Wfc_GetSessionState();
    extern M2C_UNK gWfcManager;
    u32 state;
    u8 slot;

    slot = WFC_FRIEND_SLOT_NONE;
    if (M2C_FIELD(&gWfcManager, void **, 0x10) == NULL) {
        return WFC_FRIEND_SLOT_NONE;
    }
    state = Wfc_GetSessionState();
    if ((state >= 0xAU) && (state <= 0x10U)) {
        slot = M2C_FIELD(M2C_FIELD(&gWfcManager, void **, 0x10), u8 *, WFC_CONTROL_FRIEND_SLOT);
    }
    return slot;
}

/* Ends the WFC session: when the session has not started or is already over,
 * release its work blocks and report that it is done; otherwise advance its
 * state machine one step and publish the new state.  Returns 1 once the session
 * is over (0 while it is still winding down). */
s32 Wfc_EndSession(void) {
    u32 Wfc_GetSessionState();
    void Wfc_FreeWorkBlocks(void);
    void Wfc_AdvanceSessionState(u8 *);
    void Wfc_PublishState(u32);
    u8 state = Wfc_GetSessionState();

    if (state == WFC_SESSION_STATE_NONE || state == WFC_SESSION_STATE_ENDED) {
        Wfc_FreeWorkBlocks();
        return 1;
    }
    Wfc_AdvanceSessionState(&state);
    Wfc_PublishState(state);
    return 0;
}

/* Store one save slot's 0xF0-byte image in the friend roster's copy of it, at
 * slot * WFC_STATE_SLOT_STRIDE of the WFC friends work block. */
void Wfc_SetSlotImage(s32 slotIndex, M2C_UNK slotImage) {
    M2C_UNK MIi_CpuCopy32(M2C_UNK, s32, M2C_UNK);
    s32 Wfc_GetWorkBlock(M2C_UNK);
    MIi_CpuCopy32(slotImage, Wfc_GetWorkBlock(WFC_WORK_FRIENDS) + (slotIndex << 8), SAVE_SLOT_IMAGE_SIZE);
}

/* Claim an owned WFC work block: set `tag`'s bit in the control block's ownership
 * mask and hand the block to the session's allocator callback.  Returns 0 when the
 * bit was already set, otherwise the callback's result. */
s32 Wfc_AcquireWorkBlock(s32 tag, M2C_UNK size) {
    u8 owned;
    void *state;

    state = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    owned = M2C_FIELD(state, u8 *, WFC_CONTROL_MASK);
    if (owned & tag) {
        return 0;
    }
    M2C_FIELD(state, u8 *, WFC_CONTROL_MASK) = (u8)(owned | tag);
    return M2C_FIELD(state, s32 (**)(s32, M2C_UNK), 0)(tag, size);
}

/* Release an owned WFC work block: clear its bit in the control block's ownership
 * mask and hand the block back to the session's free-block callback. */
void Wfc_ReleaseWorkBlock(s32 tag, void *block, s32 size) {
    WfcAllocationState *state = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    u8 mask;

    mask = state->ownedMask;
    if (!(mask & tag)) {
        return;
    }
    state->ownedMask = mask & ~tag;
    state->freeBlock(tag, block, size);
}

