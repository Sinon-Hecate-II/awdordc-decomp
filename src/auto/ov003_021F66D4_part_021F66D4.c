/* Split from ov003_021F66D4.c; original range 0x021F66D4–0x021F676C. */
#include "common.h"

typedef struct UnkUnitOv003 {
    u8 pad00[0x3A];
    u8 cnt : 7;
    u8 f3a7 : 1;
    u8 state : 4;
    u8 f3b4 : 1;
    u8 active : 1;
    u8 f3b67 : 2;
    u8 pad3C[8];
    u8 *f44;
    u8 pad48[4];
    u8 *f4C;
    u8 pad50[8];
    u8 *f58;
    u8 pad5C[4];
    u8 *f60;
    u8 *f64;
    u8 *f68;
} UnkUnitOv003;

/* Link-sync step of the ov003 scene: consume the pending 0x24-byte link packet,
 * clear its two request words and send the packet back as the acknowledgement, then
 * resume the scene sprite's animation. */
void Ov003_AcknowledgeLinkSync(M2C_UNK sprite) {
    M2C_UNK Sprite_ResumeAnimation(M2C_UNK);
    s32 Link_ReceivePacket(s32 *, M2C_UNK);
    M2C_UNK Link_SendPacket(s32 *, M2C_UNK);
    M2C_UNK Link_FlushSend();
    s32 packet[9];

    if (Link_ReceivePacket(packet, 0x24) == 0) {
        return;
    }
    packet[0] = 0;
    packet[1] = 0;
    Link_SendPacket(packet, 0x24);
    Link_FlushSend();
    Sprite_ResumeAnimation(sprite);
}

/* Slide-hide the six part sprites the map-list scene keeps at +0x68, then run
 * the scene's map-list display update. */
void Ov003_RefreshMapListDisplay(void *scene) {
    M2C_UNK Hide3DSpriteSlide(s32);
    M2C_UNK Ov003_ApplyMapSelectState(void *);
    void *parts;

    parts = M2C_FIELD(scene, void **, 0x68);
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 0));
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 4));
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 8));
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 0xC));
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 0x10));
    Hide3DSpriteSlide(M2C_FIELD(parts, s32 *, 0x14));
    Ov003_ApplyMapSelectState(scene);
}

#pragma opt_instruction_scheduling off
void Ov003_MapList_Update(UnkUnitOv003 *arg0);
#pragma opt_instruction_scheduling reset
