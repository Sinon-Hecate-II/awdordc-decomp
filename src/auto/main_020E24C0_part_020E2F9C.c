/* Split from main_020E24C0.c; original range 0x020E2F9C–0x020E34BC. */
#include "common.h"
#include "gx.h"
typedef struct { u8 low:4; u8 high:4; } MenuNibble;
typedef struct { u32 x:9; u32 y:9; u32 layer:8; u32 rest:6; } MenuSpriteFlags;
extern M2C_UNK data_0212c6a8, gPlayerLabelVTable, gSpriteDesc64x32, data_0212c5c4;
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
static inline void MenuSpriteOrigin(void *p,u16 x,u16 y) { M2C_FIELD(p,MenuSpriteFlags*,0x40).x=x; M2C_FIELD(p,MenuSpriteFlags*,0x40).y=y; }
static inline void MenuSetFrame(void *p,u16 frame) { M2C_FIELD(p,u16*,0x3e)=frame; }
static inline void MenuSetResource(void *p,void *resource) { M2C_FIELD(p,void**,0x44)=resource; }

extern s32 gNameGraphicFiles[];
extern M2C_UNK sBmapDir, sTerrainMojiFile, sUnitMojiFile, sGroundUnitDir, sCgNameNarc, sTerrainNameFile, sUnitNameFile, sWeaponNameFile;

#pragma opt_propagation off
void func_020e24c0(s32 arg0);
#pragma opt_propagation reset
void func_020e2a2c(s32 arg0);

/* Deleting destructor of a scene player label: restore the class vtable, free
 * the label's heap block, release the shared username font and free the object.
 * (PlayerLabel_Destroy is the non-deleting twin.) */
void *PlayerLabel_DestroyAndFree(void *label) {
    M2C_UNK MemFree();
    M2C_UNK ReleaseUsernameFont();
    extern M2C_UNK gPlayerLabelVTable;
    M2C_FIELD(label, M2C_UNK **, PLAYER_LABEL_VTABLE) = &gPlayerLabelVTable;
    if (M2C_FIELD(label, void **, PLAYER_LABEL_BUFFER) != 0) MemFree(M2C_FIELD(label, void **, PLAYER_LABEL_BUFFER));
    ReleaseUsernameFont();
    MemFree(label);
    return label;
}

/* Non-deleting destructor of a scene player label: restore the class vtable,
 * free the label's heap block and release the shared username font. */
void *PlayerLabel_Destroy(void *label) {
    M2C_UNK MemFree();
    M2C_UNK ReleaseUsernameFont();
    extern M2C_UNK gPlayerLabelVTable;
    M2C_FIELD(label, M2C_UNK **, PLAYER_LABEL_VTABLE) = &gPlayerLabelVTable;
    if (M2C_FIELD(label, void **, PLAYER_LABEL_BUFFER) != 0) {
        MemFree(M2C_FIELD(label, void **, PLAYER_LABEL_BUFFER));
    }
    ReleaseUsernameFont();
    return label;
}

/* Point the file loader at the shogun (CO) info archive's directory,
 * "/info/syogun_info", before its localized NARC is opened. */
void SetShogunInfoFileDirectory(void) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    extern M2C_UNK sShogunInfoDir;
    SetFileDirectory(&sShogunInfoDir);
}

/* Returns the name-graphic file (.cg) of the CO whose face id is `faceId`, or
 * NULL when no CO has that face. */
s32 GetNameFileForFace(s32 faceId) {
    extern FaceNameFile gShogunNameFiles[];
    s32 i;
    FaceNameFile *entry;

    entry = gShogunNameFiles;
    i = 0;
    do {
        if (faceId == entry->faceId) return (s32)entry->nameFile;
        i++;
        entry++;
    } while (i < FACE_NAME_FILE_COUNT);
    return 0;
}

/* Return the file name ("shogun_name.cl") of the CO (shogun) name graphic. */
M2C_UNK *GetShogunNameFileName(void) {
    extern M2C_UNK sShogunNameFile;
    return &sShogunNameFile;
}

/* Creates one menu text sprite for `owner` at (x, y), configures its tile and
 * style, clips and draws it, and stores it in *outSprite.  When `value` is not
 * -1 the sprite is also given that value to display. */
