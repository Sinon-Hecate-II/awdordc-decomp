/* Split from main_020B8CCC.c; original range 0x020B939C–0x020B9874. */
#include "common.h"
#include "sound.h"
#include "battle_map.h"
#include "ds3dsprite.h"
typedef struct { u8 value; u8 flag; } Unk020BChoice;
typedef struct UiB8ccc {u8 pad[0x40];u32 a:18;u32 tile:8;u32 b:6;u8 pad44[0x15];u8 mode:4;u8 active:1;u8 c:3;u8 reset;u8 pad5b[9];s8 *state;} UiB8ccc;

static inline s32 MulUiB8ccc(s32 a,s32 b){return ((s64)a*b+0x800)>>12;}
static inline u8 IsUiB8ccc(UiB8ccc *p){return p->state[11]==1 || (p->active && p->state[12]==1);}

#pragma optimization_level 2
void func_020b8ccc(void *a);
#pragma optimization_level 4
/* Close the current sub-screen and return to the map: switch to the main 3D
 * sprite engine, clear its two overlay layers, mark them dirty, redraw the map
 * view and release the map's overlay, then restore the previous engine. */
void ReturnToMapView(void);

/* Create the scrollable menu list (gMenuListClass) owned by `owner`; owner 0
 * asks for the default owner, 7 (the screen the menus are created under). */
void CreateMenuList(s32 owner);

#pragma optimization_level 2
#pragma opt_common_subs off
void DrawFundsCostRow(s32 x,s32 y,s32 a,s32 b,s32 c);
#pragma opt_common_subs reset
#pragma optimization_level 4
/* Start the production row's funds count-up: reset its elapsed-frame counter, set
 * the count-up to run for 8 frames, play the unit-arrival sound at the map cursor's
 * target tile, and in fast-animation mode remove the row straight away instead of
 * animating the count-up. */
void ProductionMenu_StartCountUp(void *row) {
    M2C_UNK DeleteSpriteObject(void *);
    M2C_UNK PlaySoundAtTile(s32, s16, s16);
    s32 IsFastAnimation();
    extern void **gCurrentMap;
    void *map;

    M2C_FIELD(row, s16 *, PRODUCTION_ROW_FRAME) = 0;
    M2C_FIELD(row, s16 *, PRODUCTION_ROW_DURATION) = 8;
    map = *gCurrentMap;
    PlaySoundAtTile(0x111, M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_X), M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_Y));
    if (IsFastAnimation() == 0) {
        return;
    }
    DeleteSpriteObject(row);
}

/* Advance the production menu's funds count-up by one frame: ease the displayed
 * funds from the player's current funds down to what is left after the row's
 * unit cost, redraw the funds line with it, tick a sound every fourth frame, and
 * once the count-up is over hand the row object on to the sprite state. */
void UpdateProductionFundsRow(void *row) {s32 GetUnitBuildCostTimes10(s32,s32);s32 EaseInterpolate(s32,s32,s32,s32,s32);void DrawFundsCostRow(s32,s32,s32,s32,s32);M2C_UNK PlaySoundEffect(s32);void Sprite_ResumeAnimation(void *);extern void **gCurrentMap;
s32 frame,duration,funds,cost,remaining,kind,player;void *map;
kind=M2C_FIELD(row,s32 *,PRODUCTION_ROW_KIND);M2C_FIELD(row,s16 *,PRODUCTION_ROW_FRAME)++;map=*gCurrentMap;frame=M2C_FIELD(row,s16 *,PRODUCTION_ROW_FRAME);duration=M2C_FIELD(row,s16 *,PRODUCTION_ROW_DURATION);
player=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);funds=M2C_FIELD((u8 *)map+player*MAP_PLAYER_STRIDE,s32 *,PLAYER_FUNDS_OFF);
cost=GetUnitBuildCostTimes10(player,kind);remaining=funds-cost;
DrawFundsCostRow(0,1,EaseInterpolate(0,funds,remaining,frame,duration),-cost,remaining);
if((frame&3)==1)PlaySoundEffect(0x10023);if(frame<duration)return;Sprite_ResumeAnimation(row);
}

/* Confirm a row of the unit-production menu: build the row's kind on the tile
 * the cursor is aimed at, move the cursor onto it, record the build command for
 * the link peer, run the map's unit-built event (14) and hand the map back to
 * normal cursor input. */
