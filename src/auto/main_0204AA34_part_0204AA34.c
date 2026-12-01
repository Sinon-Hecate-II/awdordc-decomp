/* Split from main_0204AA34.c; original range 0x0204AA34–0x0204B154. */
#include "common.h"
#include "ghttp.h"

/* Find a free connection slot, growing the connection table by four slots when all
 * are in use; return the slot index, or -1 if growing the table fails. */
s32 ghiFindFreeConnection(void) {
    extern M2C_UNK gGhiConnectionList, ghiAssertNumConnectionsEqLen, ghiAssertFile, ghiAssertFuncFindFreeSlot;
    s32 slot, newLength, oldLength;
    void *slotPtr;

    for (slot = 0; slot < M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH); slot++) {
        if (M2C_FIELD(M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[slot], s32 *, 0) == 0) return slot;
    }
    if (M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_NUM_CONNECTIONS) != M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH))
        AssertFailed(&ghiAssertNumConnectionsEqLen, &ghiAssertFile, &ghiAssertFuncFindFreeSlot, 0x33);
    oldLength = M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH);
    newLength = oldLength + GHI_CONNECTION_GROW_STEP;
    slotPtr = gpiRealloc(M2C_FIELD(&gGhiConnectionList, void **, GHI_LIST_CONNECTIONS), newLength * 4);
    if (slotPtr == NULL) return -1;
    M2C_FIELD(&gGhiConnectionList, void **, GHI_LIST_CONNECTIONS) = slotPtr;
    for (slot = oldLength; slot < newLength; slot++) {
        M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[slot] = gpiMalloc(GHI_CONNECTION_SIZE);
        slotPtr = M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[slot];
        if (slotPtr == NULL) {
            for (--slot; slot >= oldLength; --slot) gpiFree(M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[slot]);
            return -1;
        }
        M2C_FIELD(slotPtr, s32 *, 0) = 0;
    }
    M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH) = newLength;
    return oldLength;
}

#pragma push
#pragma opt_propagation off
/* Take a free connection slot (growing the table if needed), clear it, give it
   the next id and initialise its three HTTP buffers. */
GHIConnection *ghiNewConnection(void) {
    extern M2C_UNK gGhiConnectionList;
    M2C_UNK ghiLockMutex();
    M2C_UNK ghiUnlockMutex();
    s32 ghiInitBuffer(void *, void *, s32, s32);
    s32 ghiFreeConnection(void *);
    s32 i, ok;
    GHIConnection *conn;

    ghiLockMutex();
    i = ghiFindFreeConnection();
    if (i == -1) {
        ghiUnlockMutex();
        return NULL;
    }
    conn = M2C_FIELD(&gGhiConnectionList, GHIConnection ***, 4)[i];
    MemSet(conn, 0, 0x184);
    M2C_FIELD(conn, volatile s32 *, 0) = 1;
    M2C_FIELD(conn, volatile s32 *, 4) = i;
    {
        s32 old = M2C_FIELD(&gGhiConnectionList, s32 *, 8);
        M2C_FIELD(&gGhiConnectionList, s32 *, 8) = old + 1;
        conn->id = old;
    }
    M2C_FIELD(conn, s32 *, 12) = 0;
    conn->state = 0;
    conn->url = 0;
    conn->host = 0;
    conn->addr = 0;
    conn->port = 0;
    conn->path = 0;
    conn->headers = 0;
    M2C_FIELD(conn, s32 *, 0x2c) = 0;
    M2C_FIELD(conn, s32 *, 0x30) = 0;
    M2C_FIELD(conn, s32 *, 0x34) = 0;
    conn->result = 0;
    M2C_FIELD(conn, s32 *, 0x3c) = 0;
    M2C_FIELD(conn, s32 *, 0x40) = 0;
    M2C_FIELD(conn, s32 *, 0x44) = 0;
    conn->socket = -1;
    conn->lastSocketError = 0;
    M2C_FIELD(conn, s32 *, 0xe0) = 0;
    M2C_FIELD(conn, s32 *, 0xe4) = 0;
    M2C_FIELD(conn, s32 *, 0xe8) = 0;
    M2C_FIELD(conn, s32 *, 0xec) = 0;
    M2C_FIELD(conn, s32 *, 0xf0) = 0;
    M2C_FIELD(conn, s32 *, 0xf4) = 0;
    M2C_FIELD(conn, s32 *, 0xf8) = 0;
    conn->completed = 0;
    conn->bytesReceived = 0;
    conn->contentLength = -1;
    conn->redirectURL = 0;
    M2C_FIELD(conn, s32 *, 0x10c) = 0;
    conn->chunked = 0;
    M2C_FIELD(conn, s32 *, 0x12c) = 0;
    conn->throttle = 0;
    M2C_FIELD(conn, s32 *, 0x138) = 0;
    conn->postData = 0;
    conn->timeout = 500;
    conn->portOverride = 80;
    conn->serverOverride = 0;
    M2C_FIELD(conn, s32 *, 0x164) = 0;
    ok = ghiInitBuffer(conn, (u8 *) conn + 0x50, 0x800, 0x1000);
    if (ok) ok = ghiInitBuffer(conn, (u8 *) conn + 0x74, 0x800, 0x800);
    if (ok) ok = ghiInitBuffer(conn, (u8 *) conn + 0x98, 0x800, 0x400);
    if (!ok) {
        ((void (*)(void *)) &ghiFreeConnection)(conn);
        ghiUnlockMutex();
        return NULL;
    }
    {
        s32 old = M2C_FIELD(&gGhiConnectionList, s32 *, 0);
        M2C_FIELD(&gGhiConnectionList, s32 *, 0) = old + 1;
    }
    ghiUnlockMutex();
    return conn;
}
#pragma pop
/* Release a connection slot: free the strings, buffers and socket it owns,
   run the encryptor cleanup and mark the slot free again. */
