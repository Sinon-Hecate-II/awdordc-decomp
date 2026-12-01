/* Split from main_02062770.c; original range 0x02062770–0x02062810. */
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
void GsCryptSetKey(void *list, s8 *challenge, s32 length) {
    s32 StringLength(void *);
    void GsCryptInit(void *, void *, s32);
    s32 i;
    s32 keyLen;
    s8 *key;

    /* Mix the challenge bytes and game key into the existing eight-byte seed. */
    keyLen = StringLength((u8 *)list + SB_SLIST_GAMEVERSION);
    key = (s8 *)list + SB_SLIST_GAMEVERSION;
    for (i = 0; i < length; i++) {
        s32 keyByte = key[i % keyLen];
        s32 slot = (i * keyByte) % 8;
        s8 value = M2C_FIELD((s8 *)list + i % 8, s8 *, SB_SLIST_CRYPT_KEY) ^ challenge[i];
        M2C_FIELD((s8 *)list + slot, s8 *, SB_SLIST_CRYPT_KEY) ^= value;
    }
    GsCryptInit((u8 *)list + SB_SLIST_CRYPT, (u8 *)list + SB_SLIST_CRYPT_KEY, 8);
}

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
