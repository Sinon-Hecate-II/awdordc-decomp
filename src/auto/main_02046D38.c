/* 18 functions from 0x02046D38 to 0x02047B84 (main), found by ds-decomp. */
#include "common.h"
#include "wfc.h"

typedef struct { char bytes[17]; } HexDigits;
typedef struct { char bytes[20]; } HashPrefix;
typedef struct { u32 lo, hi; } Unk046Pair;
typedef struct { Unk046Pair a, b; s32 flag; } Unk046State;
void GetWfcProfile(void *);
s32 FifoUploadWfcProfile(void *, s32);
s32 BuildWfcProfile(void *);

/* Encode a WFC profile code: pack the 16-bit seed, the 24-bit MAC address and
   the flag bits together, then obfuscate the bytes with a fixed XOR, a nibble
   substitution and a byte permutation. */
u64 EncodeWfcProfileCode(u32 seed,u32 mac,u32 flag,u32 type){
void MI_CpuCopy8(u8 *,u8 *,u32);extern u8 sWfcCodeByteOrder[];extern u8 sWfcCodeNibbleMap[];
union { u64 value; u8 bytes[8]; } code;u8 scrambled[8];s32 i;u8 *p;u8 *q;u8 *order;
code.value=((u64)type&3) | (((u64)flag&1)<<2) | (((u64)mac&0xffffff)<<3) | (((u64)seed&0xffff)<<27);
p=code.bytes;
for(i=0;i<6;i++){*p^=0xd6;p++;}
p=code.bytes;
for(i=0;i<5;i++){u8 x=*p;*p++=(sWfcCodeNibbleMap[(x>>4)&15]<<4)|sWfcCodeNibbleMap[x&15];}
MI_CpuCopy8(code.bytes,scrambled,8);
q=scrambled;order=sWfcCodeByteOrder;
for(i=0;i<5;i++)code.bytes[*order++]=*q++;
code.bytes[5]&=7;code.bytes[7]=0;code.bytes[6]=0;
code.value<<=1;
code.bytes[0]|=(code.bytes[5]>>3)&1;
p=code.bytes;for(i=0;i<6;i++){*p^=0x67;p++;}
code.bytes[7]=0;code.bytes[6]=0;code.bytes[5]&=7;
return code.value;
}

#pragma opt_common_subs on
s32 BuildWfcProfile(void *arg0) {
void GetWfcProfile(void *);void RTC_Init(void);s32 GetRtcDate(void *);s32 GetRtcTime(void *);long long MakeTime(void *,void *);u16 IsSystemTickInitialized(void);void GetMacAddress(void *);u64 GetSystemTick(void);
u8 *p=arg0;u8 sp[0x24];long long diff;long long seed;u32 state;u8 flag;u32 mac;
GetWfcProfile(p);RTC_Init();
if(GetRtcDate(sp+0x14))return 0;
if(GetRtcTime(sp+8))return 0;
diff=MakeTime(sp+0x14,sp+8);if(diff<0)return 0;
seed=diff;
if(IsSystemTickInitialized()!=0)seed+=(u32)GetSystemTick;
GetMacAddress(sp);
state=(u32)seed*0x5d588b65+0x269ec3;
flag=(((sp[0]<<16)|(sp[1]<<8)|sp[2])!=0x9bf);
mac=(sp[3]<<16)|(sp[4]<<8)|sp[5];
*(u16 *)(p+0x10)=((state>>16)*1000)>>16;
*(u64 *)p=0;
if(*(u16 *)(p+0x12)==0){
*(u64 *)(p+8)=0;
while(*(u64 *)(p+8)==0){
state=state*0x5d588b65+0x269ec3;while(state==0)state=state*0x5d588b65+0x269ec3;
*(u16 *)(p+0x12)=state;
*(u64 *)(p+8)=EncodeWfcProfileCode(*(u16 *)(p+0x12),mac,flag,0);
}
}else {
*(u64 *)(p+8)=0;
while(*(u64 *)(p+8)==0){
*(u16 *)(p+0x12)+=1;
*(u64 *)(p+8)=EncodeWfcProfileCode(*(u16 *)(p+0x12),mac,flag,0);
}
}
return 1;
}
/* Build a fresh WFC profile record into a local scratch record and upload it
 * over the FIFO, using `workBuffer` as the transfer scratch space.
 * Returns 1 when the upload finished. */
