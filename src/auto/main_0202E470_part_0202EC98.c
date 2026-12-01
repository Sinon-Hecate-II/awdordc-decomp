/* Split from main_0202E470.c; original range 0x0202EC98–0x0202EF64. */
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
void Sound_SetPlayerCallbacks(void *player,s32 soundId) {
 if(GetLoadedArchiveFile(soundId)==0) {
 M2C_FIELD(player,void **,SOUND_HANDLE_START_CB)=Sound_OpenFileSource;
 M2C_FIELD(player,void **,SOUND_HANDLE_RELEASE_CB)=Sound_ReleaseFileSource;
 M2C_FIELD(player,void **,SOUND_HANDLE_READ_CB)=Sound_ReadFileSource;
 M2C_FIELD(player,void **,SOUND_HANDLE_CLOSE_CB)=Sound_CloseFileSource;
 } else {
 M2C_FIELD(player,void **,SOUND_HANDLE_START_CB)=Sound_OpenMemorySource;
 M2C_FIELD(player,void **,SOUND_HANDLE_RELEASE_CB)=Sound_ReleaseMemorySource;
 M2C_FIELD(player,void **,SOUND_HANDLE_READ_CB)=Sound_ReadMemorySource;
 M2C_FIELD(player,void **,SOUND_HANDLE_CLOSE_CB)=Sound_CloseMemorySource;
 }
}

/* Reads the sample header and opens a separate file request for streaming its data. */
s32 Sound_OpenFileSource(void *player, s32 fileId) {
    s32 Sound_ReadArchiveFile(u32, void *, u32, u32);
    void Sound_GetArchiveFileRange(FSFileRange *);
    s32 OpenFileRange(void *, FSFileRange);
    s32 Sound_GetArchiveFileOffset(u32);
    FSFileRange archiveRange;

    if (Sound_ReadArchiveFile(fileId, player + SOUND_HANDLE_SOURCE_HEADER, SOUND_SOURCE_HEADER_SIZE, 0)
        != SOUND_SOURCE_HEADER_SIZE)
        return 0;

    Sound_GetArchiveFileRange(&archiveRange);
    if (!OpenFileRange(player + SOUND_HANDLE_FILE_REQUEST, archiveRange))
        return 0;

    M2C_FIELD(player, s32 *, SOUND_HANDLE_SOURCE_BASE) = Sound_GetArchiveFileOffset(fileId);
    return 1;
}

/* Release the file request a sound player streams its sample data through;
 * installed as SOUND_HANDLE_RELEASE_CB by Sound_SetPlayerCallbacks. */
void Sound_ReleaseFileSource(void *player) {
    s32 CloseFileRequest(void *);
    CloseFileRequest(player + SOUND_HANDLE_FILE_REQUEST);
}

void Sound_ReadFileSource(void *player, M2C_UNK destination, M2C_UNK byteCount, s32 sourceOffset) {
    M2C_UNK FileRead(void *, M2C_UNK, M2C_UNK);
    M2C_UNK FileSeek(void *, s32, M2C_UNK);

    /* Seek within the archive-backed request and stream the requested sample bytes into the caller's buffer. */
    FileSeek(player + SOUND_HANDLE_FILE_REQUEST, M2C_FIELD(player, s32 *, SOUND_HANDLE_SOURCE_BASE) + sourceOffset, 0);
    FileRead(player + SOUND_HANDLE_FILE_REQUEST, destination, byteCount);
}

/* Close a file-backed sound source: cancel the player's pending sample file
 * request. */
void Sound_CloseFileSource(s32 player) {
    M2C_UNK CancelFileRequest(s32);
    CancelFileRequest(player + SOUND_HANDLE_FILE_REQUEST);
}

/* Open a sound player's sample data straight from the loaded archive memory of
 * sound `soundId`: remember the loaded block as the player's sample base and
 * copy the file's 0x40-byte sample header in front of the data.  Always
 * returns 1. */
s32 Sound_OpenMemorySource(void *player, s32 soundId) {
    M2C_UNK MI_CpuCopy8(s32, s32, M2C_UNK);
    s32 GetLoadedArchiveFile(s32);
    s32 block;

    block = GetLoadedArchiveFile(soundId);
    M2C_FIELD(player, s32 *, SOUND_HANDLE_SOURCE_BASE) = block;
    MI_CpuCopy8(block, player + SOUND_HANDLE_SOURCE_HEADER, SOUND_SOURCE_HEADER_SIZE);
    return 1;
}

