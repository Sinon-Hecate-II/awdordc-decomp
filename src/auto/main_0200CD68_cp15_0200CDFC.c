/* HMAC implementation; the adjacent SHA-1 transform keeps its pre-entry constant pool in a separate assembly unit. */
/* 18 functions from 0x0200CD68 to 0x0200DD40 (main), found by ds-decomp. */
#include "common.h"
#include "hw_div.h"
typedef struct { u16 x,y; } TouchPair;
/* The factory touch calibration kept in the firmware's user-settings block at
 * 0x027FFC80: two sampled raw touch points, each with the screen position it was
 * taken at. */
typedef struct { u8 pad[0x58]; u16 rawX1,rawY1; u8 screenX1,screenY1; u16 rawX2,rawY2; u8 screenX2,screenY2; } TouchCalibrationPoints;
#include "touch_panel.h"
extern HashDescriptor gSha1HashDescriptor;
extern M2C_UNK gTouchDriverState;
void Sha1Init(void *);
void Sha1Update(void *, const void *, s32);
void SHA1_Finalize(void *, void *);
void TP_OnFifoReceive(u32,u32,u32);
typedef struct { u32 x:12; u32 y:12; u32 touch:1; u32 valid:2; u32 unused:5; } TouchPacket;
typedef union { TouchPair pair; TouchPacket bits; } TouchSample;
typedef struct { u16 x,y,touch,valid; } TouchResult;
/* Touch calibration block starting at gTouchDriverState.calXOffset (+0x1C):
 * the per-axis raw offset, range and scale (1<<28 / range). */
typedef struct {
    s32 xOffset; /* +0x00 */
    s32 xRange;  /* +0x04 */
    s32 xScale;  /* +0x08 */
    s32 yOffset; /* +0x0C */
    s32 yRange;  /* +0x10 */
    s32 yScale;  /* +0x14 */
} TouchCalibration;

/* Computes the HMAC-SHA1 (RFC 2104) of `message` under `key` into the 20-byte
 * `digest`, using a private hash descriptor that points the SHA1 state and the
 * inner digest at this function's buffers.  The caller has already copied the
 * key into its own work buffer. */
void HmacSha1(u32 digest,u32 message,u32 messageLength,u32 key,u32 keyLength);

#pragma scheduling off
/* Keyed-hash message authentication (HMAC): when the key is longer than one
 * block it is hashed first, then the inner (0x36) and outer (0x5c) padded keys
 * are built and fed through the descriptor's hash callbacks with the message
 * and the inner digest. */
void Hmac(u8 *digest, u8 *msg, s32 msgLen, u8 *key, s32 keyLen, HashDescriptor *hash) {
    u8 keyHash[64];
    u8 innerPad[64];
    u8 outerPad[64];
    s32 i;
    s32 k;
    u8 *p;
    u8 *p2;
    u8 *q;
    u8 *src;
    s32 j;
    u8 b;
    u8 c;

    k = keyLen;
    src = key;
    if ((digest != NULL) && (msg != NULL) && (msgLen != 0) && (src != NULL) && (k != 0) && (hash != NULL)) {
        if (k > (s32)hash->blockSize) {
            hash->init(hash->context);
            hash->update(hash->context, src, k);
            hash->final(hash->context, keyHash);
            k = hash->digestSize;
            src = keyHash;
        }
        i = 0;
        if (k > 0) {
            p = innerPad;
            do {
                b = src[i];
                i += 1;
                *p = b ^ 0x36;
                p += 1;
            } while (i < k);
        }
        if (i < (s32)hash->blockSize) {
            p = &innerPad[i];
            do {
                *p = 0x36;
                p += 1;
                i += 1;
            } while (i < (s32)hash->blockSize);
        }
        hash->init(hash->context);
        hash->update(hash->context, innerPad, hash->blockSize);
        hash->update(hash->context, msg, msgLen);
        hash->final(hash->context, hash->digest);
        j = 0;
        if (k > 0) {
            p2 = outerPad;
            do {
                c = src[j];
                j += 1;
                *p2 = c ^ 0x5C;
                p2 += 1;
            } while (j < k);
        }
        if (j < (s32)hash->blockSize) {
            q = &outerPad[j];
            do {
                *q = 0x5C;
                q += 1;
                j += 1;
            } while (j < (s32)hash->blockSize);
        }
        hash->init(hash->context);
        hash->update(hash->context, outerPad, hash->blockSize);
        hash->update(hash->context, hash->digest, hash->digestSize);
        hash->final(hash->context, digest);
    }
}
#pragma scheduling reset
void func_0200cfc8(u32 *state,const u8 *data,s32 len);

#pragma push
#pragma opt_global_reg off
void TP_OnFifoReceive(u32 unused,u32 value,u32 error);
#pragma pop
/* Initialize the touch panel driver and register its ARM7 FIFO callback once. */
void TP_Init(void);

#pragma opt_propagation off
/* Build the touch screen calibration from the factory points stored in the
 * firmware's user-settings block: the two raw/screen point pairs are handed to
 * TP_CalculateCalibration, and cal is zeroed when the firmware has no usable
 * points or the calculation fails. */
s32 TP_GetFirmwareCalibration(u16 *cal);
#pragma opt_propagation reset
/* Store the touch screen's calibration offsets and ranges, and use the hardware
 * divider to precompute the per-axis scale factors (1<<28 / range). */
void SetTouchCalibration(s16 *cal);

#pragma opt_propagation off
void func_0200d778(void);
#pragma opt_propagation reset
/* Wait for the touch panel controller's sample command to finish, then copy the
 * raw point (x, y, touch, valid) into `sample`.  Returns 1 when the command
 * failed, 0 when the sample was read. */
s32 TP_ReadTouchSample(u16 *sample);

#pragma opt_instruction_scheduling off
void TP_RequestAutoSamplingStartAsync(s32 arg0, s32 arg1, s32 arg2, u32 arg3);
#pragma opt_instruction_scheduling reset
/* Stop the touch driver's sampling through the ARM7: send command 2 and record
 * the outcome in the driver's command-failed/completed masks (bit 2).  A failed
 * send is also reported to the driver's state callback as error 4. */
void TP_StopSampling(void);
#pragma opt_instruction_scheduling reset
/* Index of the slot the touch driver will store the next sample in. */
u16 TP_GetSampleIndex(void);

#pragma opt_instruction_scheduling off
s32 TP_CalculateCalibration(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8);
#pragma opt_instruction_scheduling reset
extern TouchCalibration gTouchCalibration;

/* Convert the raw touch sample `raw` to calibrated screen coordinates in `out`:
 * an uncalibrated sample is copied through; otherwise each axis is scaled by
 * (raw*4 - offset) * scale >> 22 and clamped (0..255 x, 0..191 y). */
void CalibrateTouchSample(u16 *out, u16 *raw);

/* Spin until none of the touch commands in `commandMask` is still in flight
 * (TouchState.flags3a, one bit per command). */
void TP_WaitBusy(u32 commandMask);

/* Return which of the touch commands in `commandMask` have reported an error
 * (TouchState.flags38 holds one bit per failed command). */
u32 TP_CheckBusy(u32 commandMask);

