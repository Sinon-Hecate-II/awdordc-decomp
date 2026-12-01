/* Split from main_0204FED0.c; original range 0x020508DC–0x02050C24. */
#include "common.h"

typedef struct { s32 unk_0; s32 unk_4; } Unk02050838Pair;

/* Format an integer as decimal text and append it to a gpi connection's output
 * buffer as a field. */
void gpiAppendIntField(M2C_UNK connection, M2C_UNK buffer, s32 value);

s32 gpiSendOrBufferChar(M2C_UNK arg0,s32 arg1,s8 *arg2,M2C_UNK arg3,M2C_UNK *arg4,s32 *arg5,M2C_UNK *arg6);

/* Send one character to the peer's socket; when nothing is queued in the peer's
 * send buffer and the socket would block, append it to that buffer instead.
 * Returns a gpi error code (0 on success). */
s32 gpiSendOrBufferSingleChar(M2C_UNK connection, void *peer, s8 ch, M2C_UNK unused);

s32 gpiSendOrBufferStringLen(M2C_UNK connection, M2C_UNK peer, M2C_UNK string, s32 stringLen);

/* Send `string` to `peer` over `connection`, buffering the bytes the socket
 * cannot take yet; the string's length is measured here. */
void gpiSendString(M2C_UNK connection, M2C_UNK peer, M2C_UNK string);

/* Receive from the connection's socket into its gpi receive buffer: grow the
   buffer by 0x800 bytes when nearly full and keep reading until 0x20000 bytes
   have arrived, the peer closes, or a fatal socket error occurs; report the
   bytes read and whether the connection closed. */
s32 gpiReceiveData(M2C_UNK connection, s32 sock, void *inputBuffer, s32 *bytesRead, s32 *connClosed, M2C_UNK tag);

/* GameSpy gpi send: flush as much of the peer's queued send buffer as the socket
   accepts, then either compact the buffer or advance its position past the sent
   bytes, and record the new [pos, len) range.  *outBuffered is set when the
   socket would block.  Returns 0, or a socket error code. */
s32 gpiSendFromBuffer(s32 connection,s32 sock,void *buffer,s32 *outBuffered,s32 compact,s32 tag);

/* Read one complete gpi message out of a peer's receive buffer: locate the
 * "\msg\" end-of-header marker, parse the \m\ (message type) and \len\
 * (message length) fields, and return the message body and length, advancing
 * the buffer's read position. Returns 0 when no complete message is ready (and
 * sets *messageOut to NULL), or 3 for a malformed message. */
s32 gpiReadMessageFromPeer(M2C_UNK connection, GPIBuffer *buf, s8 **messageOut, s32 *messageType, s32 *messageLength);

/* Drop the bytes a peer's receive buffer has already read: compact the unread
 * remainder (len - pos) to the front of the storage, NUL-terminate it and reset
 * the read position.  The gpi connection argument is unused. */
s32 gpiConsumeReadBuffer(M2C_UNK gpi, GPIBuffer *buf);

/* Queues the connection's registered error callback with the result and the
 * fatal flag; a fatal error also latches the connection's fatal state.  Nothing
 * is queued when no error callback is registered. */
void gpiCallErrorCallback(void **connectionRef, s32 result, s32 fatal);

s32 gpiAddCallback(void *arg0,volatile Unk02050838Pair pair,s32 c,s32 arg4,u32 arg5);

