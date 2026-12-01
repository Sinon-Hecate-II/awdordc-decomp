/* Split from main_02062770.c; original range 0x02062810–0x02062E30. */
#include "common.h"
#include "sb_serverlist.h"
extern s32 data_0210019c, sSbFileName;
extern u8 data_021000b4[16];
typedef struct { u8 lo, hi; } PairBytes;
static inline void copy633(void *dst, void *src) { *(PairBytes *)dst=*(PairBytes *)src; *((PairBytes *)dst+1)=*((PairBytes *)src+1); }
static inline void copy633h(void *dst, void *src) { *(PairBytes *)dst=*(PairBytes *)src; }

/* Set up the server list's GameSpy stream cipher for a session: mix the
 * challenge bytes with the list's key string into the 8-byte key at
 * SB_SLIST_CRYPT_KEY, then build the cipher state at SB_SLIST_CRYPT from it. */
void GsCryptSetKey(void *list,s8 *challenge,s32 length);

/* Length in bytes of a gpi record's header from its flags byte: the flags byte
 * and the server's 4-byte address, then the optional 4-byte id and value and the
 * two optional 2-byte ports.  The variable fields and keys its other flags name
 * start right after this header. */
s32 gpiGetRecordHeaderLength(u8 flags) {
    s32 length = GPI_RECORD_HEADER_BASE;

    if (flags & GPI_REC_FLAG_ID) length += 4;
    if (flags & GPI_REC_FLAG_VALUE) length += 4;
    if (flags & GPI_REC_FLAG_SKIP) length += 2;
    if (flags & GPI_REC_FLAG_PORT) length += 2;
    return length;
}

/* Check that the player record's key/value pairs fit and end with an empty key. */
s32 gpiCheckPlayerKeyValueList(void *data, s32 remaining) {
    s8 *field = data;
    s32 BoundedStringLength(s8 *, s32);

    while (remaining > 0 && *field) {
        s32 fieldBytes = BoundedStringLength(field, remaining);
        if (fieldBytes < 0) {
            return 0;
        }
        remaining -= fieldBytes;
        field += fieldBytes;
        fieldBytes = BoundedStringLength(field, remaining);
        if (fieldBytes < 0) {
            return 0;
        }
        field += fieldBytes;
        remaining -= fieldBytes;
    }
    if (remaining == 0) {
        return 0;
    }
    return *field == 0;
}

/* Walks a list of opcodes, advancing data/n as commands require; returns 1 on success. */
s32 func_020628c0(M2C_UNK context, void *data, s32 n) {
 s32 Vector_GetCount(s32); void *Vector_GetItem(s32,s32); s32 BoundedStringLength(s8*,s32); void AssertFailed(void*,void*,void*,s32);
 s32 count, i, k; u8 *p = data;
 count = Vector_GetCount(M2C_FIELD(context, s32 *, 8));
 for (i = 0; i < count; i++) {
 switch (M2C_FIELD(Vector_GetItem(M2C_FIELD(context, s32 *, 8), i), s32 *, 4)) {
 case 1: p++; n--; break;
 case 2: p += 2; n -= 2; break;
 case 0:
 if (n < 1) return 0;
 k = *p++; n--;
 if (k == 255) {
 k = BoundedStringLength((s8 *) p, n);
 if (k == -1) return 0;
 p += k; n -= k;
 }
 break;
 default: AssertFailed(&data_0210019c, &sSbFileName, data_021000b4, 0x317); return 0;
 }
 if (n < 0) return 0;
 }
 return 1;
}

/* Read the address and port of the server a browser record describes: the 4-byte
 * big-endian address at +1 and, when the record carries its own port (bit 4), the
 * 2-byte port at +5, otherwise the list's default port. */
void gpiReadServerAddress(M2C_UNK list,u8 *record,s32 length,s32 *address,u16 *port) {
u8 flags;
if(length<5)return;
flags=record[0];
*(PairBytes *)address=*(PairBytes *)(record+1);
*((PairBytes *)address+1)=*(PairBytes *)(record+3);
if(flags&GPI_REC_FLAG_SKIP){
if(length-5<2)return;
*(PairBytes *)port=*(PairBytes *)(record+5);
}else *port=M2C_FIELD(list,u16 *,SB_SLIST_DEFAULT_PORT);
}

/* Decodes one gpi player record: stores the flags, the optional id/port/value fields
 * and then the typed field list and raw key/value list into the player. Returns the
 * number of bytes consumed. */