s32 CreateWfcProfile(s32 workBuffer) {
    WfcProfileRecord profile;

    if (BuildWfcProfile(&profile) == 0) return 0;
    if (FifoUploadWfcProfile(&profile, workBuffer) != 0) return 1;
    return 0;
}

/* Copy the console's generated profile code into both id fields of the local
 * profile record and upload the record over the FIFO, using `workBuffer` as the
 * transfer scratch space.  Returns 1 when the transfer finished. */
s32 UploadWfcProfileRecord(Unk046State *profile, s32 workBuffer) {
    Unk046State own;
    GetWfcProfile(&own);
    *(u64 *)&profile->a = *(u64 *)&profile->b;
    *(u64 *)&profile->b = *(u64 *)&own.b;
    if (FifoUploadWfcProfile(profile, workBuffer) != 0) return 1;
    return 0;
}

#pragma opt_propagation off
#pragma opt_common_subs off
s32 func_0204712c(void *arg0) {
    void GetWfcProfile(void *);
    void RTC_Init(void);
    s32 GetRtcDate(void *);
    s32 GetRtcTime(void *);
    long long MakeTime(void *, void *);
    u16 IsSystemTickInitialized(void);
    void GetMacAddress(void *);
    u64 GetSystemTick(void);
    u64 EncodeWfcProfileCode(u32, u32, u32, u32);

    u8 *p;
    u8 sp[0x24];
    long long diff;
    u32 seed;
    register u32 mult, inc;
register u32 tmp4, tmp3;
    u32 spval;
    register u32 r9;
    register u8 flag;
    register u32 r8;
    u16 f10;
    u16 cand;
    u64 res;

    p = arg0;
    { u8 *q=sp; q[0]=0;q[1]=0;q[2]=0;q[3]=0;q[4]=0;q[5]=0; }

    GetWfcProfile(p);
    RTC_Init();
    if (GetRtcDate(&sp[0x14]) != 0) return 0;
    if (GetRtcTime(&sp[0x8]) != 0) return 0;

    diff = MakeTime(&sp[0x14], &sp[0x8]);
    if (diff < 0) return 0;
    if (IsSystemTickInitialized() != 0) diff += (u32)GetSystemTick;

    seed = (u32)diff;
    GetMacAddress(sp);
    mult=0x5d588b65;inc=0x269ec3;
    r9 = seed * mult + inc;
    spval = (sp[0] << 16) | (sp[1] << 8) | sp[2];
    flag = (spval != 0x9bf) ? 1 : 0;
    r8 = (sp[3] << 16) | (sp[4] << 8) | sp[5];
    f10 = (u16)(((r9 >> 16) * 1000u) >> 16);
    *(u16 *)((u8 *)p + 0x10) = f10;
    *(u64 *)(p+8) = 0;


    while (*(u64 *)(p + 8) == 0) {
        r9 = r9 * mult + inc;
        while (r9 == 0 || *(u16 *)(p + 0x12) == (u16)r9)
            r9 = r9 * mult + inc;
        *(u16 *)(p + 0x12) = (u16)r9;
        *(u64 *)(p + 8) = EncodeWfcProfileCode(*(u16 *)(p + 0x12), r8, flag, 0);
    }
    return 1;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Read the console's WFC profile into `ids`: copy the friend code and the
   generated profile code out of the raw profile record, and report whether the
   friend code is set. */
void GetWfcProfileIds(WfcProfileIds *ids) {
    WfcProfileIds profile;
    GetWfcProfile(&profile);
    *(u64 *)&ids->friendCode = *(u64 *)&profile.friendCode;
    *(u64 *)&ids->profileCode = *(u64 *)&profile.profileCode;
    ids->hasFriendCode = *(u64 *)&profile.friendCode != 0;
}

/* True when the local WFC profile holds no code: both the console's friend code
 * and the profile code generated from its seed are zero. */
s32 IsWfcProfileEmpty(void) {
    WfcProfileRecord profile;
    GetWfcProfile(&profile);
    if (*(u64 *)&profile.profileCode == 0 && *(u64 *)&profile.friendCode == 0) return 1;
    return 0;
}

/* Bytes of base64 text `byteCount` input bytes encode to: one 4-character group
 * per 3 input bytes, a final partial group padded to a whole one. */
u32 Base64EncodedLength(u32 byteCount) {
    return ((byteCount % BASE64_GROUP_BYTES != 0) + byteCount / BASE64_GROUP_BYTES) * BASE64_GROUP_CHARS;
}

/* ghttp progress callback registered for the WFC profile web requests: the
 * game only needs the completion callback, so progress updates are ignored. */
void WebRequestProgress(void) {

}

#pragma push
#pragma opt_propagation on
void WebRequestComplete(void *arg0, u32 arg1, s32 arg2) {
    void MemCopy(void *, const void *, s32);
    void Sha1Digest(u8 *, u8 *, s32);
    s32 StringLength(const void *);
    s32 StringCompareN(void *, void *, s32);
    void HeapFree(s32, s32, s32);
    extern M2C_UNK gWebRequestState;
    extern u8 data_020ea95c[];
    extern u8 data_020fca88[];
    extern u8 sWebParamHash[];
    extern u8 data_020fcac8[];

    char input[32];
    HashPrefix prefix;
    HexDigits digits;
    s32 state;
    s32 i;
    u8 *target;
    u8 *base;
    s32 len;

    M2C_FIELD(&gWebRequestState, s32 *, 0x8) = -1;
    state = M2C_FIELD(&gWebRequestState, s32 *, 0x4);
    if (state == 1) return;
    if(arg2) goto error;
    switch(state) { case 5:
        if (arg1 == 0x20) {
            target=M2C_FIELD(&gWebRequestState,u8 **,0x58)+20;
            digits=*(HexDigits *)data_020ea95c;
            prefix=*(HashPrefix *)data_020fca88;
            MemCopy(input, arg0, 0x20);
            Sha1Digest(target, prefix.bytes, 0x34);
            for (i = 0; i < 20; i++) {
                M2C_FIELD(&gWebRequestState,u8 **,0x58)[i*2] = digits.bytes[target[i] >>4];
                M2C_FIELD(&gWebRequestState,u8 **,0x58)[i*2+1] = digits.bytes[target[i]&15];
            }
            len = StringLength(sWebParamHash);
            *(M2C_FIELD(&gWebRequestState,u8 **,0x58)-len) = 0x26;
            M2C_FIELD(&gWebRequestState, s32 *, 0x4) = 6;
            goto free_input;
        } else {
            M2C_FIELD(&gWebRequestState, s32 *, 0x4) = 1;
          free_input:
            HeapFree(0, (s32)arg0, 0);
            return;
        }
    break;
    case 7:
        len = StringLength(data_020fcac8);
        if (StringCompareN(arg0, data_020fcac8, len) == 0) {
            HeapFree(0, (s32)arg0, 0);
            M2C_FIELD(&gWebRequestState, s32 *, 0x4) = 1;
            return;
        } else {
            if (M2C_FIELD(&gWebRequestState, s32 *, 0x60) != 0) {
                HeapFree(0, (s32)M2C_FIELD(&gWebRequestState, s32 *, 0x60), 0);
            }
            M2C_FIELD(&gWebRequestState, s32 **, 0x60) = (s32 *)arg0;
            M2C_FIELD(&gWebRequestState, s32 *, 0x64) = (s32)arg1;
            M2C_FIELD(&gWebRequestState, s32 *, 0x4) = 8;
            return;
        }
    break;
    }
    return;
error:
    M2C_FIELD(&gWebRequestState,s32 *,4)=1;
}
#pragma pop
/* Seed the WFC request-body obfuscation PRNG with the body's byte-sum
 * `checksum`, repeating it in both 16-bit halves of the state. */
void WebPrngSeed(s32 checksum) {
    extern s32 sWebPrngState;
    sWebPrngState = checksum | (checksum << 0x10);
}

/* Advance the WFC request-body obfuscation PRNG (a linear congruential
 * generator) one step and return the next byte, bits 16..23 of its state. */
s32 WebPrngNextByte(void) {
    extern M2C_UNK gWebRequestState;
    extern s32 sWebPrngState;
    sWebPrngState = (M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PRNG_MUL) * sWebPrngState +
                     M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PRNG_ADD)) %
                    M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PRNG_MOD);
    return (sWebPrngState >> 16) & 255;
}

