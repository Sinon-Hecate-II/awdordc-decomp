/* Split from main_020E4490.c; original range 0x020E4EB0–0x020E5080. */
#include "common.h"
#include "gx.h"
#include "ds3dsprite.h"
#include "battle_map.h"
#include "hw_div.h"

typedef struct {
    u16 unused : 4;
    u16 slot : 3;
} SaveSlotBits;

typedef struct { u32 words[64]; } SaveProgressWords;
typedef struct { u8 bytes[8]; } SaveProgressFlags;

typedef struct { u8 pixels[32]; } Unk020ETile;
typedef struct { u8 count; u8 pad[3]; s32 ptr; } Unk02168Fec;
u16 *LowerBoundU16(u16 *,u16 *,u16 *,u32);
extern s32 gMicTestIpc;

#pragma opt_common_subs off
void InitGameEngine(void);
#pragma opt_common_subs reset
/* Switch both displays on at boot: wait for VBlank, turn on the main engine's
 * display, then enable the sub engine's graphics display. */
void StartDisplay(void);

/* NNS/NitroSDK main loop body, run once per frame by main(): wait for the game
 * frame to be ready, run the input, sound and 3D-sprite updates for every
 * sprite layer, then let the pending frame callback (VBlank) run. */
void NitroMain(void);

/* VBlank interrupt handler.  It saves the hardware divide/square-root registers
 * (a division may be in progress), ticks the VBlank counter, marks the sprite
 * update busy and walks the 3D sprite layers: layer 1 every VBlank, and layers
 * 0/2 plus the bank, VRAM and OAM uploads only when the main loop has already
 * taken the previous frame; otherwise it only blanks the OAM entries the last
 * upload added (ClearLast3DSpriteOamEntries).  It then signals the VBlank
 * event, restores the math registers and waits for the divider to finish. */
void VBlankHandler(void);

/* Resets everything a fresh game session needs before the title screen: the
 * default settings and dialog state, the sprite slot and text tables, the
 * campaign map headers, and both 3D sprite engines (each is put back into
 * graphics display mode and its bank flushed to the hardware).  Afterwards the
 * map's buffers, graphics files and config are set up again. */
void ResetGameState(void);

/* Clear every campaign save record's 8-byte save summary, emptying the slots. */
void ClearAllCampaignSaveHeaders(void);

/* Clear the 8-byte header (the save-slot summary) of save record `record`. */
void ClearSaveRecordHeader(s32 record);

#pragma peephole off
void StoreSaveSlotProgress(s32 arg0);
#pragma peephole reset
/* Start a fresh campaign: reset the map progress records and clear every high
 * event flag (0x60..0x9F), which is where the campaign's story flags live. */
void ResetCampaignProgress(void);

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Loads save slot `slot` from the newest campaign save record and copies its
 * fields into the live progress globals: the slot summary, the per-map progress
 * records, the high event flags and value bytes, and the three map-slot entries. */
void LoadSaveSlotProgress(s32 slot);
#pragma pop
/* Intentionally empty hook run at the end of func_020beabc once the loaded
 * settings snapshot has been copied back into the live global settings. */
void OnSettingsRestoredNoOp(void);

/* True when campaign save slot `slot` holds a record: the count byte at +0x02
 * of the slot's 0x118-byte record in gCampaignSaveRecords is nonzero. */
u8 CampaignSaveSlotInUse(s32 slot);

/* True on the campaign's final battle (story map MAP_ID_STORY_FINAL) while the
 * battle runs in the default mode (the low three bits of gMapConfig clear). */
s32 IsFinalCampaignMap(void);

#pragma push
#pragma opt_common_subs off
s32 func_020e4b9c(u16 key,...);
#pragma pop
/* Binary-search the sorted u16 table [first, last) for the first element not less
 * than *key (std::lower_bound); `unused` is a spare fourth argument. */
u16 *LowerBoundU16(u16 *first, u16 *last, u16 *key, u32 unused);
#pragma opt_propagation reset
/* Acquire the shared username font: count the acquire and load the font on the
 * first one, so every user shares a single decompressed copy. */
void AcquireUsernameFont(void);

/* Release one acquire of the shared username font; the last release frees the
 * decompressed glyphs and leaves the cache empty. */
void ReleaseUsernameFont(void);

