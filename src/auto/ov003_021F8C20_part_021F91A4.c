/* Split from ov003_021F8C20.c; original range 0x021F91A4–0x021F92F4. */
#include "common.h"
extern void **gCurrentMap;
extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub;
extern u8 data_ov003_02210398[], data_ov003_022103a0[], data_ov003_022103b0[], data_ov003_022103b8[];
#define IsMapKind92(obj) ((u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==0)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==2)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==3)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==4)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==6)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==7)||(u8)(((u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28)==8))
static inline u16 MapId92(void *obj) {
    if(IsMapKind92(obj)) {
        s16 id = M2C_FIELD(M2C_FIELD(obj,void **,0x4c),s32 *,0x14);
        return M2C_FIELD((u8 *)M2C_FIELD(obj,void **,0x44) + ((u8)M2C_FIELD(M2C_FIELD(obj,void **,0x5c),s32 *,4))*512 + (u16)id*2,u16 *,0x2e);
    }
    return M2C_FIELD(obj,u16 *,0x3c);
}
static inline u8 IsUnavailable92(s32 id) {
    u8 result = 0;
    s32 range = id >= 225 && id < 425;
    if (range) { if(IsCampaignMapRecordValid(id)==0) result=1; }
    return result;
}

void Ov003_ApplyMapSelectState(void *arg0);

/* Map-select link step the host runs each frame: consume a pending link packet
 * and send the local player's map-select state back in it -- the list cursor row
 * (byte 9) and the menu's two selection values (bytes 10 and 11). */
void Ov003_SendLocalMapSelectState(void *menu) {
    s32 Link_ReceivePacket(void *, s32);
    void Link_SendPacket(void *, s32);
    u8 buffer[0x24];

    if (Link_ReceivePacket(buffer, 0x24) == 0) {
        return;
    }
    buffer[9] = M2C_FIELD(M2C_FIELD(menu, void **, 0x5C), s32 *, 4);
    buffer[10] = M2C_FIELD(M2C_FIELD(menu, void **, 0x4C), s16 *, 0xC);
    buffer[11] = M2C_FIELD(M2C_FIELD(menu, void **, 0x4C), s32 *, 0x14);
    Link_SendPacket(buffer, 0x24);
}

/* Advance obj's animation step, or reset it, depending on its kind. */
void func_ov003_021f9200(void *obj) {
    void Sprite_ResumeAnimation(void *);
    u32 kind=(u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28;
    if ((u8)(kind==0)||(u8)(kind==2)||(u8)(kind==3)||(u8)(kind==4)) {
        if(M2C_FIELD(obj,u8 *,0x38)==12) Sprite_ResumeAnimation(obj);
        M2C_FIELD(obj,u8 *,0x38)++;
    } else if ((u8)(kind==1)||(u8)(kind==5)||(u8)(kind==6)||(u8)(kind==7)||(u8)(kind==8)) {
        Sprite_ResumeAnimation(obj);
    }
}

#pragma opt_propagation off
#pragma opt_if-conversion off
void Ov003_RefreshMapPreview(void *obj);
#pragma opt_if-conversion reset