/* Builds a WFC request body in out: copies the header and payload into a
 * scratch buffer, seeds the obfuscation PRNG with their byte sum, XORs the
 * payload with it, prefixes the checksum word and base64-encodes the lot.
 * Returns 2 when the scratch buffer cannot be allocated. */
s32 EncodeWfcRequestBody(u8 *out, u8 *header, u32 headerLen, u8 *payload, u32 payloadLen) {
    extern M2C_UNK gWebRequestState;
    u8 *data;
    u32 checksum;
    u32 totalLen;
    s32 i, checksumIndex, encodeIndex;
    u8 *HeapAlloc(s32, s32);
    void WebPrngSeed(s32);
    s32 WebPrngNextByte(void);
    void Base64Encode(u8 *, u8 *, s32, s32);

    totalLen = payloadLen + headerLen;
    checksum = 0;
    data = HeapAlloc(0, totalLen + 4);
    if (data == 0) return 2;
    for (i = 0; i < headerLen; i++) data[i + 4] = header[i];
    for (i = 0; i < payloadLen; i++) data[headerLen + i + 4] = payload[i];
    for (checksumIndex = 0; checksumIndex < totalLen; checksumIndex++) checksum += data[checksumIndex + 4];
    WebPrngSeed(checksum);
    for (encodeIndex = 0; encodeIndex < totalLen; encodeIndex++) {
        data[encodeIndex + 4] ^= WebPrngNextByte();
    }
    checksum ^= M2C_FIELD(&gWebRequestState, u32 *, WEB_REQ_CHECK_KEY);
    data[0] = checksum >> 24;
    data[1] = checksum >> 16;
    data[2] = checksum >> 8;
    data[3] = checksum;
    Base64Encode(data, out, totalLen + 4, 2);
    HeapFree(0, (s32)data, 0);
    out[Base64EncodedLength(totalLen + 4)] = 0;
    return 0;
}

