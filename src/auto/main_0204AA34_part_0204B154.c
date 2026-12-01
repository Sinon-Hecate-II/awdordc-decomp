/* Split from main_0204AA34.c; original range 0x0204B154–0x0204B210. */
#include "common.h"
#include "ghttp.h"

/* Find a free connection slot, growing the connection table by four slots when all
 * are in use; return the slot index, or -1 if growing the table fails. */
s32 ghiFindFreeConnection(void);

#pragma push
#pragma opt_propagation off
/* Take a free connection slot (growing the table if needed), clear it, give it
   the next id and initialise its three HTTP buffers. */
GHIConnection *ghiNewConnection(void);
#pragma pop
/* Release a connection slot: free the strings, buffers and socket it owns,
   run the encryptor cleanup and mark the slot free again. */
s32 ghiFreeConnection(void *connection);

/* GameSpy ghttp (ghttpConnection.c): returns the connection holding the given
 * request index, or NULL when the index is out of range or the slot is free.
 * Asserts the index bounds, then re-checks them under the connection-list mutex. */
void *ghiRequestToConnection(s32 request);

/* Run callback(conn) for every connection slot currently in use, holding the
 * connection-list mutex; does nothing until the first connection is created. */
void ghiForEachConnection(M2C_UNK *callback);

/* Reset and release an object's resources and counters, logging if null/empty. */
void func_0204afd8(void *obj);

/* GameSpy ghttp shutdown: release every connection still in use, then free the
 * connection table and reset its counters. */
void ghiCleanupConnections(void);

/* Map a finished request's HTTP status code to a GHTTPResult: 1xx-3xx are not
 * errors, 4xx pick a specific result (the generic update error when unhandled)
 * and 5xx is a server error. */
void ghiSetResultFromStatusCode(GHIConnection *conn) {
    s32 status = conn->statusCode;

    switch (status / 100) {
    case 0: break;
    case 1: case 2: case 3: return;
    case 4:
        switch (status) {
        case 401: conn->result = GHTTP_RESULT_UNAUTHORIZED; return;
        case 403: conn->result = GHTTP_RESULT_FORBIDDEN; return;
        case 404: case 410: conn->result = GHTTP_RESULT_FILE_NOT_FOUND; return;
        default: conn->result = GHTTP_RESULT_UPDATE_ERROR; return;
        }
    case 5: conn->result = GHTTP_RESULT_SERVER_ERROR; return;
    }
}

void func_0204c738(void *);
void ghiDoConnect(void *);
void ghiProcessConnected(void *);
void ghiSendRequest(void *);
void ghiDoPosting(void *);
void ghiDoWaiting(void *);
void ghiReceiveStatusLine(void *);
void func_0204d5c0(void *);
void ghiReceiveFile(void *);
/* Run one tick of an async operation/state machine: validate the handle, dispatch by its kind, then settle (signal completion and release the handle) unless it is still busy. */
s32 ghiPumpConnection(void *operation);

/* Initialise the ghttp library on first use: count the library's users under the
 * connection mutex and, for the first, run the platform init and set the throttle
 * parameters (pause between reads and receive chunk size). */
void ghttpInit(void);

/* Release a ghttp library user: when the last one goes away, tear the connection
 * list down, drop the server override and run the platform cleanup. */
void ghttpCleanup(void);

s32 ghttpGetEx(char *url, char *headers, void *buffer, s32 bufferSize, s32 post, s32 throttle, s32 blocking, s32 progressCallback, s32 completedCallback, s32 callbackParam);

/* Tick every live HTTP connection once: ghiForEachConnection runs
 * ghiPumpConnection on each connection slot that is in use. */
void ghiPumpConnections(void);

/* GameSpy ghttp ghPostGetAutoFree: nonzero when the request should free the post once it has been sent. */
s32 ghiPostGetAutoFree(GHIPost *post);

/* Free a POST source: release the vector holding its multipart parts, then the
 * source record itself. */
void ghiPostFree(GHIPost *post);

/* The Content-Type a POST request needs: multipart/form-data when its source
 * carries files, application/x-www-form-urlencoded otherwise, or the empty
 * string when the connection has no post source (which it must not). */
M2C_UNK *GetContentType(void *connection);

/* Byte length of a query-string POST body (a POST with no file parts): for every
 * string part its name, its value, two extra bytes per character the URL encoding
 * expands, and the '=', plus one '&' between consecutive parts. */
s32 ghiPostGetNoFilesContentLength(void *connection);

/* Byte length of the multipart/form-data body of a POST that contains files:
 * the closing boundary line plus, for every part, its fixed header bytes, its
 * field and file names, and the length of its value or file contents. */
s32 ghiPostGetHasFilesContentLength(void *obj);

/* Byte length of the POST body this connection will send: the multipart
 * form-data length when the post has file parts, otherwise the urlencoded length
 * of its query string. */
s32 ghiPostGetContentLength(void *connection);