s32 ghiFreeConnection(void *connection) {
    extern M2C_UNK ghiAssertConnection, ghiAssertFile, ghiAssertFuncFreeConnection, ghiAssertConnectionRequestNonNegative, gGhiConnectionList, ghiAssertConnectionRequestInLength, ghiAssertConnectionInUse;
    M2C_UNK ghiLockMutex(); M2C_UNK ghiUnlockMutex();
    M2C_UNK ghiSocketShutdown(s32, M2C_UNK); M2C_UNK ghiCloseSocket(s32);
    void ghiFreeBuffer(void *); void ghiPostCleanup(void *);
          s32 ghiPostGetAutoFree(); void ghiPostFree();
    GHIConnection *conn = (GHIConnection *)connection;

    if (!connection) AssertFailed(&ghiAssertConnection, &ghiAssertFile, &ghiAssertFuncFreeConnection, 0xb3);
    if (conn->request < 0) AssertFailed(&ghiAssertConnectionRequestNonNegative, &ghiAssertFile, &ghiAssertFuncFreeConnection, 0xb4);
    if (conn->request >= ((GHIConnectionList *)&gGhiConnectionList)->length) AssertFailed(&ghiAssertConnectionRequestInLength, &ghiAssertFile, &ghiAssertFuncFreeConnection, 0xb5);
    if (!conn->inUse) AssertFailed(&ghiAssertConnectionInUse, &ghiAssertFile, &ghiAssertFuncFreeConnection, 0xb6);
    if (!connection) return 0;
    if (!conn->inUse) return 0;
    if (conn->request < 0) return 0;
    if (conn->request >= ((GHIConnectionList *)&gGhiConnectionList)->length) return 0;
    ghiLockMutex();
    gpiFree(conn->url);
    gpiFree(conn->host);
    gpiFree(conn->path);
    gpiFree(conn->headers);
    gpiFree(conn->redirectURL);
    gpiFree(conn->serverOverride);
    if (conn->socket != -1) {
        ghiSocketShutdown(conn->socket, 2);
        ghiCloseSocket(conn->socket);
    }
    ghiFreeBuffer(&conn->buffer);
    ghiFreeBuffer(&conn->readBuffer);
    ghiFreeBuffer(&conn->decryptBuffer);
    ghiFreeBuffer(&conn->bodyBuffer);
    if (conn->postItems) ghiPostCleanup(conn);
    if (conn->postData && ghiPostGetAutoFree(conn->postData)) {
        ghiPostFree(conn->postData);
        conn->postData = 0;
    }
    if (conn->encryptor) {
        if (conn->encryptorCleanup) conn->encryptorCleanup(conn, conn->encryptorState);
        conn->encryptor = 0;
    }
    {s32 *counts = &gGhiConnectionList; M2C_FIELD(conn, s32 *, 0) = 0; (*counts)--;}
    ghiUnlockMutex();
    return 1;
}

/* GameSpy ghttp (ghttpConnection.c): returns the connection holding the given
 * request index, or NULL when the index is out of range or the slot is free.
 * Asserts the index bounds, then re-checks them under the connection-list mutex. */
void *ghiRequestToConnection(s32 request) {
    extern M2C_UNK ghiAssertRequestNonNegative, ghiAssertFile, ghiAssertFuncRequestToConnection, ghiAssertRequestWithinLen, gGhiConnectionList;
    M2C_UNK ghiLockMutex();
    M2C_UNK ghiUnlockMutex();
    void *conn;

    if (request < 0) AssertFailed(&ghiAssertRequestNonNegative, &ghiAssertFile, &ghiAssertFuncRequestToConnection, 0x101);
    if (request >= M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH)) AssertFailed(&ghiAssertRequestWithinLen, &ghiAssertFile, &ghiAssertFuncRequestToConnection, 0x102);
    ghiLockMutex();
    if (request < 0 || request >= M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH)) {
        ghiUnlockMutex();
        return NULL;
    }
    conn = M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[request];
    if (M2C_FIELD(conn, s32 *, 0) == 0) conn = NULL;
    ghiUnlockMutex();
    return conn;
}

