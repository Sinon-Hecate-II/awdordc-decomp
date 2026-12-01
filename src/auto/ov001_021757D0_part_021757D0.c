/* Split from ov001_021757D0.c; original range 0x021757D0–0x02175928. */
#include "common.h"
#include "ov001_wh.h"

typedef struct { s32 x; u32 y; } Position;

extern Ov001WirelessSetup gOv001WirelessSetup;

/* Leave the ov001 local-wireless setup screen: step the WH connection task
 * once, and when this screen's connection was accepted, save the room setup
 * packet into the save data.  Finally release the wireless work buffer. */
void Ov001_FinishWirelessSetup(s32 wasConnected) {
    void func_ov001_0216d14c(void);
    void Ov001_SaveRoomSetupPacket(u8 *);
    extern M2C_UNK gOv001WirelessWork;
    func_ov001_0216d14c();
    if (wasConnected != 0) {
        if ((gOv001WirelessSetup.request[OV001_SETUP_STATUS] == 0) && (gOv001WirelessSetup.connected == 1)) {
            Ov001_SaveRoomSetupPacket(gOv001WirelessSetup.request + OV001_SETUP_PACKET);
        }
    }
    Ov001_FreeAlloc(&gOv001WirelessWork);
}

/* One frame of the wireless setup screen's connection attempt: run the setup
 * exchange and report whether the local player's connection was accepted (1),
 * is still pending (0) or has failed (2). */
s32 Ov001_UpdateWirelessSetup(void) {
    s32 func_ov001_0216ad74(void *);
    if (func_ov001_0216ad74(gOv001WirelessSetup.request) == 0) {
        gOv001WirelessSetup.connected = 1;
        return OV001_SETUP_JOINED;
    }
    {
        u8 status = gOv001WirelessSetup.request[OV001_SETUP_STATUS];
        if (status == 1) goto still_pending;
        if ((u8)(status + 0xFD) > 2) goto failed;
    still_pending:
        return OV001_SETUP_PENDING;
    failed:
        return OV001_SETUP_FAILED;
    }
}

/* Wireless setup worker allocator callback: allocate `size` bytes aligned to
 * 0x20 from the overlay heap. */
void Ov001_AllocWirelessWork(M2C_UNK size) {
    M2C_UNK Ov001_Alloc(M2C_UNK, M2C_UNK);
    Ov001_Alloc(size, 0x20);
}

/* Wireless worker free callback: return the block allocated by
 * Ov001_AllocWirelessWork to the overlay heap. */
void Ov001_FreeWirelessWork(s32 block) {
    void Ov001_FreeHeapBlock(s32);
    Ov001_FreeHeapBlock(block);
}

/* Run the ov001 front end (title and menu screens) on the caller's work buffer
 * `work` for screen mode `mode` with screen options `options`: store them in the
 * screen state, then initialise the core devices, the display and the sound
 * engine, and call the screen step callback once per frame until the exit flag is
 * set.  Returns -1 when the screen mode and options are not valid, 0 after the
 * overlay's shutdown routine has run. */
s32 Ov001_RunFrontEnd(M2C_UNK work, s32 mode, s32 options) {
    void Ov001_InitScreen(void);
    s32 Ov001_InitScreenMode(s32, s32);
    void Ov001_InitCore(void);
    void Ov001_SetupDisplay(void);
    void Ov001_InitSound(void);
    void Ov001_SetStepCallback(s32);
    void Ov001_UpdateInput(void);
    void Ov001_UpdateTaskGroup(s32);
    void Ov001_UpdateLidState(void);
    void Ov001_UpdateArm7Value(void);
    void WaitForVBlank(void);
    void Ov001_ShutdownCore(void);
    extern u8 gOv001ScreenState;

    M2C_FIELD(&gOv001ScreenState, M2C_UNK *, OV001_SCREEN_WORK) = work;
    if (!Ov001_InitScreenMode(mode, options)) return -1;
    M2C_FIELD(&gOv001ScreenState, u8 *, OV001_SCREEN_EXIT) = 0;
    Ov001_InitCore();
    Ov001_SetupDisplay();
    Ov001_InitSound();
    Ov001_SetStepCallback((s32)Ov001_InitScreen);
    do {
        Ov001_UpdateInput();
        M2C_FIELD(&gOv001ScreenState, void (**)(void), OV001_SCREEN_STEP)();
        Ov001_UpdateTaskGroup(0);
        Ov001_UpdateLidState();
        Ov001_UpdateArm7Value();
        WaitForVBlank();
    } while (!M2C_FIELD(&gOv001ScreenState, u8 *, OV001_SCREEN_EXIT));
    Ov001_ShutdownCore();
    return 0;
}

