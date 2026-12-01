/* Split from main_02008EF0.c; original range 0x02008EF0–0x02009100. */
#include "common.h"
#include "sound.h"

typedef struct { u16 values[5]; } Unk02009B0CFields;
typedef struct { u16 values[6]; } Unk02009B0CRecord;
typedef struct Shared09d40 { u8 pad[0x388]; u32 value; } Shared09d40;
extern u16 gLinkInitialized;
extern s32 gFifoMessageHandlers[32];
void FifoReceiveHandler(void);
void InitSoundCommandQueue(void);
void InitSoundCommandLink(void);
void *AllocSoundCommand(int);
s32 Sound_FlushCommands(s32);
void Sound_InitCommandBuffer(void *);
typedef struct Link09a0c { void *owner; struct Link09a0c *next; } Link09a0c;

void ClearSoundChannelCallbacks(void);
typedef struct QueueNode09298 { struct QueueNode09298 *next; } QueueNode09298;
typedef struct { QueueNode09298 *head; s32 count, unk8, unkc; QueueNode09298 *tail; s32 index, unk18, pending, unk20; } State09100;
typedef struct Queue09298 { s32 unk0, unk4; QueueNode09298 *head, *tail; } Queue09298;

/* ARM7 sound command 0x17: silence the sound driver.  HaltWithMessage sends it
 * with 0 after fading the music out, before it halts the game. */