/* Release callback for a memory-backed sound source (SOUND_HANDLE_RELEASE_CB):
 * the sample data lives in the already-loaded archive memory, which the player
 * does not own, so there is nothing to release -- a no-op. */
void Sound_ReleaseMemorySource(void) {

}

/* Copy sample data straight from the loaded archive memory of the sound: the
 * block at SOUND_HANDLE_SOURCE_BASE, shifted by `sourceOffset`, into the
 * caller's buffer.  Returns the number of bytes read. */
s32 Sound_ReadMemorySource(void *player, s32 destination, s32 byteCount, s32 sourceOffset) {
    MI_CpuCopy8(M2C_FIELD(player, s32 *, SOUND_HANDLE_SOURCE_BASE) + sourceOffset, destination, byteCount);
    return byteCount;
}

/* Close callback for a memory-backed sound source (SOUND_HANDLE_CLOSE_CB): the
 * sample data is the already-loaded archive memory the player does not own, so
 * there is nothing to close -- a no-op. */
void Sound_CloseMemorySource(void) {
}

#pragma opt_common_subs off
/* Body of the sound worker task: sleep on its wait queue, then, while holding
 * the request-queue mutex, fill each pending segment request and free it. */
void Sound_WorkerThread(void *worker) {
void OS_SleepThread(void *);void LockMutex(void *);void UnlockMutex(void *);void *Sound_DequeueRequest(void *);void Sound_FillRequestBuffers(void *);void Sound_FreeRequest(void *);
void *request;
char *task=(char*)worker; task+=0xC8; /* the queue mutex (SOUND_TASK_LOCK, 0x4C8) is task + 0x400 */
for(;;){OS_SleepThread((char*)worker+SOUND_TASK_WAIT_QUEUE);for(;;){
LockMutex(task+0x400);request=Sound_DequeueRequest((char*)worker+SOUND_TASK_REQUEST_QUEUE);
if(!request){UnlockMutex(task+0x400);break;}
Sound_FillRequestBuffers(request);Sound_FreeRequest(request);UnlockMutex(task+0x400);
}}
}
#pragma opt_common_subs reset
/* Return entry `index` of the loaded sequence-archive file `archive`, or NULL
 * when the index is out of range or the entry is unused. */
void *GetSoundArchiveEntry(void *archive, s32 index) {
    SoundArchiveEntry *entry;

    if (index < 0) return NULL;
    if ((u32)index >= M2C_FIELD(archive, u32 *, SOUND_FILE_ENTRY_COUNT)) return NULL;
    entry = (SoundArchiveEntry *)((u8 *)archive + SOUND_FILE_ENTRIES + index * SOUND_FILE_ENTRY_SIZE);
    if (entry->soundId == SOUND_FILE_ENTRY_NONE) return NULL;
    return entry;
}

/* Reset a fade envelope to silence: no ramp (start and target zero) and no
 * elapsed or length ticks. */
void Sound_ResetFade(FadeEnvelope *fade) {
    fade->target = 0;
    fade->start = 0;
    fade->length = 0;
    fade->elapsed = 0;
}

/* Start the fade at `fade`: keep the envelope's current value as the new
 * starting point, ramp it to `target` over `length` ticks and reset the elapsed
 * count. */
void Sound_StartFade(FadeEnvelope *fade, s32 target, s32 length) {
    s32 GetFadeValue(FadeEnvelope *);

    fade->start = GetFadeValue(fade);
    fade->target = target;
    fade->length = length;
    fade->elapsed = 0;
}

/* The fade envelope's current value: `start` plus the elapsed fraction of the
 * ramp to `target`, or `target` once the fade's full length has elapsed. */
s32 GetFadeValue(FadeEnvelope *fade) {
    s32 _s32_div_f(s32, s32);
    s32 length = fade->length;
    s32 elapsed = fade->elapsed;
    s32 start;

    if (elapsed >= length) return fade->target;
    start = fade->start;
    return start + _s32_div_f(elapsed * (fade->target - start), length);
}

/* Advance a fade envelope by one tick, saturating at the fade's length. */
void AdvanceFade(FadeEnvelope *fade) {
    s32 elapsed;

    elapsed = fade->elapsed;
    if (elapsed < fade->length) {
        fade->elapsed = (s32) (elapsed + 1);
    }
}

/* Has the fade envelope reached (or passed) its length, so the fade is over? */
s32 IsFadeDone(FadeEnvelope *fade) {
    if (fade->elapsed >= fade->length) {
        return 1;
    }
    return 0;
}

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

