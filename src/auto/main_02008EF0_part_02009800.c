/* Split from main_02008EF0.c; original range 0x02009800–0x02009E8C. */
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
void Sound_StopAllSound(M2C_UNK arg);

/* Send ARM7 sound command 0x19 with its four arguments.  The streamed voice's
 * teardown (StopStreamVoice) is its only caller: it sends the command with all
 * zeros once the stream reached its end, to end the driver's side of the stream. */
void Sound_EndStreamSound(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3);

/* Send ARM7 sound command 6 for hardware `channel`: set channel parameter
 * `parameter` (4 = pan, 6 = volume) to `value` with curve `mode`. */
void Sound_SetChannelParameter(M2C_UNK channel, M2C_UNK parameter, M2C_UNK value, s32 mode);

/* Send ARM7 sound command 7 to set a sequence player's parameter: `player`
 * (low 24 bits) with `mode` in the top byte of the same word, the value, the
 * parameter id (9 = pan, 0xC = the other player parameter in use) and the
 * duration the change runs over. */
void Sound_SetPlayerParameter(s32 player, M2C_UNK value, M2C_UNK parameter, s32 duration, s32 mode);

/* Send one command to the ARM7 sound driver: take a command node, fill in its
 * command id and four arguments, and queue it.  Returns 0 if no node could be
 * taken. */
s32 SendArm7Message(int commandId, int arg0, int arg1, int arg2, int arg3);

/* Bring up the sound command layer once: initialise its mutex, build the ARM7
 * command queue and clear the per-channel callback table. */
void InitSoundCommandSystem(void);

/* Lock the sound layer's shared OSMutex, guarding the ARM7 command queue. */
void Sound_LockMutex(void);

/* Release the mutex that guards the sound command queue. */
void Sound_UnlockMutex(void);

#pragma opt_strength_reduction off
#pragma peephole off
/* Set up the ARM7 sound command queue: chain the node pool into a free list,
 * reset the queue state and the driver work area, point the shared
 * command-argument buffer at its base and post command 29 with that buffer so
 * the ARM7 side knows where the arguments live. */
void InitSoundCommandQueue(void);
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
s32 Sound_GetActiveChannels(void) {
    M2C_UNK DC_InvalidateRange(s32 *, M2C_UNK);
    extern s32 *gSoundCommandBufferPtr;

    DC_InvalidateRange(gSoundCommandBufferPtr + 1, 4);
    return gSoundCommandBufferPtr[1];
}

/* Read the command-batch count the ARM7 sound driver has taken so far from the
 * first word of the shared command buffer, after dropping the ARM9's cached copy
 * of that word so the driver's latest update is read. */
s32 Sound_GetProcessedCommandCount(void) {
    M2C_UNK DC_InvalidateRange(s32 *, M2C_UNK);
    extern s32 *gSoundCommandBufferPtr;

    DC_InvalidateRange(gSoundCommandBufferPtr, 4);
    return *gSoundCommandBufferPtr;
}

/* Resets the ARM7 sound driver's shared command-argument buffer: clears its
 * handshake counters and status words, fills the 16 argument entries' parameter
 * arrays with -1 and their value words with 0, and clears the final parameter
 * array, then flushes the buffer for the ARM7 to read. */
void Sound_InitCommandBuffer(void *buffer){
int entryIndex,paramIndex;void *entry=buffer;
M2C_FIELD(buffer,u32 *,SND_CMD_BUFFER_CHANNELS)=0;M2C_FIELD(buffer,s16 *,SND_CMD_BUFFER_UNK08)=0;M2C_FIELD(buffer,s16 *,SND_CMD_BUFFER_UNK0A)=0;M2C_FIELD(buffer,int *,SND_CMD_BUFFER_PROCESSED)=0;
for(entryIndex=0;entryIndex<SND_CMD_BUFFER_ENTRY_COUNT;entryIndex++,entry=(char *)entry+SND_CMD_BUFFER_ENTRY_STRIDE){M2C_FIELD(entry,int *,SND_CMD_BUFFER_ENTRY_VALUE)=0;for(paramIndex=0;paramIndex<SND_CMD_BUFFER_PARAM_COUNT;paramIndex++)((s16 *)entry+paramIndex)[SND_CMD_BUFFER_ENTRY_PARAMS/2]=-1;}
for(paramIndex=0;paramIndex<SND_CMD_BUFFER_PARAM_COUNT;paramIndex++)((s16 *)buffer+paramIndex)[SND_CMD_BUFFER_TAIL_PARAMS/2]=-1;
DC_FlushRange(buffer,SND_CMD_BUFFER_SIZE);
}

/* Convert a NitroSDK volume (0 is full, down to -723 in the SDK's logarithmic
 * units) into the ARM7 volume word: the linear amplitude byte from
 * gSoundVolumeTable in the low 8 bits and the 2-bit volume step picked by the
 * -60/-120/-240 boundaries in bits 8-9. */
