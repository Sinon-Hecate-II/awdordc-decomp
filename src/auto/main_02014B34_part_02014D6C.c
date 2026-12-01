/* Split from main_02014B34.c; original range 0x02014D6C–0x02015008. */
#include "common.h"

/* Start the battle of the next player group that has joined players: cycle to the
 * group after the one started last, send that group's unit roster (command 3) to its
 * members and return the send result, or 21 when no group has players yet.
 * The playerMask argument is unused: the mask is rebuilt from the player states. */
s32 StartGroupBattle(u16 playerMask);

/* Multiboot image-load task: read the cached block the loader picked (arg0+0x10)
 * out of the archive named in the load queue (arg0+0x14) into the block's own
 * buffer, over the block's range [offset, offset+size).  Marks the block resident
 * once the whole range is read; on failure it resets the block to the empty one
 * at offset 0 and still marks it resident. */
void Mb_LoadBlockTask(void *arg0);

#pragma push
#pragma opt_common_subs off
s32 func_02014d6c(void) {
    extern void *gMbWork;
    void AdvanceGroupChunkCursor(s32);
    s32 Mb_GetChunkTransfer(void *,void *,u16,void *);
    s32 SerializeCommand(s8 *,void *);
    s32 Mb_CopyImageRange(void *,u32,s32,u32);
    s32 Mb_IsTaskQueued(void *);
    void SystemHalt(void);
    void Mb_QueueTask(void *,void (*)(void *),s32,s32);
    s32 SendMatchPacket(s32,u16,s32);
    u8 packet[8];
    u32 output[4];
    u8 tries,candidate;
    s32 i;
    s32 offset;
    void *buffer;
    void *task;
    u32 *best;
    void *base;
    void *entry;
    void *loopEntry;
    u32 (*records)[4];
    s32 j;
    s32 command;
    u32 size;
    u32 bank;
    s32 *table;
    void *interior;
    u32 position;
    u32 previous;
    if (!M2C_FIELD(gMbWork,u8 *,0x1524)) return 21;
    for (tries=0;tries<16;tries++) {
        M2C_FIELD(gMbWork,u8 *,0x1525)=(M2C_FIELD(gMbWork,u8 *,0x1525)+1)%16;
        base=gMbWork;
        candidate=M2C_FIELD(base,u8 *,0x1525);
        loopEntry=base+candidate*0x5d4;
        if (M2C_FIELD(loopEntry,u8 *,0x1d52) && M2C_FIELD(loopEntry,u16 *,0x1d4c)) break;
    }
    if (tries==16) return 21;
    AdvanceGroupChunkCursor(candidate);
    base=gMbWork;
    i=M2C_FIELD(base,u8 *,0x1525);
    if (!Mb_GetChunkTransfer(output,base+0x1d2c+i*0x5d4,M2C_FIELD(base+i*0x5d4,u16 *,0x1d48),base+0x1788+i*0x5d4)) return 21;
    base=gMbWork;
    packet[0]=4;
    *(u16 *)(packet+2)=M2C_FIELD(base,u8 *,0x1525);
    *(u16 *)(packet+4)=M2C_FIELD(base+M2C_FIELD(base,u8 *,0x1525)*0x5d4,u16 *,0x1d48);
    command=SerializeCommand((s8 *)packet,base);
    base=gMbWork;
    entry=base+M2C_FIELD(base,u8 *,0x1525)*0x5d4;
    bank=((u8 *)output)[12];
    position=output[2];
    interior=entry+0x1000;
    table=M2C_FIELD(interior,s32 **,0xd58);
    previous=M2C_FIELD(entry+bank*4,u32 *,0x1d2c);
    offset=table[bank]+(position-previous);
    buffer=M2C_FIELD(interior,void **,0xd54);
    size=output[1];
    if (!Mb_CopyImageRange(buffer,offset,command,size)) {
        task=gMbWork+0x7ce0;
        if (!Mb_IsTaskQueued(task)) {
            if (M2C_FIELD(buffer,u32 *,0)) M2C_FIELD(buffer,u32 *,0)--;
            else {
                records=(u32 (*)[4])(buffer+0x30);
                best=0;
                for(j=0;j<4;j++) {
                    if (records[j][3]==2) {
                        if (!best || M2C_FIELD(best,u32 *,0)>records[j][0]) best=records[j];
                    }
                }
                if (!best) SystemHalt();
                M2C_FIELD(buffer,u32 *,0)=2;
                M2C_FIELD(best,s32 *,12)=1;
                M2C_FIELD(best,u32 *,0)=offset&~31;
                M2C_FIELD(task,void **,16)=best;
                M2C_FIELD(task,void **,20)=buffer;
                Mb_QueueTask(task,Mb_LoadBlockTask,0,4);
            }
        }
        return 21;
    }
    base=gMbWork;
    return SendMatchPacket(output[1]+6,M2C_FIELD(base+M2C_FIELD(base,u8 *,0x1525)*0x5d4,u16 *,0x1d4c),(s32)base);
}
#pragma pop
/* Select units by state into priority groups, then dispatch the matching network action. */
void func_02015008(void);

/* Move group `group`'s outgoing chunk cursor on towards the chunk its members
 * asked for: one step on while that chunk is at most two ahead, otherwise
 * straight to it.  Does nothing while no member of the group waits for a chunk
 * (the group record's active flag, cursor, goal and pending-member mask live at
 * MB_GROUPS + MB_GROUP_ACTIVE / CHUNK_CURSOR / CHUNK_GOAL / 0x5C4). */
void AdvanceGroupChunkCursor(s32 group);

/* The larger of two multiboot chunk indices: a group's current chunk goal and a
 * chunk index just received from one of its members. */
u32 Mb_MaxChunk(u32 chunk, u32 received);

/* Whether `player` is a multiboot player number (1..MB_PLAYER_MAX); 0 is the
 * local console and higher values are unused slots. */
s32 Mb_IsValidPlayer(u32 player);

/* Report `status` for multiboot player `player` to the match's event callback,
 * as an MB_EVENT_STATUS event carrying the code (packet = the s16 code). */
void Mb_ReportPlayerStatus(M2C_UNK player, s16 status);

