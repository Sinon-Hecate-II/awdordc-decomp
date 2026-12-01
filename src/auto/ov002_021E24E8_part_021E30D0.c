/* Split from ov002_021E24E8.c; original range 0x021E30D0–0x021E3210. */
#include "common.h"
#include "ov002_panel.h"
#include "gx.h"

typedef struct SlotEntry { s16 value; u8 index:3; u8 rest:5; u8 pad; } SlotEntry;
static inline void SetSlotIndex(SlotEntry *p, u8 index) { p->index=index; }
extern M2C_UNK data_ov002_021ea704;
static inline void *init_021e2848(void *p) {
M2C_FIELD(p,M2C_UNK **,0)=&data_ov002_021ea704;
M2C_FIELD(p,s32 *,8)=0;
M2C_FIELD(p,s32 *,12)=0;
return p;
}



/* Recursively tear down a node's right/child subtree, freeing every child pointer. */
void FreeModelList1(void *, void *);
/* Recursively tear down a node's right/child subtree, freeing every child pointer. */
void FreeModelNode(void *node);

void FreeModelList1(void *owner, void *node);

/* Set the active flag on an effect node and on every node below it, so the whole
 * subtree is stepped again (effect script command 27). */
void Ov002_EnableEffectNodes(void *node);

/* Clear the active flag on an effect node and on every node below it, so the
 * whole subtree stops being stepped (the counterpart of Ov002_EnableEffectNodes). */
void Ov002_DisableEffectNodes(void *node);

/* Set a value on the effect node's FX_NODE_FLAG_51 byte and on every node below
 * it in its child chain. */
void Ov002_SetEffectNodesFlag51(void *node, s8 value);

/* Total length in frames of an effect node's selected script: the sum of its
 * commands' frame counts.  A command that stops or finishes the script ends the
 * sum; one that loops or jumps may run forever, so the whole script is 0 frames. */
s32 Ov002_GetEffectScriptDuration(void *node);

/* Create the effect node for a template: chain the template's previous node as a
 * sibling, allocate and initialise a new node, and copy the template's resource,
 * translation and display fields into it.  `variant` picks the resource variant
 * (the template's command byte minus 0x41 or 0x51); side is -1 or 1, the node's
 * initial translation offset. */
void Ov002_CreateEffectNode(void *tmpl, s32 variant, s32 side);

/* Clear every effect node below `node` whose selected script is `scriptIndex`:
 * detach its resource and current frame so it stops drawing. */
void Ov002_ClearEffectNodesWithScript(void *node, s32 scriptIndex);

/* Free-entry vtable slot (+0x00) of the base effect-node class: the generic effect
 * node owns no resource of its own to release, so this is intentionally empty. */
void BaseEffectNodeFreeEntry(void);

/* Per-frame update vtable slot (+0x04) of the base effect-node class: the
 * generic node has no update of its own, so this is intentionally empty. */
void BaseEffectNodeUpdate(void);

/* "At limit" vtable slot (+0x08) of the base effect-node class: the generic
 * effect node never reaches a variant limit, so this always reports 0. */
s32 BaseEffectNodeAtLimit(void);

/* Effect-script action (opcodes 16/17): flash the node's effect.  The node's
 * palette/effect bank and its row in the CO's effect tables select both the
 * effect node to flash (first table) and the palette to flash it with (second);
 * the selected node flashes for `frames` ticks. */
void SetEffectNodePaletteFlash(void *node, s32 frames);

/* Effect-script command 18: start the screenshake of the unit view the effect
 * node's palette/effect bank selects. */
void Ov002_StartEffectNodeUnitViewShake(void *node);

/* Effect-script action (opcode 26): create the effect disc of the unit model
 * standing in the node's side's model slot of the battle unit views: the node's
 * FX_NODE_PALETTE picks the side and FX_NODE_TABLE_INDEX the model slot, and the
 * disc sits (x, y) pixels from the model's default position. */
void Ov002_CreateSlotEffectDisc(void *node, s32 x, s32 y);

/* Reset an effect node's script selection and clear its motion, scale ramp and
 * screen-drift state. */
void InitEffectNode(void *node);

/* Give an effect node its resource, shape, kind and starting script, then start
 * its lifetime counter at 0 so the node is stepped from the next frame on (a
 * lifetime of -1 leaves it finished). */
void SetEffectNodeResource(void *node, s32 resource, s16 shape, s8 kind, u8 script);

/* Per-frame update of an effect node.  While it is alive, advance its lifetime
 * and integrate its motion (position += velocity, velocity += acceleration, scale
 * += scale step).  A node that moves while scaling (FX_NODE_MODE_86) finishes
 * after FX_NODE_DURATION ticks, otherwise once it leaves the screen; before that
 * its scale eases from FX_NODE_SCALE_FROM to FX_NODE_SCALE_TO.  The node's script
 * and children are updated last. */
void UpdateEffectNode(void *node);

