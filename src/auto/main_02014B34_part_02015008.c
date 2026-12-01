/* Split from main_02014B34.c; original range 0x02015008–0x02015248. */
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
s32 func_02014d6c(void);
#pragma pop
/* Select units by state into priority groups, then dispatch the matching network action. */
void func_02015008(void) {
extern void *gMbWork;
void FillU16(s32,void *,s32); s32 Mb_SendPlayerCommand(s32,u16); s32 StartGroupBattle(u16); s32 func_02014d6c(void);
u16 masks[5];u16 i; s32 result;
FillU16(0,masks,10);
for(i=1;i<=15;i++){
switch(M2C_FIELD((u8 *)gMbWork+4*i,s32 *,0x14e4)){
case 2:masks[0]|=1<<i;break;
case 5:masks[1]|=1<<i;break;
case 4:masks[2]|=1<<i;break;
case 8:masks[3]|=1<<i;break;
case 11:masks[4]|=1<<i;break;
}
}
if(masks[3])result=Mb_SendPlayerCommand(5,masks[3]);
else if(masks[0])result=Mb_SendPlayerCommand(1,masks[0]);
else if(masks[4])result=Mb_SendPlayerCommand(6,masks[4]);
else if(masks[2])result=Mb_SendPlayerCommand(2,masks[2]);
else if(masks[1])result=StartGroupBattle(masks[1]);
else result=func_02014d6c();
if(result==21)Mb_SendPlayerCommand(0,0xffff);
}

/* Move group `group`'s outgoing chunk cursor on towards the chunk its members
 * asked for: one step on while that chunk is at most two ahead, otherwise
 * straight to it.  Does nothing while no member of the group waits for a chunk
 * (the group record's active flag, cursor, goal and pending-member mask live at
 * MB_GROUPS + MB_GROUP_ACTIVE / CHUNK_CURSOR / CHUNK_GOAL / 0x5C4). */
void AdvanceGroupChunkCursor(s32 group) {
 extern s32 gGroupChunkPendingMask;
    extern void *gMbWork;
 u16 cursor,goal; void *record;
 if(!(gGroupChunkPendingMask & (1<<group)))return;
 record=(void *)(group*0x5d4+gMbWork);
 if(M2C_FIELD(record,u8 *,0x1d52)!=0 && M2C_FIELD(record,u16 *,0x1d4c)!=0){
 cursor=M2C_FIELD(record+0x1d00,u16 *,0x48); goal=M2C_FIELD(record,u16 *,0x1d4a);
 if((u32)goal<=(u32)cursor && (s32)cursor<=goal+2){M2C_FIELD(record+0x1d00,u16 *,0x48)=cursor+1;return;}
 M2C_FIELD(record+0x1d00,u16 *,0x48)=goal;
 }
}

/* The larger of two multiboot chunk indices: a group's current chunk goal and a
 * chunk index just received from one of its members. */
u32 Mb_MaxChunk(u32 chunk, u32 received) {
    u32 result;

    result = received;
    if (result <= chunk) {
        result = chunk;
    }
    return result;
}

/* Whether `player` is a multiboot player number (1..MB_PLAYER_MAX); 0 is the
 * local console and higher values are unused slots. */
s32 Mb_IsValidPlayer(u32 player) {
    if ((player >= 1U) && (player <= MB_PLAYER_MAX)) {
        return 1;
    }
    return 0;
}

/* Report `status` for multiboot player `player` to the match's event callback,
 * as an MB_EVENT_STATUS event carrying the code (packet = the s16 code). */
void Mb_ReportPlayerStatus(M2C_UNK player, s16 status) {
    M2C_UNK Mb_DispatchPlayerEvent(M2C_UNK, M2C_UNK, s16 *);
    s16 code;

    code = status;
    Mb_DispatchPlayerEvent(player, MB_EVENT_STATUS, &code);
}

