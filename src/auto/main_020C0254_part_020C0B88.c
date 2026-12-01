/* Split from main_020C0254.c; original range 0x020C0B88–0x020C10A4. */
#include "common.h"
#include "sprite_slot.h"
#include "ds3dsprite.h"
#include "battle_map.h"
#include "sound.h"
/* A row of the caller-supplied 0x28-byte entry table a carried-unit list menu is
 * built from: the row kind (0xff ends the table), the callback that reports the
 * row's status, the row's icon/highlight/action callbacks and the sprite-slot id
 * and icon kind it draws. */
typedef struct {
    u8 kind;                          /* +0x00 row kind, 0xff ends the table */
    u8 pad01[3];
    s32 (*getStatus)(void);           /* +0x04 returns the row's status byte (2 = hidden) */
    void (*drawIcon)(s32, u8, u8);    /* +0x08 draws the row's icon */
    void (*update)(s32, u8, u8);      /* +0x0C run every frame by the row's slot */
    void (*highlight)(s32, u8, u8);   /* +0x10 highlights the row in the sprite batch */
    u8 pad14[4];
    void (*action)(s32, u8, u8);      /* +0x18 the row's confirm action */
    void (*cancel)(s32, u8, u8);      /* +0x1C the row's cancel action */
    u8 pad20[4];
    u16 slot;                         /* +0x24 sprite-slot id of the row */
    u16 icon;                         /* +0x26 icon kind the row draws */
} MenuRowC0634;
/* The carried-unit list menu func_020c0634 builds and OpenListMenu drives: the
 * caller's entry table, a status and an entry index per visible row, the row
 * counts, the chosen row and the panel's screen position. */
typedef struct {
    u8 pad[0x34];
    void *entries;    /* +0x34 caller's 0x28-byte entry table */
    u8 status[10];    /* +0x38 per-row status; a row whose status is 2 is hidden */
    u8 indices[10];   /* +0x42 entry-table index of each visible row */
    u8 total;         /* +0x4c rows the entry table holds */
    u8 count;         /* +0x4d visible rows */
    u8 selection;     /* +0x4e chosen row */
    u8 width;         /* +0x4f panel width */
    u8 pad50[4];      /* +0x50 */
    s16 x, y;         /* +0x54 panel screen position */
} MenuC0634;
typedef struct { u8 pad[0x1420]; u8 tiles[0x2338]; u16 rows[0x40]; u8 pad37d8[0x196c]; u16 width,height; u8 pad5148[0xb9]; u8 visible[0x200]; } MapC10;
extern void *gCarriedUnitMenuStackPtr;
extern u8 gCarriedUnitMenuStateStack[];
/* One saved carried-unit list menu on the menu-state stack: the panel's
 * position and width, the chosen row and the caller's entry table. */
typedef struct { s8 x, y, selection, width; s32 entries; } CarriedUnitMenuState;

/* TRUE while a pending save/load screen open sprite exists (the screen is
 * about to be opened once the current screen has faded out). */
u8 IsSaveLoadScreenOpening(void);

/* In each graphics bank, clear the low status bits of the first entry and set status bit 0x100. */
void func_020c0278(void);

/* Flush the save list: queue a no-op update request, then start the save-flush
 * task that applies the queue and rewrites the save directory. */
void FlushSaveList(void);

/* Create the save-progress sprite, owned by `owner`, when the save list has
 * changes to write: the sprite flushes the queued saves, blocks input and shows
 * the saving message until the save task has finished. */
void CreateSaveProgressSprite(M2C_UNK owner);

/* The 0x28-byte entry of the caller's entry table that visible row `row` of a
 * carried-unit list shows (the row's index is one byte, scaled by the entry
 * size). */
s32 GetCarriedUnitListEntry(MenuC0634 *menu, s32 row);

/* Return the per-row status byte of a carried-unit list menu (2 = hidden). */
s8 GetCarriedUnitListEntryStatus(MenuC0634 *menu, s32 row);

/* Highlight a carried-unit list row: draw the list batch with the row's icon kind
 * picked out in the highlight palette, then run the row's highlight callback when
 * it has one, passing the row's entry, index and status byte. */
void HighlightListMenuRow(void *menu, s32 row);

/* Draw the icon of carried-unit list row `row`: run the row's icon callback,
 * when it has one, with the row's entry, its index and its status byte. */
void DrawListMenuRowIcon(void *menu, s32 row);

/* Run the per-frame update of carried-unit list row `row`: look the row's entry
 * table row up and, when it has an update callback, run it with the row's entry,
 * its index and its status byte. */
