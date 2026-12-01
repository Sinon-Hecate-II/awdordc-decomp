/* Split from ov003_021F8C20.c; original range 0x021F92F4–0x021F9B30. */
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
void Ov003_SendLocalMapSelectState(void *menu);

/* Advance obj's animation step, or reset it, depending on its kind. */
void func_ov003_021f9200(void *obj);

#pragma opt_propagation off
#pragma opt_if-conversion off
void Ov003_RefreshMapPreview(void *obj) {
    s32 id;
    s32 value;
    void *saved;
    u32 kind;
    M2C_FIELD(obj,u8 *,0x39) &= ~0x80;
    id=MapId92(obj);
    M2C_FIELD(obj,u8 *,0x3a) = (M2C_FIELD(obj,u8 *,0x3a)&~0x7f)|0x20;
    if(IsMapKind92(obj)) {
        if((u32)id>=225 && (u32)id<425 && IsCampaignMapCategory()) {
            value=0;
            if(IsMapKind92(obj)) value=id;
            if(!Ov003Battle_IsSoloLinkSession() && IsCampaignMapHeaderCategory() && IsCampaignMapForLocalPlayer(id)) value=GetCampaignMapBaseId(id);
            if(value) { LoadMapRecord(value,GetMapRecordBuffer()); ResetMapUnits(); }
        }
        PreloadMapTileset(id);
        if((u32)id>=225 && (u32)id<425 && IsCampaignMapHeaderCategory() && !Ov003Battle_IsSoloLinkSession() && !IsCampaignMapForLocalPlayer(id)) {
            M2C_FIELD(obj,u8 *,0x39)|=0x80;
            ApplyMapHeader(GetCampaignMapHeader(id-225));
        } else LoadBattleMap(id);
    }
    M2C_FIELD(obj,u16 *,0x40)=M2C_FIELD(*gCurrentMap,u16 *,0x5144)*4;
    M2C_FIELD(obj,u16 *,0x42)=M2C_FIELD(*gCurrentMap,u16 *,0x5146)*4;
    saved=gCur3DSpriteEngine;
    gCur3DSpriteEngine=g3DSpriteEngineSub;
    ClearTileRect(M2C_FIELD(gCur3DSpriteEngine,void **,0x2c),17,2);
    DrawTextLine(0,0,3,GetMapName(id),0x9000,(u16)((((u32)M2C_FIELD(obj,u8 *,0x3b)<<24)>>31)*32+1));
    M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=8;
    Clear3DSpriteLayer(0);
    kind=(u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28;
    if(((u8)(kind==2)||(u8)(kind==4)||(u8)(kind==6)||(u8)(kind==7)||(u8)(kind==8)) && (u8)IsUnavailable92(id)) {
        SetFileDirectory(data_ov003_02210398);
        LoadDecompressedFileTo(GetLocalizedFileName(data_ov003_022103a0),M2C_FIELD(gCur3DSpriteEngine,void **,0x20));
        OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,void **,0x20),(u16)Get3DSpriteLayerSize((u8)((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<29)>>29),0),0);
    } else if(!Ov003Battle_IsSoloLinkSession() && IsLinkSessionActive() && (u32)id>=225 && (u32)id<425 && !IsCampaignMapForLocalPlayer(id)) {
        SetFileDirectory(data_ov003_022103b0);
        LoadDecompressedFileTo(GetLocalizedFileName(data_ov003_022103b8),M2C_FIELD(gCur3DSpriteEngine,void **,0x20));
        OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,void **,0x20),(u16)Get3DSpriteLayerSize((u8)((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<29)>>29),0),0);
    } else {
        DrawMapPreviewLayer(M2C_FIELD(gCur3DSpriteEngine,void **,12),M2C_FIELD(gCur3DSpriteEngine,void **,0x20),(((u32)M2C_FIELD(obj,u8 *,0x3b)<<24)>>31)*322+1,5);
        M2C_FIELD(obj,u8 *,0x3b)=(M2C_FIELD(obj,u8 *,0x3b)&~0x80)|((u8)!(((u32)M2C_FIELD(obj,u8 *,0x3b)<<24)>>31)<<7);
    }
    M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
    gCur3DSpriteEngine=saved;
    if((!IsLinkSessionActive() && (u8)IsUnavailable92(id)) || (IsLinkSessionActive() && !Ov003Battle_IsSoloLinkSession() && (u32)id>=225 && (u32)id<425 && !IsCampaignMapForLocalPlayer(id)))
        MI_CpuFill8((u8 *)M2C_FIELD(obj,void **,0x44)+0x1830,0,60);
    else CountMapProperties((u8 *)M2C_FIELD(obj,void **,0x44)+0x1830);
    kind=(u32)(M2C_FIELD(obj,u8 *,0x3b)<<28)>>28;
    if((u8)(kind==2)) return;
    value=IsUnavailable92(MapId92(obj));
    {
        void *sprite=M2C_FIELD(M2C_FIELD(obj,void **,0x68),void **,0x20);
        if ((u8)value == 0) {
            u16 palette=(u32)(M2C_FIELD(sprite,u8 *,0x59)<<28)>>28;
            M2C_FIELD(sprite,u32 *,0x40)=(M2C_FIELD(sprite,u32 *,0x40)&~0x3fc0000)|(((u32)palette<<24)>>6);
            M2C_FIELD(sprite,u8 *,0x5a)=0;
            return;
        } else {
            u16 palette=((u32)(M2C_FIELD(sprite,u8 *,0x59)<<28)>>28)+2;
            M2C_FIELD(sprite,u32 *,0x40)=(M2C_FIELD(sprite,u32 *,0x40)&~0x3fc0000)|(((u32)palette<<24)>>6);
            M2C_FIELD(sprite,u8 *,0x5a)=0;
        }
    }
}
#pragma opt_if-conversion reset
