/* Split from main_02062770.c; original range 0x0206325C–0x02063678. */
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
s32 gpiGetRecordHeaderLength(u8 flags);

/* Check that the player record's key/value pairs fit and end with an empty key. */
s32 gpiCheckPlayerKeyValueList(void *data, s32 remaining);

/* Walks a list of opcodes, advancing data/n as commands require; returns 1 on success. */
s32 func_020628c0(M2C_UNK context, void *data, s32 n);

/* Read the address and port of the server a browser record describes: the 4-byte
 * big-endian address at +1 and, when the record carries its own port (bit 4), the
 * 2-byte port at +5, otherwise the list's default port. */
void gpiReadServerAddress(M2C_UNK list,u8 *record,s32 length,s32 *address,u16 *port);

/* Decodes one gpi player record: stores the flags, the optional id/port/value fields
 * and then the typed field list and raw key/value list into the player. Returns the
 * number of bytes consumed. */
s32 gpiProcessPlayerRecord(M2C_UNK ctx,s32 player,u8 *data,s32 size,s32 readLength);

/* Validates an encoded data block and, if valid, decodes it. */
s32 func_02062cf8(M2C_UNK context, u8 *data, s32 size);

/* Record the error message the master reported for the list (SB_SLIST_ERROR,
 * NULL while there is none). */
void SBServerListSetError(void *list, char *error);

s32 SBServerListProcessConnectReply(void *a);

/* Decode the key-list message of a server-browser reply: a count byte, then one
 * type byte and a NUL-terminated key name per key.  The names are interned and
 * stored as the list's key schema (SB_SLIST_KEY_LIST), which the records that
 * follow are decoded with.  Returns 0, or 4 on a short reply and 5 when the
 * schema cannot be allocated. */
s32 SBServerListParseKeyList(void *list, u8 *data, s32 size) {
    s32 Vector_New(s32, s32, s32);
    void Vector_Append(s32, s32 *);
    s32 StringIntern(void *, void *);
    s32 BoundedStringLength(s8 *, s32);
    void SBServerListFreeKeyList(void *);
    SBServerListKey entry;
    s32 i, count, len;

    size--;
    count = *data++;
    if (M2C_FIELD(list, s32 *, SB_SLIST_KEY_LIST)) {
        SBServerListFreeKeyList(list);
    }
    M2C_FIELD(list, s32 *, SB_SLIST_KEY_LIST) = Vector_New(8, count, 0);
    if (!M2C_FIELD(list, s32 *, SB_SLIST_KEY_LIST)) {
        return 5;
    }
    for (i = 0; i < count; i++) {
        if (size < 2) {
            return 4;
        }
        len = BoundedStringLength((s8 *)data + 1, size - 1);
        if (len == -1) {
            return 4;
        }
        entry.type = *data;
        entry.name = (char *)StringIntern(list, data + 1);
        Vector_Append(M2C_FIELD(list, s32 *, SB_SLIST_KEY_LIST), (s32 *)&entry);
        data += len + 1;
        size -= len + 1;
    }
    return 0;
}

/* Handle an incoming GameSpy GPI record-list message (response type 6): reads a
 * count and a flag, then for each record reads a key string, its fixed
 * id/port/value field block and a trailing string, and dispatches it through the
 * connection's record callback (at +0x490).  When the flag is set one final empty
 * record is delivered. */