void Sound_StopAllSound(M2C_UNK arg) {
    M2C_UNK SendArm7Message(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    SendArm7Message(0x17, arg, 0, 0, 0);
}

/* Send ARM7 sound command 0x19 with its four arguments.  The streamed voice's
 * teardown (StopStreamVoice) is its only caller: it sends the command with all
 * zeros once the stream reached its end, to end the driver's side of the stream. */
void Sound_EndStreamSound(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    SendArm7Message(0x19, arg0, arg1, arg2, arg3);
}

/* Send ARM7 sound command 6 for hardware `channel`: set channel parameter
 * `parameter` (4 = pan, 6 = volume) to `value` with curve `mode`. */
void Sound_SetChannelParameter(M2C_UNK channel, M2C_UNK parameter, M2C_UNK value, s32 mode) {
    SendArm7Message(6, channel, parameter, value, mode);
}

/* Send ARM7 sound command 7 to set a sequence player's parameter: `player`
 * (low 24 bits) with `mode` in the top byte of the same word, the value, the
 * parameter id (9 = pan, 0xC = the other player parameter in use) and the
 * duration the change runs over. */
void Sound_SetPlayerParameter(s32 player, M2C_UNK value, M2C_UNK parameter, s32 duration, s32 mode) {
    SendArm7Message(7, player | (mode << 0x18), value, parameter, duration);
}

/* Send one command to the ARM7 sound driver: take a command node, fill in its
 * command id and four arguments, and queue it.  Returns 0 if no node could be
 * taken. */
s32 SendArm7Message(int commandId, int arg0, int arg1, int arg2, int arg3) {
    void *AllocSoundCommand(int);
    void *command = AllocSoundCommand(1);
    if (!command) return (s32) command;
    M2C_FIELD(command, s32 *, SOUND_CMD_NODE_ID) = commandId;
    M2C_FIELD(command, s32 *, SOUND_CMD_NODE_ARG0) = arg0;
    M2C_FIELD(command, s32 *, SOUND_CMD_NODE_ARG1) = arg1;
    M2C_FIELD(command, s32 *, SOUND_CMD_NODE_ARG2) = arg2;
    M2C_FIELD(command, s32 *, SOUND_CMD_NODE_ARG3) = arg3;
    return EnqueueSoundCommand(command);
}

/* Bring up the sound command layer once: initialise its mutex, build the ARM7
 * command queue and clear the per-channel callback table. */
void InitSoundCommandSystem(void) {
    extern s32 gSoundCommandSystemReady;
    extern M2C_UNK gSoundMutex;
    if (gSoundCommandSystemReady) return;
    gSoundCommandSystemReady = 1;
    OS_InitMutex(&gSoundMutex);
    InitSoundCommandQueue();
    ClearSoundChannelCallbacks();
}

/* Lock the sound layer's shared OSMutex, guarding the ARM7 command queue. */
void Sound_LockMutex(void) {
    void LockMutex(OSMutex *);
    extern M2C_UNK gSoundMutex;
    LockMutex((OSMutex *)&gSoundMutex);
}

/* Release the mutex that guards the sound command queue. */
void Sound_UnlockMutex(void) {
    void UnlockMutex(void *);
    extern M2C_UNK gSoundMutex;
    UnlockMutex((OSMutex *)&gSoundMutex);
}

#pragma opt_strength_reduction off
#pragma peephole off
/* Set up the ARM7 sound command queue: chain the node pool into a free list,
 * reset the queue state and the driver work area, point the shared
 * command-argument buffer at its base and post command 29 with that buffer so
 * the ARM7 side knows where the arguments live. */
void InitSoundCommandQueue(void){
extern u8 gSoundCommandNodes[];
extern M2C_UNK gSoundCommandQueueState,gSoundWork,gSoundCommandQueueEnd,gSoundCommandBuffer;
extern s32 *gSoundCommandBufferPtr;
int index;void *command;
InitSoundCommandLink();
M2C_FIELD(&gSoundCommandQueueState,void **,0)=&gSoundCommandNodes;
index=0;goto check;
loop:M2C_FIELD(&gSoundCommandNodes,void **,index*24)=(char *)&gSoundCommandNodes+(index+1)*24;
index++;check: if(index<255)goto loop;
M2C_FIELD(&gSoundWork,int *,0xac8)=0;
M2C_FIELD(&gSoundCommandQueueState,void **,16)=&gSoundCommandQueueEnd;
M2C_FIELD(&gSoundCommandQueueState,int *,8)=0;
M2C_FIELD(&gSoundCommandQueueState,int *,12)=0;
M2C_FIELD(&gSoundCommandQueueState,int *,28)=0;
M2C_FIELD(&gSoundCommandQueueState,int *,20)=0;
M2C_FIELD(&gSoundCommandQueueState,int *,24)=0;
M2C_FIELD(&gSoundCommandQueueState,int *,32)=1;
M2C_FIELD(&gSoundCommandQueueState,int *,4)=0;
gSoundCommandBufferPtr=(s32 *)&gSoundCommandBuffer;
Sound_InitCommandBuffer((void *)gSoundCommandBufferPtr);
command=AllocSoundCommand(1);
if(!command)return;
M2C_FIELD(command,int *,4)=29;
M2C_FIELD(command,s32 **,8)=gSoundCommandBufferPtr;
EnqueueSoundCommand(command);Sound_FlushCommands(1);
}
#pragma peephole on
s32 Sound_DequeueCommand(s32 flags);
/* Take a free node of the ARM7 sound command queue so a command can be written
 * into it. Bit 0 of `flags` makes it wait for one: it first discards commands
 * that are still only queued when others are already in flight, or else flushes
 * the queue to the ARM7, then blocks until a command has been handed over. */
void *AllocSoundCommand(int flags);


#pragma opt_common_subs off
s32 EnqueueSoundCommand(M2C_UNK *arg0);
#pragma opt_common_subs reset
s32 Sound_FlushCommands(s32 flags);
#pragma opt_common_subs reset
/* Block until the ARM7 sound driver has processed every command queued up to
 * the counter `mark`: drop commands still only queued, wake the ARM7, then wait
 * for its completion counter to reach the mark.  Returns at once if it already
 * has. */
void Sound_WaitForCommand(int mark);

/* Take a mark to wait on with Sound_WaitForCommand: with commands queued, the
 * number the batch they are sent as will take once the ARM7 reports it; with
 * nothing queued, the count of batches the ARM7 has already taken, which is
 * reached at once. */
s32 Sound_GetQueueMark(void);

/* Test whether the driver's completed-command counter has reached a queue mark, accounting for wraparound. */
s32 Sound_IsCommandReached(u32 commandMark);

/* Count the sound command nodes still unused: walk the queue's free list from
 * its head with interrupts locked and return how many nodes remain. */
s32 Sound_CountFreeCommands(void);

/* Count commands waiting on the ARM7 queue's queued-command list while interrupts are disabled. */
s32 Sound_CountQueuedCommands(void);

/* Count the sound commands currently in flight: the command pool's nodes minus
 * the free ones and the ones still waiting on the send list. */
s32 Sound_CountInFlightCommands(void);

/* FIFO message handler for the sound command channel: `message` carries the
 * hardware channel in its low byte and the generation its callback was registered
 * with in bits 8..15; run the channel's timer callback if that generation still
 * matches. */
void Sound_CommandChannelHandler(s32 tag, s32 message);

/* Ready the ARM7 sound command channel: install its FIFO message handler and,
 * when the channel is usable, wait until the ARM7 firmware reports it ready. */
void InitSoundCommandLink(void);

/* Nudge the ARM7's sound side: keep posting an empty message with the sound
 * command FIFO tag until the IPC FIFO takes it (a failed send is retried). */
void Sound_SignalArm7(void);

/* Takes a free command node off the queue's free list, interrupts locked; returns
 * 0 when the list is empty, and clears the list tail when the last node is taken. */
void *Sound_PopFreeCommand(void);

/* Test whether the ARM7 sound command channel can take commands: on hardware
 * that has the channel, probe its status register with interrupts locked and
 * report it ready when the probe reads back nonzero. */
s32 Sound_IsCommandChannelReady(void);

/* Clear all eight per-channel sound timer callbacks: zero every entry's callback,
 * its argument and its generation counter. */
void ClearSoundChannelCallbacks(void);

/* Drop the pending ARM7 timer callback of hardware `channel` by bumping its
 * generation counter, so a reply carrying the old generation is ignored. */
void Sound_InvalidateChannelCallback(s32 channel);

/* Register hardware channel `channel`'s timer callback and its argument in the
 * per-channel table, and return the entry's bumped generation counter, which the
 * ARM7's reply to sound command 0x12 must echo before the callback may run. */
u8 Sound_RegisterChannelCallback(int channel, int callback, int callbackArg);

s32 Sound_DispatchChannelCallback(s32 a);

/* Read the ARM7 sound driver's playing-channel mask (bit i set while hardware
 * channel i plays) from the shared command buffer, after dropping the ARM9's
 * cached copy of that word so the ARM7's latest update is read. */
s32 Sound_GetActiveChannels(void);

/* Read the command-batch count the ARM7 sound driver has taken so far from the
 * first word of the shared command buffer, after dropping the ARM9's cached copy
 * of that word so the driver's latest update is read. */
s32 Sound_GetProcessedCommandCount(void);

/* Resets the ARM7 sound driver's shared command-argument buffer: clears its
 * handshake counters and status words, fills the 16 argument entries' parameter
 * arrays with -1 and their value words with 0, and clears the final parameter
 * array, then flushes the buffer for the ARM7 to read. */
void Sound_InitCommandBuffer(void *buffer);

/* Convert a NitroSDK volume (0 is full, down to -723 in the SDK's logarithmic
 * units) into the ARM7 volume word: the linear amplitude byte from
 * gSoundVolumeTable in the low 8 bits and the 2-bit volume step picked by the
 * -60/-120/-240 boundaries in bits 8-9. */
u16 SND_CalcVolume(s32 volume);

/* Make `newOwner` the owner of link slot `index` of `object`: detach the slot
 * from its previous owner's linked list, prepend it to newOwner's list (both
 * list heads live at +0x18) and clean the slot's and the owners' caches; holds
 * the sound mutex throughout. */
void Link_SetSlotOwner(void *object,int index,void *newOwner);

/* Detaches all four link slots of an object from their owners' slot lists,
 * cleaning the caches of the slots and of the owners they had; holds the sound
 * mutex throughout. */
void Link_ClearSlotOwners(void *object);

/* Clear the chain of 8-byte link slots rooted at `object`'s +0x18 word: each
 * slot's owner and next are zeroed and cleaned for the ARM7, under the sound
 * mutex. */
void Link_ClearSlotChain(void *object);

/* Clear a packed-table iterator to its start: entry index 0 and intra-entry
 * index 0, before the first IteratePackedTableRecord call. */
void InitPackedTableCursor(u32 *cursor);

/* Iterate the entries of a packed animation table: read the entry-table word
   (entry type in the low byte, data offset in the upper 24 bits) and copy the
   associated record into outEntry. Types 1-5 copy one shared 10-byte field
   block; type 16 walks a variable run of 12-byte records; type 17 up to eight
   12-byte records prefixed by a present-flags table. cursor holds the iterator
   state (entry index, intra-entry index); returns 1 while entries remain. */
s32 IteratePackedTableRecord(void *animation,u8 *outEntry,s32 *cursor);

/* Number of entries in a packed table (a wave archive, or the sound bank /
 * animation table): the count stored at its +0x38 header word. */
s32 GetPackedTableCount(void *table);

/* Store `value` in entry `index` of a wave archive's packed pointer table and clean
 * the cache line the slot was written to; the table is updated under the sound mutex. */
void SetPackedTableEntry(s32 archive, s32 index, s32 value);

/* Resolve entry `index` of a wave archive's packed table: its slot holds either
 * an absolute main-RAM pointer or, when below the main-RAM base, an offset into
 * the archive.  Returns NULL when the entry is not loaded. */
void *GetPackedTableEntry(char *archive,s32 index);

/* Bring up the ARM7 link (its FIFO interrupt and message handlers); the real
 * work is InitArm7Link, which sets the link up only once. */
void PXI_Init(void);

#pragma scheduling off
/* Connect to the ARM7 firmware once: reset the FIFO channel, install the FIFO
 * receive interrupt and clear the message handlers, then wait until the
 * firmware's channel report reads idle, stopping every channel it names. */
s32 InitArm7Link(void);
#pragma scheduling on
/* Register `handler` as the receiver of IPC FIFO messages tagged `tag` (NULL
 * removes it), mirroring the registration into the shared work area's tag mask
 * that the ARM7 reads, with interrupts off. Returns the previous interrupt state. */
s32 SetFifoMessageHandler(s32 tag, M2C_UNK *handler);

/* Checks whether the ARM7/ARM9 shared work area's ready word `wordIndex` (at
 * 0x027FFC00 + 0x388 + wordIndex*4) has bit `fifoTag` set: InitSoundCommandLink
 * polls word 1 for the sound-command FIFO tag until the ARM7 reports the channel
 * ready. */
s32 IsFifoMessageReady(s32 fifoTag, s32 wordIndex);

