/* Split from main_0204EEE8.c; original range 0x0204F89C–0x0204FED0. */
#include "common.h"

typedef struct { s32 function; s32 parameter; } GpiCallbackPair;
static inline u32 gpiParseAddress(char *buffer, void *key, char *small) {
 s32 gpiValueForKey(void *,void *,void *,s32);
 s32 ParseInt(void *);
 u32 a,b,c,d;
 if(!gpiValueForKey(buffer,key,small,16))return 0;
 a=ParseInt(small);b=ParseInt(small);
 c=ParseInt(small);d=ParseInt(small);
 return ((c>>24)&255)|((d>>8)&0xff00)|((b<<8)&0xff0000)|((a<<24)&0xff000000);
}

#pragma opt_instruction_scheduling off
s32 gpiHandleBuddyMessage(void *arg0, void *arg1);
#pragma opt_instruction_scheduling reset
/* Queue a buddy message for server delivery with session key and recipient fields. */
s32 gpiSendMessageToServer(void **gpi, s32 playerId, s32 messageType, void *message) {
    void gpiAppendStringField(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK gpiKeyBm;
    extern M2C_UNK gpiKeySessionKey;
    extern M2C_UNK gpiKeyTarget;
    extern M2C_UNK gpiKeyMsg;
    extern M2C_UNK gpiKeyFinal;
    u8 messageCopy[GPI_MESSAGE_STACK_SIZE];
    void *connection;
    connection = *gpi;
    StringCopyN(messageCopy, message, GPI_MESSAGE_COPY_SIZE);
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, &gpiKeyBm);
    gpiAppendIntField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, messageType);
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, &gpiKeySessionKey);
    gpiAppendIntField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, M2C_FIELD(connection, s32 *, GPI_CONN_SESSION_KEY));
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, &gpiKeyTarget);
    gpiAppendIntField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, playerId);
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, &gpiKeyMsg);
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, (s32)messageCopy);
    gpiAppendStringField(gpi, connection + GPI_CONN_OUTPUT_BUFFER, &gpiKeyFinal);
    return 0;
}

/* Queues an outgoing gpi message for a player: a peer that is already connected
 * takes it directly, otherwise the player's buddy record is used to create a
 * peer and start its challenge or connect, and when there is no usable record
 * the message goes to the server instead. */
s32 gpiSendMessageToPlayer(void **gpi,s32 playerId,s32 messageType,void *message) {
s32 gpiFindConnectedPeer(void **,s32);
s32 gpiFindBuddyStatus(void **,s32,void **);
s32 gpiCreatePeer(void **,s32,s32);
s32 gpiStartPeerChallenge(void **,s32);
s32 gpiPeerBeginConnect(void **,s32);
s32 gpiPeerAddMessage(void **,s32,s32,void *);
void *buddy; s32 peer,r;
peer=gpiFindConnectedPeer(gpi,playerId);
if(!peer) {
if(!gpiFindBuddyStatus(gpi,playerId,&buddy) || !M2C_FIELD(buddy,void **,8) || !M2C_FIELD(M2C_FIELD(buddy,void **,8),s32 *,0x14)) return gpiSendMessageToServer(gpi,playerId,messageType,message);
peer=gpiCreatePeer(gpi,playerId,1);
if(!peer) return 1;
if(!M2C_FIELD(buddy,s32 *,0x18)) {r=gpiStartPeerChallenge(gpi,peer);if(r)return r;}
else {r=gpiPeerBeginConnect(gpi,peer);if(r)return r;}
}
r=gpiPeerAddMessage(gpi,peer,messageType,message);if(!r)return 0;return r;
}

/* Sends the \authadd\ message that adds the profile `profileId` to the buddy
 * list, then releases the temporary profile record: its use count is decremented
 * and, once it reaches zero, its signature string and the record are freed. */
