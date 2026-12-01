/* Split from main_0204B9B8.c; original range 0x0204BC64–0x0204BCDC. */
#include "common.h"
#include "ghttp.h"
typedef struct { u8 bytes[4]; } BCDCBytes;

/* GameSpy ghttpPost.c: prepare one POST part for upload.  Clears the part's
 * position (-1: the part header has not been written yet).  A string part needs
 * no further setup; a file part is measured from its size and rewound to the
 * start; a memory-file part passes straight through.  Returns 0 when the part
 * cannot be posted. */
s32 ghiPostStateInit(void *arg0);

/* Free what ghiPostStateInit set up for one POST part: a disk-file part closes
 * its open file handle and clears it.  String and in-memory parts need nothing,
 * and any other part kind trips the assertion. */
void ghiPostStateCleanup(void *arg0);

s32 func_0204bad4(void *arg0);

/* Free a connection's POST upload state: clean up every per-part state of the
 * working part list and free the list, then free the post source itself when
 * the request owns it. */
void ghiPostCleanup(void *arg0) {
    GHIConnection *connection = (GHIConnection *)arg0;
    GHIPost *post;
    void Vector_Free(s32);
    s32 Vector_GetCount(s32);
    void *Vector_GetItem(s32, s32);
    void ghiPostStateCleanup(void *);
    void ghiPostFree(GHIPost *);
    s32 i, count;

    if (connection->postItems) {
        count = Vector_GetCount(connection->postItems);
        for (i = 0; i < count; i++) ghiPostStateCleanup(Vector_GetItem(connection->postItems, i));
        Vector_Free(connection->postItems);
        connection->postItems = 0;
    }
    post = (GHIPost *)connection->postData;
    if (post && post->autoFree) {
        ghiPostFree(post);
        connection->postData = 0;
    }
}

s32 ghiPostStringStateDoPosting(void *p,void *ctx);

/* Upload a file-from-disk POST part: check the part read position, then read
   the file in 4 KiB chunks and send each chunk until the whole part is sent.
   Returns 0 on failure, 1 when the part is complete, 2 when more is pending. */
s32 ghiPostFileDiskStateDoPosting(void *state,void *context);

/* Posts pending bytes from state->data into context, up to 0x8000 at a time; returns 0 on write error, 1 when fully posted, 2 when no progress. */
s32 ghiPostFileMemoryStateDoPosting(void *state, M2C_UNK context);

/* Posts one part of a multipart/form-data request: on the first call it writes
 * the part header (or the "name=" query parameter for a GET) and sends it, then
 * hands the body to the string, disk-file or in-memory-file state handler. */
s32 ghiPostStateDoPosting(void *state, void *context, s32 isFirstPart);

/* Uploads the prepared POST body of the connection through its item list:
 * flushes any buffered bytes first, writes each item with the state machine's
 * do-posting routine (the first item marks the start of the body), then sends
 * the closing multipart boundary. Returns 0 on error, 1 when done, 2 when the
 * caller has to come back for more. */
s32 ghiPostDoPosting(void *connection);

/* Parses connection->url: picks the "http://" (port 80) or "https://" (port 443)
 * scheme, copies the host into connection->host, takes the port from the URL or the
 * scheme default, then stores the path (defaulting to "/") in connection->path with
 * spaces turned into '+'.  Returns 0 on a missing or unsupported URL. */
s32 ghiParseURL(void *connection);

/* GHI_STATE_HOST_LOOKUP: fires the request's callbacks, parses the request URL and
 * finds the address to connect to - the server override or the URL's host, first
 * from the host table and then from a blocking lookup - then moves the connection
 * on to GHI_STATE_CONNECTING.  A URL that does not parse or a host that does not
 * resolve finishes the request with the matching result. */
void func_0204c738(void *arg0);