#pragma scheduling off
s32 Ov001_InitScreenMode(s32 arg0,s32 arg1);
#pragma scheduling reset
/* Bring overlay 001 up: stop interrupts and the sub display, halt if a core
 * device fails to initialise, reset the display and the vblank IRQ, then
 * initialise the ov001 subsystems (tasks, fades, sound, streaming) and run the
 * save-block initialiser on a temporary 0x700-byte scratch buffer. */
void Ov001_InitCore(void);

/* Initialise the display for overlay 001: allocate VRAM banks for the
 * background, reset and configure the background control/scroll registers of
 * both the main and sub engines, set up alpha blending and master brightness,
 * then turn the main display on. */
void Ov001_SetupDisplay(void);

/* Tear down overlay 001, the counterpart of Ov001_InitCore: stop the sub
 * display, the input and the vblank handler, then release the subsystems the
 * overlay brought up (its tasks, sprite and tile pools, fades, sound and
 * streaming) and finally the heap. */
void Ov001_ShutdownCore(void);

/* Set the front end's per-frame step callback (OV001_SCREEN_STEP), called once
 * each frame by the ov001 main loop. */
void Ov001_SetStepCallback(s32 stepCallback);

/* Ask the front end to switch to screen `mode` with `argument` next; read back by
 * Ov001_GetNextScreenMode. */
void Ov001_SetNextScreenMode(s32 mode, s32 argument);

/* Copy the next screen mode and the argument it is entered with, as stored by
 * Ov001_SetNextScreenMode, into the caller's out parameters; a NULL pointer skips
 * that value. */
void Ov001_GetNextScreenMode(s32 *mode, s32 *argument);

/* Store the name-entry screen mode and the argument it is entered with, read
 * back by Ov001_GetNameEntryMode. */
void Ov001_SetNameEntryMode(s32 mode, s32 argument);

/* Read the name-entry screen mode and its argument that a previous screen asked
 * for (see Ov001_SetNameEntryMode); either output pointer may be NULL. */
void Ov001_GetNameEntryMode(s32 *outMode, s32 *outArg);

/* Returns the console language the ov001 front end was started with (a
 * LANGUAGE_* value). */
u8 Ov001_GetLanguage(void);

/* The screen layout the front end was started with: the low nibble of the
 * screen options word (a OV001_LAYOUT_* value). */
s32 Ov001_GetScreenLayout(void);

/* Whether any of the screen options in `optionMask` is set: the screen options
 * word keeps option n at bit 4+n, so shifting it down aligns mask bit n. */
s32 Ov001_HasScreenOption(s32 optionMask);

/* Ask the ov001 screen loop to leave the running screen on its next iteration. */
void Ov001_RequestScreenExit(void);

/* The id this console advertises in its download-play data-sharing connect
 * entry: '1' plus the console language, except English without screen option 1
 * ('7') and Korean ('8'). */
s32 Ov001_GetConnectEntryId(void);

/* Allocate the message archive pool and fill its free queue with the pool's eight
 * 12-byte archive records, keeping the queue at the end of the pool. */
void Ov001_InitMessageArchiveQueue(void);

/* Free the message archive pool allocated by Ov001_InitMessageArchiveQueue. */
void Ov001_FreeMessageArchiveQueue(void);

/* Load the message file at `path` and fill one archive record from the pool with
 * it: the file image, the per-message offset table and the base its offsets are
 * relative to, so Ov001_GetMessageText can address the texts. Returns the record;
 * Ov001_ReleaseMessageArchive hands it back. */
M2C_UNK Ov001_LoadMessageArchive(M2C_UNK path);

/* Release the message archive record `archive` handed out by
 * Ov001_LoadMessageArchive: free its loaded file image and push the record back
 * onto the pool's free queue so the next load can hand it out again. */
void Ov001_ReleaseMessageArchive(M2C_UNK archive);

/* Return message `index`'s text from a loaded archive record: the record's offset
 * for the message added to its texts base. */
s32 Ov001_GetMessageText(Ov001MessageArchive *archive, u32 index);