void CreateMenuTextSprite(void **outSprite, s32 x, s32 y, M2C_UNK kind, s32 resourceId, u8 style, s32 value, s32 owner, u8 secondLayer) {
    M2C_UNK SpriteCellListSetCellRect(void *, M2C_UNK, s16, s16, s32, s32);
    M2C_UNK Show3DSprite(void *);
    M2C_UNK Set3DSpriteSlideTargetAndStart(void *, s16, s16, s16, s32);
    M2C_UNK InitUnitSprite(void *, M2C_UNK, s32, u8, s32);
    M2C_UNK RefreshUnitSpriteCell(void *);
    s32 GetUnitSpriteWidth(void *);
    s32 GetUnitSpriteHeight(void *);
    M2C_UNK CreateUnitSpriteButtonTask(void *, u16);
    void *CreateUnitSprite(s32);
    void *sprite;
    s16 fh1, fw1;
    s16 yPos, xPos;
    s32 fw;
    s16 fh2, fw2;
    s32 fw3;
    s32 hasFrame1, hasFrame2;
    u8 second;

    *outSprite = CreateUnitSprite(owner);
    if (secondLayer != 0) {
        second = 1;
    } else {
        second = 0;
    }
    InitUnitSprite(*outSprite, kind, resourceId, style, (s32) second);
    yPos = y;
    xPos = x;
    sprite = *outSprite;
    Set3DSpriteSlideTargetAndStart(sprite, xPos, yPos, xPos, (s32) yPos);
    if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) {
        hasFrame1 = 1;
    } else {
        hasFrame1 = 0;
    }
    if (hasFrame1 & 0xFF) {
        fh1 = M2C_FIELD(sprite, s16 *, 0x52);
        fw1 = M2C_FIELD(sprite, s16 *, 0x50);
        fw = GetUnitSpriteWidth(sprite);
        SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, fw1, fh1, (s32)(u16) fw, (s32)(u16) GetUnitSpriteHeight(sprite));
    }
    M2C_FIELD(sprite, s16 *, 0x34) = xPos;
    M2C_FIELD(sprite, s16 *, 0x36) = yPos;
    if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) {
        hasFrame2 = 1;
    } else {
        hasFrame2 = 0;
    }
    if (hasFrame2 & 0xFF) {
        fh2 = M2C_FIELD(sprite, s16 *, 0x52);
        fw2 = M2C_FIELD(sprite, s16 *, 0x50);
        fw3 = GetUnitSpriteWidth(sprite);
        SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, fw2, fh2, (s32)(u16) fw3, (s32)(u16) GetUnitSpriteHeight(sprite));
    }
    Show3DSprite(*outSprite);
    RefreshUnitSpriteCell(*outSprite);
    if (value == -1) {
        return;
    }
    CreateUnitSpriteButtonTask(*outSprite, (u16) value);
}

/* Returns the console's current menu language (a LANGUAGE_* value). */
u8 GetLanguage(void) {
    extern u8 gLanguage;
    return gLanguage;
}

/* Set the game's language from `language`: only English, French and Spanish
 * ship with this version, so any other value keeps the default, English. */
void SetLanguage(s32 language) {
    extern u8 gLanguage;
    gLanguage = LANGUAGE_ENGLISH;
    if (language == LANGUAGE_ENGLISH || language == LANGUAGE_FRENCH || language == LANGUAGE_SPANISH) {
        gLanguage = language;
    }
}

/* Format `fileName` into the shared name buffer with the prefix of the console's
 * current language ("e_%s", "f_%s", ...), or the plain name while no language is
 * set.  Returns the buffer, or NULL for a null name. */
M2C_UNK *GetLocalizedFileName(s32 fileName) {
    M2C_UNK StringFormat(M2C_UNK *, M2C_UNK *, s32);
    extern M2C_UNK gFileNameFormatPlain;
    extern M2C_UNK gFileNameFormatEnglish;
    extern M2C_UNK gFileNameFormatFrench;
    extern M2C_UNK gFileNameFormatGerman;
    extern M2C_UNK gFileNameFormatItalian;
    extern M2C_UNK gFileNameFormatSpanish;
    extern M2C_UNK gLocalizedFileName;
    u32 language;

    if (fileName == 0) {
        return NULL;
    }
    language = GetLanguage();
    switch (language) {
    default:
        break;
    case LANGUAGE_UNSET:
        StringFormat(&gLocalizedFileName, &gFileNameFormatPlain, fileName);
        break;
    case LANGUAGE_ENGLISH:
        StringFormat(&gLocalizedFileName, &gFileNameFormatEnglish, fileName);
        break;
    case LANGUAGE_FRENCH:
        StringFormat(&gLocalizedFileName, &gFileNameFormatFrench, fileName);
        break;
    case LANGUAGE_GERMAN:
        StringFormat(&gLocalizedFileName, &gFileNameFormatGerman, fileName);
        break;
    case LANGUAGE_ITALIAN:
        StringFormat(&gLocalizedFileName, &gFileNameFormatItalian, fileName);
        break;
    case LANGUAGE_SPANISH:
        StringFormat(&gLocalizedFileName, &gFileNameFormatSpanish, fileName);
        break;
    }
    return &gLocalizedFileName;
}