s32 gpiProcessPlayerRecord(M2C_UNK ctx,s32 player,u8 *data,s32 size,s32 readLength) {
void gpiPlayerSetFlags(s32,s32);void gpiPlayerSetAddress(s32,s32,u16);void gpiPlayerSetValue(s32,s32);s32 Vector_GetCount(s32);void *Vector_GetItem(s32,s32);void gpiPlayerSetInt(s32,s32,s32);void gpiPlayerSetString(s32,s32,void *);s32 StringLength(void *);u8 gpiPlayerGetState(s32);void gpiPlayerSetState(s32,u8);
s32 id;u16 rawPort,port; s32 totalSize=size; s32 flags=*data;s32 count,index,length; s32 *field;u8 *key;
data+=5;gpiPlayerSetFlags(player,flags);size-=5;
if(flags&GPI_REC_FLAG_SKIP){data+=2;size-=2;}
if(flags&GPI_REC_FLAG_ID){{PairBytes *dst=(PairBytes *)&id; *dst=*(PairBytes *)data;dst[1]=((PairBytes *)data)[1];}data+=4;size-=4;}else id=0;
if(flags&GPI_REC_FLAG_PORT){{u8 *dst=(u8 *)&port;u8 x=((volatile u8 *)data)[0],y=((volatile u8 *)data)[1];*dst++=x;*dst=y;}data+=2;size-=2;}else port=M2C_FIELD(ctx,u16 *,0x4a8);
gpiPlayerSetAddress(player,id,port);
if(flags&GPI_REC_FLAG_VALUE){{PairBytes *dst=(PairBytes *)&id; *dst=*(PairBytes *)data;dst[1]=((PairBytes *)data)[1];}data+=4;size-=4;gpiPlayerSetValue(player,id);}
if(flags&GPI_REC_FLAG_FIELDS){
count=Vector_GetCount(M2C_FIELD(ctx,s32 *,8));
for(index=0;index<count;index++){
field=Vector_GetItem(M2C_FIELD(ctx,s32 *,8),index);
switch(field[1]){
case GPI_FIELD_BYTE:gpiPlayerSetInt(player,field[0],*data++);size--;break;
case GPI_FIELD_PORT:{u8 *dst=(u8 *)&rawPort;u8 x=((volatile u8 *)data)[0],y=((volatile u8 *)data)[1];*dst++=x;*dst=y;}gpiPlayerSetInt(player,field[0],(u16)(((rawPort>>8)&255)|((rawPort<<8)&0xff00)));data+=2;size-=2;break;
case GPI_FIELD_STRING:
if(readLength){length=*data++;size--;}else length=255;
if(length==255){gpiPlayerSetString(player,field[0],data);length=StringLength(data)+1;data+=length;size-=length;}else gpiPlayerSetString(player,field[0],M2C_FIELD((u8 *)ctx+length*4,void **,0x84));
break;
}
}
gpiPlayerSetState(player,gpiPlayerGetState(player)|GPI_PLAYER_STATE_FIELDS);
}
if(flags&GPI_REC_FLAG_KEYS){
while(*(s8 *)data && size>0){key=data;length=StringLength(data)+1;data+=length;size-=length;gpiPlayerSetString(player,(s32)key,data);length=StringLength(data)+1;data+=length;size-=length;}
size--;gpiPlayerSetState(player,gpiPlayerGetState(player)|GPI_PLAYER_STATE_KEYS);
}
return totalSize-size;
}

/* Validates an encoded data block and, if valid, decodes it. */
s32 func_02062cf8(M2C_UNK context, u8 *data, s32 size) {
    s32 SBServerNew(M2C_UNK, s32, u16);
    s32 func_02061168();
    M2C_UNK SBServerListAddServer(M2C_UNK, s32);
    s32 gpiGetRecordHeaderLength(u8);
    s32 gpiCheckPlayerKeyValueList(void *, s32);
    s32 func_020628c0(M2C_UNK, void *, s32);

    s32 gpiProcessPlayerRecord(M2C_UNK, s32, u8 *, s32, s32);
    s32 ByteCompareN(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_021001a0;
    s32 sp8;
    u16 sp4;
    s32 headerLen;
    s32 result;
    s32 handle;
    u8 flags;

    if (size < 1) {
        return 0;
    }
    flags = *data;
    headerLen = gpiGetRecordHeaderLength(flags);
    if (size < headerLen) {
        return 0;
    }
    if ((flags & 0x40) && (func_020628c0(context, data + headerLen, size - headerLen) == 0)) {
        return 0;
    }
    if ((flags & 0x80) && (gpiCheckPlayerKeyValueList(data + headerLen, size - headerLen) == 0)) {
        return 0;
    }
    if (ByteCompareN(data + 1, &data_021001a0, 4) == 0) {
        return -1;
    }
    gpiReadServerAddress(context, data, size, &sp8, &sp4);
    handle = SBServerNew(context, sp8, sp4);
    if (func_02061168() != 0) {
        return -2;
    }
    result = gpiProcessPlayerRecord(context, handle, data, size, 1);
    SBServerListAddServer(context, handle);
    return result;
}

/* Record the error message the master reported for the list (SB_SLIST_ERROR,
 * NULL while there is none). */
void SBServerListSetError(void *list, char *error) {
    M2C_FIELD(list, char **, SB_SLIST_ERROR) = error;
}

s32 SBServerListProcessConnectReply(void *a);

/* Decode the key-list message of a server-browser reply: a count byte, then one
 * type byte and a NUL-terminated key name per key.  The names are interned and
 * stored as the list's key schema (SB_SLIST_KEY_LIST), which the records that
 * follow are decoded with.  Returns 0, or 4 on a short reply and 5 when the
 * schema cannot be allocated. */
s32 SBServerListParseKeyList(void *list, u8 *data, s32 size);

/* Handle an incoming GameSpy GPI record-list message (response type 6): reads a
 * count and a flag, then for each record reads a key string, its fixed
 * id/port/value field block and a trailing string, and dispatches it through the
 * connection's record callback (at +0x490).  When the flag is set one final empty
 * record is delivered. */
s32 GpiHandleRecordList(void *gpi, u8 *data, s32 size);

/* Handle an incoming GPI server-info reply (message type 5): find the server it
   refers to by address and port, read the 32-bit value and the list of
   NUL-terminated strings that follow, then hand them to the server-info callback
   (at +0x48c).  Returns 4 on a malformed message, 0 otherwise. */
s32 GpiHandleServerInfoResponse(void *gpi, u8 *data, s32 size);

#pragma scheduling off
s32 func_02063678(M2C_UNK arg0, u8 *arg1, s32 arg2);
#pragma scheduling reset
