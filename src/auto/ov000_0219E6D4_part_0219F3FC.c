/* Split from ov000_0219E6D4.c; original range 0x0219F3FC–0x0219F6D0. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma inline_depth(0)
static inline s32 E6D4Offset(s16 index) { return index * (s16)14; }
static inline s32 E6D4Call(u8 *p,s16 index) { s32 StepMapViewToTile(u8,u8); u8 *q=p+0x59a4+E6D4Offset(index);return StepMapViewToTile(q[1],q[2]); }
static inline s32 E6D4Check(u8 *p, s16 index) { u8 *q=p+0x59a4+E6D4Offset(index); s32 yes=M2C_FIELD(p+M2C_FIELD(p,u16*,0x52a4)*0x8c,u8*,0x67c3); s32 y=q[2]; u32 x=q[1],bit; if(yes&2)yes=1;else{bit=x+M2C_FIELD(p+y*2,u16*,0x3758);yes=1;if((u8)(M2C_FIELD(p+(bit>>3),u8*,0x5201)&(1<<(bit&7)))==0)yes=0;} return yes; }

/* AI turn-plan phase 7: no single unit is picked.  Install the army-wide
 * MarkAiUnitAttackCells action, which marks the cells each of the current
 * player's units can attack; the AI_UNIT_LIST_NO_UNIT entry runs it once
 * without a cursor unit. */
void StartAiAttackCellScanPhase(void);

/* AI turn phase starter for kind-5 units (the kind-5..6 family, such as
 * submarines): collect the current player's available kind-5 units into
 * gAiUnitList and install their action callback. */
void SelectAiKind5Unit(void);

/* AI state setter: hand control back to the turn-planning phase, so the next
 * frame runs the turn plan's order step again. */
void ReturnToAiTurnPlan(void);

/* Run the AI's unit-selection step for the current plan phase: call the routine
 * the normal role table holds for that phase, or the blind one when the AI cannot
 * see its units (fog of war, or snow cutting vision), then move on to the next
 * plan phase. */
void RunAiUnitSelectionStep(void);

/* Whether the AI action view may be skipped: the battle has ended while another
 * console's AI command is being replayed, unless this console is the host and the
 * current player is a CPU. */
s32 ShouldSkipAiActionView(void);

/* Runs the handler of the AI command's current step (AI_COMMAND_STATE_STEP) and
 * keeps dispatching while the handler returns nonzero: the handlers advance the
 * step themselves and return 0 once the AI has to wait for the screen. */
s32 ProcessAiCommandStep(void);

#pragma push
#pragma opt_common_subs off
s32 func_ov000_0219e9f4(void);
#pragma pop
/* AI command step 1: clear the old cursor sprites, restore the command's path
 * onto the map and line the acting unit up for its move, then work out whether
 * the path ends in an attack (which records a battle command).  Starts the unit
 * move, advances the command to step 2 and returns 1 when the path is already at
 * its destination (MOVE_DIR_STOP), so the command machine can carry on at once. */
s32 RunAiCommandMoveStep(void);

#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_ov000_0219f0d8(void);
#pragma opt_common_subs reset
#pragma opt_propagation reset
/* AI command 2 build action, the twin of AiProduceUnitCommand (command 3): build
 * the command's unit kind on its cursor tile, play the unit-arrival sound and move
 * on to command step 9. */
void AiProduceUnitAtCommandTile(void) {
    void PlaySoundAtTile(s32, u8, u8);
    void ProduceUnit(u8, u8, u8);
    extern u8 gAiCommand[];
    extern s8 *gAiCommandState;

    ProduceUnit(gAiCommand[AI_COMMAND_CURSOR_X], gAiCommand[AI_COMMAND_CURSOR_Y], gAiCommand[AI_COMMAND_ACTOR]);
    PlaySoundAtTile(0x111, gAiCommand[AI_COMMAND_CURSOR_X], gAiCommand[AI_COMMAND_CURSOR_Y]);
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = 9;
}

/* AI command 3 (build a unit): build the command's unit kind at its cursor
 * tile, play the unit-arrival sound and move on to command step 9. */
