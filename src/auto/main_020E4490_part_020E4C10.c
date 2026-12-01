/* Split from main_020E4490.c; original range 0x020E4C10–0x020E4CD8. */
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
u16 *LowerBoundU16(u16 *first, u16 *last, u16 *key, u32 unused) {
    s32 count = last - first;

    while (count > 0) {
        s32 half = count / 2;
        u16 *mid = first + half;
        if (*mid < *key) {
            half++;
            first = mid + 1;
            count -= half;
        } else {
            count = half;
        }
    }
    return first;
}
#pragma opt_propagation reset
/* Acquire the shared username font: count the acquire and load the font on the
 * first one, so every user shares a single decompressed copy. */
void AcquireUsernameFont(void) {
    s32 LoadDecompressedFile(M2C_UNK *, M2C_UNK);
    extern M2C_UNK sUsernameFontPath;
    extern M2C_UNK gUsernameFontCache;
    u8 refCount;

    refCount = ((UsernameFontCache *) &gUsernameFontCache)->refCount;
    ((UsernameFontCache *) &gUsernameFontCache)->refCount = (u8) (refCount + 1);
    if (refCount != 0) {
        return;
    }
    ((UsernameFontCache *) &gUsernameFontCache)->glyphs = (void *) LoadDecompressedFile(&sUsernameFontPath, 1);
}

/* Release one acquire of the shared username font; the last release frees the
 * decompressed glyphs and leaves the cache empty. */
void ReleaseUsernameFont(void) {
    M2C_UNK HeapFreeBlock(s32);
    extern M2C_UNK gUsernameFontCache;
    u32 refCount;

    refCount = ((UsernameFontCache *) &gUsernameFontCache)->refCount - 1;
    ((UsernameFontCache *) &gUsernameFontCache)->refCount = (u8) refCount;
    if (refCount & 0xFF) {
        return;
    }
    HeapFreeBlock((s32) ((UsernameFontCache *) &gUsernameFontCache)->glyphs);
    ((UsernameFontCache *) &gUsernameFontCache)->glyphs = 0;
}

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
void func_020e4eb0(void *arg0);
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma scheduling reset