s32 gpiAuthAddProfile(void **connection, M2C_UNK profileId) {
    M2C_UNK gpiFree(s32);
    s32 gpiAppendAuthAddCommand(void **, void *);
    s32 gpiFindBuddyStatus(void **, M2C_UNK, void **);
    M2C_UNK gpiFreeBuddyList(void **, void *);
    s32 gpiPeerConnectionDone(void *);
    M2C_UNK gpiSetErrorString(void **, M2C_UNK *);
    extern M2C_UNK gGpiMsgInvalidProfile;
    void *profile;
    s32 result;
    void *gpi;

    gpi = *connection;
    if (gpiFindBuddyStatus(connection, profileId, &profile) == 0) {
        gpiSetErrorString(connection, &gGpiMsgInvalidProfile);
        return 2;
    }
    if (M2C_FIELD(profile, s32 *, 0x10) == 0) {
        gpiSetErrorString(connection, &gGpiMsgInvalidProfile);
        return 2;
    }
    result = gpiAppendAuthAddCommand(connection,profile);
    if (result != 0) {
        return result;
    }
    M2C_FIELD(profile, s32 *, 0x14) = (s32) (M2C_FIELD(profile, s32 *, 0x14) - 1);
    if ((M2C_FIELD(gpi, s32 *, 0x100) == 0) && ((s32) M2C_FIELD(profile, s32 *, 0x14) <= 0)) {
        gpiFree(M2C_FIELD(profile, s32 *, 0x10));
        M2C_FIELD(profile, s32 *, 0x10) = 0;
        if (gpiPeerConnectionDone(profile) != 0) {
            gpiFreeBuddyList(connection, profile);
        }
    }
    return 0;
}

/* Buddy-table walk callback after buddy `removedIndex` was removed: shift every
 * buddy listed after it down one place so the list indices stay contiguous. */
s32 gpiDecrementBuddyIndex(void *connection, void *buddy, s32 removedIndex) {
    GpiBuddyStatusDetails *details = M2C_FIELD(buddy, GpiBuddyStatusDetails **, GPI_BUDDY_DETAILS);
    if (details) {
        s32 index = details->index;
        if (index > removedIndex) details->index = index - 1;
    }
    return 1;
}

/* Removes operation `opId` from the session: appends the removal fields to the
   outgoing message, frees the operation's shared buffers, unlinks it from the
   callback table and decrements the session's operation counter. */
s32 gpiAuthDeleteProfile(void **connection,s32 opId) {
void gpiAppendStringField(M2C_UNK,M2C_UNK,M2C_UNK);
s32 gpiDecrementBuddyIndex(void *,void *,s32);
s32 gpiFindBuddyStatus(void **,s32,void **);
s32 gpiPeerConnectionDone(void *);
M2C_UNK gpiFreeBuddyList(void **,void *);
M2C_UNK gpiSetErrorString(void **,M2C_UNK *);
M2C_UNK gpiFree(s32);
void AssertFailed(void *,void *,void *,s32);
extern M2C_UNK gGpiMsgInvalidProfile,data_020fde74,gpiKeySessionKey,data_020fde80,gpiKeyFinal,data_020fde90,data_020fde9c,data_020fdd84,data_020fdea8;
void *session=*connection,*op; s32 refCount;
if(!gpiFindBuddyStatus(connection,opId,&op)){gpiSetErrorString(connection,&gGpiMsgInvalidProfile);return 2;}
gpiAppendStringField(connection,session+0x1f4,&data_020fde74);
gpiAppendStringField(connection,session+0x1f4,&gpiKeySessionKey);
gpiAppendIntField(connection,session+0x1f4,M2C_FIELD(session,s32 *,0x198));
gpiAppendStringField(connection,session+0x1f4,&data_020fde80);
gpiAppendIntField(connection,session+0x1f4,M2C_FIELD(op,s32 *,0));
gpiAppendStringField(connection,session+0x1f4,&gpiKeyFinal);
if(M2C_FIELD(op,void **,8)){
refCount=M2C_FIELD(M2C_FIELD(op,void **,8),s32 *,0);
if(refCount<0)AssertFailed(&data_020fde90,&data_020fde9c,&data_020fdd84,0x1fd);
gpiFree(M2C_FIELD(M2C_FIELD(op,void **,8),s32 *,8));
M2C_FIELD(M2C_FIELD(op,void **,8),s32 *,8)=0;
gpiFree(M2C_FIELD(M2C_FIELD(op,void **,8),s32 *,12));
M2C_FIELD(M2C_FIELD(op,void **,8),s32 *,12)=0;
gpiFree(M2C_FIELD(op,s32 *,8));M2C_FIELD(op,s32 *,8)=0;
if(gpiPeerConnectionDone(op))gpiFreeBuddyList(connection,op);
if(--M2C_FIELD(session,s32 *,0x430)<0)AssertFailed(&data_020fdea8,&data_020fde9c,&data_020fdd84,0x204);
gpiWalkBuddyTable(connection,gpiDecrementBuddyIndex,refCount);
}
return 0;
}

