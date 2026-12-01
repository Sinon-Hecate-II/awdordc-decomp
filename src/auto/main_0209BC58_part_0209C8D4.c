/* Split from main_0209BC58.c; original range 0x0209C8D4–0x0209CBE4. */
#include "common.h"
#include "ds3dsprite.h"
typedef struct { s16 value; s8 mode; u8 low:4; u8 high:4; } SpriteAttribute0209;

/* The fields of a text object (TextState, main_0209ACC4.c) that this file touches. */
typedef struct TextState0209 {
    u8  filler_00[0x4a];
    u8  cellX;      /* +0x4A current cell x offset in the line */
    u8  cellY;      /* +0x4B current cell y offset in the line */
    u16 linePixel;  /* +0x4C pixel offset of the current line */
    u16 lineStart;  /* +0x4E pixel offset the line starts at */
    void (*callback)(void); /* +0x50 redraw callback */
    s8  delay;      /* +0x54 frames left before the next step */
    s8  speed;      /* +0x55 frames per step */
    u8  column;     /* +0x56 pixel offset inside the current cell (0..7) */
} TextState0209;
/* One map's progress record in gMapProgressRecords, indexed by mapId - 0xA1.
 * Each field name gives its bit offset, low end first:
 *   state (0-2)    "new" marker: 0 none, 1 newly unlocked, 2 seen,
 *                  3 best score improved, 4 improvement acknowledged
 *   field3 (3-6)   player slot the record was set for
 *   field7 (7-16)  map/turn word
 *   field17 (17-25) best score
 *   field26 (26-28) rating rank before the last update
 *   field29 (29-31) current rating rank (record >> 29) */
typedef struct SpriteStateWord {
    u32 state : 3;
    u32 field3 : 4;
    u32 field7 : 10;
    u32 field17 : 9;
    u32 field26 : 3;
    u32 field29 : 3;
} SpriteStateWord;

extern s32 gCur3DSpriteEngine;
extern s32 g3DSpriteEngineMain;
/* gCarriedUnitIconTable holds one SpriteAttribute0209 icon record per carried-unit
 * slot, in two halves: the active main sprite engine uses the first 32 records and
 * the sub engine the next 32. */
#define CARRIED_UNIT_ICON_COUNT 32
#define CARRIED_UNIT_ICON_HALF_SHIFT 7 /* bytes into the sub engine's half: CARRIED_UNIT_ICON_COUNT * 4 */
extern u8 gCarriedUnitIconTable[256];
extern s32 gMapProgressRecords[58];  // 232 bytes / 4
extern s32 gSaveSlotSummary[2];   // 8 bytes / 4

/* Draw one line of the text script `text` into the current screen engine's shared
 * default text object (see DS3D_ENGINE_TEXT_STATE) at cell (x, y), with glyph
 * palette `palette`, the layer's VRAM and tile addresses and the cell attributes,
 * then create the sprite that renders the object. */
void DrawScreenTextLine(M2C_UNK x, M2C_UNK y, M2C_UNK palette, s32 layerVram, s32 layerTiles, s32 text, u16 attr, u16 tile);

/* Create a message sprite for the localized string `textId` drawn as one line at
 * cell (x, y) on DS 3D sprite layer `layer`, using that layer's VRAM address and
 * tile buffer. */
void CreateLocalizedMessageSpriteOnLayer(s32 x, s32 y, s32 layer, s32 textId, u16 attr, u16 tile);

/* Create a message sprite whose text is the localized string for `textId`. */
void CreateLocalizedMessageSprite(s32 x, s32 y, s32 palette, s32 layerVram, s32 layerTiles, s32 textId, u16 attr, u16 tile);

/* Create a message-box text sprite and set it up to draw the text script `text`
 * at cell (x, y) with glyph palette `palette`, the layer's VRAM and tile
 * addresses and the cell attributes. */
s32 CreateMessageSprite(s32 x, s32 y, s32 palette, s32 layerVram, s32 layerTiles, s32 text, u16 attr, u16 tile);

/* Initialise a text object to draw the text script `text` at cell (x, y) with
 * glyph palette `palette`, the layer's VRAM and tile addresses, cell attribute
 * `attr` and line pixel offset `tile`; the glyph draw attribute is left 0. */