void AiProduceUnitCommand(void) {
    void PlaySoundAtTile(s32, u8, u8);
    void ProduceUnit(u8, u8, u8);
    extern u8 gAiCommand[];
    extern s8 *gAiCommandState;

    ProduceUnit(gAiCommand[AI_COMMAND_CURSOR_X], gAiCommand[AI_COMMAND_CURSOR_Y], gAiCommand[AI_COMMAND_ACTOR]);
    PlaySoundAtTile(0x111, gAiCommand[AI_COMMAND_CURSOR_X], gAiCommand[AI_COMMAND_CURSOR_Y]);
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = 9;
}

/* AI command kind 4: apply a weather change to the battle map.  It switches the
 * map to its weather state, spawns the weather sprite and resets the AI command
 * phase, then copies the command's weather start and the four per-player change
 * delays onto the map. */
void ApplyWeatherCommand(void) {
extern void **gCurrentMap;
extern s8 *gAiCommandState;
extern u8 gAiCommand[];
void SpawnAreaDamageEffect(void);
s32 i;
u8 *p;
M2C_FIELD(*gCurrentMap,u16 *,MAP_STATE)=1;
SpawnAreaDamageEffect();
p=gAiCommand;
*gAiCommandState=AI_COMMAND_PHASE_START_TURN;
M2C_FIELD(*gCurrentMap,u8 *,MAP_WEATHER_START)=p[6];
for(i=0;i<4;i++){
M2C_FIELD((u8 *)*gCurrentMap+i,u8 *,MAP_WEATHER_DELAY)=p[12];
p++;
}
}

#pragma opt_common_subs off
#pragma opt_propagation off
/* AI command 8, "move the cursor": when the command's target tile is on the current
   player's team (or in the second team's visibility bitmap), move the map cursor
   to that tile and report 1; then reset the command timer and advance the AI
   command step.  The target tile is the unit record's x/y at gAiCommand[6]. */
u8 AiMoveCursorToCommandTile(void){
extern void **gCurrentMap;
extern u8 gAiCommand[];
extern s8 *gAiCommandState;
extern s32 gAiCommandTimer;
s32 StepMapViewToTile(u8,u8);
u8 result;
s32 value;
u8 *p;
s16 index;
s32 offset;
u8 *q;
s32 yes,y;
u32 x,bit;
p=*gCurrentMap;
index=gAiCommand[AI_COMMAND_UNIT];
offset=index*(s16)14;
yes=M2C_FIELD(p+M2C_FIELD(p,u16 *,MAP_CURRENT_PLAYER)*140,u8 *,0x67c3);
q=p+0x59a4+offset;
y=q[2];x=q[1];
value=0;
if(yes&2)yes=1;
else{
bit=x+M2C_FIELD(p+y*2,u16 *,MAP_ROW_OFFSETS);
yes=1;
if((u8)(M2C_FIELD(p+(bit>>3),u8 *,MAP_CELL_BITMAP)&(1<<(bit&7)))==0)yes=0;
}
if(yes){
q=p+0x59a4+offset;
value=StepMapViewToTile(q[1],q[2]);
}
gAiCommandTimer=0;
M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_STEP)=7;
result=value==0;
return result;
}
/* AI command 9: move the cursor to the tile named by the command's two
 * parameters when the current player can see it; clear the command timer and
 * advance to step 7, otherwise fail to step 3.  Returns 1 when the move
 * failed. */
u8 AiMoveCursorToCommandPoint(void){
s32 StepMapViewToTile(u8,u8);extern void **gCurrentMap;extern u8 gAiCommand[];extern s8 *gAiCommandState;extern s32 gAiCommandTimer;
void *map=*gCurrentMap;u8 y=gAiCommand[7],x=gAiCommand[6];s32 moved=0;u32 index;u32 flags; s32 visible;
flags=M2C_FIELD((u8 *)map+M2C_FIELD(map,u16 *,0x52a4)*140,u8 *,0x67c3);
if(flags&2)visible=1;
else {
visible=1;
index=x+M2C_FIELD((u8 *)map+y*2,u16 *,MAP_ROW_OFFSETS);
if(!(u8)(M2C_FIELD((u8 *)map+(index>>3),u8 *,MAP_CELL_BITMAP)&(1<<(index&7))))visible=0;
}
if(visible){moved=StepMapViewToTile(x,y);gAiCommandTimer=0;gAiCommandState[1]=7;}else gAiCommandState[1]=3;
return moved==0;
}