void UpdateListMenuRow(void *menu, s32 row);

/* Run the confirm action of carried-unit list row `row`: look the row's entry
 * table row up and, when it has an action callback, run it with the row's entry,
 * its index and its status byte. */
void RunCarriedUnitRowAction(void *menu, s32 row);

/* Run the cancel action of carried-unit list row `row`: look the row's entry
 * table row up and, when it has a cancel callback, run it with the row's entry,
 * its index and its status byte. */
void RunListMenuRowCancelAction(void *menu, s32 row);

/* Per-frame redraw task of the carried-unit list menu: while the menu object is
 * still open, redraw its list. */
void UpdateListMenu(void);

/* Lay out and show the list menu: draw the row batch and the preview unit
   sprite, let every visible row draw its own icon, highlight the selected row,
   create one sprite slot per row, then register the per-frame redraw task. */
void OpenListMenu(void *arg0);

/* Closes the carried-unit list menu: stops its per-frame redraw task, requests the
 * outro of the menu's row slots, clears the map-view sprite layers, runs the view
 * controller's callback at +0x04, then releases the map-view hold the menu took
 * while it was open. */
void CloseCarriedUnitListMenu(void *menu);

/* Return the carried-unit list menu object while it is open (the sprite object
 * of gCarriedUnitListMenuClass), or NULL when the menu is not on screen. */
s32 GetCarriedUnitMenu(void);

/* Nonzero while the carried-unit list menu is open (an object of its sprite
 * class exists). */
u8 IsCarriedUnitListOpen(void);

/* Carried-unit list menu predicate: this build stubs it to always return 0. */
s32 func_020c05e8(void);

/* Thunk that deletes the carried-unit list menu's map-menu sprites. */
void DeleteMapMenuSpritesThunk(void);

/* Open the carried-unit list menu from the caller's 0x28-byte entry table: clear
 * the saved menu-state stack, then build the menu at (x, y), `width` pixels wide,
 * starting on row `selection`. */
void CreateMenuFromEntries(s32 entries, s32 x, s32 y, s32 selection, s32 width);

#pragma opt_instruction_scheduling off
s32 func_020c0634(s32 entries,s32 x,s32 y,s32 selection,s32 width);
#pragma opt_instruction_scheduling reset
/* Create a list menu from the caller's entry table `entries` at screen position
 * (x, y), `width` pixels wide, starting on its first row, with the menu-open
 * sound. */
void CreateMenuAt(M2C_UNK entries, M2C_UNK x, M2C_UNK y, s32 width);

/* Delete the map menu's text-line sprites and every carried-unit list menu
 * object; the cleanup the map menu runs before switching to another mode. */
void DeleteMapMenuSprites(void);

/* Stamps a filled window frame into the 32-column tile map `tilemap`: the frame
 * tiles along the border (one corner tile mirrored by the flip bits at each
 * corner) and the interior fill, in the plain or striped window style. Each cell
 * holds the tile id plus the palette in bits 12-15. */
void DrawFrameTiles(s32 x,s32 y,s32 w,s32 h,s32 tilemap,s32 pal,u8 striped);

/* Stamp a filled window frame at tile (x, y), width x height, into the current
 * 3D-sprite engine's layer-2 tile map in palette 3; then run the map-view
 * controller's frame callback and mark layer 2 dirty so it uploads. */
void DrawWindowFrame(s32 x, s32 y, s32 width, s32 height, u8 striped);

/* Clear the map view's unit and terrain sprite layers, mark both dirty so they
 * upload again, then run the view controller's presentation-setup callback. */
void ResetMapViewLayers(void);

/* Load player `player`'s army colour palette into the battle map's OBJ palette
 * slot at 0x160. */
void LoadPlayerArmyPalette(s32 player);

/* Put the UI tile graphics block into the 3D sprite engine at VRAM address
 * `vramDest` (decompressing it when it is stored compressed). */
void LoadUiGraphicsBlock(u32 vramDest);

/* Copy the UI sprite palette into the current 3D sprite engine's OBJ palette
 * shadow, at palette slot `slot`. */
void LoadUiSpritePalette(s32 slot);

/* Load the UI graphics into one 3D sprite engine layer: put the UI tile block at
 * the layer's VRAM address, copy the UI sprite palette into palette slot 3, load
 * scene panel palette 0 and queue the UI pattern in its colour. */
void LoadUiLayerGraphics(s32 layer);

/* Load the shared UI graphics into 3D sprite engine layer 2. */
void LoadUiGraphics(void);

