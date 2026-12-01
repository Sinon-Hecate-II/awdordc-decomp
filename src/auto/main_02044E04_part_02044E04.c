/* Split from main_02044E04.c; original range 0x02044E04–0x02044E88. */
#include "common.h"

/* One player record in a web response, as GetWebResponsePlayer copies it out:
 * 0x18 bytes of header (five leading words, then the payload size), followed in
 * the response by dataSize bytes of payload.  When the record is returned, its
 * data pointer is filled in with the address of that payload. */
typedef struct WebResponsePlayer {
    u32 unk[5];          /* +0x00 leading record words */
    u32 dataSize;        /* +0x14 bytes of payload that follow the record */
    u8 *data;            /* payload address inside the response */
} WebResponsePlayer;
#include "wfc.h"
#include "ghttp.h"
typedef struct { u32 words[4]; } CallbackRecord;

/* Open the web request module: start the ghttp library and count this caller as
 * one of the request list's openers (EndWebRequest closes it again). */
s32 BeginWebRequest(void) {
    M2C_UNK ghttpInit();
    extern M2C_UNK gHttpRequestList;
    ghttpInit();
    M2C_FIELD(&gHttpRequestList, s32 *, HTTP_REQUEST_LIST_OPEN_COUNT) = (s32) (M2C_FIELD(&gHttpRequestList, s32 *, HTTP_REQUEST_LIST_OPEN_COUNT) + 1);
    return 1;
}

/* Close one web request: release the ghttp library user and drop the request
 * list's open count, freeing every request node left once the last caller has
 * closed the list. Returns 1 even when there was nothing to close. */
s32 EndWebRequest(void) {
    extern M2C_UNK gHttpRequestList;
    void ghttpCleanup(void);
    void HttpRequestFreeAll(void);
    s32 remaining;

    if (M2C_FIELD(&gHttpRequestList, s32 *, HTTP_REQUEST_LIST_OPEN_COUNT) <= 0) return 1;
    ghttpCleanup();
    remaining = M2C_FIELD(&gHttpRequestList, s32 *, HTTP_REQUEST_LIST_OPEN_COUNT) - 1;
    M2C_FIELD(&gHttpRequestList, s32 *, HTTP_REQUEST_LIST_OPEN_COUNT) = remaining;
    if (remaining == 0) HttpRequestFreeAll();
    return 1;
}

/* Advance the ghttp web-request connections one step: refuse when the network
 * has an error, otherwise pump every live connection and report success. */
s32 PumpWebRequest(void) {
    s32 HasNetError();
    void ghiPumpConnections();
    if (HasNetError() != 0) {
        return 0;
    }
    ghiPumpConnections();
    return 1;
}

#pragma opt_instruction_scheduling off
s32 HttpCompletedCallback(s32 unused,s32 a,s32 b,s32 c,void *arg);
#pragma opt_instruction_scheduling reset
/* ghttp progress callback for a web request node: pass the ghttp progress
 * arguments (minus the request index) on to the node's progress callback, with
 * the node's user data as the last argument. */
void HttpProgressCallback(s32 unused,s32 state,s32 buffer,s32 bufferLen,s32 bytesReceived,s32 contentLength,void *p);

/* Start an asynchronous ghttp request through the game's request list: fetch url with an
 * optional POST source, a body buffer of bufferSize bytes and the caller's progress/completion
 * callbacks. Returns the ghttp request id, or a negative error reported through onComplete. */
s32 HttpRequestStart(s32 url, s32 bufferSize, s32 reuseConnection, s32 post,
                     s32 onProgress, s32 onComplete, s32 userData);

/* Start an asynchronous HTTP GET: HttpRequestStart with the POST source forced to 0
 * (the URL, buffer size, connection reuse and callbacks pass straight through). */
s32 HttpGetStart(s32 url, s32 bufferSize, s32 reuseConnection, s32 onProgress, s32 onComplete, s32 userData);

/* Maps a ghttp result code (0 = success) to the game's network error pair
 * (kind, detail): the detail starts from the base network error value and is
 * shifted by a per-code offset, then the pair is recorded with SetNetError.
 * Returns the result unchanged. */
