/* Split from main_02081400.c; original range 0x02081400–0x0208184C. */
#include "common.h"
#include "ds3dsprite.h"
#include "gx.h"

typedef struct DS3DSpritePreset {
    u8 mode;
    u8 mainScreenEnabled;
    u8 firstLayer : 4;
    u8 secondLayer : 4;
    u8 mainScreenLayer;
} DS3DSpritePreset;

typedef struct DS3DSpritePresetFlags {
    u16 mode : 3;
    u16 reserved : 9;
    u16 firstLayer : 1;
    u16 secondLayer : 2;
    u16 reservedTop : 1;
} DS3DSpritePresetFlags;

typedef struct DS3DSpritePresetFlagRef {
    DS3DSpritePresetFlags *flags;
} DS3DSpritePresetFlagRef;

/* Load the file at `path` and copy its first `size` bytes into the main OBJ
 * extended palette at byte `offset`, then free the loaded buffer. */
void LoadFileToObjExtPalette(s32 path, s32 paletteOffset, s32 size) {
    M2C_UNK CopyMainOBJExtPalette(s32, s32, s32);
    s32 data;

    data = LoadFileToBuffer(path, 0);
    DC_FlushRange(data, size);
    CopyMainOBJExtPalette(data, paletteOffset, size);
    HeapFreeBlock(data);
}

/* Load the file at `path`, flush it, and queue a copy of its first `size` bytes
 * into the main OBJ extended palette at byte `paletteOffset`; the loaded buffer
 * is freed once the queued copy has run. */