u16 SND_CalcVolume(s32 volume) {
    extern u8 gSoundVolumeTable[];
    int step;
    u8 amplitude;

    if (volume < -723) volume = -723;
    else if (volume > 0) volume = 0;

    amplitude = gSoundVolumeTable[volume + 723];

    if (volume < -240) step = 3;
    else if (volume < -120) step = 2;
    else if (volume < -60) step = 1;
    else step = 0;

    return amplitude | (step << 8);
}

/* Make `newOwner` the owner of link slot `index` of `object`: detach the slot
 * from its previous owner's linked list, prepend it to newOwner's list (both
 * list heads live at +0x18) and clean the slot's and the owners' caches; holds
 * the sound mutex throughout. */
void Link_SetSlotOwner(void *object,int index,void *newOwner){
Link09a0c *entry,*p,*next;void *previousOwner;
Sound_LockMutex();
previousOwner=((Link09a0c *)object+index)[3].owner;
if(previousOwner){
if(newOwner==previousOwner){Sound_UnlockMutex();return;}
entry=(Link09a0c *)((char *)object+24)+index;
p=M2C_FIELD(previousOwner,Link09a0c **,24);
if(entry==p){M2C_FIELD(previousOwner,Link09a0c **,24)=((Link09a0c *)object+index)[3].next;DC_CleanRange(((Link09a0c *)object+index)[3].owner,60);}
else{
if(p){do{next=p->next;if(entry==next)break;p=next;}while(next);}
p->next=((Link09a0c *)object+index)[3].next;DC_CleanRange(p,8);
}
}
p=M2C_FIELD(newOwner,Link09a0c **,24);
M2C_FIELD(newOwner,Link09a0c **,24)=(Link09a0c *)((char *)object+24)+index;
((Link09a0c *)object+index)[3].next=p;
((Link09a0c *)object+index)[3].owner=newOwner;
Sound_UnlockMutex();DC_CleanRange(object,60);DC_CleanRange(newOwner,60);
}

/* Detaches all four link slots of an object from their owners' slot lists,
 * cleaning the caches of the slots and of the owners they had; holds the sound
 * mutex throughout. */
void Link_ClearSlotOwners(void *object) {
    int i;
    Link09a0c *slot, *p, *next;
    void *owner;

    Sound_LockMutex();
    slot = (Link09a0c *)((char *)object + 24);
    for (i = 0; i < 4; i++, slot++) {
        owner = ((Link09a0c *)object + i)[3].owner;
        if (owner) {
            p = M2C_FIELD(owner, Link09a0c **, 24);
            if (slot == p) {
                M2C_FIELD(owner, Link09a0c **, 24) = ((Link09a0c *)object + i)[3].next;
                DC_CleanRange(owner, 60);
            } else {
                if (p) {
                    do {
                        next = p->next;
                        if (slot == next) break;
                        p = next;
                    } while (next);
                }
                p->next = ((Link09a0c *)object + i)[3].next;
                DC_CleanRange(p, 8);
            }
        }
    }
    Sound_UnlockMutex();
}

/* Clear the chain of 8-byte link slots rooted at `object`'s +0x18 word: each
 * slot's owner and next are zeroed and cleaned for the ARM7, under the sound
 * mutex. */
void Link_ClearSlotChain(void *object) {
    void *next;
    void *slot;

    Sound_LockMutex();
    slot = M2C_FIELD(object, void **, 0x18);
    if (slot != NULL) {
        do {
            next = M2C_FIELD(slot, void **, 4);
            M2C_FIELD(slot, s32 *, 0) = 0;
            M2C_FIELD(slot, void **, 4) = NULL;
            DC_CleanRange(slot, 8);
            slot = next;
        } while (next != NULL);
    }
    Sound_UnlockMutex();
}

/* Clear a packed-table iterator to its start: entry index 0 and intra-entry
 * index 0, before the first IteratePackedTableRecord call. */
void InitPackedTableCursor(u32 *cursor) {
    volatile u32 cleared[2];

    cursor[0] = 0;
    cleared[0] = 0;
    cleared[1] = 0;
    cursor[1] = 0;
}

/* Iterate the entries of a packed animation table: read the entry-table word
   (entry type in the low byte, data offset in the upper 24 bits) and copy the
   associated record into outEntry. Types 1-5 copy one shared 10-byte field
   block; type 16 walks a variable run of 12-byte records; type 17 up to eight
   12-byte records prefixed by a present-flags table. cursor holds the iterator
   state (entry index, intra-entry index); returns 1 while entries remain. */