/* Appends one character to a gpi text buffer, growing its storage by
 * GPI_BUFFER_GROWTH bytes when it is full; sets the session's error and returns
 * 1 when that reallocation fails. */
s32 gpiAppendChar(void **gpi, GPIBuffer *buffer, s32 c) {
    extern char sAssertOutputBufferNotNull[], gGpiBufferFileName[], data_020fdf0c[];
    extern M2C_UNK gGpiRecvOutOfMemory;
    void AssertFailed(void *, void *, void *, s32);
    void *gpiRealloc(void *, s32);
    M2C_UNK gpiSetErrorString(void **, M2C_UNK *);
    s32 len, capacity;
    u8 *data;

    if (!buffer) AssertFailed(sAssertOutputBufferNotNull, gGpiBufferFileName, data_020fdf0c, 0x25);
    len = buffer->len;
    data = buffer->data;
    capacity = buffer->size;
    if (capacity == len) {
        capacity += GPI_BUFFER_GROWTH;
        data = gpiRealloc(data, capacity + 1);
        if (!data) {
            gpiSetErrorString(gpi, &gGpiRecvOutOfMemory);
            return 1;
        }
    }
    data[len] = c;
    data[len + 1] = 0;
    buffer->len++;
    buffer->size = capacity;
    buffer->data = data;
    return 0;
}

/* Append stringLen bytes, growing the buffer as needed and retaining a trailing NUL. */
s32 gpiAppendStringToBufferLen(void **connection, void *outputBuffer, void *string, s32 stringLen) {
    extern char sAssertGpiStringNotNull[], gGpiBufferFileName[], sGpiAppendStringToBufferLenName[];
    extern char sAssertGpiStringLengthNonnegative[], sAssertOutputBufferNotNull[];
    extern M2C_UNK gGpiRecvOutOfMemory;
    void AssertFailed(void *, void *, void *, s32);
    void *gpiRealloc(void *, s32);
    M2C_UNK gpiSetErrorString(void **, M2C_UNK *);
    s32 length, capacity;
    u8 *data;

    if (!string)
        AssertFailed(sAssertGpiStringNotNull, gGpiBufferFileName, sGpiAppendStringToBufferLenName, 0x51);
    if (stringLen < 0)
        AssertFailed(sAssertGpiStringLengthNonnegative, gGpiBufferFileName, sGpiAppendStringToBufferLenName, 0x52);
    if (!outputBuffer)
        AssertFailed(sAssertOutputBufferNotNull, gGpiBufferFileName, sGpiAppendStringToBufferLenName, 0x53);
    if (!string) return 0;
    length = ((GPIBuffer *)outputBuffer)->len;
    capacity = ((GPIBuffer *)outputBuffer)->size;
    data = ((GPIBuffer *)outputBuffer)->data;
    if (capacity - length < stringLen) {
        capacity += stringLen < GPI_BUFFER_GROWTH ? GPI_BUFFER_GROWTH : stringLen;
        data = gpiRealloc(data, capacity + 1);
        if (!data) {
            gpiSetErrorString(connection, &gGpiRecvOutOfMemory);
            return 1;
        }
    }
    MemCopy(data + length, string, stringLen);
    data[length + stringLen] = 0;
    ((GPIBuffer *)outputBuffer)->len += stringLen;
    ((GPIBuffer *)outputBuffer)->size = capacity;
    ((GPIBuffer *)outputBuffer)->data = data;
    return 0;
}

/* Append the NUL-terminated `string` as a field to a gpi connection's output
 * buffer; its length is taken from the string itself.  The gpi layer declares
 * these as raw words (M2C_UNK), so the parameters stay untyped here. */
void gpiAppendStringField(M2C_UNK connection, M2C_UNK outputBuffer, M2C_UNK string) {
    s32 gpiAppendStringToBufferLen(void **, void *, void *, s32);
    s32 StringLength(M2C_UNK);
    gpiAppendStringToBufferLen(connection, outputBuffer, string, StringLength(string));
}
