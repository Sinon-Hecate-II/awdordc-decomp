/* Split from ov003_0220856C.c; original range 0x02209258–0x02209310. */
#include "common.h"
#include "ov003_menu.h"
#include "ov003_menu.h"

s16 GetSpriteAnimValue(void *);
void FinishSprite3DScene(void);
void SetupSprite3DScene(s32);
s32 Divide(s32, s32);
void SetGxPolygonAttr(s32, s32);
void func_020a8cf0(s32, s32, s32, s32, u16, s32, u16, u16, u16, volatile u16);
s32 Ov003_IsValueInRange(s32, s32, s32);
s32 CampaignSaveSlotInUse(s32);
s32 GetCenteredMargin(s32, s32);
void GetSaveType(s32, s32);
s32 IsUnitAvailable(void);
void DrawSolidQuadScaled(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
static inline u8 Animated856(void *p){return M2C_FIELD(p,u8 *,0x34)!=0;}
static inline u8 Mode856(void *p,s32 m){return M2C_FIELD(M2C_FIELD(p,void **,0x3c),u8 *,15)==m;}
static inline u8 Pair856(void *p,u8 i){return M2C_FIELD(M2C_FIELD(p,void **,0x3c),u8 *,15)==8 && i<=1;}
static inline u8 Split856(void *p,u8 i){return Mode856(p,8)&&Ov003_IsValueInRange(i,2,4)!=0;}
static inline u8 Row856(void *p,u8 i,u8 target){return Mode856(p,8)&&i==target;}
static inline s32 Selected856(void *p,s32 none){void *q=M2C_FIELD(M2C_FIELD(p,void **,0x5c),void **,0);return (u8)((q?M2C_FIELD(q,u16 *,8):none)-11);}
static inline u8 Small856(s32 value){return value<3;}

void func_ov003_0220856c(void *arg0,s32 arg1,s32 arg2);

/* Whether the ov003 menu's selection context is showing the campaign save-slot
 * list, whose rows are the campaign's save slots. */
u8 Ov003_IsCampaignSaveSlotMode(void *menu) {
    u8 isSaveSlotList;

    if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_CAMPAIGN_SAVE) {
        isSaveSlotList = 1;
    } else {
        isSaveSlotList = 0;
    }
    return isSaveSlotList;
}

/* True when the unit-list menu is in its split-row mode and `row` is the first
 * split option row (MENU_SPLIT_ROW_FIRST), the row whose option counter the
 * left/right keys step (Ov003_StepOptionCounter0). */
u8 IsMenuSplitCounter0Row(void *menu, s32 row) {
    s32 active;
    s32 result;

    if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_SPLIT_ROWS) active = 1;
    else active = 0;
    if ((active & 0xFF) && row == MENU_SPLIT_ROW_FIRST) result = 1;
    else result = 0;
    return result;
}

/* Whether `row` is the second split option row (row 3) of the unit list while
 * the selection context is in the split-row layout. */
u8 IsMenuSplitCounter1Row(void *menu, s32 row) {
 s32 active;
 s32 result;
 if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_SPLIT_ROWS) active = 1;
 else active = 0;
 if ((active & 0xFF) && row == MENU_SPLIT_ROW_FIRST + 1) result = 1;
 else result = 0;
 return result;
}

/* Whether `row` is the third split option row (row 4) of the unit list while the
 * selection context is in the split-row layout. */
u8 IsMenuSplitCounter2Row(void *menu, s32 row) {
 s32 active;
 s32 result;
 if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_SPLIT_ROWS) active = 1;
 else active = 0;
 if ((active & 0xFF) && row == MENU_SPLIT_ROW_LAST) result = 1;
 else result = 0;
 return result;
}

