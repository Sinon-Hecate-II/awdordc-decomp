/* Split from main_02046D38.c; original range 0x020477AC–0x02047B84. */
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
u64 EncodeWfcProfileCode(u32 seed,u32 mac,u32 flag,u32 type);

#pragma opt_common_subs on
s32 BuildWfcProfile(void *arg0);
/* Build a fresh WFC profile record into a local scratch record and upload it
 * over the FIFO, using `workBuffer` as the transfer scratch space.
 * Returns 1 when the upload finished. */
s32 CreateWfcProfile(s32 workBuffer);

/* Copy the console's generated profile code into both id fields of the local
 * profile record and upload the record over the FIFO, using `workBuffer` as the
 * transfer scratch space.  Returns 1 when the transfer finished. */
s32 UploadWfcProfileRecord(Unk046State *profile, s32 workBuffer);

#pragma opt_propagation off
#pragma opt_common_subs off
s32 func_0204712c(void *arg0);
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Read the console's WFC profile into `ids`: copy the friend code and the
   generated profile code out of the raw profile record, and report whether the
   friend code is set. */
void GetWfcProfileIds(WfcProfileIds *ids);

/* True when the local WFC profile holds no code: both the console's friend code
 * and the profile code generated from its seed are zero. */
s32 IsWfcProfileEmpty(void);

/* Bytes of base64 text `byteCount` input bytes encode to: one 4-character group
 * per 3 input bytes, a final partial group padded to a whole one. */
u32 Base64EncodedLength(u32 byteCount);

/* ghttp progress callback registered for the WFC profile web requests: the
 * game only needs the completion callback, so progress updates are ignored. */
void WebRequestProgress(void);

#pragma push
#pragma opt_propagation on
void WebRequestComplete(void *arg0, u32 arg1, s32 arg2);
#pragma pop
/* Seed the WFC request-body obfuscation PRNG with the body's byte-sum
 * `checksum`, repeating it in both 16-bit halves of the state. */
void WebPrngSeed(s32 checksum);

/* Advance the WFC request-body obfuscation PRNG (a linear congruential
 * generator) one step and return the next byte, bits 16..23 of its state. */
s32 WebPrngNextByte(void);

/* Builds a WFC request body in out: copies the header and payload into a
 * scratch buffer, seeds the obfuscation PRNG with their byte sum, XORs the
 * payload with it, prefixes the checksum word and base64-encodes the lot.
 * Returns 2 when the scratch buffer cannot be allocated. */
s32 EncodeWfcRequestBody(u8 *out, u8 *header, u32 headerLen, u8 *payload, u32 payloadLen);

#pragma scheduling off
void func_02047750(s32 arg0);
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