#pragma scheduling off
void func_02047750(s32 arg0) { M2C_UNK *p; extern M2C_UNK gWebRequestState,data_020fcad0,data_020fcaf8; M2C_FIELD(&gWebRequestState,s32 *,8)=-1; M2C_FIELD(&gWebRequestState,s32 *,0x54)=0; M2C_FIELD(&gWebRequestState,s32 *,0x58)=0; p=arg0?&data_020fcad0:&data_020fcaf8; M2C_FIELD(&gWebRequestState,s32 *,0x5c)=0; M2C_FIELD(&gWebRequestState,s32 *,0x60)=0; M2C_FIELD(&gWebRequestState,s32 *,0x64)=0; M2C_FIELD(&gWebRequestState,M2C_UNK **,0)=p; BeginWebRequest(0); M2C_FIELD(&gWebRequestState,s32 *,4)=3; }
#pragma scheduling reset
/* Advance the WFC web request one step and return its phase: send the put.asp
   request (WEB_REQ_PUT_SEND) and wait for its reply (WEB_REQ_PUT_WAIT), then send
   the follow-up get.asp request (WEB_REQ_GET_SEND) and wait for its reply
   (WEB_REQ_GET_WAIT); the reply handlers move the phase on.  A request that fails
   to start or a network error falls back to WEB_REQ_FAILED. */