/* Clear the carried-unit menu-state stack and point its cursor at the base. */
void ResetCarriedUnitMenuStack(void);

/* Saves the current carried-unit list menu onto the menu-state stack: copies its
 * entry table, chosen row, position and width into the next free 8-byte state and
 * advances the stack cursor by one.  Does nothing when no menu is open. */
void PushCarriedUnitMenuState(void);

#pragma opt_instruction_scheduling off
void PopCarriedUnitMenuState(void);
#pragma opt_instruction_scheduling reset
/* Set the chosen row of the carried-unit list menu state on top of the
 * menu-state stack (read back by GetCarriedUnitMenuSelection). */
void SetCarriedUnitMenuSelection(s8 selection) {
    extern void *gCarriedUnitMenuStackPtr;
    ((CarriedUnitMenuState *)gCarriedUnitMenuStackPtr)->selection = selection;
}

/* The chosen row of the carried-unit list menu state on top of the menu-state
 * stack (the counterpart of SetCarriedUnitMenuSelection). */
s8 GetCarriedUnitMenuSelection(void) {
    extern void *gCarriedUnitMenuStackPtr;
    return ((CarriedUnitMenuState *)gCarriedUnitMenuStackPtr)->selection;
}

/* Draws the cargo list of the unit under the cursor: one row per carried-unit
 * slot (the row's +0x24 slot, 0xFFFF when empty), with the carried unit's icon
 * and, when that unit is damaged, the number of health bars it has left. */
void DrawCarriedUnitList(void *list) {
M2C_UNK DrawCarriedUnitIcon(u16,u16,u16,M2C_UNK,s32);
M2C_UNK DrawDecimalNumber(s32,s32,s32);
s32 GetUnitHealthBarCount(s32);
extern void *gCurrentMap;
s32 row=0,x,y,bars;s32 rowOffset;void *entry,*map;u16 slot;u8 carriedId;
if((s32)M2C_FIELD(list,u8 *,0x4d)<=0)return;
rowOffset=0;
do{
entry=(void *)GetCarriedUnitListEntry(list,row);slot=M2C_FIELD(entry,u16 *,0x24);
if(slot!=0xffff){
x=M2C_FIELD(list,s16 *,0x54);y=M2C_FIELD(list,s16 *,0x56)+((u32)rowOffset<<3);
DrawCarriedUnitIcon(slot,(u16)(x+2),(u16)y,0,11);
slot=M2C_FIELD(entry,u16 *,0x24);
if((slot!=0)&&(slot!=1)){}else{map=*(void **)gCurrentMap;carriedId=M2C_FIELD(M2C_FIELD(map,s32 *,0x52d0)+slot,u8 *,12);
if(carriedId){bars=GetUnitHealthBarCount((s32)map+0x59a4+carriedId*14);if(bars!=10)DrawDecimalNumber(x+9,y+7,bars);}
}}
row++;rowOffset+=2;
}while(row<(s32)M2C_FIELD(list,u8 *,0x4d));
}

/* D-pad handler for the carried-unit list: moves the selected row up or down,
 * wrapping round at the ends only on a fresh press, keeps the sprite-slot focus
 * on it, then confirms the row (A) or cancels the menu (B). */
void HandleCarriedUnitListInput(void *arg0, u8 *selection) {
    extern void *gKeyState;
    MenuC0634 *list = (MenuC0634 *)arg0;
    s32 old = *selection;
    s32 value = old;
    u16 keys = M2C_FIELD(gKeyState, u16 *, 2);

    if (keys & KEY_UP) {
        if (old == 0) {
            if (keys != M2C_FIELD(gKeyState, u16 *, 0)) return;
            value = list->count;
        }
        value--;
    } else if (keys & KEY_DOWN) {
        if (old == list->count - 1) {
            if (keys != M2C_FIELD(gKeyState, u16 *, 0)) return;
            value = -1;
        }
        value++;
    }
    if (value != old) {
        FocusSpriteSlotById(value);
        list->selection = value;
    } else if (M2C_FIELD(gKeyState, u16 *, 0) & KEY_A) {
        InvokeConfirmCallback(selection);
    } else if (M2C_FIELD(gKeyState, u16 *, 0) & KEY_B) {
        InvokeCancelCallback();
    }
}

/* Key callback of a carried-unit row slot: while the carried-unit list is open,
 * run the list's D-pad input handler with the focused slot as the selection. */
void HandleListMenuRowSlotInput(void *slot) {
    void HandleCarriedUnitListInput(void *, u8 *);
    s32 list;

    list = M2C_FIELD(slot, s32 *, SPRITE_SLOT_OWNER);
    if (IsCarriedUnitListOpen() == 0) {
        return;
    }
    HandleCarriedUnitListInput(list, slot);
}