s32 GpiHandleRecordList(void *gpi, u8 *data, s32 size) {
    s32 BoundedStringLength(s8 *, s32);
    s32 flag;
    void *keyStart;
    s32 count;
    u16 port;
    u32 id;
    u32 value;
    u8 *hx; u8 *h0; u8 *h1;
    u8 *p;
    u8 *key;
    s32 i;
    s32 remaining;
    s32 len;
    void (*callback)(void *, void *, u32, u16, u32, void *, s32);

    remaining=size;
    if (remaining < 2) {
        return 4;
    }
    p = data;
    count = p[1];
    flag = p[0];
    p += 2;
    remaining -= 2;
    i = 0;
    while (i < count) {
        h0=(u8 *)&id; hx=(u8 *)&value; h1=(u8 *)&port;
        keyStart = p;
        len = BoundedStringLength((s8 *)p, remaining);
        if (len == -1) {
            return 4;
        }
        remaining -= len;
        key = p + len;
        if (remaining < 0xb) {
            return 4;
        }
        p = key + 0xa;
        remaining -= 0xa;
        *(volatile PairBytes *)h0=*(PairBytes *)key;
        { u8 lo=key[2]; u8 hi=key[3]; h0[3]=hi; h0[2]=lo; }
        *(volatile PairBytes *)h1=*(PairBytes *)(key+4);
        *(volatile PairBytes *)hx=*(PairBytes *)(key+6);
        *((volatile PairBytes *)hx+1)=*(PairBytes *)(key+8);
        { u32 a=(value<<24)&0xff000000u; u32 b=(value<<8)&0xff0000u; u32 c=(value>>24)&255; u32 d=(value>>8)&0xff00u; value=a|(b|(c|d)); }
        len = BoundedStringLength((s8 *)p, remaining);
        if (len == -1) {
            return 4;
        }
        callback = *(void (**)(void *, void *, u32, u16, u32, void *, s32))((u8 *)gpi + 0x490);
        callback(gpi, keyStart, id, port, value, p, *(s32 *)((u8 *)gpi + 0x494));
        i++;
        p += len;
        remaining -= len;
    }
    if (flag != 0) {
        callback = *(void (**)(void *, void *, u32, u16, u32, void *, s32))((u8 *)gpi + 0x490);
        callback(gpi, 0, 0, 0, 0, 0, *(s32 *)((u8 *)gpi + 0x494));
    }
    return 0;
}

/* Handle an incoming GPI server-info reply (message type 5): find the server it
   refers to by address and port, read the 32-bit value and the list of
   NUL-terminated strings that follow, then hand them to the server-info callback
   (at +0x48c).  Returns 4 on a malformed message, 0 otherwise. */
s32 GpiHandleServerInfoResponse(void *gpi, u8 *data, s32 size) {
    s32 SBServerListFindByAddress(M2C_UNK, s32, u16);
    s32 SBServerListGetServerAt(void *,s32);
    s32 BoundedStringLength(s8 *, s32);

    u8 *ipBytes,*valueBytes; register u8 *portBytes;
    u32 value;
    u16 port;
    s32 ip;
    void *strings[16];
    s32 index;
    s32 server;

    s32 declaredCount;
    s32 actualCount;

    s32 userdata;
    void (*callback)(void *, s32, u32, s32, void *, s32);

    if (size < 0xb) {
        return 4;
    }

    ipBytes=(u8 *)&ip; portBytes=(u8 *)&port;
    *(volatile PairBytes *)ipBytes=*(PairBytes *)data;
    { u8 lo=data[2],hi=data[3]; ipBytes[3]=hi; ipBytes[2]=lo; }
    { u8 hi=data[5],lo=data[4]; portBytes[1]=hi; portBytes[0]=lo; }

    index = SBServerListFindByAddress(gpi, (s32)ip, (s32)port);
    if (index == -1) {
        return 0;
    }

    server = SBServerListGetServerAt(gpi,index);

    valueBytes=(u8 *)&value;
    *(volatile PairBytes *)valueBytes=*(PairBytes *)(data+6);
    *((volatile PairBytes *)valueBytes+1)=*(PairBytes *)(data+8);
    { u32 a=(value<<24)&0xff000000u; u32 b=(value<<8)&0xff0000u; u32 c=(value>>24)&255; u32 d=(value>>8)&0xff00u; value=a|(b|(c|d)); }

    declaredCount = data[10];
    data += 0xb;
    size -= 0xb;
    actualCount = 0;

    while(actualCount < declaredCount && actualCount < 16) {
        s32 k;
        if(size < 1) break;
        k=BoundedStringLength((s8 *)data,size);
        if(k == -1)return 4;
        strings[actualCount]=data;
        data+=k; size-=k; actualCount++;
    }

    callback = *(void (**)(void *, s32, u32, s32, void *, s32))((u8 *)gpi + 0x48c);
    if (callback == 0) {
        return 0;
    }
    userdata = *(s32 *)((u8 *)gpi + 0x494);
    callback(gpi, server, value, actualCount, strings, userdata);
    return 0;
}

#pragma scheduling off
s32 func_02063678(M2C_UNK arg0, u8 *arg1, s32 arg2);
#pragma scheduling reset