/* Format the file name with the console's language prefix; while no language is
 * set yet (LANGUAGE_UNSET) the English prefix is used, then the old language is
 * restored. */
M2C_UNK *GetLocalizedFileNameDefault(s32 fileName) {
    M2C_UNK *localizedName;
    u8 language;

    language = ((s32 (*)(void))GetLanguage)();
    if (language == LANGUAGE_UNSET) SetLanguage(LANGUAGE_ENGLISH);
    localizedName = GetLocalizedFileName(fileName);
    SetLanguage(language);
    return localizedName;
}

/* Clear the name/character graphic buffer slots; the buffers themselves are
 * released by FreeNameGraphicFiles. */
void ClearNameGraphicFiles(void) {
    extern s32 gNameGraphicFiles[];
    s32 i = 0;

    do {
        gNameGraphicFiles[i] = 0;
        i++;
    } while (i < NAME_GRAPHIC_FILE_COUNT);
}

/* Reload the name/character graphics: the two standalone .cg files
   "ter_moji.cg" and "unit_moji.cg", then the terrain, unit and weapon name
   tables held in cg_name.narc. */
void LoadNameGraphicFiles(void) {
 void FreeNameGraphicFiles(void);
 M2C_UNK SetFileDirectory();
 s32 LoadFileToBuffer();
 void OpenNarcArchive();
 s32 LoadNarcMemberToBuffer();
 void CloseNarcArchive();
 FreeNameGraphicFiles();
 SetFileDirectory(&sBmapDir);
 gNameGraphicFiles[0]=LoadFileToBuffer(GetLocalizedFileName((s32)&sTerrainMojiFile),1);
 gNameGraphicFiles[1]=LoadFileToBuffer(GetLocalizedFileName((s32)&sUnitMojiFile),1);
 SetFileDirectory(&sGroundUnitDir);
 OpenNarcArchive(GetLocalizedFileName((s32)&sCgNameNarc));
 gNameGraphicFiles[2]=LoadNarcMemberToBuffer(GetLocalizedFileName((s32)&sTerrainNameFile));
 gNameGraphicFiles[3]=LoadNarcMemberToBuffer(GetLocalizedFileName((s32)&sUnitNameFile));
 gNameGraphicFiles[4]=LoadNarcMemberToBuffer(GetLocalizedFileName((s32)&sWeaponNameFile));
 CloseNarcArchive();
}

/* Frees the five name/character graphics buffers loaded by LoadNameGraphicFiles
 * (the two standalone .cg files and the terrain, unit and weapon name tables)
 * and clears their slots. */
void FreeNameGraphicFiles(void) {
    void HeapFreeBlock(s32);
    s32 file = 0;

    do {
        if (gNameGraphicFiles[file] != 0) {
            HeapFreeBlock(gNameGraphicFiles[file]);
        }
        gNameGraphicFiles[file] = 0;
        file++;
    } while (file < 5);
}

/* The loaded buffer of the name-graphic file at index `file` (0..4, in the order
 * NAME_GRAPHIC_FILE_COUNT describes), or NULL when it is not loaded. */
s32 GetNameGraphicFile(s32 file) {
    extern s32 gNameGraphicFiles[];
    return gNameGraphicFiles[file];
}

/* Creates the game's main heap: hand the whole arena (its low to high bound,
 * 8-byte aligned) to CreateExpHeapInRange, store the resulting expanded heap in
 * gGameHeap and clear its allocation flags. */
void InitGameHeap(void) {
    s32 GetArenaHi(M2C_UNK);
    s32 GetArenaLo(M2C_UNK);
    s32 AllocFromArena(M2C_UNK, s32, M2C_UNK);
    s32 CreateExpHeapInRange(s32, s32, M2C_UNK);
    M2C_UNK SetHeapFlags(s32, M2C_UNK);
    extern s32 gGameHeap;
    s32 heap;
    s32 arenaLo;
    s32 arenaSize;

    arenaLo = GetArenaLo(0);
    arenaSize = (GetArenaHi(0) - arenaLo) & ~7;
    heap = CreateExpHeapInRange(AllocFromArena(0, arenaSize, 8), arenaSize, 0);
    gGameHeap = heap;
    SetHeapFlags(heap, 0);
}

/* Temporarily clear the interrupt master enable (REG_IME), read its value back
 * while cleared, restore the saved value and return the value read while
 * interrupts were disabled.  Called after resource loads/unloads and at the end
 * of boot init. */
u16 ClearAndRestoreInterrupts(void) {
    u16 saved;
    u16 cleared;
    saved = REG_IME;
    REG_IME = 0;
    cleared = REG_IME;
    REG_IME = saved;
    return cleared;
}