s32 StepWebRequest(void) {
    extern M2C_UNK gWebRequestState;
    void WebRequestProgress(void);
    void WebRequestComplete(void *, u32, s32);
    M2C_UNK HttpGetStart(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 PumpWebRequest(void);

    switch (M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE)) {
    case WEB_REQ_PUT_SEND:
        {
            M2C_UNK r = HttpGetStart(M2C_FIELD(&gWebRequestState, M2C_UNK *, WEB_REQ_BUFFER), (M2C_UNK)0, (M2C_UNK)0,
                          (M2C_UNK)WebRequestProgress, (M2C_UNK)WebRequestComplete, (M2C_UNK)0);
            M2C_FIELD(&gWebRequestState, M2C_UNK *, WEB_REQ_RESULT) = r;
            if ((s32)r >= 0) {
                M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_PUT_WAIT;
            } else {
                M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_FAILED;
            }
        }
        break;
    case WEB_REQ_PUT_WAIT:
        if (PumpWebRequest() == 0) {
            M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_FAILED;
        }
        break;
    case WEB_REQ_GET_SEND:
        {
            M2C_UNK r = HttpGetStart(M2C_FIELD(&gWebRequestState, M2C_UNK *, WEB_REQ_BUFFER), (M2C_UNK)0, (M2C_UNK)0,
                          (M2C_UNK)WebRequestProgress, (M2C_UNK)WebRequestComplete, (M2C_UNK)0);
            M2C_FIELD(&gWebRequestState, M2C_UNK *, WEB_REQ_RESULT) = r;
            if ((s32)r >= 0) {
                M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_GET_WAIT;
            } else {
                M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_FAILED;
            }
        }
        break;
    case WEB_REQ_GET_WAIT:
        if (PumpWebRequest() == 0) {
            M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = WEB_REQ_FAILED;
        }
        break;
    case WEB_REQ_DONE:
    default:
        break;
    }
    return M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE);
}

s32 StepWebRequest(void);

/* Free the WFC web request's formatted request buffer and response payload and
 * release its ghttp reference, returning the request to its idle phase. */
void ResetWebRequest(void) {
    extern M2C_UNK gWebRequestState;
    M2C_UNK HeapFree(s32,s32,s32);
    s32 buffer;
    buffer = M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_BUFFER);
    if (buffer) {
        HeapFree(0, buffer, 0);
        M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_BUFFER) = 0;
    }
    buffer = M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PAYLOAD);
    if (buffer) {
        HeapFree(0, buffer, 0);
        M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PAYLOAD_SIZE) = 0;
        M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PAYLOAD) = 0;
    }
    EndWebRequest();
    M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PHASE) = 2;
}

/* Report the payload of the last completed WFC web request: its pointer is
 * returned and its byte size is written to `sizeOut`. */
s32 GetWebResponseBody(s32 *sizeOut) {
    extern M2C_UNK gWebRequestState;
    *sizeOut = M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PAYLOAD_SIZE);
    return M2C_FIELD(&gWebRequestState, s32 *, WEB_REQ_PAYLOAD);
}

/* Builds the Nintendo WFC put.asp request into gWebRequestState: formats the
 * base URL with the player id and a hash placeholder, then base64-encodes the
 * 20-byte header plus the payload after "&data=". Returns 0 on success, 2 when
 * the buffer cannot be allocated, and 3 when the request builder is not ready. */
