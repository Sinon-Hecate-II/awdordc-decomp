/* Split from main_020E4490.c; original range 0x020E4570–0x020E4870. */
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
void StartDisplay(void) {
    M2C_UNK GX_TurnOnDisplay();
    M2C_UNK WaitForVBlank();
    WaitForVBlank();
    GX_TurnOnDisplay();
    REG_DISPCNT_SUB |= DISPCNT_DISPLAY_MODE_GRAPHICS;
}

/* NNS/NitroSDK main loop body, run once per frame by main(): wait for the game
 * frame to be ready, run the input, sound and 3D-sprite updates for every
 * sprite layer, then let the pending frame callback (VBlank) run. */
void NitroMain(void) {
extern u8 gFramePending;
extern s32 gFrameCounter;
extern void (*gFrameEndCallback)(void);
void SoundEngineStartFrameTimer(void);
void func_0208184c(void);
void UpdateTouchInput(void);
void Sound_UpdateDriverIfEnabled(void);
void CreateSleepRequestSprite(void);
void IncrementPlayTime(void);
void UpdateSpriteSlots(void);
void DrawSpriteSlots(void);
void func_0209db48(void);
void SoundEngineUpdateTimers(void);
void GetSpriteLayerHead(int);
void Update3DSpriteObject(void);
void OS_WaitIrq(int,int);
if (!gFramePending) return;
gFrameEndCallback=0;
SoundEngineStartFrameTimer();
gFrameCounter++;
func_0208184c(); UpdateTouchInput(); Sound_UpdateDriverIfEnabled(); CreateSleepRequestSprite();
GetSpriteLayerHead(3);Update3DSpriteObject();
GetSpriteLayerHead(4);Update3DSpriteObject();
GetSpriteLayerHead(5);Update3DSpriteObject();
GetSpriteLayerHead(6);Update3DSpriteObject();
GetSpriteLayerHead(7);Update3DSpriteObject();
GetSpriteLayerHead(8);Update3DSpriteObject();
IncrementPlayTime();UpdateSpriteSlots();DrawSpriteSlots();
GetSpriteLayerHead(9);Update3DSpriteObject();
GetSpriteLayerHead(10);Update3DSpriteObject();
func_0209db48();
if(gFrameEndCallback) gFrameEndCallback();
gFramePending=0;
SoundEngineUpdateTimers();
OS_WaitIrq(1,1);
}

/* VBlank interrupt handler.  It saves the hardware divide/square-root registers
 * (a division may be in progress), ticks the VBlank counter, marks the sprite
 * update busy and walks the 3D sprite layers: layer 1 every VBlank, and layers
 * 0/2 plus the bank, VRAM and OAM uploads only when the main loop has already
 * taken the previous frame; otherwise it only blanks the OAM entries the last
 * upload added (ClearLast3DSpriteOamEntries).  It then signals the VBlank
 * event, restores the math registers and waits for the divider to finish. */
void VBlankHandler(void) {
    void Upload3DSpriteOam(void);
    void ClearLast3DSpriteOamEntries(void);
    M2C_UNK Apply3DSpriteBanks();
    void Update3DSpriteVram(void);
    void GetSpriteLayerHead(int);
    void Update3DSpriteObject(void);
    void func_0200d248(void *);
    void func_0200d288(void *);
    extern int gOsArea;
    extern unsigned char gFramePending;
    extern unsigned char gSpriteUpdateBusy;
    extern int gVBlankCount;
    int savedMathState[7];

    volatile int *vblankCount = &gVBlankCount;
    func_0200d248(savedMathState);
    (*(volatile unsigned char *)&gSpriteUpdateBusy) = 1;
    ++*vblankCount;
    if ((*(volatile unsigned char *)&gFramePending) == 0) {
        GetSpriteLayerHead(0);
        Update3DSpriteObject();
    }
    GetSpriteLayerHead(1);
    Update3DSpriteObject();
    if ((*(volatile unsigned char *)&gFramePending) == 0) {
        GetSpriteLayerHead(2);
        Update3DSpriteObject();
        Apply3DSpriteBanks();
        Update3DSpriteVram();
        Upload3DSpriteOam();
        (*(volatile unsigned char *)&gFramePending) = 1;
    } else {
        ClearLast3DSpriteOamEntries();
    }
    (*(volatile unsigned char *)&gSpriteUpdateBusy) = 0;
    M2C_FIELD(&gOsArea, s32 *, OS_AREA_EVENT_FLAGS) = (M2C_FIELD(&gOsArea, s32 *, OS_AREA_EVENT_FLAGS) | OS_EVENT_VBLANK);
    func_0200d288(savedMathState);
    while (REG_DIVCNT & DIVCNT_BUSY) {
    }
}

/* Resets everything a fresh game session needs before the title screen: the
 * default settings and dialog state, the sprite slot and text tables, the
 * campaign map headers, and both 3D sprite engines (each is put back into
 * graphics display mode and its bank flushed to the hardware).  Afterwards the
 * map's buffers, graphics files and config are set up again. */
void ResetGameState(void) {
    M2C_UNK Apply3DSpriteBanks();
    M2C_UNK ResetCurrentMapBlocks();
    M2C_UNK ResetTextLabelSlots();
    M2C_UNK ResetTextState();
    M2C_UNK ResetDialogUI();
    M2C_UNK QueueDialogSequenceUpdate();
    M2C_UNK ResetMapConfig();
    M2C_UNK ResetScreenStates();
    M2C_UNK ApplyScreenMode(M2C_UNK);
    M2C_UNK ResetSpriteSlots();
    M2C_UNK InitDefaultGameSettings();
    M2C_UNK ClearCampaignMapHeaders();
    M2C_UNK ResetMapListsAndGraphics();
    M2C_UNK ClearUnitMoveSlots();
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    s32 savedEngine;
    s32 engine;
    s32 screen;

    InitDefaultGameSettings();
    ResetDialogUI();
    ResetSpriteSlots();
    ResetTextState();
    ResetTextLabelSlots();
    ClearCampaignMapHeaders();
    ResetScreenStates();
    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        ApplyScreenMode(DS3D_DISPLAY_GRAPHICS);
        Apply3DSpriteBanks();
        screen += 1;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
    ResetCurrentMapBlocks();
    ResetMapListsAndGraphics();
    ResetMapConfig();
    ClearUnitMoveSlots();
    QueueDialogSequenceUpdate();
}

/* Clear every campaign save record's 8-byte save summary, emptying the slots. */
void ClearAllCampaignSaveHeaders(void) {
    void ClearSaveRecordHeader(s32);
    s32 record;

    record = 0;
    do {
        ClearSaveRecordHeader(record);
        record += 1;
    } while (record < CAMPAIGN_RECORD_COUNT);
}

/* Clear the 8-byte header (the save-slot summary) of save record `record`. */
void ClearSaveRecordHeader(s32 record) {
extern u8 gCampaignSaveRecords[];
u32 *header=(u32 *)(gCampaignSaveRecords+record*0x118);
header[0]&=~15;
header[0]&=~240;
header[1]&=0xffff0000;
header[1]=(u16)header[1];
header[0]&=~0xff00;
header[0]&=~0xff0000;
header[0]&=~0xff000000;
}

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
void func_020e4eb0(void *arg0);
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma scheduling reset