s32 InitTextObject(s32 textObject, s32 x, s32 y, s32 palette, s32 layerVram, s32 layerTiles, s32 text, u16 attr, u16 tile);

#pragma scheduling on
void InitTextStateEx(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7, u16 arg8, u16 arg9);
#pragma scheduling off
/* (Re)configure a text object's line without touching its script cursor or
 * timers: set its glyph palette (+0x57), x pixel position (+0x3C), glyph cell
 * buffer (+0x40), base cell attribute (+0x44), line pixel offset and start
 * (+0x4C/+0x4E) and the line's first and current cell (+0x48..+0x4B). */
void SetTextObjectLine(void *textObject,s32 lineX,s32 lineY,s32 palette,s32 pixelX,s32 cells,u16 baseAttr,u16 linePixel);

/* Returns 1 while any message or text sprite is still alive. */
u8 IsTextSpriteActive(void);

/* Delete every text sprite still alive: the message sprites and the sprites of
 * both text-line classes. */
void DeleteTextSprites(void);

/* Delete every live sprite of the two text-line classes: the in-world text line
 * and the screen text line. */
void DeleteTextLineSprites(void);

/* The first live message-box sprite, or NULL when no message is on screen. */
s32 FindMessageSprite(void);

/* Draw the localized text whose id is `textId` into the tilemap at `tiles`,
 * starting at cell (x, y), with cell attributes `attrs` and glyph set `variant`. */
void DrawLocalizedTextToTilemap(s32 x, s32 y, s32 tiles, s32 textId, u16 attrs, u16 variant);

/* Draw text into the tilemap at `tiles`, starting at cell (x, y), with cell
 * attributes `attrs` and glyph set `variant`. */
s32 DrawTextToTilemap(s32 x,s32 y,s32 tiles,s32 text,u16 attrs,u16 variant);

/* Writes an unsigned decimal number right to left from (rightX, y), using two tiles per digit. */
void DrawTilemapNumber(s32 rightX, s32 y, s32 tiles, u32 value, u16 attrs, u16 variant);

/* Write one symbol of the number font (a plus, minus, decimal point or comma
 * character code) at tile column `x`, row `y` of the tilemap at `tiles`: the
 * upper entry holds the glyph's first half and the entry one row below its second
 * half, both OR'ed with `attrs`; `variant` 3 selects the alternate glyph set. */
void DrawTilemapSymbol(s32 x, s32 y, s32 tiles, s32 symbol, u16 attrs, u16 variant);

/* Advances a text object's current glyph column (0..7) by `delta`; each full cell
 * moves the line one cell on (two pixels) and the drawing cursor with it. Returns
 * nonzero while the column is part-way through a cell. */
s32 AdvanceTextColumn(TextState0209 *text, s32 delta);

/* Measure one glyph at `glyph`: add its pixel advance to *width (including the
 * one-pixel gap that follows it once something has already been measured) and
 * return the number of bytes the glyph occupies (2 for a lead byte or an escape
 * pair, 1 for a plain glyph, 0 for a NULL pointer). */
s32 MeasureGlyphWidth(u8 *glyph, s32 *width);

/* Pixel width of a plain text string: walk it glyph by glyph, adding each
 * glyph's advance to the running width. */
s32 MeasureStringWidth(u8 *text);

/* Width of the message string `text` in 8-pixel text cells: its pixel width,
 * plus 6, divided by 8 and rounded toward zero. */
s32 MeasureMessageCellWidth(u8 *text);

/* Pixel width of a message string: walks it, honouring the message control
 * codes (0x0B 0x80/0x81 and 0x08 are fixed 16px items, 0x0B 0x82/0x83 insert
 * the current player's commander name, 0x16/0x17/0x1C/0x1D are two-byte codes
 * with no width) and adding each glyph's advance. */
s32 MeasureMessageWidth(u8 *text);

/* Advance a text object's script cursor (the byte pointer at +0x34) by one byte. */
void Text_AdvanceScript(void *text);

/* Advance the text object's script cursor one byte, then keep skipping while it
 * sits on a line end (CR or LF), so the cursor lands on the next drawn byte. */
void Text_SkipLineEnds(void *text);