/* Click handler for a carried-unit list row (a sprite slot whose id is the row
 * and whose owner is the menu): ignore it when the list has closed or a map
 * event's condition rejects the carried unit, buzz on a row that cannot be
 * picked, else play the confirm sound and run the row's action. */
s32 ClickCarriedUnitRow(void *slot) {
s32 RunUnitEvent(u8,s32);
u8 index=M2C_FIELD(slot,u8 *,SPRITE_SLOT_ID); MenuC0634 *list=M2C_FIELD(slot,MenuC0634 **,SPRITE_SLOT_OWNER);
if(!IsCarriedUnitListOpen())return 0;
if(RunUnitEvent(M2C_FIELD(GetCarriedUnitListEntry(list,index),u8 *,0),0))return 0;
if(list->status[index]==1)PlaySoundEffect(0x1001d);
else {PlaySoundEffect(0x10016);RunCarriedUnitRowAction(list,index);}
return 1;
}

/* Cancel handler of a list-menu row: clear the row's old text sprites, play the
 * back sound (SOUND_MENU_BACK) and run the row's cancel action. */
s32 CancelListMenuRow(void *slot) {
u8 index=M2C_FIELD(slot,u8 *,SPRITE_SLOT_ID); void *menu=M2C_FIELD(slot,void **,SPRITE_SLOT_OWNER);
if(!IsCarriedUnitListOpen())return 0;
DeleteTextLineSprites();PlaySoundEffect(0x10018);RunListMenuRowCancelAction(menu,index);return 1;
}

/* Focus handler of a list-menu row: when the carried-unit list is still open,
 * play the menu select sound and highlight the row under the slot. */
void FocusListMenuRow(void *slot) {
    u8 index = M2C_FIELD(slot, u8 *, SPRITE_SLOT_ID);
    void *menu = M2C_FIELD(slot, void **, SPRITE_SLOT_OWNER);

    if (!IsCarriedUnitListOpen()) return;
    PlaySoundEffect(SOUND_MENU_SELECT);
    HighlightListMenuRow(menu, index);
}

/* Per-frame update handler of a carried-unit list row slot: while the carried-unit
 * list is open, run the row's update callback with the slot's owner (the list menu)
 * and the slot's id (the row index). */
void UpdateListMenuRowSlot(void *slot) {
    u8 row = M2C_FIELD(slot, u8 *, SPRITE_SLOT_ID);
    void *menu = M2C_FIELD(slot, void **, SPRITE_SLOT_OWNER);

    if (!IsCarriedUnitListOpen()) return;
    UpdateListMenuRow(menu, row);
}

/* Create one sprite slot per visible row of the carried-unit list: stack them
 * down the panel by each row graphic's height and record the list as their
 * owner, then put the focus frame on the selected row. */
M2C_UNK CreateCarriedUnitRowSlots(void *p) {
extern M2C_UNK gCarriedUnitRowSlotDef;
void *AddSpriteSlot(s32,s32,M2C_UNK *,s32);
s32 GetBatchSpriteSourceWidth(s32); s32 GetBatchSpriteSourceHeight(s32);
M2C_UNK FocusSpriteSlotById(); M2C_UNK SetSpriteSlotFrameToFocus();
s32 i,y; y=0; i=y;
for(;i<M2C_FIELD(p,u8 *,0x4d);i++) {
void *slot=AddSpriteSlot(M2C_FIELD(p,s16 *,0x54),M2C_FIELD(p,s16 *,0x56)+y*8,&gCarriedUnitRowSlotDef,i);
s32 w=GetBatchSpriteSourceWidth(i);
s32 h=GetBatchSpriteSourceHeight(i);
M2C_FIELD(slot,s16 *,SPRITE_SLOT_W)=w;M2C_FIELD(slot,s16 *,SPRITE_SLOT_H)=h;
M2C_FIELD(slot,void **,SPRITE_SLOT_OWNER)=p;y+=h>>3;
}
FocusSpriteSlotById(M2C_FIELD(p,u8 *,0x4e));SetSpriteSlotFrameToFocus();
}

/* Close handler of the carried-unit list: close every active sprite slot, fading
 * out the list's row sprites. */
void CloseCarriedUnitListSprites(void) {
    void CloseAllActiveSpriteSlots(void);
    CloseAllActiveSpriteSlots();
}

/* Draw the carried-unit list menu: add one sprite-batch cell per visible row
 * (its icon kind and status byte), then draw the finished batch at the menu's
 * screen position. */
