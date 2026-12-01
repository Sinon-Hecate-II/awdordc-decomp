/* Split from main_0204EEE8.c; original range 0x0204EEE8–0x0204F89C. */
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
s32 gpiHandleBuddyMessage(void *arg0, void *arg1) {
extern M2C_UNK gpiKeyBm,gpiErrorUnexpectedData,gpiKeyFrom,gpiKeyDate,gpiErrorOutOfMemoryText,gpiKeyMsg,gpiSepSigned,gpiSepS,gpiSepSs,gpiSepLs,gpiSepIp,gpiSepP,gpiSepL,gpiChallengeAccept;
s32 gpiValueForKey(void *,void *,void *,s32);
s32 ParseInt(void *);
s32 gpiGetTime(s32);
void *gpiMalloc(s32);
s32 StringLength(M2C_UNK);
void StringCopy(void *,void *);
s32 gpiAddCallback(void *,GpiCallbackPair,void *,s32,s32);
void *func_02055aa0(void *,s32);
char *StringFind(void *,void *);
s32 gpiStringDup(char *);
s32 gpiSendMessageToPlayer(void **,s32,s32,void *);
u32 w,x,v,y,value; register s32 id; s32 kind,time,r,err; s32 *q,*b,*f; char *c; u16 port; GpiCallbackPair cb,cb4,cb3,cb2; void *p=*(void **)arg0; char buf[4096],text[256],small[16];
if(!gpiValueForKey(arg1,&gpiKeyBm,buf,4096)) {gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
kind=ParseInt(buf);
if(!gpiValueForKey(arg1,&gpiKeyFrom,buf,4096)) {gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
id=ParseInt(buf);
if(gpiValueForKey(arg1,&gpiKeyDate,buf,4096)) time=ParseInt(buf); else time=gpiGetTime(0);
switch(kind) {
case 1:
cb= M2C_FIELD(p,GpiCallbackPair *,0x1bc);
if(!cb.function)break;
q=gpiMalloc(12);if(!q){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
if(!gpiValueForKey(arg1,&gpiKeyMsg,buf,4096)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
q[2]=(s32)gpiMalloc(StringLength((s32)buf)+1);
if(!q[2]){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
StringCopy((void *)q[2],buf);
q[0]=id;q[1]=time;r=gpiAddCallback(arg0,cb,q,0,2);if(r)return r;break;
case 2:
b=func_02055aa0(arg0,id);if(!b){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
if(!gpiValueForKey(arg1,&gpiKeyMsg,buf,4096)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
c=StringFind(buf,&gpiSepSigned);if(!c){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
*c=0;if(StringLength((s32)(c+8))!=32){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
gpiFree(b[4]);b[4]=0;b[4]=gpiStringDup(c+8);b[5]++;
cb2=M2C_FIELD(p,GpiCallbackPair *,0x1ac);if(!cb2.function)break;
q=gpiMalloc(0x40c);if(!q){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
StringCopyN(q+2,buf,0x401);q[0]=id;q[1]=time;
r=gpiAddCallback(arg0,cb2,q,0,6);if(r)return r;break;
case 100:
b=func_02055aa0(arg0,id);if(!b){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
if(!b[2]){
b[2]=(s32)gpiMalloc(24);if(!b[2]){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
c=(char *)b[2];v=6;do {c[0]=0;c[1]=0;c[2]=0;c[3]=0;c+=4;}while(--v);
v=M2C_FIELD(p,s32 *,0x430);M2C_FIELD(p,s32 *,0x430)=v+1;*(s32 *)b[2]=v;
}
f=(s32 *)b[2];
if(!gpiValueForKey(arg1,&gpiKeyMsg,buf,4096)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
if(!gpiValueForKey(buf,&gpiSepS,small,16)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
f[1]=ParseInt(small);
gpiFree(f[2]);f[2]=0;
if(!gpiValueForKey(buf,&gpiSepSs,text,256))text[0]=0;
f[2]=gpiStringDup(text);if(!f[2]){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
gpiFree(f[3]);f[3]=0;
if(!gpiValueForKey(buf,&gpiSepLs,text,256))text[0]=0;
f[3]=gpiStringDup(text);if(!f[3]){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
if(!gpiValueForKey(buf,&gpiSepIp,small,16))f[4]=0;
else {v=ParseInt(small);w=ParseInt(small);x=ParseInt(small);y=ParseInt(small);
f[4]=((w>>24)&255)|((y>>8)&0xff00)|((x<<8)&0xff0000)|((v<<24)&0xff000000);}

if(!gpiValueForKey(buf,&gpiSepP,small,16))v=0;
else {port=ParseInt(small);v=(u16)(((port>>8)&255)|((port<<8)&0xff00));}
f[5]=v;
cb3=M2C_FIELD(p,GpiCallbackPair *,0x1b4);if(!cb3.function)break;
q=gpiMalloc(12);if(!q){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
q[0]=id;q[2]=f[0];q[1]=time;
r=gpiAddCallback(arg0,cb3,q,0,5);if(r)return r;break;
case 101:
if(!gpiValueForKey(arg1,&gpiKeyMsg,buf,4096)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
c=StringFind(buf,&gpiSepP);if(!c){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
if(!c[3]){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
err=ParseInt(c+3);c=StringFind(buf,&gpiSepL);
if(!c)text[0]=0;else StringCopyN(text,c+3,256);
cb4=M2C_FIELD(p,GpiCallbackPair *,0x1c4);if(!cb4.function)break;
q=gpiMalloc(0x108);if(!q){gpiSetErrorString(arg0,&gpiErrorOutOfMemoryText);return 1;}
q[0]=id;q[1]=err;StringCopy(q+2,text);
r=gpiAddCallback(arg0,cb4,q,0,0);if(r)return r;break;
case 102:
if(!gpiValueForKey(arg1,&gpiKeyMsg,buf,4096)){gpiSetError(arg0,1,&gpiErrorUnexpectedData);gpiCallErrorCallback(arg0,3,1);return 3;}
gpiSendMessageToPlayer(arg0,id,103,&gpiChallengeAccept);break;

}
return 0;
}
#pragma opt_instruction_scheduling reset
/* Queue a buddy message for server delivery with session key and recipient fields. */
s32 gpiSendMessageToServer(void **gpi, s32 playerId, s32 messageType, void *message);

/* Queues an outgoing gpi message for a player: a peer that is already connected
 * takes it directly, otherwise the player's buddy record is used to create a
 * peer and start its challenge or connect, and when there is no usable record
 * the message goes to the server instead. */
s32 gpiSendMessageToPlayer(void **gpi,s32 playerId,s32 messageType,void *message);

/* Sends the \authadd\ message that adds the profile `profileId` to the buddy
 * list, then releases the temporary profile record: its use count is decremented
 * and, once it reaches zero, its signature string and the record are freed. */
s32 gpiAuthAddProfile(void **connection, M2C_UNK profileId);

/* Buddy-table walk callback after buddy `removedIndex` was removed: shift every
 * buddy listed after it down one place so the list indices stay contiguous. */
s32 gpiDecrementBuddyIndex(void *connection, void *buddy, s32 removedIndex);

/* Removes operation `opId` from the session: appends the removal fields to the
   outgoing message, frees the operation's shared buffers, unlinks it from the
   callback table and decrements the session's operation counter. */
s32 gpiAuthDeleteProfile(void **connection,s32 opId);

/* Appends one character to a gpi text buffer, growing its storage by
 * GPI_BUFFER_GROWTH bytes when it is full; sets the session's error and returns
 * 1 when that reallocation fails. */
s32 gpiAppendChar(void **gpi, GPIBuffer *buffer, s32 c);

/* Append stringLen bytes, growing the buffer as needed and retaining a trailing NUL. */
s32 gpiAppendStringToBufferLen(void **connection, void *outputBuffer, void *string, s32 stringLen);

/* Append the NUL-terminated `string` as a field to a gpi connection's output
 * buffer; its length is taken from the string itself.  The gpi layer declares
 * these as raw words (M2C_UNK), so the parameters stay untyped here. */
void gpiAppendStringField(M2C_UNK connection, M2C_UNK outputBuffer, M2C_UNK string);
