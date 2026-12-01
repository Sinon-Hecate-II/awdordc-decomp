/* Split from main_02052600.c; original range 0x02052E18–0x0205342C. */
#include "common.h"
typedef struct {
 s8 buf14[51],buf47[31],buf66[31],buf85[51],bufB8[21],bufCD[31],bufEC[64],buf12C[76];
} Buffers526;
typedef struct {
 s8 *p0,*p4,*p8,*pC,*p10,*p14;
 s32 n18; s8 b1C[11],b27[3],pad2A[2]; s32 n2C,n30; s8 b34[128];
 s32 nB4,nB8,nBC,nC0,nC4; s8 *pC8;
 s32 nCC,nD0,nD4,nD8,nDC,nE0,nE4,nE8,nEC;
} Response526;
typedef struct {s32 a,b;} Callback526;
static inline Response526 MakeResponse526(void) { Response526 r={0}; return r; }
typedef struct {s32 a,b,c,d;} ZeroBlock526;
static inline void ClearResponse526(Response526 *r) {
ZeroBlock526 z={0}; ZeroBlock526 *p=(ZeroBlock526*)r; s32 i=7;
do { *p++=z; *p++=z; } while(--i); *p=z;
}

#pragma c99 on
s32 gpiProcessGetInfoReply(void **arg0, void *arg1, char *arg2);
/* Flush the accumulated profile ("updatepro") and user-info ("updateui") fields
 * to the connection's outgoing buffer: each pending block gets its command
 * header, the session key and the accumulated fields, then a "\final\"
 * terminator, and is emptied. */
s32 gpiFlushUpdateBuffers(void **connection, void *outputBuffer) {
    M2C_UNK gpiAppendIntField(void **, M2C_UNK, s32);
    extern M2C_UNK gGpiUpdateProHeader;
    extern M2C_UNK gGpiUpdateFinal;
    extern M2C_UNK gGpiUpdateUiHeader;
    void *session;

    session = *connection;
    if ((s32) M2C_FIELD(session, s32 *, GPI_CONN_UPDATE_PRO_LEN) > 0) {
        gpiAppendStringField(connection, outputBuffer, &gGpiUpdateProHeader);
        gpiAppendIntField(connection, outputBuffer, M2C_FIELD(session, s32 *, GPI_CONN_SESSION_KEY));
        gpiAppendStringField(connection, outputBuffer, M2C_FIELD(session, M2C_UNK **, GPI_CONN_UPDATE_PRO_BUFFER));
        gpiAppendStringField(connection, outputBuffer, &gGpiUpdateFinal);
        M2C_FIELD(session, s32 *, GPI_CONN_UPDATE_PRO_LEN) = 0;
    }
    if ((s32) M2C_FIELD(session, s32 *, GPI_CONN_UPDATE_UI_LEN) > 0) {
        gpiAppendStringField(connection, outputBuffer, &gGpiUpdateUiHeader);
        gpiAppendIntField(connection, outputBuffer, M2C_FIELD(session, s32 *, GPI_CONN_SESSION_KEY));
        gpiAppendStringField(connection, outputBuffer, M2C_FIELD(session, M2C_UNK **, GPI_CONN_UPDATE_UI_BUFFER));
        gpiAppendStringField(connection, outputBuffer, &gGpiUpdateFinal);
        M2C_FIELD(session, s32 *, GPI_CONN_UPDATE_UI_LEN) = 0;
    }
    return 0;
}

/* Append a key and its value to the connection's accumulated "updatepro" profile
 * fields (the block gpiFlushUpdateBuffers later flushes out).  Returns the first
 * append's error, or the second's. */
s32 AppendUpdateProField(s32 *connection, M2C_UNK key, M2C_UNK value) {
    s32 gpiAppendStringField(s32 *, s32, M2C_UNK);
    s32 temp_r0;
    s32 session;
    s32 var_r0;

    session = *connection;
    temp_r0 = gpiAppendStringField(connection, session + GPI_CONN_UPDATE_PRO_BUFFER, key);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    var_r0 = gpiAppendStringField(connection, session + GPI_CONN_UPDATE_PRO_BUFFER, value);
    if (var_r0 == 0) {
        var_r0 = 0;
    }
    return var_r0;
}

/* Append a key and its value to the connection's accumulated "updateui" UI
 * fields (the block gpiFlushUpdateBuffers later flushes out).  Returns the
 * first append's error, or the second's. */
s32 AppendUpdateUiField(s32 *connection, M2C_UNK key, M2C_UNK value) {
    s32 gpiAppendStringField(s32 *, s32, M2C_UNK);
    s32 temp_r0;
    s32 session;
    s32 var_r0;

    session = *connection;
    temp_r0 = gpiAppendStringField(connection, session + GPI_CONN_UPDATE_UI_BUFFER, key);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    var_r0 = gpiAppendStringField(connection, session + GPI_CONN_UPDATE_UI_BUFFER, value);
    if (var_r0 == 0) {
        var_r0 = 0;
    }
    return var_r0;
}