/* Pixel width of a message string.  Like MeasureMessageWidth, but when
 * stopAtBreak is set it stops at the first line break and returns that line's
 * width; otherwise it returns the widest of the lines, where a line ends at
 * 0x0A/0x0D.  0x04 is a one-byte code, 0x16/0x17/0x1C/0x1D two-byte codes with
 * no width, everything else is a glyph laid out by MeasureGlyphWidth. */
s32 MeasureMessageLinesWidth(u8 *text, s32 stopAtBreak);

/* Height in pixels of a message string: each line is 0x10 pixels tall, so the
 * result counts one line per 0x0A/0x0D break.  0x16/0x17/0x1C/0x1D introduce a
 * two-byte code with no glyph of its own; every other byte advances one.  A NULL
 * string has no height. */
s32 MeasureMessageHeight(u8 *text);

/* Return the start of line `line` of `text`: skip that many line ends, each the
 * next TEXT_CODE_LINE_END (or TEXT_CODE_LINE_END_ALT when the line has none),
 * and point just past it.  Returns NULL when `text` is NULL or holds fewer than
 * `line` lines. */
void *Text_GetLineStart(void *text, s32 line);

/* Point just past the text's first line break (TEXT_CODE_LINE_BREAK), skipping
 * one more byte when the break is followed by a CR (0xD) or LF (0xA); NULL when
 * the text has no line break. */
void *Text_FindLineBreakEnd(void *text);

/* Return a text line's alignment from its TEXT_CODE_LINE_ALIGN control code:
 * TEXT_LINE_ALIGN_CENTER/LEFT/RIGHT, or CENTER when the line carries no such
 * code or an unknown operand. */
s32 GetTextLineAlignment(u8 *text);

/* Return the icon record for carried-unit slot `slot`, from the half of
 * gCarriedUnitIconTable that belongs to the active 3D sprite engine (the main
 * engine's first half, the sub engine's second). */
void *GetCarriedUnitIcon(s32 slot);

/* Set the carried-unit icon's tile index, palette and square dimensions (in 8-pixel units). */
void SetCarriedUnitIconSprite(s32 slot, s16 tileIndex, s8 palette, s32 unused, u8 size);

/* Draw the icon of the unit carried in list slot `slot` at screen position
 * (x, y): look up the slot's icon record, size its sprite from the record's
 * width and height nibbles (in 8-pixel units), and add that sprite with
 * `tileBase`, the record's tile index shifted by the engine's display mode and
 * its palette, at `priority`. */
void DrawCarriedUnitIcon(s32 slot, s32 x, s32 y, s32 tileBase, s32 priority);

#pragma opt_propagation off
/* Clears every map progress record back to its initial zero state and sets the
 * low three bits of the save-slot summary status word (gSaveSlotSummary + 8) to
 * 1, marking the progress as freshly reset. */
void ResetMapProgress(void);
#pragma opt_propagation reset
/* When a map's view is closed, mark this session's map progress as seen: every
 * record's "newly unlocked" state (1) and "score improved" state (3) advance to
 * 2 and 4, and the current rating rank is latched into the previous-rank slot
 * (field26 <- field29) so the map list stops flagging the change. */
void AcknowledgeMapProgress(void);

