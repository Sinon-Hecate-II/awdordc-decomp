/* 9 functions from 0x02226214 to 0x022262EC (ov009), found by ds-decomp. */
#include "common.h"
#include "ov009_link.h"

/* During an active link game, re-announce the local player when its stored slot
 * no longer matches the local player record (both are 0x60-byte announce
 * records).  `owner` is the sprite object the announce hangs off. */
void RefreshLinkPlayerAnnounce(M2C_UNK owner) {
    s32 ByteCompareN(s32, s32, M2C_UNK);
    s32 GetLinkLocalPlayerInfo();
    s32 GetLinkPlayerSlot(s32);
    s32 GetLinkPhase();
    M2C_UNK GetLinkLocalPlayerId();
    M2C_UNK SpawnLinkPlayerAnnounce(M2C_UNK);
    s32 localRecord;

    if ((GetLinkPhase() != LINK_PHASE_ACTIVE) && (GetLinkPhase() != LINK_PHASE_INGAME)) {
        return;
    }
    localRecord = GetLinkLocalPlayerInfo();
    if (ByteCompareN(localRecord, GetLinkPlayerSlot(GetLinkLocalPlayerId()), LINK_PLAYER_ANNOUNCE_SIZE) == 0) {
        return;
    }
    SpawnLinkPlayerAnnounce(owner);
}

/* Create a link announce refresher sprite object for `owner` and install the
 * refresher's vtable (its destroy method and draw callback) on it. */
void SpawnLinkPlayerAnnounceRefresher(M2C_UNK owner) {
    extern M2C_UNK gLinkAnnounceRefresherVtable;
    extern M2C_UNK gLinkAnnounceRefresherClass;
    M2C_UNK **object;

    object = CreateSpriteFromClass(&gLinkAnnounceRefresherClass, owner);
    if (object != NULL) {
        *object = &gLinkAnnounceRefresherVtable;
    }
}

/* Remove every link announce refresher: the sprites of
 * gLinkAnnounceRefresherClass that re-announce the local player while a link
 * game is active. */
void DeleteLinkAnnounceRefreshers(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gLinkAnnounceRefresherClass;
    DeleteSpriteObjectsOfClass(&gLinkAnnounceRefresherClass);
}

/* Deleting destructor of the link announce refresher (slot 1 of
 * gLinkAnnounceRefresherVtable): the refresher owns nothing, so only free it. */
s32 DeleteLinkAnnounceRefresher(s32 refresher) {
    M2C_UNK MemFree();
    MemFree();
    return refresher;
}

/* Non-deleting destructor of the link announce refresher (slot 0 of
 * gLinkAnnounceRefresherVtable): the refresher owns nothing, so it is empty. */
void LinkAnnounceRefresherDestructor(void) {

}

/* Deleting destructor of the link-result sprite (slot 1 of
 * gLinkResultSpriteVtbl): the sprite owns nothing, so only free it. */
s32 LinkResultSprite_Delete(s32 sprite) {
    M2C_UNK MemFree();
    MemFree();
    return sprite;
}

/* Non-deleting destructor of the link-result sprite (slot 0 of
 * gLinkResultSpriteVtbl): the sprite owns nothing, so it is empty. */
void LinkResultSprite_Destructor(void) {

}

/* Non-deleting destructor of the link status label CreateLinkStatusLabel builds
 * (slot 0 of gLinkStatusLabelVTable): the label owns nothing, so it is empty. */
void LinkStatusLabel_Destroy(void) {

}

/* Deleting destructor of the link status label CreateLinkStatusLabel builds
 * (slot 1 of gLinkStatusLabelVTable): the label owns nothing, so only free it
 * and return it. */
s32 LinkStatusLabel_Delete(s32 label) {
    M2C_UNK MemFree();
    MemFree();
    return label;
}