s32 SetHttpError(s32 result);

/* Allocate a request node, copy the caller's callbacks and data into it, clear
 * its buffer, result and link and push it onto gHttpRequestList.  Returns the
 * node, or 0 when the heap is exhausted. */
void *HttpRequestAlloc(CallbackRecord *src);

/* Unlink request node `node` from gHttpRequestList and free it. */
void HttpRequestFree(void *node);

/* Free every request node left in gHttpRequestList, each one's body buffer
 * first, and leave the list empty. */
void HttpRequestFreeAll(void);

/* Reads the size, server status and record pointer from a completed web response. */
s32 GetWebResponseHeader(s32 *header);

/* Validates a NAS web request: checks the network state and the request context,
 * copies the 20-byte key and the four request words out of the request string,
 * builds the stored request descriptor, records the context's source id, and
 * selects the GameSpy endpoint for the configured NAS server. Returns 0 on
 * success, otherwise a nonzero error code. */
s32 RegisterWebRequest(s32 requestStr, s32 context);

/* Finish the current web transaction: release the request's buffers and put the
 * transaction back to idle so the next request may be sent. */
s32 FinishWebRequest(void);

/* Validate and send a put.asp web request: the record count and payload size
 * must be in range (a payload needs a size), then the put request is built and
 * queued. Returns 0 once sent, otherwise a web error code (8/9 build failures). */
s32 SendWebPutRequest(u32 recordCount, s32 arg1, s32 arg2, s32 payload, u32 payloadSize);

/* Validate and send a get.asp web request: the payload's size, flag and count
   must be in range for the request kind, then build and enqueue the request. */
s32 SendWebGetRequest(s32 kind, u32 playerId, s32 field2, void *payload);

/* Queue a sync.asp web request once the web request API is ready (registered
 * or complete) and the record parameters are in range. Marks the transaction
 * "sync sent", or returns a web request status code. */
s32 SendWebSyncRequest(s32 kind, s32 playerId, u32 recordCount, s32 payload);

/* Poll the request behind the active web transaction: the transaction fails when
 * the request state falls back to idle/ready and completes when the request is
 * done.  Returns 1 on a network error, 14 when no put/get/sync request is active,
 * otherwise 0. */
s32 PollWebTransaction(void);

/* Return the high-level web request's current status (one of WEB_TXN_*). */
s32 GetWebTransactionStatus(void);

s32 HasNetError(void);
/* Copy the web response's player record at `index` into *player: return 1 on a
 * network error or the response header's error, 2 when there is no output
 * pointer or the record is out of range, WEB_STATUS_NO_DATA when the reply
 * carries no player data, otherwise 0.  The returned record's data pointer
 * addresses its payload inside the response. */
s32 GetWebResponsePlayer(WebResponsePlayer *player, u32 index);

/* Read the number of player records in the current web response: return 1 on a
 * network error, the response header's error, 2 when there is no output pointer,
 * WEB_STATUS_NO_DATA when the server's reply has no player data, otherwise store
 * the record count through `total` and return 0. */
s32 GetWebResponsePlayerTotal(s32 *total);

/* Read the number of players online on the server from the current web response:
 * on success store it through `online` and return 0, else return 1 on a network
 * error, the response header's error, or 2 when there is no output pointer. */
s32 GetWebResponseOnlinePlayerCount(s32 *online);

/* Read the three player save-slot images that hold the friend codes from the save
 * area over the FIFO into `slots` (the front of the WFC friends block), which is
 * WFC_SAVE_SLOT_COUNT images of WFC_STATE_SLOT_STRIDE bytes.  Returns 1 when the
 * read succeeded. */
s32 FifoReadWfcSaveSlots(void *slots);

/* Unpacks the local WFC profile from the packed firmware blob into the 20-byte
 * record the game passes around: the 43-bit friend code, the generated 43-bit
 * profile code, the 10-bit profile id and the 16-bit seed the code came from. */
void GetWfcProfile(void *profile);

