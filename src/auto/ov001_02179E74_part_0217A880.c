/* Split from ov001_02179E74.c; original range 0x0217A880–0x0217A98C. */
#include "common.h"
void MapSelectList_HandleIconRowChoice(void);

/* Hold the save screen for 120 frames: advance its timer once per frame, then
 * hand over to the step that fades the screen out. */
void Ov001_TickSaveDelay(void);

/* Enter the map-select list screen: allocate and initialise its list object,
 * load its backgrounds and row label sprites, create its text panel and scroll
 * task, then hand over to the fade-in step. */
void MapSelectList_Init(void);

/* Set up the map-select screen's graphics: load the list-background tilemap and
 * the step-31 background tiles into VRAM, upload the tilemap, then point the
 * layered background control registers at the new layers. */
void InitMapSelectGraphics(void);

/* Creates the map-select list's scroll bar: sets how far the list can scroll from
 * the number of maps, picks the bar's handle size, and places the handle at the
 * position that matches the list's current scroll. */
void MapSelectList_InitScrollBar(void);

#pragma opt_common_subs off
/* Create the map-select list's row sprites: up to MAPSELECT_ROWS row-label and
 * map-name objects, into whose first one the label and name tile sets are loaded;
 * the resulting tile words fill the list's label and name tile tables, and every
 * created row gets its priority bits set. */
void MapSelectList_InitRows(void);
#pragma opt_common_subs reset
/* Fade the map-select list screen in from white and show its planes: the sub
 * screen blends BG0, the main screen BG0/BG2/BG3 and the sprites. */
void MapSelectList_FadeIn(void);

/* Step that runs once the map-select list's fade-in has finished: wait for the
 * sub and main engine fades, then put up the shared back/confirm icon row and
 * hand over to the step that waits for it to slide in. */
void MapSelectList_FadeInDone(void);

/* Step that waits for the map-select list's icon row to finish sliding in,
 * then unlocks it and hands over to the list's input-update step. */
void MapSelectList_WaitIconRow(void);

/* Per-frame update step of the map-select list: poll and apply this frame's
 * input, then act on any icon-row choice latched during it. */
void MapSelectList_Update(void);

/* Polls the map-select list's touch rows and keys: a tapped/held row becomes the
 * selected map, A confirms, B cancels, and L/R or the D-pad scroll or switch the
 * list panel. */
void MapSelectList_PollInput(void);

/* Per-frame input handler for the map-select list: handles page jumps and
 * row-by-row scrolling, plays the cursor-move or bump sound, and schedules
 * the scroll-snap callback that finishes the scroll animation. */
void MapSelectList_HandleInput(void);

#pragma optimize_for_speed off
void MapSelectList_HandleIconRowChoice(void) {
    s32 Ov001_GetIconRowSelection();
    M2C_UNK Ov001_LockIconRow();
    M2C_UNK Ov001_PlaySound(M2C_UNK);
    void MapSelectList_LoadObjTile(void);
    s32 HardwareDivide(s32, u16);
    void Ov001_BlockScrollBar(void);
    M2C_UNK Ov001_ShowMessage(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    void Ov001_ConfirmMapSelectNotice(void);
    void MapSelectList_BeginExit(void);
    extern M2C_UNK gMapSelectState;
    void *map;
    s32 r;
    map = M2C_FIELD(&gMapSelectState, void **, 4);
    if (M2C_FIELD(map, M2C_UNK *, 0x38) != 0) return;
    if (M2C_FIELD(map, u8 *, 0x57) != 0) return;
    r = Ov001_GetIconRowSelection();
    switch (r) {
    case 0:
        Ov001_PlaySound(7);
        goto done;
    case 1:
        if (M2C_FIELD(&gMapSelectState, u8 *, 0) == 4) {
            map = M2C_FIELD(&gMapSelectState, void **, 4);
            M2C_FIELD(map, u8 *, 0x54) = 1;
            Ov001_PlaySound(6);
            MapSelectList_LoadObjTile();
            goto done;
        } else {
            u8 field28;
            s32 idx = (u8)M2C_FIELD(&gMapSelectState, u8 *, 0) + HardwareDivide(M2C_FIELD(&gMapSelectState, u16 *, 2), 0x1c);
            field28 = M2C_FIELD((u8 *)M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, 4), void **, 0) + idx * 42, u8 *, 0x28);
            if (field28 == 2) {
                Ov001_PlaySound(9);
                Ov001_BlockScrollBar();
                Ov001_LockIconRow();
                Ov001_ShowMessage(0xe, 1, 1, -1, 0);
                Ov001_SetStepCallback((M2C_UNK *)&Ov001_ConfirmMapSelectNotice);
                goto done;
            } else {
                void *map2 = M2C_FIELD(&gMapSelectState, void **, 4);
                M2C_FIELD(map2, u8 *, 0x54) = 1;
                map = M2C_FIELD(&gMapSelectState, void **, 4);
                M2C_FIELD(map, u8 *, 0x52) = (u8)idx;
                Ov001_PlaySound(6);
                Ov001_SetStepCallback((M2C_UNK *)&MapSelectList_BeginExit);
                goto done;
            }
        }
    default:
        break;
    }
done:
    return;
}
#pragma optimize_for_speed reset
/* Map-select list exit step (a map was chosen): lock the icon row, hold it for a
 * few frames, then hand the step over to the screen's fade-out. */
void MapSelectList_BeginExit(void);

/* Fade the map-select list out: once the previous fade has finished, slide the
 * icon row away when a map was chosen (otherwise lock it), then start the white
 * fade over both screens and hand over to MapSelectList_Leave. */
void MapSelectList_FadeOut(void);

#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Leaves the map-select list: once the fades have finished, frees the list's
 * row sprites and loaded backgrounds and starts the selected map's preview,
 * the match, or the cancel path. */
void MapSelectList_Leave(void);
/* Redraws the map-select list's visible rows: clears the row-name panel, draws
 * each visible map's name into it, points each row's label and name sprites at
 * that map's tiles, then closes the panel and lays the rows out again. */
void MapSelectList_Redraw(void);

/* Draws the name of the map at list position `index` on row `row` of the
   map-select list: up to 16 characters on the first line and, when the name is
   longer, the next 16 on a second line 12 pixels below. */
void MapSelectList_DrawMapName(s32 index, s32 row);