void gpiCallCallback(void *connection, GPICallbackData *data) {
    void gpiFree(void *);
    M2C_UNK AssertFailed(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK gGpiAssertCallback, gGpiCallbackFileName, gGpiCallCallbackName, gGpiAssertArg;
    s32 code;

    /* Run a queued gpi callback, then release the typed data it was given. */
    if (!data->callback.callback) {
        AssertFailed(&gGpiAssertCallback, &gGpiCallbackFileName, &gGpiCallCallbackName, 0x6e);
    }
    if (!data->arg) {
        AssertFailed(&gGpiAssertArg, &gGpiCallbackFileName, &gGpiCallCallbackName, 0x6f);
    }
    data->callback.callback(connection, data->arg, data->callback.param);

    code = data->type;
    if (code == GPI_CALLBACK_PLAYER_INFO) {
        gpiFree(((GpiPlayerInfoData *)data->arg)->name);
        ((GpiPlayerInfoData *)data->arg)->name = 0;
    } else if (code == GPI_CALLBACK_INFO_LISTS) {
        s32 i;
        GpiInfoListsData *lists;
        lists = data->arg;
        for (i = 0; i < lists->count; i++) {
            gpiFree(lists->names[i]);
            lists->names[i] = 0;
            gpiFree(lists->values[i]);
            lists->values[i] = 0;
        }
        gpiFree(lists->names);
        lists->names = 0;
        gpiFree(lists->values);
        lists->values = 0;
    } else if (code == GPI_CALLBACK_INFO_RECORDS) {
        GpiInfoRecordsData *info = data->arg;
        gpiFree(info->records);
        info->records = 0;
    } else if (code == GPI_CALLBACK_OWNED_POINTER) {
        GpiOwnedPointerData *info = data->arg;
        if (info->pointer) {
            gpiFree(info->pointer);
            info->pointer = 0;
        }
    } else if (code == GPI_CALLBACK_RECORD_LIST) {
        GpiRecordListData *list = data->arg;
        if (list->records) {
            gpiFree(list->records);
            list->records = 0;
        }
    } else if (code == GPI_CALLBACK_STRING_LIST) {
        s32 i;
        GpiStringListData *list;
        list = data->arg;
        for (i = 0; i < list->count; i++) {
            gpiFree(list->strings[i]);
            list->strings[i] = 0;
        }
        gpiFree(list->strings);
        list->strings = 0;
    }

    gpiFree(data->arg);
    data->arg = 0;
    gpiFree(data);
}

/* Take queued gpi callbacks off the connection's queue and run them.  With an
 * operation id, only that operation's callbacks and the queued error callbacks
 * go, the rest stay queued in order; with 0, everything queued goes. */
s32 gpiRemoveCallbacks(void **connectionRef, s32 operationId) {
    void *conn;
    void *head;
    void *tail;
    void *prev;
    void *data;
    void *next;
    void *cur;

    conn = *connectionRef;

    if (operationId != 0) {
        head = M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD);
        tail = M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_TAIL);
        prev = (void *)0;
        M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD) = (void *)0;
        cur = head;
        M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_TAIL) = (void *)0;
        if (head != (void *)0) {
            do {
                next = M2C_FIELD(cur, void **, 0x14);
                if ((M2C_FIELD(cur, s32 *, 0x10) == operationId) ||
                    (M2C_FIELD(cur, s32 *, 0xC) == GPI_CALLBACK_ERROR)) {
                    if (prev != (void *)0) {
                        M2C_FIELD(prev, void **, 0x14) = next;
                    } else {
                        head = next;
                    }
                    if (tail == cur) {
                        tail = prev;
                    }
                    gpiCallCallback(connectionRef, cur);
                } else {
                    prev = cur;
                }
                cur = next;
            } while (next != (void *)0);
        }
        if (M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD) != (void *)0) {
            M2C_FIELD(M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_TAIL), void **, 0x14) = head;
        } else {
            M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD) = head;
        }
        M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_TAIL) = tail;
        return 0;
    }

    cur = M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD);
    if (cur != (void *)0) {
        do {
            head = (void *)0;
            M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD) = (void *)0;
            M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_TAIL) = (void *)0;
            if (cur != (void *)0) {
                do {
                    data = M2C_FIELD(cur, void **, 0x14);
                    gpiCallCallback(connectionRef, cur);
                    cur = data;
                } while (data != (void *)0);
            }
            cur = M2C_FIELD(conn, void **, GPI_CONN_CALLBACK_HEAD);
        } while (cur != (void *)0);
    }
    return 0;
}

/* Fill `dst` with `length` random characters from the base62 alphabet
 * ("A-Za-z0-9") and NUL-terminate it. */
void GenerateRandomString(s8 *dst, s32 length) {
    u32 Rand(void);
    extern s8 gBase62Alphabet[];
    s32 i = 0;
    for (; i < length; i++) dst[i] = gBase62Alphabet[Rand() % 62U];
    dst[i] = 0;
}