s32 IteratePackedTableRecord(void *animation,u8 *outEntry,s32 *cursor) {
while((u32)cursor[0]<M2C_FIELD(animation,u32*,0x38)){
u32 entry=M2C_FIELD((u8*)animation+cursor[0]*4,u32*,0x3c);
s32 entryType=entry&255;
u32 dataOffset=entry>>8;
outEntry[0]=entry;
switch(entryType){
case 1: case 2: case 3: case 4: case 5:
*(Unk02009B0CFields*)(outEntry+2)=*(Unk02009B0CFields*)((u8*)animation+dataOffset);
cursor[0]++; return 1;
case 16:{
u8 *recordSet=(u8*)animation+dataOffset;
while((u32)cursor[1]<(u32)(recordSet[1]-recordSet[0]+1)){
*(Unk02009B0CRecord*)outEntry=*(Unk02009B0CRecord*)(recordSet+2+cursor[1]*12);
cursor[1]++;return 1;
}
break;
}
case 17:{
u8 *recordSet=(u8*)animation+dataOffset;
while((u32)cursor[1]<8){
if(!recordSet[cursor[1]])break;
*(Unk02009B0CRecord*)outEntry=*(Unk02009B0CRecord*)(recordSet+8+cursor[1]*12);
cursor[1]++;return 1;
}
break;
}
}
cursor[0]++;cursor[1]=0;
}
return 0;
}

/* Number of entries in a packed table (a wave archive, or the sound bank /
 * animation table): the count stored at its +0x38 header word. */
s32 GetPackedTableCount(void *table) {
    return M2C_FIELD(table, s32 *, PACKED_TABLE_ENTRY_COUNT);
}

/* Store `value` in entry `index` of a wave archive's packed pointer table and clean
 * the cache line the slot was written to; the table is updated under the sound mutex. */
void SetPackedTableEntry(s32 archive, s32 index, s32 value) {
    M2C_UNK DC_CleanRange(s32, M2C_UNK);
    Sound_LockMutex();
    M2C_FIELD(archive + index * 4, s32 *, WAVE_ARCHIVE_ENTRIES) = value;
    DC_CleanRange(archive + WAVE_ARCHIVE_ENTRIES + index * 4, 4);
    Sound_UnlockMutex();
}

/* Resolve entry `index` of a wave archive's packed table: its slot holds either
 * an absolute main-RAM pointer or, when below the main-RAM base, an offset into
 * the archive.  Returns NULL when the entry is not loaded. */
void *GetPackedTableEntry(char *archive,s32 index){
void *entry;Sound_LockMutex();entry=M2C_FIELD(archive+index*4,void **,WAVE_ARCHIVE_ENTRIES);
if(entry){if((u32)entry<WAVE_ARCHIVE_POINTER_BASE)entry=archive+(u32)entry;}else entry=0;
Sound_UnlockMutex();return entry;
}

/* Bring up the ARM7 link (its FIFO interrupt and message handlers); the real
 * work is InitArm7Link, which sets the link up only once. */
void PXI_Init(void) {
    M2C_UNK InitArm7Link();
    InitArm7Link();
}

#pragma scheduling off
/* Connect to the ARM7 firmware once: reset the FIFO channel, install the FIFO
 * receive interrupt and clear the message handlers, then wait until the
 * firmware's channel report reads idle, stopping every channel it names. */
s32 InitArm7Link(void){
s32 OS_DisableInterrupts(void);s32 state=OS_DisableInterrupts();int i,timeout,value,stable;
if(!gLinkInitialized){
gLinkInitialized=1;
{Shared09d40 *p=(Shared09d40 *)0x027ffc00; p->value=0;}
for(i=0;i<32;i++)gFifoMessageHandlers[i]=0;
*(volatile u16 *)0x04000184=0xc408;
OS_SetIrqMask(0x40000);OS_SetIrqHandler(0x40000,FifoReceiveHandler);OS_EnableIrqMask(0x40000);
stable=0;
for(;;){value=*(volatile u16 *)0x04000180&15;
*(volatile u16 *)0x04000180=value<<8;
if(!value&&stable>4)break;
timeout=1000;
while((*(volatile u16 *)0x04000180&15)==value){
if(timeout<=0){stable=0;break;}timeout--;
}
stable++;
}
}
return OS_RestoreInterrupts(state);
}
#pragma scheduling on
/* Register `handler` as the receiver of IPC FIFO messages tagged `tag` (NULL
 * removes it), mirroring the registration into the shared work area's tag mask
 * that the ARM7 reads, with interrupts off. Returns the previous interrupt state. */
s32 SetFifoMessageHandler(s32 tag, M2C_UNK *handler) {
    s32 OS_DisableInterrupts(void);
    extern s32 gFifoMessageHandlers[];
    s32 irqState;
    s32 *handledTags;

    irqState = OS_DisableInterrupts();
    handledTags = (s32 *)SHARED_WORK_BASE;
    gFifoMessageHandlers[tag] = (s32)handler;
    if (handler) handledTags[SHARED_FIFO_TAG_WORD] |= 1 << tag;
    else handledTags[SHARED_FIFO_TAG_WORD] &= ~(1 << tag);
    return OS_RestoreInterrupts(irqState);
}

/* Checks whether the ARM7/ARM9 shared work area's ready word `wordIndex` (at
 * 0x027FFC00 + 0x388 + wordIndex*4) has bit `fifoTag` set: InitSoundCommandLink
 * polls word 1 for the sound-command FIFO tag until the ARM7 reports the channel
 * ready. */
s32 IsFifoMessageReady(s32 fifoTag, s32 wordIndex);

