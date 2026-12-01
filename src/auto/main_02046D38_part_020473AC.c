/* Split from main_02046D38.c; original range 0x020473AC–0x020475B8. */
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
s32 StepWebRequest(void);

s32 StepWebRequest(void);

/* Free the WFC web request's formatted request buffer and response payload and
 * release its ghttp reference, returning the request to its idle phase. */
void ResetWebRequest(void);

/* Report the payload of the last completed WFC web request: its pointer is
 * returned and its byte size is written to `sizeOut`. */
s32 GetWebResponseBody(s32 *sizeOut);

/* Builds the Nintendo WFC put.asp request into gWebRequestState: formats the
 * base URL with the player id and a hash placeholder, then base64-encodes the
 * 20-byte header plus the payload after "&data=". Returns 0 on success, 2 when
 * the buffer cannot be allocated, and 3 when the request builder is not ready. */
s32 BuildWebPutRequest(s32 playerId, s32 sourceId, s32 field2, s32 field3, s32 payload, void *payloadSize);

