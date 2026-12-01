/* Split from ov003_021EBEC0.c; original range 0x021EBEC0–0x021EBFCC. */
#include "common.h"
#include "waypoint_panel.h"
typedef struct { u32 x:9; u32 y:9; u32 rest:14; } SpritePosC57C;
#pragma opt_propagation off
static inline s32 ov003_entries_differ(s32 arg0) {
 s32 count; s32 entry; u8 i;
 i=0; count=M2C_FIELD(arg0,s8*,4)-1;
 for(;i<count;i++){entry=arg0+i*24; if(M2C_FIELD(entry,s32*,0x18)!=M2C_FIELD(entry,s32*,0x30))return 1;}
 return 0;
}

void RestoreWaypointOption(u8 *);
#pragma inline off
/* Cancel the selected panel action, restoring an option edit before returning to its player slot. */
void HandleWaypointPanelCancel(void *panel, u32 selection) {
    void PlaySoundEffect(u32);
    void ToggleWaypointPanelMode(void *);
    s32 IsWaypointPanelIdle(void *);
    void SetWaypointPanelState(void *, s32);
    void RestoreWaypointOption(u8 *);
    void UpdateWaypointSelection(void *, s32);

    PlaySoundEffect(0x1000f);
    switch (selection) {
    case 25:
    case 3:
    case 2:
    case 1:
    case 0:
        ToggleWaypointPanelMode(panel);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (IsWaypointPanelIdle(panel)) ToggleWaypointPanelMode(panel);
        else SetWaypointPanelState(panel, WAYPOINT_PANEL_IDLE);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        RestoreWaypointOption(M2C_FIELD(panel, u8 **, WAYPOINT_PANEL_MENU_OFFSET));
        SetWaypointPanelState(panel, WAYPOINT_PANEL_IDLE);
        UpdateWaypointSelection(panel, WAYPOINT_ACTION_CURRENT_SLOT);
        break;
    case 21:
    case 22:
    case 23:
    case 24:
        if (IsWaypointPanelIdle(panel)) ToggleWaypointPanelMode(panel);
        else SetWaypointPanelState(panel, WAYPOINT_PANEL_IDLE);
        break;
    }
}

#pragma push
#pragma opt_propagation on
void ToggleWaypointPanelMode(void *p);
#pragma pop

/* Apply the option the player-option menu was editing to the selected waypoint
 * slot (and to the list's current option), unless the link rules reserve the
 * slot for another player, or the option itself is not a usable CO choice. */
void RestoreWaypointOption(u8 *list);

#pragma push
#pragma opt_propagation on
/* Applies a waypoint-input action to the option panel's waypoint list and, if
 * the selection changed, refreshes the option cursor, its info text and the
 * saved cursor position. */
void UpdateWaypointSelection(void *panel, s32 action);
#pragma pop
/* Toggle a waypoint slot's two-state variant byte (WAYPOINT_LIST_SLOT_VARIANTS
 * + slot) between 1 and 2; the slot draws its alternate option-cell tile when
 * the variant is 2. */
void ToggleWaypointSlotVariant(u8 *list, s32 slot);

s32 InRange(u8,s32,s32);
void StepCounter(s32,s32,s32);
s32 WaypointOptionsDiffer(void*);
#pragma inline on
#pragma opt_propagation on
/* Decrements counter entry `index` by one (wrapping or clamping to its min/max at
 * +0x1c/+0x20 when the wrap byte at +0x28 is set), then steps the sibling counter
 * -1 and recurses while the entry group keeps changing. */
void StepCounterDown(void *counters, s32 index, s32 force);
/* Applies the waypoint option panel action the player picked (direction group 0-3,
 * slot group 4-7, option group 8-20, group 21-24, or 25 = confirm): updates the
 * panel's selection and state, and plays the select or error sound. */
void ApplyWaypointMenuAction(void *arg0, u32 arg1);

/* Whether the waypoint panel may run `action`: every action is allowed without a
 * link session; in one, the groups 0-3, 8-20 and 25 are open to everyone, 21-24
 * only to the session host, and 4-7 to nobody. */
s32 CanUseWaypointAction(M2C_UNK panel,M2C_UNK action);

