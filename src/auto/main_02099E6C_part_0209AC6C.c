/* Split from main_02099E6C.c; original range 0x0209AC6C–0x0209ACC4. */
#include "common.h"

/* Glyph text object state (the TextState the text engine uses; same layout as
 * the one in main_0209ACC4.c): the glyph cell buffer of the current line, the
 * attribute OR-ed into every cell and the line's tile/pixel offset. */
typedef struct TextState {
    u8   pad_00[0x40];
    u16 *cells;      /* +0x40 glyph cell buffer base */
    u16  baseAttr;   /* +0x44 attribute OR-ed into every cell */
    u8   pad_46[6];
    u16  linePixel;  /* +0x4C pixel/tile offset of the current line */
    u8   pad_4E[0x0D];
    u8   messageBoxState; /* +0x5B message box state recorded while the text waits */
    u8   flags;      /* +0x5C: TEXT_FLAG_* */
} TextState;
/* TEXT_FLAG_* bits of TextState.flags. */
#define TEXT_FLAG_WAIT_MESSAGE_BOX 0x01 /* set: the text waits while a message box is active */
/* Byte offset from a cell to the cell directly below it: the buffer is 32 u16
 * entries (0x40 bytes) wide. */
#define TEXT_CELL_ROW_BYTES 0x40

#pragma push
#pragma scheduling off
s32 func_02099e6c(void *arg0, s32 arg1);
#pragma pop
/* Write the two tilemap entries of the glyph cell at `cell` in the text object's
 * cell buffer: the current line's tile (linePixel) and the tile directly below it
 * (linePixel + 1), each OR-ed with the text's base attribute. */
void WriteTextCellTilePair(void *textObject, void *cell) {
    TextState *text = textObject;

    if (cell == NULL) {
        return;
    }
    M2C_FIELD(cell, s16 *, 0) = (s16) (text->linePixel | text->baseAttr);
    M2C_FIELD(cell, s16 *, TEXT_CELL_ROW_BYTES) = (s16) ((text->linePixel + 1) | text->baseAttr);
}

/* Flag the text object to hold its script while the active message box is up:
 * remember the box's state and rebuild the sprite scene. */
void Text_StartWaitingForMessageBox(TextState *text) {
    s8 GetMessageBoxState();
    M2C_UNK Build3DSpriteScene(void *);
    text->flags |= TEXT_FLAG_WAIT_MESSAGE_BOX;
    text->messageBoxState = GetMessageBoxState();
    Build3DSpriteScene(text);
}
