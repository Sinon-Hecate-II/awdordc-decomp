/* Split from ov000_021A2100.c; original range 0x021A2100–0x021A21F8. */
#include "common.h"
extern void **gCurrentMap;
extern u8 *gAiState;
extern u8 gAiTargetCandidates;
extern s8 gProductionSiteTerrain[], gTerrainPropertyType[], gAiRangeLayer[];
extern u16 gPlayerUnitIdBase[];
extern u8 data_ov000_021df590[], data_ov000_021df594[];
extern u8 gAiCommand[];

/* Among candidate entries, return index of the one with highest score that is visible/passable. */
s16 func_ov000_021a2100(s32 areaX, s32 areaY) {
    void SelectMapLayer(void *);
    void FloodFillUnitRange(s32, s32, s32, s32, s32);
    extern void **gCurrentMap;
    extern u8 *gAiState;
    extern u8 gAiTargetCandidates;
    extern s8 gAiRangeLayer[];
    u8 *entry;
    s32 i;
    s32 bestScore;
    s16 bestIndex;
    u8 score;

    bestScore = 0;
    bestIndex = -1;
    entry = &gAiTargetCandidates;
    SelectMapLayer(gAiRangeLayer);
    FloodFillUnitRange(areaX, areaY, 1, 3, 0);
    SelectMapLayer((u8 *)*gCurrentMap + 0x1E30);
    for (i = 0; i < *gAiState; i++, entry += 12) {
        if (entry[3] < 252U && entry[2] == 1 &&
            gAiRangeLayer[entry[0] + entry[1] * M2C_FIELD(*gCurrentMap, u16 *, 0x5144)] >= 0) {
            score = entry[8];
            if (bestScore <= score) {
                bestScore = score;
                bestIndex = i;
            }
        }
    }
    return bestIndex;
}

s32 func_ov000_021a21f8(s32 arg0);

#pragma opt_propagation off
/* Plan a special-unit action if no conflicting units exist, a target is available, and the player can afford it. */
s32 func_ov000_021a2db8(void);