void ProductionMenu_ConfirmBuild(void *row) {
    s32 ProduceUnit(s32, s32, s32);
    void SetBattleCommand(s32, u8, s32, s32);
    void RunUnitEvent(s32, s32);
    extern void **gCurrentMap;
    s32 kind = M2C_FIELD(row, s32 *, PRODUCTION_ROW_KIND);
    s32 unit;
    void *map = *gCurrentMap;

    unit = ProduceUnit(M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_X), M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_Y), kind);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X) = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y) = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y);
    SetBattleCommand(1, kind, 0, 0);
    RunUnitEvent(14, unit);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_MODE) = MAP_MODE_CURSOR;
}

/* Create the production menu's row object for unit kind `kind` (the row then
 * counts the kind's cost up on the funds line).  `screen` is not used here. */
void CreateProductionMenuRow(s32 kind, s32 screen) {
    void *CreateSpriteObject(M2C_UNK *);
    extern M2C_UNK gProductionRowClass;
    M2C_FIELD(CreateSpriteObject(&gProductionRowClass), s32 *, PRODUCTION_ROW_KIND) = kind;
}

/* Draws the selected unit's cost and projected balance, then updates the unit info panel. */
void DrawProductionUnitPreview(u8 unitKind) {
    s32 GetUnitBuildCostTimes10(s32, s32);
    void DrawFundsCostRow(s32, s32, s32, s32, s32);
    void Ov000_InfoWindow_ShowProductionUnit(s32, s32);
    extern void **gCurrentMap;
    void *map = *gCurrentMap;
    s32 player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
    s32 funds = M2C_FIELD((u8 *)map + player * MAP_PLAYER_STRIDE, s32 *, PLAYER_FUNDS_OFF);
    s32 cost = GetUnitBuildCostTimes10(player, unitKind);

    DrawFundsCostRow(0, 1, funds, -cost, funds - cost);
    Ov000_InfoWindow_ShowProductionUnit(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), unitKind);
}

void ProductionMenu_HandleInput(u8 *selection) {
extern u16 *gKeyState;
extern s32 gProductionMenuState;
void FocusSpriteSlotById(s32),InvokeConfirmCallback(void *),InvokeCancelCallback(void);
/* D-pad handler for the unit-production menu: moves the selected entry within the
 * grid of buildable kinds (7 rows, wrapping top/bottom at the ends, left/right onto
 * the other column), clamps it to the entry count, focuses its sprite slot, then
 * confirms (A) or cancels (B). */
u16 *keyState=gKeyState;
s32 sel=*selection;
u32 pressed=keyState[KEY_PRESSED];
s32 count;
if(pressed&KEY_UP) {
if(sel==0||sel==7) {if(pressed==keyState[KEY_HELD]) {sel+=6;count=M2C_FIELD(&gProductionMenuState,s32 *,4)-1;if(sel>=count)sel=count;}}
else sel--;
}
if(pressed&KEY_DOWN) {
if(sel==6||sel==13||sel==M2C_FIELD(&gProductionMenuState,s32 *,4)-1) {if(pressed==keyState[KEY_HELD]) {sel-=6;if(sel<0)sel=0;}}
else sel++;
}
count=M2C_FIELD(&gProductionMenuState,s32 *,4);
if(count>7) {
if((pressed&KEY_LEFT)&&sel>=7)sel-=7;
if((pressed&KEY_RIGHT)&&sel<7)sel+=7;
count--;if(sel>=count)sel=count;
}
FocusSpriteSlotById(sel);
if(gKeyState[KEY_HELD]&KEY_A) {InvokeConfirmCallback(selection);return;}
if(gKeyState[KEY_HELD]&KEY_B)InvokeCancelCallback();
}

/* Confirms the selected row of the unit-production menu: a kind the player cannot
 * afford only plays the error sound, and otherwise the per-kind cost row is opened
 * on the menu screen while a unit record is free; either refusal shows a message
 * instead. The sprite slots are cleared and the screen finished afterwards. */
