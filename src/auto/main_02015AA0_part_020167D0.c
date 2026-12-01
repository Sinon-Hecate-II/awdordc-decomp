/* Split from main_02015AA0.c; original range 0x020167D0–0x02016934. */
#include "common.h"
#include "fs.h"
typedef struct RangePair { u32 address; u32 size; } RangePair;
typedef struct MemoryDescriptor {u32 dest;u32 source;u32 size;u32 flags;} MemoryDescriptor;
typedef struct PacketBits { u8 low:2; u8 high:6; } PacketBits;
typedef struct PacketSource165 { u8 pad[0x358]; u8 field358,pad359; u16 field35a,field35c; } PacketSource165;

/* Builds a MemoryDescriptor describing a resource chunk: validates that src lies in a valid memory range, then either describes it in place (case 0) or copies it into the pool (case 1); case 2 is a fixed loader region. */
void Mb_DescribeChunk(void *srcInfo, s32 *kind, MemoryDescriptor *out, u32 *pool);

/* Build a multiboot program's chunk index: three u32 byte offsets followed by
 * three u16 cumulative block counts (the last doubling as the total at +0x12),
 * derived from the program descriptor's three 16-byte chunk entries.  Returns 0
 * if the descriptor is null or a chunk's source range is invalid. */
s32 Mb_BuildChunkIndex(void *chunkIndex,void *program);

/* Fill the transfer descriptor for multiboot download `block`: find the chunk the
 * block falls in, then give its destination address, the bytes left from there
 * (at most one block) and its offset in the download image.  Returns 0 when the
 * block index is past the end of the chunk index. */
s32 Mb_GetChunkTransfer(MbChunkTransfer *xfer,void *chunkIndex,u32 block,void *chunks);

/* Whether a download chunk of `size` bytes at `addr` fits the memory window its
   kind allows: a kind-2 chunk only the fixed header window, a kind-0 chunk only
   the first main RAM window, a kind-1 chunk the rest of main RAM or all of it. */
s32 Mb_ValidateChunkWindow(s32 chunk,u32 addr,u32 size);

/* Validate a multiboot download chunk of `size` bytes at `addr`: sMbChunkKinds
 * gives the chunk's memory kind and the range must fit that kind's address
 * window (kinds 0 and 2 have fixed windows; kind 1 may sit in main RAM, crossing
 * 0x02300000 only for a small block, or in the 0x037F8000 region).  Returns 1
 * when the range is valid. */
s32 Mb_ValidateChunkRange(u32 chunk, u32 addr, u32 size);

void SendMatchPacket(s32 packetLength, M2C_UNK playerMask, M2C_UNK packetBuffer);

/* 16-bit one's-complement checksum (RFC 1071) over `bytes` bytes of native-order
 * 16-bit words: sum the words, fold the carries twice and return the complement.
 * Used for the download-play packet's checksum field. */
u16 Mb_Checksum16(u16 *words, s32 bytes);

/* Initialize an entry's 0x4C0-byte work buffer from a source descriptor: zero it, load two optional resources, and copy fixed fields. */
void func_02015f94(void *dest, void *src, s32 extra);

/* Read one of an entry's two fixed-size resource files into its work buffer: the
 * large resource is 0x200 bytes at the buffer's +0x20, the small one 0x20 bytes at
 * its start.  Returns 1 once the file was read, 0 when there is no path, the file
 * cannot be opened or its size is not the expected one. */
s32 LoadEntryResource(s32 path,void *buffer,s32 large);

/* Load the roster a download file is sent with: copy the 15 players' info blocks
 * into the file record, set the player count and the mask of players to send it
 * to (bit 0 is the sender), and bump the file's step counter. */
void DownloadFileSetRoster(void *fileInfo, void *playerInfo, u32 pendingMask, u16 readyMask);

#pragma dont_inline on
/* Length in code units of the UTF-16 string at `text`: walk it until the
 * terminating 0 unit (the terminator itself is not counted). */
s32 Mb_Utf16StringLength(u16 *text);
#pragma dont_inline reset

/* Append a download file to the tail of the DS Download Play send queue. */
void DownloadQueueFile(void *file);

/* Reset the DS Download Play sender: drop the queued and current downloads,
 * restart the send state machine at its first step, clear the progress callback
 * and the packet progress of the file that was being sent. */
void DownloadResetSender(void);

/* Clear the progress of the file being downloaded, so the file started next sends
 * its chunk packets from the beginning: per-file progress, file index, chunk
 * packet index and count, and the packet sequence number all go back to zero. */
void DownloadResetProgress(void);