s32 BuildWebPutRequest(s32 playerId, s32 sourceId, s32 field2, s32 field3, s32 payload, void *payloadSize) {
    extern M2C_UNK gWebRequestState;
    extern M2C_UNK sWebParamData;
    extern M2C_UNK sWebHashPlaceholder;
    extern unsigned char sWebParamHash[];
    extern M2C_UNK sWebParamPid;
    extern M2C_UNK sWebPutPath;
    extern M2C_UNK data_020fca68;
    extern M2C_UNK sWebEmptySuffix;
    extern M2C_UNK sWebRequestFormat;
    M2C_UNK StringFormat(M2C_UNK, M2C_UNK, ...);

    s32 dataBase64Len;
    void *buffer;
    u32 header[5];
    char pidText[16];
    s32 lenDataParam, lenHashPlaceholder, lenHashParam, lenPidText;
    s32 lenPidParam, lenPath, lenBase, lenSuffix;
    s32 totalLen;
    s32 formattedLen;
    s32 lenDataParam2, lenHashPlaceholder2;
    s32 encodeResult;
    s32 lenHashParam2;

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x0c) != 1) {
        return 3;
    }

    if (M2C_FIELD(&gWebRequestState, s32 *, 0x54) != 0) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
    }
    dataBase64Len = Base64EncodedLength((u8 *)payloadSize+0x18);
    lenDataParam = StringLength(&sWebParamData);
    lenHashPlaceholder = StringLength(&sWebHashPlaceholder);
    lenHashParam = StringLength(sWebParamHash);
    lenPidText = StringLength(func_0206f8b8((void *)sourceId,pidText,10));
    lenPidParam = StringLength(&sWebParamPid);
    lenPath = StringLength(&sWebPutPath);
    lenBase = StringLength(M2C_FIELD(&gWebRequestState,void **,0));
    lenSuffix = StringLength(&data_020fca68);
    totalLen = dataBase64Len + (lenDataParam + (lenHashPlaceholder + (lenHashParam + (lenPidText + (lenPidParam + (lenPath + (lenBase + lenSuffix)))))));
    buffer = HeapAlloc(0, totalLen + 1);
    M2C_FIELD(&gWebRequestState, void **, 0x54) = buffer;
    if (buffer == 0) {
        return 2;
    }

    StringFormat(buffer, &sWebRequestFormat,
                    M2C_FIELD(&gWebRequestState, s32 *, 0x00),
                    &data_020fca68,
                    &sWebPutPath, sourceId, &sWebHashPlaceholder, &sWebEmptySuffix);

    buffer=M2C_FIELD(&gWebRequestState,void **,0x54);
    formattedLen = StringLength(buffer);
    M2C_FIELD(&gWebRequestState, void **, 0x5c) = (void *)((u8 *)buffer + formattedLen);

    lenDataParam2 = StringLength(&sWebParamData);
    lenHashPlaceholder2 = StringLength(&sWebHashPlaceholder);
    M2C_FIELD(&gWebRequestState, s32 *, 0x58) =
        (s32)M2C_FIELD(&gWebRequestState, void **, 0x5c) - lenDataParam2 - lenHashPlaceholder2;

    header[0] = (u32)sourceId;
    header[1] = (u32)field2;
    header[2] = (u32)playerId;
    header[3] = (u32)field3;
    header[4] = (u32)payloadSize;

    encodeResult = EncodeWfcRequestBody(M2C_FIELD(&gWebRequestState, void **, 0x5c), header, 0x14, (void *)payload, (s32)payloadSize);
    if (encodeResult == 2) {
        HeapFree(0, M2C_FIELD(&gWebRequestState, s32 *, 0x54), 0);
        M2C_FIELD(&gWebRequestState, s32 *, 0x54) = 0;
        return 2;
    } else {
        lenHashParam2 = StringLength(sWebParamHash);
        *(u8 *)((u8 *)M2C_FIELD(&gWebRequestState, void **, 0x58) - lenHashParam2) = 0;
        M2C_FIELD(&gWebRequestState, s32 *, 0x04) = 4;
        return 0;
    }
}