void ProductionMenu_ConfirmSelection(u8 *selection) {
    s32 FindFreeUnitRecord(s32);
    M2C_UNK PlaySoundEffect(s32);
    void ShowUiMessageStyle1(u32);
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK HideAllSpriteSlots();
    M2C_UNK ResumeAnimationOfSpriteClass(M2C_UNK *);
    void CreateProductionMenuRow(s32, s32);
    extern void **gCurrentMap;
    extern u8 gProductionChoices[];
    extern u8 gProductionChoicesUnaffordable[];
    extern M2C_UNK gProductionMenuScreenClass;
    u8 index = *selection;

    if (gProductionChoicesUnaffordable[index * 2] == 1) {
        PlaySoundEffect(0x1001d);
        return;
    }
    if (!FindFreeUnitRecord(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        PlaySoundEffect(0x1001d);
        ShowUiMessageStyle1(0xc0000332);
    } else {
        void *screen = FindObjectByClass(&gProductionMenuScreenClass);
        CreateProductionMenuRow(gProductionChoices[index * 2], (s32)screen);
    }
    HideAllSpriteSlots();
    ResumeAnimationOfSpriteClass(&gProductionMenuScreenClass);
}

/* Cancel out of the unit-production menu: play the back sound, hide the menu's
 * sprite slots and resume the production menu screen's animation. */
void ProductionMenu_Cancel(void) {
    M2C_UNK ResumeAnimationOfSpriteClass(M2C_UNK *);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK HideAllSpriteSlots();
    extern M2C_UNK gProductionMenuScreenClass;
    PlaySoundEffect(SOUND_MENU_BACK);
    HideAllSpriteSlots();
    ResumeAnimationOfSpriteClass(&gProductionMenuScreenClass);
}

/* The production menu's row-change handler: draw the preview of the selected
 * entry's unit kind and play the menu's cursor-move sound. */
void ProductionMenu_PreviewSelection(u8 *selection) {
    void DrawProductionUnitPreview(u8);
    M2C_UNK PlaySoundEffect(s32);
    extern u8 gProductionChoices[];

    DrawProductionUnitPreview(gProductionChoices[*selection * 2]);
    PlaySoundEffect(0x10019);
}

/* Open the unit-production menu on the property tile at (x, y): pick the build
 * mask from the tile's terrain kind (the ground facilities offer the ground
 * kinds, an airport the air kinds and a port the naval kinds), rebuild the
 * menu's entry list from that mask and create the production menu screen. */
void OpenProductionMenu(s32 x, s32 y) {
    void BuildProductionMenuEntries(s8 mask);
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, s32);
    extern void **gCurrentMap;
    extern M2C_UNK gProductionMenuState;
    extern M2C_UNK gProductionMenuScreenClass;
    u8 *map = *gCurrentMap;
    u32 terrain = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
    switch (terrain) {
    case MAP_TERRAIN_PROPERTY_FIRST:     /* headquarters */
    case MAP_TERRAIN_PROPERTY_FIRST + 1: /* city */
    case MAP_TERRAIN_PROPERTY_FIRST + 2: /* base */
        M2C_FIELD(&gProductionMenuState, s32 *, PRODUCTION_MENU_KIND_MASK) = PRODUCTION_BUILD_GROUND;
        break;
    case MAP_TERRAIN_PROPERTY_FIRST + 3: /* airport */
        M2C_FIELD(&gProductionMenuState, s32 *, PRODUCTION_MENU_KIND_MASK) = PRODUCTION_BUILD_AIR;
        break;
    case MAP_TERRAIN_PROPERTY_FIRST + 4: /* port */
        M2C_FIELD(&gProductionMenuState, s32 *, PRODUCTION_MENU_KIND_MASK) = PRODUCTION_BUILD_NAVAL;
        break;
    }
    BuildProductionMenuEntries((s8)M2C_FIELD(&gProductionMenuState, s32 *, PRODUCTION_MENU_KIND_MASK));
    CreateSpriteFromClass(&gProductionMenuScreenClass, 7);
}

#pragma push
#pragma opt_common_subs off
void BuildProductionMenuEntries(s8 mask);
#pragma pop
/* Wipe the current 3D-sprite engine's terrain layer (layer 1) tile buffer and
 * mark that layer dirty so the engine uploads it again.  The layer's buffer
 * pointer is passed along as well; Clear3DSpriteLayer only uses the layer
 * number and looks the buffer up itself. */
void ClearTerrainLayerTiles(void);

#pragma opt_common_subs off
void DrawProductionMenuColumnEntries(s32 arg0,s32 arg1,s32 arg2);
#pragma opt_instruction_scheduling off
void AddProductionMenuColumnSprites(s32 a, s32 b, s32 c);
#pragma opt_instruction_scheduling reset
/* Draw one column of the unit-production menu: the bordered window at (x, y)
 * and then the column's rows, starting at entry `first`. */
void DrawProductionMenuColumn(s32 x, s32 y, s32 first);

/* Lay out the sprite slots for the unit-production menu's entries: one column of
   7 when the list fits on a single page, otherwise two columns split across the
   page, then focus the first slot. */
void CreateProductionMenuSprites(void);

/* Draw the unit-production menu's windowed columns: a single column when the
 * list fits on one page, otherwise two columns split across the page. */
void DrawProductionMenuColumns(void);