/* Run callback(conn) for every connection slot currently in use, holding the
 * connection-list mutex; does nothing until the first connection is created. */
void ghiForEachConnection(M2C_UNK *callback) {
    extern M2C_UNK gGhiConnectionList;
    M2C_UNK ghiLockMutex();
    M2C_UNK ghiUnlockMutex();
    s32 i;
    GHIConnection *conn;

    if (((GHIConnectionList *) &gGhiConnectionList)->numConnections <= 0) return;
    ghiLockMutex();
    for (i = 0; i < ((GHIConnectionList *) &gGhiConnectionList)->length; i++) {
        conn = ((GHIConnectionList *) &gGhiConnectionList)->connections[i];
        if (conn->inUse != 0) ((void (*)(GHIConnection *))callback)(conn);
    }
    ghiUnlockMutex();
}

/* Reset and release an object's resources and counters, logging if null/empty. */
void func_0204afd8(void *obj) {
    M2C_UNK ghiCloseSocket(s32);
    M2C_UNK ghiSocketShutdown(s32, M2C_UNK);
    M2C_UNK ghiResetBuffer(void *);
    extern M2C_UNK ghiAssertFuncRedirectConnection;
    extern M2C_UNK ghiAssertFile;
    extern M2C_UNK ghiAssertConnection;
    extern M2C_UNK ghiAssertConnectionRedirectURL;
    if (obj == NULL) {
        AssertFailed(&ghiAssertConnection, &ghiAssertFile, &ghiAssertFuncRedirectConnection, 0x132);
    }
    if (M2C_FIELD(obj, s32 *, 0x108) == 0) {
        AssertFailed(&ghiAssertConnectionRedirectURL, &ghiAssertFile, &ghiAssertFuncRedirectConnection, 0x133);
    }
    M2C_FIELD(obj, s32 *, 0x10) = 0;
    gpiFree(M2C_FIELD(obj, s32 *, 0x14));
    M2C_FIELD(obj, s32 *, 0x14) = (s32) M2C_FIELD(obj, s32 *, 0x108);
    M2C_FIELD(obj, s32 *, 0x108) = 0;
    gpiFree(M2C_FIELD(obj, s32 *, 0x18));
    M2C_FIELD(obj, s32 *, 0x18) = 0;
    M2C_FIELD(obj, s32 *, 0x1C) = 0;
    M2C_FIELD(obj, s16 *, 0x20) = 0;
    gpiFree(M2C_FIELD(obj, s32 *, 0x24));
    M2C_FIELD(obj, s32 *, 0x24) = 0;
    ghiSocketShutdown(M2C_FIELD(obj, s32 *, 0x48), 2);
    ghiCloseSocket(M2C_FIELD(obj, s32 *, 0x48));
    M2C_FIELD(obj, s32 *, 0x48) = -1;
    ghiResetBuffer(obj + 0x50);
    ghiResetBuffer(obj + 0x74);
    ghiResetBuffer(obj + 0x98);
    M2C_FIELD(obj, s32 *, 0xE4) = 0;
    M2C_FIELD(obj, s32 *, 0xE8) = 0;
    M2C_FIELD(obj, s32 *, 0xEC) = 0;
    M2C_FIELD(obj, s32 *, 0xF0) = 0;
    M2C_FIELD(obj, s32 *, 0xF4) = 0;
    M2C_FIELD(obj, s32 *, 0xF8) = 0;
    M2C_FIELD(obj, s32 *, 0x130) = 0;
    M2C_FIELD(obj, s32 *, 0x10C) = (s32) (M2C_FIELD(obj, s32 *, 0x10C) + 1);
}

/* GameSpy ghttp shutdown: release every connection still in use, then free the
 * connection table and reset its counters. */
void ghiCleanupConnections(void) {
    extern M2C_UNK gGhiConnectionList;
    s32 ghiFreeConnection(void *);
    void ghiForEachConnection(M2C_UNK *);
    s32 slot;

    if (M2C_FIELD(&gGhiConnectionList, void **, GHI_LIST_CONNECTIONS) == NULL) return;
    ghiForEachConnection((M2C_UNK *) ghiFreeConnection);
    for (slot = 0; slot < M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH); slot++)
        gpiFree(M2C_FIELD(&gGhiConnectionList, void ***, GHI_LIST_CONNECTIONS)[slot]);
    gpiFree(M2C_FIELD(&gGhiConnectionList, void **, GHI_LIST_CONNECTIONS));
    M2C_FIELD(&gGhiConnectionList, void **, GHI_LIST_CONNECTIONS) = NULL;
    M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_LENGTH) = 0;
    M2C_FIELD(&gGhiConnectionList, s32 *, GHI_LIST_NUM_CONNECTIONS) = 0;
}

/* Map a finished request's HTTP status code to a GHTTPResult: 1xx-3xx are not
 * errors, 4xx pick a specific result (the generic update error when unhandled)
 * and 5xx is a server error. */
void ghiSetResultFromStatusCode(GHIConnection *conn);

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