void func_0209c8d4(void) {
    s32 GetActiveOverlay();
    s32 IsLinkSessionActive();
    M2C_UNK SetCampaignMapPlayed(u16, M2C_UNK);
    M2C_UNK SetCampaignMapCleared(u16, M2C_UNK);
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    s32 GetRatingRank(s32);
    M2C_UNK UnlockCosForMap(u16);
    s32 IsCoUnlocked(s32);
    s32 DidPlayerWin();
    s32 HasActiveHumanPlayer();
    s32 HasHumanPlayerGivenUp();
    s32 IsFinalCampaignMap();
    extern M2C_UNK gCoState;
    extern M2C_UNK gCoPlayerSlots;
    extern s32 gSaveSlotSummary[2];
    extern s32 gMapProgressRecords[58];
    extern u16 gMapConfig;
    extern void **gCurrentMap;
    s32 temp_r0_3;
    s32 var_r0;
    s32 var_r5;
    s32 var_r7;
    s32 temp_r9;
    u16 temp_r8;
    u32 var_r1;
    u8 temp_r11;

    temp_r11 = M2C_FIELD(&gCoState, u8 *, 4);
    temp_r8 = M2C_FIELD(*gCurrentMap, u16 *, 0x5142);
    var_r7 = 0;
    temp_r9 = temp_r8 - 0xA1;
    do {
        if (IsCoUnlocked(var_r7) != 0) {
            var_r0 = M2C_FIELD(&gCoState, s32 *, 8) | (1 << var_r7);
        } else {
            var_r0 = M2C_FIELD(&gCoState, s32 *, 8) & (-1 ^ (1 << var_r7));
        }
        var_r7 += 1;
        M2C_FIELD(&gCoState, s32 *, 8) = var_r0;
    } while (var_r7 < 0xF);
    if (IsLinkSessionActive() == 0) {
        SetCampaignMapPlayed(temp_r8, 1);
        if (DidPlayerWin() != 0) {
            if ((HasActiveHumanPlayer() != 0) && (HasHumanPlayerGivenUp() == 0)) {
                AddRecordValue(0x1A, 1);
                SetCampaignMapCleared(temp_r8, 1);
            }
            switch (temp_r8) {                      /* switch 1; irregular */
            case 0xB1:                              /* switch 1 */
                AddRecordValue(0x1D, 1);
                break;
            case 0xBA:                              /* switch 1 */
                AddRecordValue(0x1E, 1);
                break;
            }
            if (!(((u32) (gMapConfig << 0x1D) >> 0x1D) & 0xFF)) {
                SpriteStateWord *records = (SpriteStateWord *)gMapProgressRecords;
                {
                    u16 score = M2C_FIELD(&gCoState, u16 *, 6);
                    if (score >= records[temp_r9].field17) {
                        records[temp_r9].field3 = M2C_FIELD(&gCoPlayerSlots, u16 *, temp_r11 * CO_SLOT_STRIDE);
                        records[temp_r9].field17 = score;
                        records[temp_r9].field7 = M2C_FIELD(*gCurrentMap, u16 *, 0x52A2);
                        records[temp_r9].field26 = records[temp_r9].field29;
                        records[temp_r9].field29 = GetRatingRank(score);
                    }
                    if (records[temp_r9].state < 3) {
                        records[temp_r9].state = 3;
                    } else {
                        records[temp_r9].state = 4;
                    }
                }
                UnlockCosForMap(temp_r8);
                if (IsFinalCampaignMap() != 0) {
                    var_r1 = (u32) (gSaveSlotSummary[0] << 8) >> 0x18;
                    if ((s32) var_r1 < 0xFF) {
                        var_r1 += 1;
                    }
                    gSaveSlotSummary[0] = (*(volatile s32 *)gSaveSlotSummary & ~0xFF0000) | ((u32) (var_r1 << 0x18) >> 8);
                }
                switch (M2C_FIELD(&gCoState, u8 *, 3)) { /* switch 2 */
                default:                            /* switch 2 */
                    break;
                case 4:                             /* switch 2 */
                    AddRecordValue(2, 1);
                    break;
                case 3:                             /* switch 2 */
                    AddRecordValue(3, 1);
                    break;
                case 2:                             /* switch 2 */
                    AddRecordValue(4, 1);
                    break;
                case 1:                             /* switch 2 */
                    AddRecordValue(5, 1);
                    break;
                }
            }
        }
    }
    var_r5 = 0;
    do {
        if (!(M2C_FIELD(&gCoState, s32 *, 8) & (1 << var_r5)) && (IsCoUnlocked(var_r5) != 0)) {
            M2C_FIELD(&gCoState, s32 *, 8) = (s32) (M2C_FIELD(&gCoState, s32 *, 8) | (1 << var_r5));
        } else {
            M2C_FIELD(&gCoState, s32 *, 8) = (s32) (M2C_FIELD(&gCoState, s32 *, 8) & (-1 ^ (1 << var_r5)));
        }
        var_r5 += 1;
    } while (var_r5 < 0xF);
    temp_r0_3 = GetActiveOverlay();
    switch (temp_r0_3) {                            /* switch 3; irregular */
    case 1:                                         /* switch 3 */
        AddRecordValue(0x21, 1);
        return;
    case 2:                                         /* switch 3 */
        AddRecordValue(0x20, 1);
        return;
    }
}

#pragma opt_propagation reset
/* Saturating increment of a play- or turn-time counter: add one tick, capped at
 * TIME_COUNTER_MAX (999:59:59) instead of wrapping. */
void IncrementCounter(u32 *counter);