/* One step of the DS Download Play sender's state machine: start the next queued
 * file, submit its 0x62-byte chunk packets, then its roster/unit packets; it
 * returns once nothing can be sent or a packet has been handed to WFC. */
void DownloadSendStep(s32 sendCode, s32 sequence, s32 flags);

/* Start the next queued download file (or send the idle packet when the queue is
 * empty): advance to the following file, reset its packet progress and move the
 * send state machine into the sending step. */
s32 DownloadStartNextFile(void);

/* Chooses the next batch of chunk packets for the file being downloaded: a file
 * without loaded resources sends its header from the record's start (nine
 * packets), one with resources sends the resource region (four packets); then the
 * sender advances to the chunk-sending step. */
void DownloadBeginPacket(void);

#pragma opt_propagation off
void DownloadSendChunkPacket(s32 a,s32 b,s32 c);
#pragma opt_propagation reset
/* The current file's chunk phase is over: mark the sender as already having
 * received its roster packets, reload the roster step from the file's step
 * counter, and move the sender into the roster state. */
void DownloadBeginRoster(void);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void DownloadSendRosterPacket(s32 a,s32 b,s32 c);
#pragma pop
/* Advance the match profile to the next player present in the WFC player mask:
 * scan the 16 slots cyclically from the profile's current slot, skipping it, and
 * store the first present slot.  Returns 0 when the mask has no player at all. */
s32 Mb_SelectNextPlayer(MbMatchProfile *profile) {
s32 WFC_GetPlayerMask();s32 playerMask;u16 scanned,currentSlot,slot;
playerMask=WFC_GetPlayerMask();if(!playerMask)return 0;
currentSlot=profile->playerSlot;scanned=0;slot=currentSlot;
do {
if((playerMask&(1<<(slot-1))) && currentSlot!=slot) {
profile->playerSlot=slot;break;
}
scanned++;slot=slot==16?1:slot+1;
}while(scanned<16);
return 1;
}

/* Whether the multiboot link can run its match-data exchange: the exchange is
 * under way, no send is still pending, the link is not shutting down and at
 * least one player is still in it. */
s32 Mb_LinkExchangeReady(void) {
    extern M2C_UNK gMbState;
    s32 ready;
    s32 notClosing;
    s32 exchangeStarted;

    ready = 0;
    exchangeStarted = 0;
    notClosing = 0;
    if ((M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, MB_LINK_EXCHANGE) == 1) && (M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u8 *, MB_LINK_SEND_PENDING) == 0)) {
        exchangeStarted = 1;
    }
    if ((exchangeStarted != 0) && (M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, MB_LINK_CLOSING) == 0)) {
        notClosing = 1;
    }
    if ((notClosing != 0) && (M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, MB_LINK_PLAYERS) != 0)) {
        ready = 1;
    }
    return ready;
}

/* Start the multiboot link's connect step: install Mb_HandleWfcEvent as the WFC
 * general handler and submit the connect request built from gMbParam, reporting
 * each result back through Mb_ReportPacketResult (message 0x80, then 0x1D). */
void Mb_StartConnect(void) {
    s32 WFC_SetGeneralHandler(M2C_UNK *);
    s32 WFC_SubmitConnectRequest(M2C_UNK *, u16, u16, u16, s32);
    M2C_UNK Mb_ReportPacketResult(M2C_UNK, s32);
    extern M2C_UNK gMbParam;
    extern M2C_UNK Mb_HandleWfcEvent;
    Mb_ReportPacketResult(0x80, WFC_SetGeneralHandler(&Mb_HandleWfcEvent));
    Mb_ReportPacketResult(0x1D, WFC_SubmitConnectRequest(&Mb_HandleWfcEvent, M2C_FIELD(&gMbParam, u16 *, 6), M2C_FIELD(&gMbParam, u16 *, 2), M2C_FIELD(&gMbParam, u16 *, 0), (s32) M2C_FIELD(&gMbParam, u16 *, 4)));
}

/* Finish cancelling the download-play link: mark the link as no longer started and
 * the download block as free, then report the cancel (event 17) to the game's link
 * callback so it tears the match state down. */
void Mb_CancelLink(s32 event) {
    extern M2C_UNK gMbState;
    void (*callback)(s32, s32);

    M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u8 *, MB_LINK_STARTED) = 0;
    M2C_FIELD(M2C_FIELD(&gMbState, void **, 12), u16 *, MB_DOWNLOAD_SET_UP) = 0;
    callback = M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), void (**)(s32, s32), MB_CTX_CALLBACK);
    if (callback) callback(MB_LINK_EVENT_CANCEL, event);
}