void DrawGlyphString(u16 *keys,u32 dst,u32 map,u32 pal,u16 x,u16 y,u32 tileArg);

/* Advance and confirm a menu button: update its sprite, and when its owner
 * reports a click (or the button's alternate frame is enabled while the owner is
 * pressed), or A is pressed, play the click sound, step the sprite to the pressed
 * frame with a fresh press timer and resume the owning object's animation. */
void ConfirmMenuButton(void *menu);

#pragma scheduling off
/* Tick the mic test's measurement timer: decrement it (not below zero) and, when
 * it reaches zero, end the running measurement by clearing its flag and setting
 * the "measurement requested" flag.  Returns 1 once the window ended, else 0. */
s32 TickMicTestTimer(MicTestScreen *screen);
#pragma scheduling reset
/* Start the ARM7 transfer that fills the microphone sample buffer and mark the
 * mic test screen as measuring. */
void StartMicTestSampleTransfer(MicTestScreen *screen);

#pragma scheduling off
#pragma opt_common_subs off
#pragma opt_propagation off
void func_020e4eb0(void *arg0) {
    void DC_InvalidateRange(void *, s32);
    s32 Divide(s32, s32);
    void AddSprite(s32, s32, s32, s32, s32);
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 gMicTestIpc;
    extern u8 gSpriteDesc32x32[];

    u8 cond;
    u8 idx;
    s32 nidx;
    u8 *r3p;
    u8 *r2p;
    s32 saved;
    u8 *arr;
    u8 b;
    u32 i;
    u32 maxv;
    u8 t;
    s32 tier;
    u32 sum;
    u8 *p;
    s32 divres;
    register s32 mask;
    register s32 *enginePtr;
    register s32 kind, scale, r8v, r9v, r10, fullmask;
    u16 a0;
    u16 **eng;
    u16 *base;
    u32 sh;
    u16 arg2;

    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;

    cond = (*(volatile s16 *)((char *)arg0 + 0x3e) == 0);
    if (!cond) goto skip_all;

    arr = (u8 *)gMicTestIpc;
    DC_InvalidateRange(arr, 0x20);

    maxv = 0;
    i = 0;
    do {
        b = arr[i];
        if (b >= 0x15 && b <= 0xea) {
            t = b;
            if (b < 0x80) {
                t = (u8)(0x100 - b);
            }
            if (maxv < t) {
                maxv = t;
            }
        }
        i = i + 1;
    } while (i < 0x20);

    if (maxv > 0xd0) tier = 4;
    else if (maxv > 0xbb) tier = 3;
    else if (maxv > 0xa3) tier = 2;
    else if (maxv > 0x8d) tier = 1;
    else tier = 0;

    idx = ((u8 *)arg0)[0x40];
    r3p = (u8 *)arg0 + 0x41;
    r2p = (u8 *)arg0 + 0x4b;
    ((u8 *)arg0 + idx)[0x41] = (u8)tier;

    idx = ((u8 *)arg0)[0x40];
    nidx = idx + 1;
    if ((u8)(((u8 *)arg0)[0x40] = nidx) >= 0x0a) {
        ((u8 *)arg0)[0x40] = 0;
    }

    sum = 0;
    p = r3p;
    if (p != r2p) {
        do {
            sum += *p;
            p++;
        } while (p != r2p);
    }

    divres = Divide(sum, 10);
    r10 = divres;
    if (r10 > 3) {
        r10 = 3;
    } else if (r10 < 0) {
        r10 = 0;
    }

    r8v = 0x50;
    r9v = 0;
    if (r10 > 0) {
        fullmask = 0x3ff;
        enginePtr = &gCur3DSpriteEngine;
        scale = 0x140;
        mask = fullmask - 0x200;
        kind = 0x11;
        do {
            eng = (u16 **)*enginePtr;
            a0 = (u16)(r8v & mask);
            base = eng[0];
            sh = ((u32)base[0] << 17) >> 30;
            arg2 = (u16)((fullmask & (scale >> sh)) | 0x6000);
            AddSprite(a0, 0x28, arg2, (s32)gSpriteDesc32x32, kind);

            r9v = (r9v + 1) & 0xff;
            r8v = (s16)(r8v + 0x20);
        } while (r9v < r10);
    }

skip_all:
    gCur3DSpriteEngine = saved;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma scheduling reset
