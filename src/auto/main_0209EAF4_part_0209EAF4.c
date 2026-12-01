/* Split from main_0209EAF4.c; original range 0x0209EAF4–0x0209EBE0. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov000_ai.h"
typedef struct MapConfigRecord {
    u16 flags;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    s32 unk_8;
    s32 unk_C;
} MapConfigRecord;
typedef struct { s16 a,b,c,d; } Unk09Position;
typedef struct { s32 unk; Unk09Position *p; s32 count; } Unk09List;

void func_0209eaf4(s32 x,s32 y,s32 a){
extern void **gCurrentMap;extern M2C_UNK gBattleCommand;extern M2C_UNK gBattlePreviewPanelDef;
s32 GetRandomSeed(s32,s32,s32);void func_020d1690(u8,s32,void *);void *CreateSpriteFromClass(void *,s32);
s32 base;void *p;s32 v,n;u32 b; s32 result;
result=GetRandomSeed(x,y,a);
p=(void *)gCurrentMap;
M2C_FIELD(&gBattleCommand,s32 *,8)=result;
base=M2C_FIELD((s32)p,s32 *,0);
func_020d1690(M2C_FIELD(base,u8 *,0x52d4),1,(void *)(base+0x52dc));
base=(s32)*gCurrentMap;
b=M2C_FIELD(base+(x+M2C_FIELD(base+y*2,u16 *,0x3758)),u8 *,0x539c);
n=M2C_FIELD(base,s16 *,0x6ed4);
v=b&127;
if(v<n)v=0;else v-=n;
M2C_FIELD(base+(x+M2C_FIELD((u32)base+(u32)y*2,u16 *,0x3758)),u8 *,0x539c)=v|(b&128);
p=CreateSpriteFromClass(&gBattlePreviewPanelDef,7);
M2C_FIELD(p,s32 *,0x5c)=M2C_FIELD(*gCurrentMap,s32 *,0x52d0);
M2C_FIELD(p,s32 *,0x60)=a;M2C_FIELD(p,s32 *,0x34)=0;M2C_FIELD(p,s32 *,0x38)=x;M2C_FIELD(p,s32 *,0x3c)=y;
}

/* Battle-preview panel step: keep the map view scrolled onto the tile the panel
 * previews, except while the battle-end screen is up (the battle has ended and
 * the map is in MAP_STATE 19). */
void StepBattlePreviewPanel(void *panel);

/* Gives the battle preview panel its graphic: the sprite of the unit under the
 * cursor when it previews a unit, otherwise the sprite of the tile itself.
 * Previewing a plain tile (one without destructible-terrain HP) is counted in
 * the records when the current player is human. */
void InitBattlePreviewSprite(void *panel);

void func_0209ecf0(s32 arg0, s32 arg1);

/* Orders two units for a battle preview: first by tile y, and for units on the
 * same row by their owner's HQ tile x (the low seven bits, bit 7 marks no HQ).
 * Returns 1 when unit a is drawn before unit b. */
s32 IsUnitDrawnBefore(u8 *a,u8 *b);

/* Start the battle preview animation of `preview`: the cursor unit and the
 * preview's target unit become the attacker and defender records, the one drawn
 * first taking the attacker side; then the battle scene sprite is created. */
void StartBattlePreview(void *preview);

/* Clear the sub (top) screen's 3D sprite bank master brightness, returning it to
 * normal after a fade. */
void ResetSubScreenBrightness(void);

/* Run the map's staged battle event: hand its recorded attacker and defender
 * (MAP_BATTLE_ATTACKER / MAP_BATTLE_DEFENDER) to RunBattleEvent. */
void RunStagedBattleEvent(void);

/* Battle-map script thunk: fade the current music down to half volume. */
void FadeMusicToHalfVolumeThunk(void);

/* Thunk that fades the background music back to full volume. */
void FadeMusicToFullVolumeThunk(void);

/* Rebuild the battle map's presentation after its data changed: run the
 * map-view controller's restore callback, then reset the 3D sprite engine's
 * queues and status flags. */
void RestoreBattleMapPresentation(void);

/* Refresh the map view and mark a map command pending. */
void RefreshMapViewAndQueueCommand(void);

/* Order the battle command for the target the cursor has selected: the battle
 * cursor is saved around the unit-cursor refresh, then, when the preview is armed
 * to issue a command, the command attacks the unit the selected cursor option names. */
void BattlePreviewAttackTarget(void *preview);

/* Order the battle command for the tile the preview panel shows: the battle cursor
 * is saved around the unit-cursor refresh, then, when the preview is armed to issue
 * a command, the command attacks the panel's own tile. */
void BattlePreviewAttackTile(void *preview);

/* Run the map cursor-unit script event for the unit under the cursor. */
void RunSelectedCursorUnitEvent(void);

/* Empty script callback of the full battle-preview sequence (the class function
 * table gBattlePreviewFullDef at +0x94, just before the pass that loads
 * resource 2 and starts the preview). One of three identical hooks; the release
 * build has nothing to do here. */
void BattlePreviewFullNoOp1(void);

/* Empty intentionally-no-op stub in the battle-preview code (one of three
 * consecutive ones at 0x0209f384/0x0209f388/0x0209f38c); nothing in this build
 * calls it. */
void func_0209f388(void);

/* Empty intentionally-no-op callback slot in the battle-preview-full class table
 * (gBattlePreviewFullDef +0xF4); nothing in this build calls it. */
void BattlePreviewFullNoOp3(void);

/* Battle start-up: copy players 1-4 out of the map's data record into the
   per-player setup tables, copy the record's rule values into the battle
   config, then set the map's battle/tileset flags. */
void InitBattleMapConfig(void);

/* Battle start-up: fill the per-player setup tables for players 1-4 (id/team
 * slots via the func_020a23xx byte setters), clear the map's edge counters,
 * and initialize the player config record at gMapConfig (flags word plus
 * default values 0/1000/0/0), setting its default flag bits. */
void ResetPlayerSetupTables(void);

/* Reset the battle-end record to its start-of-battle state: the battle has not
 * ended and no end condition has been raised (the qualifier byte keeps its
 * default of 1). */
void ResetBattleEndState(void);

/* Reset the map config record to its free-play defaults: mode 1 in
 * gMapConfig.flags, the default map id, the player setup tables and the
 * battle-end record. */
void ResetMapConfig(void);

/* Empty the shared battle target list before the cursor code rebuilds it: no
 * entry of gTargetList is in use. */
void ResetTargetList(void);

/* Return the number of entries currently stored in the battle map's target list. */
s32 GetTargetCount(void);

/* Pointer to entry n of the shared battle target list (the list the cursor code
 * builds: one MapTargetEntry per targeted cell). */
void *GetTargetPosition(s32 n);

/* Append a battle-target entry for cell (x, y) to the shared target list
 * gTargetList: the id of the unit standing there and the damage to deal (or the
 * cell's visibility value), then bump the list's count. */
void AppendTargetEntry(s32 x, s32 y, s32 id, s32 value);

/* Return 1 when the battle target list already holds the cell (x, y). */
s32 IsTargetCellListed(s32 x, s32 y);