/* Writes one numeric profile field to the connection's outgoing GameSpy
 * messages: the field id picks the protocol key and whether it belongs in the
 * profile ("updatepro") or UI ("updateui") buffer. */
s32 AppendInfoIntField(s32 *connection,s32 fieldId,s32 value) {
s32 gpiSetErrorString(void **,M2C_UNK *);
s32 StringFormat(s8 *,M2C_UNK *,...);
extern M2C_UNK data_020fe868;
extern M2C_UNK data_020fe87c;
extern M2C_UNK data_020fe77c;
extern M2C_UNK data_020fe7bc;
extern M2C_UNK data_020fe880;
extern M2C_UNK data_020fe884;
extern M2C_UNK data_020fe888;
extern M2C_UNK data_020fe88c;
extern M2C_UNK data_020fe764;
extern M2C_UNK data_020fe89c;
extern M2C_UNK data_020fe8ac;
extern M2C_UNK data_020fe8b8;
extern M2C_UNK data_020fe8c4;
extern M2C_UNK data_020fe8d4;
extern M2C_UNK data_020fe8e4;
extern M2C_UNK data_020fe8f4;
extern M2C_UNK data_020fe908;
extern M2C_UNK data_020fe7d4;
extern M2C_UNK data_020fe7dc;
extern M2C_UNK data_020fe7e4;
extern M2C_UNK data_020fe7ec;
extern M2C_UNK data_020fe7f4;
extern M2C_UNK data_020fe7fc;
extern M2C_UNK data_020fe804;
extern M2C_UNK gGpiMsgInvalidInfo;
s8 text[16];
s32 err;
switch(fieldId) {
case 0x708:
if(value<0){gpiSetErrorString((void **)connection,&data_020fe868);return 2;}
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe77c,(s32)text);
if(err!=0)return err;
break;
case 0x70b:
switch(value){
case 0x500:
err=AppendUpdateProField(connection,(s32)&data_020fe7bc,(s32)&data_020fe880);
if(err!=0)return err;
break;
case 0x501:
err=AppendUpdateProField(connection,(s32)&data_020fe7bc,(s32)&data_020fe884);
if(err!=0)return err;
break;
case 0x502:
err=AppendUpdateProField(connection,(s32)&data_020fe7bc,(s32)&data_020fe888);
if(err!=0)return err;
break;
default:gpiSetErrorString((void **)connection,&data_020fe88c);return 2;
}
break;
case 0x706:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe764,(s32)text);
if(err!=0)return err;
break;
case 0x70c:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateUiField(connection,(s32)&data_020fe89c,(s32)text);
if(err!=0)return err;
break;
case 0x70d:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateUiField(connection,(s32)&data_020fe8ac,(s32)text);
if(err!=0)return err;
break;
case 0x70e:
StringFormat(text,&data_020fe87c,value/16);
err=AppendUpdateUiField(connection,(s32)&data_020fe8b8,(s32)text);
if(err!=0)return err;
break;
case 0x710:
StringFormat(text,&data_020fe87c,value/4);
err=AppendUpdateUiField(connection,(s32)&data_020fe8c4,(s32)text);
if(err!=0)return err;
break;
case 0x712:
StringFormat(text,&data_020fe87c,value/4);
err=AppendUpdateUiField(connection,(s32)&data_020fe8d4,(s32)text);
if(err!=0)return err;
break;
case 0x713:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateUiField(connection,(s32)&data_020fe8e4,(s32)text);
if(err!=0)return err;
break;
case 0x714:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateUiField(connection,(s32)&data_020fe8f4,(s32)text);
if(err!=0)return err;
break;
case 0x715:
if(value!=0)value=1;
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateUiField(connection,(s32)&data_020fe908,(s32)text);
if(err!=0)return err;
break;
case 0x718:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7d4,(s32)text);
if(err!=0)return err;
break;
case 0x719:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7dc,(s32)text);
if(err!=0)return err;
break;
case 0x71a:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7e4,(s32)text);
if(err!=0)return err;
break;
case 0x71b:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7ec,(s32)text);
if(err!=0)return err;
break;
case 0x71c:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7f4,(s32)text);
if(err!=0)return err;
break;
case 0x71d:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe7fc,(s32)text);
if(err!=0)return err;
break;
case 0x71e:
StringFormat(text,&data_020fe87c,value);
err=AppendUpdateProField(connection,(s32)&data_020fe804,(s32)text);
if(err!=0)return err;
break;
default:gpiSetErrorString((void **)connection,&gGpiMsgInvalidInfo);return 2;
}
return 0;
}