/* Effect-node class transform callback (vtable +0x0C), run by DrawEffectNode just
 * before the node's vertices: queue the node's translation into the geometry
 * engine's matrix (x negated on the flipped side; the node's mode-86 flag inverts
 * `flip`), then, unless the scale (current scale * speed / 256) is exactly 1.0,
 * a uniform scale of it in the GX's 20.12 fixed point. */
void SetEffectNodeDrawTransform(void *node,u8 flip);

/* Draw an effect node and its subtree, flipped when its move-while-scaling flag is set. */
void Ov002_DrawEffectNode(void *node);

/* Set an effect node's position: its whole-pixel translation (SetEffectNodeTranslation
 * reads the same node/x/y registers) and its 8.8 fixed-point position fields. */
void SetEffectNodePosition(void *node, s32 x, s32 y);

/* Fill an effect node's timed motion from an effect record: per-tick velocity
 * and acceleration, the duration and the scale ramp.  The node starts at the
 * ramp's from-scale when the motion runs for a duration, otherwise at its
 * to-scale; clearing the move-while-scaling mode makes it ease first, then move. */
void SetEffectNodeMotion(void *node, s32 velocityX, s32 velocityY, s32 accelX, s32 accelY, s32 duration, s16 scaleFrom, s16 scaleTo, s16 scaleStep);

/* Configure an effect node's timed motion from an effect's transform values:
 * per-tick velocity and acceleration, the duration and the scale ramp, then
 * rewind the node's fixed-point position by the whole path so it settles on
 * (x, y) once the motion finishes. */
void SetEffectNodeTransform(void *node, s32 x, s32 y, s32 accelX, s32 accelY, s32 frames, s16 endScale, s16 scaleStep);

/* Set the screen-space drift and scale factor used when drawing an effect node. */
void SetEffectNodeScreenPosition(void *node, s16 screenX, s16 screenY, u16 screenScale);

/* Whether an effect node has left the screen in the direction it is
 * accelerating towards: its drifted position (whole pixels, scaled by
 * FX_NODE_SCREEN_S) is past that edge, so its handler can finish and free it. */
s32 IsEffectNodeOffScreen(void *node);

/* Shuffle the five auto-attack slot indices for a panel: take a fixed order from the caller when given, otherwise randomize-then-anchor specific slots, then build a descending priority index table. */
void func_ov002_021e2eb8(void *panel, void *slotTable, void *orderSeq);

/* Swap the bytes stored at `first` and `second`. */
void Ov002_SwapBytes(u8 *first, u8 *second);

#pragma opt_strength_reduction off
void func_ov002_021e3044(u8 *arg0, s32 arg1, s32 arg2);
#pragma opt_strength_reduction on
/* Count the stat entries filled in a panel's PanelStat array, stopping at the
 * first unused (-1) entry: at most PANEL_ENTRY_MAX of them. */
s32 CountPanelEntries(s16 *value) {
    s32 count = 0;
    while (*value != -1 && count < PANEL_ENTRY_MAX) {
        count++;
        value += 2; /* the next PanelStat: its s16 value, then its flags word */
    }
    return count;
}

/* Build a versus screen player's status panel: clear its five stat entries, and
 * while the player is in the match copy each selected stat's value from the CO's
 * stat table (the panel's own table for the local player, the opponent's table
 * for the other panel), tagging the entry with the stat's icon index. */
void BuildPanelStatEntries(void *panel){
extern u8 gVersusPlayerStates[];extern volatile u8 gPlayerSettings[];
SlotEntry *slot;s32 clearIndex,n,orderIndex;u32 statIndex;u8 *statTable;void *entry;
clearIndex=0;do{M2C_FIELD(panel+((u32)clearIndex<<2),s16 *,PANEL_ENTRIES)=-1;clearIndex++;}while(clearIndex<5);
if(!gVersusPlayerStates[(s16)M2C_FIELD(panel,u8 *,PANEL_PLAYER)*24])return;
n=0;orderIndex=0;slot=panel+PANEL_ENTRIES;
do{
statIndex=M2C_FIELD(panel+orderIndex,u8 *,PANEL_STAT_ORDER);
if(M2C_FIELD(panel,u8 *,PANEL_PLAYER)==gPlayerSettings[0]){
if(M2C_FIELD(panel+statIndex*2,u8 *,PANEL_STAT_STATE)){
statTable=M2C_FIELD(panel,u8 **,PANEL_STAT_TABLE);
slot->value=statTable[0]+statTable[n+3];n++;
SetSlotIndex(slot,statIndex);slot++;
}
}else if(M2C_FIELD(panel+statIndex*2,u8 *,PANEL_STAT_STATE+1)){
statTable=M2C_FIELD(M2C_FIELD(panel,void **,PANEL_OTHER),u8 **,PANEL_STAT_TABLE);
slot->value=statTable[0]+statTable[n+8];n++;
SetSlotIndex(slot,statIndex);slot++;
}
orderIndex++;
}while(orderIndex<5);
}