void QueueFileToObjExtPalette(s32 path, s32 paletteOffset, s32 size) {
    M2C_UNK DC_FlushRange(s32, M2C_UNK);
    M2C_UNK QueueMainOBJExtPaletteCopy(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 LoadFileToBuffer(M2C_UNK, M2C_UNK);
    s32 data;

    data = LoadFileToBuffer(path, 0);
    DC_FlushRange(data, size);
    QueueMainOBJExtPaletteCopy(data, paletteOffset, size, 1);
}

void LoadFileAndDrawTilemapBlock(M2C_UNK path, M2C_UNK tilemap, M2C_UNK tileOffset, M2C_UNK palette) {
    M2C_UNK DrawTilemapBlock(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 fileBuffer;

    /* Load the raw tilemap block, draw it into the destination tilemap, and release the temporary buffer. */
    fileBuffer = LoadFileToBuffer(path, 0);
    DrawTilemapBlock(fileBuffer, tilemap, tileOffset, palette);
    HeapFreeBlock(fileBuffer);
}

/* Load the decompressed file at `path` into a buffer and draw it as a tile block
 * into `tilemap`, using `tileBase` and `palette`, then free the buffer. */
void LoadDecompressedFileAndDrawTilemapBlock(s32 path, M2C_UNK tilemap, M2C_UNK tileBase, M2C_UNK palette) {
    s32 data;

    data = LoadDecompressedFile(path, 0);
    DrawTilemapBlock(data, tilemap, tileBase, palette);
    HeapFreeBlock(data);
}

/* Open the NARC archive at `path`: load the archive file into the shared buffer
 * and initialise the archive handle under the name "ARC".  Returns 1 when the
 * archive is open, 0 when it could not be. */
u8 OpenNarcArchive(M2C_UNK path) {
    s32 InitNarcArchive(M2C_UNK *, M2C_UNK *, s32);
    extern M2C_UNK gNarcArchiveName;
    extern s32 gNarcFileData;
    extern M2C_UNK gNarcArchive;
    u8 opened;
    gNarcFileData = LoadFileToBuffer(path, 0);
    if (InitNarcArchive(&gNarcArchive, &gNarcArchiveName, gNarcFileData) != 0) {
        opened = 1;
    } else {
        opened = 0;
    }
    return opened;
}

/* Close the NARC archive opened by OpenNarcArchive: release the archive handle
 * and free the image buffer it was loaded into.  Does nothing when there is no
 * open archive. */
void CloseNarcArchive(void) {
    M2C_UNK CloseArchive(M2C_UNK *);
    extern s32 gNarcFileData;
    extern M2C_UNK gNarcArchive;

    if (gNarcFileData == 0) {
        return;
    }
    CloseArchive(&gNarcArchive);
    HeapFreeBlock(gNarcFileData);
    gNarcFileData = 0;
}

/* Size in bytes of the NARC member whose name the caller just set up:
 * BuildNarcPath assembles its path (picking the name up from r0) and GetFileSize
 * opens it and returns its length.  The map-background loader switches on it to
 * tell a 0x100-byte palette from a 0x200-byte one. */
s32 GetNarcMemberSize(void) {
    M2C_UNK GetFileSize();
    M2C_UNK BuildNarcPath();
    BuildNarcPath();
    return GetFileSize();
}

/* Load the NARC member at `memberPath` into `dest` and return the number of bytes
 * loaded (0 after halting the system when the member cannot be read). */
s32 LoadNarcFileRaw(void *memberPath, void *dest) {
    return LoadFileToAddress(BuildNarcPath(memberPath), dest);
}

/* Decompress the NARC member at `memberPath` into `dest` and return what
 * LoadDecompressedFileTo returns (the decompressed size, or 0 when it fails). */
s32 LoadNarcFileDecompressed(void *memberPath, void *dest) {
    return LoadDecompressedFileTo(BuildNarcPath(memberPath), dest);
}

/* Decompress the NARC member at `memberPath` into a newly allocated persistent
 * buffer and return it. */
s32 LoadNarcMemberToBuffer(void *memberPath) {
    s32 BuildNarcPath(M2C_UNK);
    s32 LoadDecompressedFile(s32, M2C_UNK);
    return LoadDecompressedFile(BuildNarcPath((M2C_UNK)memberPath), 1);
}

/* Allocate `size` bytes and load the NARC member at `memberPath` into them,
 * returning the buffer (0 when the member cannot be read). */
s32 LoadNarcFileToNewBuffer(void *memberPath, void *size) {
    return LoadFileToNewBuffer(BuildNarcPath(memberPath), size);
}

/* Copy `size` bytes at `offset` of the NARC member `memberPath` into `dest`.
 * Returns what ReadFileSection returns: 0 after halting the system when the
 * member cannot be read, 1 on success. */
void LoadNarcFileSection(M2C_UNK memberPath, M2C_UNK dest, M2C_UNK offset, M2C_UNK size) {
    s32 BuildNarcPath(M2C_UNK);
    void ReadFileSection(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    ReadFileSection(BuildNarcPath(memberPath), dest, offset, size);
}

/* Load the NARC member at `memberPath` into the 3D sprite engine's palette
 * buffer at byte `paletteOffset`, `size` bytes long. */
void LoadNarcFileToSpriteBuffer(M2C_UNK memberPath, M2C_UNK paletteOffset, M2C_UNK size) {
    s32 BuildNarcPath(M2C_UNK);
    M2C_UNK LoadFileToSpriteBuffer(s32, M2C_UNK, M2C_UNK);
    LoadFileToSpriteBuffer(BuildNarcPath(memberPath), paletteOffset, size);
}

/* Load the NARC member at `memberPath` into the main or sub engine's BG extended
 * palette (`paletteSlot`), at byte `offset`, `size` bytes long. */
void LoadNarcFileToBGExtPltt(M2C_UNK memberPath, M2C_UNK paletteSlot, M2C_UNK offset, M2C_UNK size) {
    s32 BuildNarcPath(M2C_UNK);
    void LoadFileToBGExtPltt(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    LoadFileToBGExtPltt(BuildNarcPath(memberPath), paletteSlot, offset, size);
}

/* Queue a copy of the NARC member at `memberPath` into the main or sub engine's
 * BG extended palette (`paletteSlot`) at byte `offset`, `size` bytes long; the copy
 * runs on the next palette upload. */
void QueueNarcFileToBGExtPltt(M2C_UNK memberPath, M2C_UNK paletteSlot, M2C_UNK offset, M2C_UNK size) {
    s32 BuildNarcPath(M2C_UNK);
    void QueueFileToBGExtPltt(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    QueueFileToBGExtPltt(BuildNarcPath(memberPath), paletteSlot, offset, size);
}

/* Load the NARC member at `memberPath` into the main OBJ extended palette at
 * byte `paletteOffset`, `size` bytes long. */
void LoadNarcFileToObjExtPalette(M2C_UNK memberPath, M2C_UNK paletteOffset, M2C_UNK size) {
    s32 BuildNarcPath(M2C_UNK);
    void LoadFileToObjExtPalette(M2C_UNK, M2C_UNK, M2C_UNK);
    LoadFileToObjExtPalette(BuildNarcPath(memberPath), paletteOffset, size);
}

/* Decompress the NARC member at `memberPath` and upload it into the texture bank
 * at `destOffset`; returns the decompressed size in bytes. */
s32 LoadNarcFileToTextureBank(void *memberPath, void *destOffset) {
    return LoadFileToTextureBank(BuildNarcPath(memberPath), destOffset);
}

/* Load the NARC member at `memberPath` and draw it as a tile block into
 * `tilemap` at tile `tileOffset` with `palette`. */
void LoadNarcFileAndDrawTilemapBlock(M2C_UNK memberPath, M2C_UNK tilemap, M2C_UNK tileOffset, M2C_UNK palette) {
    s32 BuildNarcPath(M2C_UNK);
    void LoadFileAndDrawTilemapBlock(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    LoadFileAndDrawTilemapBlock(BuildNarcPath(memberPath), tilemap, tileOffset, palette);
}

/* Load the decompressed NARC member at `memberPath` and draw it as a tilemap
 * block into `tilemap`, using `tileBase` and `palette`. */
void LoadNarcFileDecompressedAndDrawTilemapBlock(M2C_UNK memberPath, M2C_UNK tilemap, M2C_UNK tileBase, M2C_UNK palette) {
    s32 BuildNarcPath(M2C_UNK);
    void LoadDecompressedFileAndDrawTilemapBlock(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    LoadDecompressedFileAndDrawTilemapBlock(BuildNarcPath(memberPath), tilemap, tileBase, palette);
}

/* Build a NARC member path in the shared 64-byte path buffer: the "ARC:/" archive
 * prefix followed by `memberPath`.  Returns the buffer. */
s32 BuildNarcPath(M2C_UNK memberPath) {
    M2C_UNK StringCopy(M2C_UNK *, M2C_UNK *);
    M2C_UNK StringAppend(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gNarcPathPrefix;
    extern M2C_UNK gNarcPathBuffer;
    StringCopy(&gNarcPathBuffer, &gNarcPathPrefix);
    StringAppend(&gNarcPathBuffer, memberPath);
    return (s32)&gNarcPathBuffer;
}

/* Clear the key and touch input state at startup: zero every key mask, seed the
 * two-frames-ago mask so releasing Start/Select/L/R is detected, restore the
 * auto-repeat delays, and clear the input-block counters and flags. */
void ResetKeyState(void) {
    extern M2C_UNK gKeyState;
    extern M2C_UNK gInputBlockState;

    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->prevHeld = 0;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->held = 0;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->pressed = 0;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->repeat = 0;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->repeat2 = 0;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->prevHeld2 = KEY_L | KEY_R | KEY_START | KEY_SELECT;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->repeatDelay = 16;
    ((KeyState *)M2C_FIELD(&gKeyState, void **, 0))->repeatRate = 10;
    M2C_FIELD(&gInputBlockState, u8 *, 4) = 0;
    M2C_FIELD(&gInputBlockState, u8 *, 0) = 0;
    M2C_FIELD(&gInputBlockState, u8 *, 2) = 0;
    M2C_FIELD(&gInputBlockState, u8 *, 3) = 0;
    M2C_FIELD(&gInputBlockState, u8 *, 1) = 0;
}

/* Soft reset (L+R+START+SELECT): turn both displays off, flush and synchronise
 * the data cache, then reset the system, passing on the reset parameter so the
 * boot code can tell this boot came from a reset. */
void RebootConsole(void) {
    M2C_UNK GX_TurnOffDisplay();
    M2C_UNK DC_FlushAll();
    M2C_UNK DC_Sync();
    M2C_UNK ResetSystem(s32);

    GX_TurnOffDisplay();
    REG_DISPCNT_SUB &= ~DISPCNT_DISPLAY_MODE_GRAPHICS;
    DC_FlushAll();
    DC_Sync();
    ResetSystem(*(s32 *)SHARED_RESET_PARAMETER + 1);
}

/* Soft reset: reboot the console when L+R+START+SELECT is held, was not
 * already held two frames ago, is freshly pressed, input is not locked and
 * the game is not in a link or Wi-Fi session. */
void CheckSoftResetCombo(void) {
    extern M2C_UNK gKeyState;
    extern M2C_UNK gInputBlockState;
    s32 IsSoftResetAllowed(void);
    u16 held = M2C_FIELD(M2C_FIELD(&gKeyState, void **, 0), u16 *, 6);

    if (held != KEY_RESET_COMBO) return;
    if (held == M2C_FIELD(M2C_FIELD(&gKeyState, void **, 0), u16 *, 10)) return;
    if (!(M2C_FIELD(M2C_FIELD(&gKeyState, void **, 0), u16 *, 0) & KEY_RESET_COMBO)) return;
    if (M2C_FIELD(&gInputBlockState, s8 *, 4) <= 0 && M2C_FIELD(&gInputBlockState, s8 *, 0) <= 0) {
        if (M2C_FIELD(&gInputBlockState, u8 *, 1) != 0) return;
        if (IsSoftResetAllowed() == 0) return;
        RebootConsole();
    }
}

void func_0208184c(void);

/* Inject a virtual key mask (the touch-screen button a menu sprite stands for)
 * into this frame's key state: unless injected presses are blocked, OR it into
 * the newly-pressed, both auto-repeat and held masks so the game reads it as a
 * real button press. */
void InjectKeyPress(s32 keys);

#pragma scheduling off
void func_02081a48(void);
#pragma scheduling reset
/* Samples the touch screen for this frame and updates the tracked touch state:
 * current and start position, the movement bounds, the hold and repeat timers,
 * and the started/pressed/tap/released flags the game reads. */
void UpdateTouchInput(void);

/* Try to switch the LCD back on: returns 1 while the power service refuses the
 * request (the caller should retry) and 0 once the display is enabled. */
u8 TryEnableLcd(void);

/* Create the sleep screen's sprite object (class gSleepScreenSpriteClass) on the
 * default sprite layer. */
void CreateSleepScreenSprites(void);

/* Tear down the sleep screen: delete its sprite objects and switch the LCD off. */
void DeleteSleepScreenSprites(void);

/* Put the display to sleep: turn the display off, switch the sub engine's display
 * mode from graphics to off, delete the sleep screen's sprites and shut the LCD
 * down, then disable input until the display wakes again. */
void EnterDisplaySleep(void);

/* Wake the display: recreate its sprite objects and turn it back on, restore the
 * graphics display mode, then clear the input-disabled flag EnterDisplaySleep set. */
void ExitDisplaySleep(void);

/* Whether the sleep screen should be shown: only when no input-lock countdown is
 * running and the shared lid word reports the console closed. */
u8 ShouldShowSleepScreen(void);

/* TRUE while the console's lid is closed (bit SHARED_LID_CLOSED of the shared
 * work area's lid word), i.e. the game should go to sleep. */
u8 IsSleepRequested(void);

/* Per-frame screen-off handling for a screen's object: clear the object's
 * display-off flag, then set it and put the display to sleep when a screen-off
 * was requested or a soft reset is not permitted (IsSoftResetAllowedThunk is
 * IsSoftResetAllowed, and a link or Wi-Fi session denies it, where a real sleep
 * would drop the connection). */
void SuspendDisplayIfRequested(void *screen);

/* One step of the sleep screen: unless the sleep/lid flag says the console is on
 * its way down, restart the screen's animation; then, when the screen is not yet
 * marked asleep, run the ARM7 sleep handshake (it returns once the console wakes)
 * and restart the animation again. */
void UpdateSleepScreen(void *screen);

/* Wake the mic test screen: leave display sleep if this screen had put the
 * console to sleep, then start (or continue) the microphone measurement. */
void ResumeMicTestScreen(void *screen);

/* While the lid is closed and no input lock is running, bring up the sleep
 * screen's sprite (class gSleepRequestSpriteClass) owned by object 3. */
void CreateSleepRequestSprite(void);

/* Add one frame to the second input-lock countdown (the halt screen keeps input
 * locked by adding a frame every iteration) and return the input-block state. */
s8 *IncrementInputLockFrames2(void);

/* Add one frame to the main input lock countdown, which makes input be ignored
 * for one more frame. */
s8 *IncrementInputLockFrames(void);

/* Ends one frame of the input lock. */
void DecrementInputLockFrames(void);

/* Block InjectKeyPress from injecting virtual key presses (used while the
 * input-block notice sprite is up). */
void BlockKeyInjection(void);

/* Let InjectKeyPress inject virtual key presses again (the input-block notice
 * sprite is gone). */
void UnblockKeyInjection(void);

/* Override this frame's input: make KEY_B appear newly pressed, auto-repeating
 * and held, and clear the touch flags. */
void ForceKeyBInput(void);

/* Create the input-block notice sprite (class gInputBlockSpriteClass), owned by object 3:
 * its class constructors block injected key presses and force a B press. */
void CreateInputBlockSprite(void);

/* Remove the input-block notice sprite, releasing the key-press block it holds. */
void DeleteInputBlockSprite(void);

/* Request that the current screen be turned off: raise the input-block state's
 * screen-off (suspend) flag, which SuspendDisplayIfRequested picks up. */
void RequestScreenOff(void);

/* Cancel a pending screen-off request: clear the input-block state's suspend
 * flag so SuspendDisplayIfRequested leaves the display on. */
void ClearScreenOffRequest(void);

/* Allocate a `size`-byte block from the engine's main heap, through the
 * interrupt-guarded HeapAllocBlock. */
void *MemAlloc(u32 size);

/* Allocate a `size`-byte array block from the engine's main heap, through the
 * interrupt-guarded HeapAllocBlock. */
void *MemAllocArray(u32 size);

/* Free a block previously returned by MemAlloc/MemAllocArray (tail call into
 * the interrupt-guarded HeapFreeBlock). */
void MemFree(void *object);

/* Free an array block that MemAllocArray allocated, through the
 * interrupt-guarded HeapFreeBlock. */
void MemFreeArray(void *block);

/* Engine start-up step: copy the firmware's personal settings into the game's
 * user profile block (gUserProfile: language, nickname and greeting). */
void InitUserProfile(void);

/* Pointer to the local player's nickname record, the name shown in the link and
 * online menus. */
u16 *GetLocalPlayerName(void);

/* Return the language code copied from the system's user profile. */
u8 GetLocalPlayerLanguage(void);

/* The local player's nickname length in characters (UserProfile::nameLength). */
u16 GetLocalPlayerNameLength(void);

/* Point one 3D sprite layer at a VRAM bank: store that bank's VRAM address for the
 * layer and record the bank number in bits 2..5 of the layer's packed tile word. */
void Set3DSpriteLayerBank(u32 layer, u32 bank);

/* Point one 3D sprite layer at a palette: store the palette index in bits 8..12 of
 * the layer's packed tile word (DS3D_BANK_LAYER_TILES). */
void Set3DSpriteLayerPalette(u32 layer, u32 palette);

/* Point one 3D sprite layer at a tile size class: store the size in bits 14..15 of
 * the layer's packed tile word (DS3D_BANK_LAYER_TILES). */
void Set3DSpriteLayerSize(s32 layer, u32 size);

#pragma optimization_level 2
#pragma opt_propagation off
void Configure3DSpriteLayout(u8 *presetData);
#pragma opt_propagation reset
#pragma optimization_level 4
/* Point the current screen's 3D sprite engine at its four layer tile buffers
 * (the main screen's or the sub screen's), then apply layout `preset` to it. */
M2C_UNK Apply3DSpriteLayout(M2C_UNK *preset);

/* Apply the fixed display layout preset to the current 3D sprite engine: the
 * plain layer mapping screens use when they reset their sprite engine. */
void Apply3DSpriteDisplayConfig(void);

