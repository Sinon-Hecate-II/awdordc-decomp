/* Split from main_02062770.c; original range 0x02062E30–0x0206325C. */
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

s32 SBServerListProcessConnectReply(void *a){
s32 Vector_New(s32,s32,s32);s32 Vector_GetCount(s32);void Vector_Append(s32,s32 *);void GsCryptData(void *,u8 *,s32);s32 BoundedStringLength(s8 *,s32);s32 StringIntern(void *,void *);void AssertFailed(void *,void *,void *,s32);void MemMove(void *,void *,s32);
extern s32 sSbNoServer;extern s32 data_021001a8,data_021000ec;
s32 n;u8 *p;s32 len,off,r,i;u8 *buffer; s32 pair[2];n=M2C_FIELD(a,s32 *,0x80);p=M2C_FIELD(a,u8 **,0x7c);
switch(M2C_FIELD(a,u32 *,0x5c8)){
case 0:
if(n<1)break;off=(p[0]^0xec)+2;if(n<off)break;len=p[off-1]^0xea;r=off+len;if(n<r)break;GsCryptSetKey(a,(s8 *)p+off,len);p+=r;n-=r;M2C_FIELD(a,s32 *,0x5c8)=1;GsCryptData((u8 *)a+0x4bc,p,n);
case 1:
if(n<6)break;
copy633((u8 *)a+0x4a0,p);
M2C_FIELD(a,void (**)(void *,s32,s32,s32),0x488)(a,6,sSbNoServer,M2C_FIELD(a,s32 *,0x494));
copy633h((u8 *)a+0x4a8,p+4);
if(M2C_FIELD(a,u16 *,0x4a8)==0xffff){
if(BoundedStringLength(p+6,n-6)==-1)break;
SBServerListSetError(a,p+6);
M2C_FIELD(a,void (**)(void *,s32,s32,s32),0x488)(a,5,sSbNoServer,M2C_FIELD(a,s32 *,0x494));
if(!M2C_FIELD(a,void **,0x7c))break;
}
p+=6;n-=6;
if((M2C_FIELD(a,s32 *,0x5c4)&2)||M2C_FIELD(a,u16 *,0x4a8)==0xffff){M2C_FIELD(a,s32 *,0x5c8)=5;M2C_FIELD(a,s32 *,0)=2;break;}
M2C_FIELD(a,s32 *,0x5c8)=2;M2C_FIELD(a,s32 *,0x484)=-1;
case 2:
if(M2C_FIELD(a,s32 *,0x484)==-1){if(n<1)break;i=p[0];M2C_FIELD(a,s32 *,0x484)=i;r=Vector_New(8,i,0);M2C_FIELD(a,s32 *,8)=r;if(!r)return 5;p++;n--;}
while(M2C_FIELD(a,s32 *,0x484)>Vector_GetCount(M2C_FIELD(a,s32 *,8))){
if(n<2)break;len=BoundedStringLength(p+1,n-1);if(len==-1)break;pair[1]=p[0];pair[0]=StringIntern(a,p+1);Vector_Append(M2C_FIELD(a,s32 *,8),pair);p+=len+1;n-=len+1;
}
if(M2C_FIELD(a,s32 *,0x484)>Vector_GetCount(M2C_FIELD(a,s32 *,8)))break;
M2C_FIELD(a,s32 *,0x5c8)=3;M2C_FIELD(a,s32 *,0x484)=-1;
case 3:
if(M2C_FIELD(a,s32 *,0x484)==-1){if(n<1)break;M2C_FIELD(a,s32 *,0x484)=*p++;n--;M2C_FIELD(a,s32 *,0x480)=0;}
while(M2C_FIELD(a,s32 *,0x484)>M2C_FIELD(a,s32 *,0x480)){
len=BoundedStringLength(p,n);if(len==-1)break;r=StringIntern(a,p);i=M2C_FIELD(a,s32 *,0x480);p+=len;M2C_FIELD(a,s32 *,0x480)++;M2C_FIELD((u8 *)a+i*4,s32 *,0x84)=r;n-=len;
}
if(M2C_FIELD(a,s32 *,0x484)>M2C_FIELD(a,s32 *,0x480))break;
M2C_FIELD(a,s32 *,0x5c8)=4;
case 4:
if(n<5)break;
do{r=func_02062cf8(a,p,n);if(r==-2)return 5;if(r==-1){M2C_FIELD(a,s32 *,0x5c8)=5;M2C_FIELD(a,s32 *,0)=2;n-=5;p+=5;M2C_FIELD(a,void (**)(void *,s32,s32,s32),0x488)(a,3,sSbNoServer,M2C_FIELD(a,s32 *,0x494));break;}
p+=r;n-=r;if(!M2C_FIELD(a,void **,0x7c))r=0;
}while(r);break;
}
if(n<0)AssertFailed(&data_021001a8,&sSbFileName,&data_021000ec,0x4af);
buffer=M2C_FIELD(a,u8 **,0x7c);if(!buffer)return 0;
if(n)MemMove(buffer,p,n);
M2C_FIELD(a,s32 *,0x80)=n;return 0;
}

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