M2C_UNK DrawCarriedUnitListBatch(void *p) {
extern u8 data_02163f30[];
void SetCurrentSpriteBatch(void *);void InitSpriteBatch(s32,s32,s32,s32);
void AddSpriteToBatch(u8,u8);void LoadSpriteBatchGraphics(void);void DrawSpriteBatchAt(s32,s32);
MenuC0634 *list=(MenuC0634 *)p;
s32 i;u16 icon;
SetCurrentSpriteBatch(data_02163f30);
InitSpriteBatch(2,1,0x24,3);
for(i=0;i<list->count;i++) {
icon=((MenuRowC0634 *)GetCarriedUnitListEntry(p,i))->icon;
AddSpriteToBatch((u8)icon,(u8)GetCarriedUnitListEntryStatus((s32)p,i));
}
LoadSpriteBatchGraphics();
DrawSpriteBatchAt(list->x,list->y);
}

/* Creates the fixed-geometry unit sprite a menu shows (style 2, size 0x120, kind
 * 3), positions it at (0xe0, 0xa0) with a 0x100 x 0xa0 box, and, when it has a
 * visible entry, sets that entry's cell rectangle. Returns the new sprite. */
void *CreateMenuUnitSprite(void *owner) {
void *CreateUnitSprite(s32);
void InitUnitSprite(void *,s32,s32,s32,s32);
void Set3DSpriteSlideTargetAndStart(void *,s16,s16,s16,s32);
u32 GetUnitSpriteWidth(void *); u32 GetUnitSpriteHeight(void *);
void SpriteCellListSetCellRect(void *,s32,s32,s32,u16,u16);
void CreateUnitSpriteButtonTask(void *,s16); void RefreshUnitSpriteCell(void *);void Show3DSpriteSlide(void *);
void *unit; s16 y; s16 x; u32 width,height; u32 visible;
unit=CreateUnitSprite((s32)owner);
InitUnitSprite(unit,2,0x120,3,1);
Set3DSpriteSlideTargetAndStart(unit,0xe0,0xa0,0x100,0xa0);
visible=M2C_FIELD(M2C_FIELD(unit,void **,0x64),u8 *,0x12)!=0?1:0;
if(visible & 0xff){
y=M2C_FIELD(unit,s16 *,0x52);x=M2C_FIELD(unit,s16 *,0x50);
width=GetUnitSpriteWidth(unit);height=GetUnitSpriteHeight(unit);
SpriteCellListSetCellRect(M2C_FIELD(unit,void **,0x64),1,x,y,(u16)width,(u16)height);
}
CreateUnitSpriteButtonTask(unit,2);RefreshUnitSpriteCell(unit);Show3DSpriteSlide(unit);return unit;
}

/* Fill gPlayerColorIndex with every player slot's player (army) id: the colour
 * index the map preview uses to pick a unit marker's tile row. */
void RefreshPlayerColorIndices(void) {
    u8 GetPlayerIdForSlot(s32);
    extern s8 gPlayerColorIndex;
    s32 slot;
    s8 *colorIndex;
    s8 playerId;

    colorIndex = &gPlayerColorIndex;
    slot = 0;
    do {
        playerId = GetPlayerIdForSlot(slot);
        slot += 1;
        *colorIndex = playerId;
        colorIndex += 1;
    } while (slot < MAX_PLAYERS);
}

#pragma push
#pragma opt_strength_reduction off
void *func_020c10a4(s32 x,s32 y,s32 flag);
#pragma pop
/* Reset the map-preview layer sprite's per-frame step counter to 0. */
void ResetMapPreviewLayerFrame(void *sprite);

/* Intentionally empty stub in the map-preview layer section; nothing in this build calls it. */
void MapPreviewLayerNoOp(void);

/* Per-frame step of one map-preview layer sprite: advance its 64-frame counter and,
 * on the frames that ask for them, copy the map's top half, then its bottom half,
 * then stamp the visible units' markers into the layer's VRAM. */
void UpdateMapPreviewLayer(void *sprite);

/* Create the map-preview layer sprite at `vram` unless one already exists; the
 * sprite's per-frame step copies the map's tiles to that VRAM offset.  Returns 1
 * when it was created, 0 when a preview layer is already up. */
s32 CreateMapPreviewLayerSprite(s32 vram);

/* Remove the map-preview layer sprite: delete the sprite objects of
 * gMapPreviewLayerSpriteClass, if the preview is up. */
void RemoveMapPreviewLayerSprite(void);

