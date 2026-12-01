/* One-byte flag word at +0x20 of the ov006/ov007 heap panel objects: whether the
 * panel is active, its mode and its kind. Include after common.h (uses u8). */
#ifndef OV006_PANEL_H
#define OV006_PANEL_H

typedef struct { u8 active:1; u8 mode:4; u8 kind:3; } Ov006C24Flags;

#endif
