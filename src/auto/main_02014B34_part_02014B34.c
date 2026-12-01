/* Split from main_02014B34.c; original range 0x02014B34–0x02014D6C. */
#include "common.h"

/* Start the battle of the next player group that has joined players: cycle to the
 * group after the one started last, send that group's unit roster (command 3) to its
 * members and return the send result, or 21 when no group has players yet.
 * The playerMask argument is unused: the mask is rebuilt from the player states. */
s32 StartGroupBattle(u16 playerMask) {
 s32 SerializeCommand(s8 *,void *);s32 SendMatchPacket(s32,u16,s32);
 extern u8 gGroupStartCursor;extern void *gMbWork;
 M2C_UNK MI_CpuFill8(M2C_UNK,M2C_UNK,M2C_UNK);M2C_UNK MI_CpuCopy8(M2C_UNK,M2C_UNK,M2C_UNK);
 void *work;u8 command[6];u8 members[16];s32 writePos;s8 group=-1;u16 idx,idx2,mask=0;u8 tries,candidate;s8 owner;
 MI_CpuFill8((s32)members,0,16);work=gMbWork;
 for(idx=1;idx<=15;idx++){
 if(M2C_FIELD(work+idx*4,s32 *,MB_PLAYER_STATE)==MB_PLAYER_STATE_GROUPED){
 owner=M2C_FIELD(work+idx,s8 *,MB_PLAYER_GROUP);members[owner]++;
 }}
 candidate=gGroupStartCursor;
 for(tries=0;tries<16;tries++){
 candidate=(candidate+1)%16;
 if(M2C_FIELD(work+MB_GROUPS+candidate*MB_GROUP_STRIDE,u8 *,MB_GROUP_ACTIVE)&&members[candidate]){
 group=candidate;break;
 }}
 if(group==-1)return 21;
 gGroupStartCursor=group;
 for(idx2=1;idx2<=15;idx2++){
 if(M2C_FIELD(work+idx2*4,s32 *,MB_PLAYER_STATE)==MB_PLAYER_STATE_GROUPED && group==M2C_FIELD(work+idx2,s8 *,MB_PLAYER_GROUP))mask|=1<<idx2;
 }
 command[0]=3;*(s16 *)(command+2)=group;
 writePos=SerializeCommand((s8 *)command,work);
 if(writePos)MI_CpuCopy8((s32)(gMbWork+MB_GROUPS+group*MB_GROUP_STRIDE),writePos,0xe4);
 return SendMatchPacket(0xea,mask,(s32)gMbWork);
}

/* Multiboot image-load task: read the cached block the loader picked (arg0+0x10)
 * out of the archive named in the load queue (arg0+0x14) into the block's own
 * buffer, over the block's range [offset, offset+size).  Marks the block resident
 * once the whole range is read; on failure it resets the block to the empty one
 * at offset 0 and still marks it resident. */
void Mb_LoadBlockTask(void *arg0) {
 s32 FindArchive(void *,s32);
 void InitFileRequest(void *);
 s32 OpenFileDirect(void *,s32,s32,s32,s32);
 void CloseFileRequest(void *);
 s32 FileRead(void *,s32,s32);
 u32 request[18];
 MbLoadBlock *block;
 MbLoadQueue *queue;
 s32 offset;
 queue=M2C_FIELD(arg0,MbLoadQueue **,0x14); block=M2C_FIELD(arg0,MbLoadBlock **,0x10);
 InitFileRequest(request);
 offset=block->offset;
 if(OpenFileDirect(request,FindArchive(&queue->name,queue->nameLength),offset,offset+block->size,-1)!=0){
 if(block->size==FileRead(request,block->data,block->size)) block->state=MB_LOAD_STATE_RESIDENT;
 CloseFileRequest(request);
 }
 if(block->state==MB_LOAD_STATE_RESIDENT)return;
 block->offset=0; block->state=MB_LOAD_STATE_RESIDENT;
}

#pragma push
#pragma opt_common_subs off
s32 func_02014d6c(void);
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

