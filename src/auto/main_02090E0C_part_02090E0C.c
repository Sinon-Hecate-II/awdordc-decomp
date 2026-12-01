/* Split from main_02090E0C.c; original range 0x02090E0C–0x02091110. */
#include "common.h"
#include "gx.h"
#include "sprite.h"
#include "battle_map.h"
#include "sprite_script.h"
#include "ds3dsprite.h"

extern u8 gSpritePaletteCycle[];
static inline s32 spriteValid02091110(void *p) { if (p != 0 && *(s32 *)p != 0) return 1; return 0; }
typedef struct SpriteLevels02091110 { u8 v[22]; } SpriteLevels02091110;

/* Apply the sprite's palette mode and submit its current 3D frame geometry,
 * then draw the frame's parts once the animation has selected a frame. */
void DrawSprite3DFrame(void *obj,s32 *pos,s32 attr,s32 extra);
/* Create a sprite driven by an animation script: allocate the scripted sprite
 * object and install its vtable, remember the script, then allocate and start
 * its first script player at (x, y).  ownsScript makes the script buffer be
 * freed together with the object; a mode of 0 selects the default mode 9. */
M2C_UNK CreateScriptedSprite(M2C_UNK script, M2C_UNK slot, M2C_UNK x, M2C_UNK y, u16 tile, s32 priority, s32 ownsScript, s32 mode) {
    extern M2C_UNK gScriptedSpriteClass;
    extern M2C_UNK gScriptedSpriteVtbl;
    M2C_UNK CreateSpriteFromClass(M2C_UNK, M2C_UNK);
    M2C_UNK MemAlloc(M2C_UNK);
    void SpritePlayer_Init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void *object;
    M2C_UNK player;

    if (mode == 0) {
        mode = 9;
    }
    object = (void *)CreateSpriteFromClass((M2C_UNK)&gScriptedSpriteClass, mode);
    if (object != 0) {
        *(M2C_UNK *)object = (M2C_UNK)&gScriptedSpriteVtbl;
        M2C_FIELD(object, M2C_UNK *, 0x40) = script;
        M2C_FIELD(object, M2C_UNK *, 0x38) = 0;
        M2C_FIELD(object, M2C_UNK *, 0x3C) = 0;
        M2C_FIELD(object, M2C_UNK *, 0x34) = 0;
        M2C_FIELD(object, u8 *, 0x44) = *((u8 *)&ownsScript);
        player = MemAlloc(0x30);
        if (player != 0) {
            SpritePlayer_Init(player, (M2C_UNK)object, script, slot, x, y, tile, priority);
        }
    }
    return (M2C_UNK)object;
}

/* Load an animation script from a file and create the scripted sprite that plays
 * it: the decompressed script buffer is owned by the sprite and freed with it. */
void CreateScriptedSpriteFromFile(M2C_UNK file, M2C_UNK slot, M2C_UNK x, M2C_UNK y, u16 tile, s32 priority, s32 mode) {
    s32 LoadDecompressedFile(M2C_UNK, M2C_UNK);
    M2C_UNK CreateScriptedSprite(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u16, s32, s32, s32);
    s32 script = LoadDecompressedFile(file, 1);
    CreateScriptedSprite(script, slot, x, y, tile, priority, 1, mode);
}

/* Delete a scripted sprite: reset its vtable, tear down its player list and its
 * auxiliary sprite list, run its optional dispose callback, then free the
 * animation script (when the object owns it) and the object itself. */
void *DeleteScriptedSprite(void *sprite) {
    M2C_UNK SpritePlayer_FreeList();
    M2C_UNK Sprite_DestroyAuxList();
    M2C_UNK HeapFreeBlock(s32);
    M2C_UNK MemFree();
    extern M2C_UNK gScriptedSpriteVtbl;
    M2C_UNK (*dispose)(void *);

    M2C_FIELD(sprite, M2C_UNK **, 0) = &gScriptedSpriteVtbl;
    if (M2C_FIELD(sprite, s32 *, SPRITE_OWNER_PLAYER_LIST) != 0) {
        SpritePlayer_FreeList();
    }
    if (M2C_FIELD(sprite, s32 *, SPRITE_OWNER_AUX_LIST) != 0) {
        Sprite_DestroyAuxList();
    }
    dispose = M2C_FIELD(sprite, M2C_UNK (**)(void *), SPRITE_OWNER_DISPOSE);
    if (dispose != NULL) {
        dispose(sprite);
    }
    if (M2C_FIELD(sprite, u8 *, SPRITE_OWNER_OWNS_SCRIPT) != 0) {
        HeapFreeBlock(M2C_FIELD(sprite, s32 *, SPRITE_OWNER_SCRIPT));
    }
    MemFree(sprite);
    return sprite;
}

/* Tear down a scripted sprite (its out-of-line destructor): reset its vtable,
   destroy its script-player and auxiliary lists and run its dispose callback,
   then free the animation script it owns.  The object itself stays allocated
   (DeleteScriptedSprite releases it). */
void *DestroyScriptedSprite(void *sprite) {
    M2C_UNK SpritePlayer_FreeList();
    M2C_UNK Sprite_DestroyAuxList();
    M2C_UNK HeapFreeBlock(s32);
    extern M2C_UNK gScriptedSpriteVtbl;
    M2C_UNK (*dispose)(void *);

    M2C_FIELD(sprite, M2C_UNK **, 0) = &gScriptedSpriteVtbl;
    if (M2C_FIELD(sprite, s32 *, SPRITE_OWNER_PLAYER_LIST) != 0) {
        SpritePlayer_FreeList();
    }
    if (M2C_FIELD(sprite, s32 *, SPRITE_OWNER_AUX_LIST) != 0) {
        Sprite_DestroyAuxList();
    }
    dispose = M2C_FIELD(sprite, M2C_UNK (**)(void *), SPRITE_OWNER_DISPOSE);
    if (dispose) {
        dispose(sprite);
    }
    if (M2C_FIELD(sprite, u8 *, SPRITE_OWNER_OWNS_SCRIPT) != 0) {
        HeapFreeBlock(M2C_FIELD(sprite, s32 *, SPRITE_OWNER_SCRIPT));
    }
    return sprite;
}

#pragma opt_propagation off
/* One frame of a child-sprite wrapper: draw the sprite it holds at the wrapper's
 * map position (x and y in cell units scaled by the map cell size, z from the
 * wrapper) and delete the wrapper once the child sprite has stopped. */
void DrawChildSprite3D(void *wrapper) {
M2C_UNK DrawSprite3D(void *); M2C_UNK DeleteSpriteObject(void *);
s32 pos[3]; s32 *child; s32 alive,gone;
pos[0]=M2C_FIELD(wrapper,s32 *,SPRITE_WRAPPER_X)*MAP_SPRITE_CELL_SIZE;
pos[1]=M2C_FIELD(wrapper,s32 *,SPRITE_WRAPPER_Y)*MAP_SPRITE_CELL_SIZE;
pos[2]=M2C_FIELD(wrapper,s32 *,SPRITE_WRAPPER_Z);
if(((s32 (*)(void *,s32 *,s32,s32))DrawSprite3D)(M2C_FIELD(wrapper,void **,SPRITE_WRAPPER_CHILD),pos,MAP_SPRITE_GFX_SIZE_SMALL,0)) return;
child=M2C_FIELD(wrapper,s32 **,SPRITE_WRAPPER_CHILD);gone=1;
if(child && *child) gone=0;
alive=gone==0;
if(alive) return;
DeleteSpriteObject(wrapper);
}
#pragma opt_propagation reset
/* Release method of the 3D child-sprite wrapper: drop the reference to the child
 * sprite it draws (SPRITE_WRAPPER_CHILD). */
void ClearChildSprite3D(void *wrapper) {
    void Sprite_ClearHandle(s32 *);
    void (*fp)(s32 *) = Sprite_ClearHandle;
    fp(M2C_FIELD(wrapper, s32 **, SPRITE_WRAPPER_CHILD));
}
/* Draw part `tag` of a sprite animation script at frame `frame`: look up that
 * part's frame quad data and, when it exists, submit its 3D geometry at `pos`
 * with the given graphics parameters.  Returns 1 when the frame was drawn, 0
 * when the script has no such frame. */
s32 DrawSpriteScript(void *scripts,s32 tag,s32 frame,const void *pos,s32 gfxAddr,s32 tileDataSize,s32 gfxSize,s32 extra,u8 geometryParam) {
s32 GetSpriteScriptFrameData(void *,s32,s32);s32 DrawSprite3DGeometry(s32,s32,s32,s32,s32,s32,u8);
s32 frameData=GetSpriteScriptFrameData(scripts,tag,frame);if(frameData) {DrawSprite3DGeometry(frameData,(s32)pos,gfxAddr,tileDataSize,gfxSize,extra,geometryParam);return 1;}return 0;
}
#pragma optimization_level reset
/* One frame of an animated 3D sprite: draw its current frame, tick its animation
 * timer and advance its script.  A sprite with no type is dead and is skipped,
 * reported as 0. */
M2C_UNK DrawSprite3D(void *sprite) {
void DrawSprite3DFrame(); void Sprite_TickTimer(void *); M2C_UNK Sprite_UpdateAnimationScript(M2C_UNK);
s32 ok=(sprite!=0 && M2C_FIELD(sprite,s32 *,SPRITE_TYPE)!=0);
if(ok==0) return 0;
((void (*)())DrawSprite3DFrame)(sprite); Sprite_TickTimer(sprite); return Sprite_UpdateAnimationScript((M2C_UNK)sprite);
}

extern void DrawSprite3DFrame();

/* Set the 3D sprite engine's default polygon attribute (its palette base) in the
 * GX polygon attribute register: polygon id 8, alpha 30.  Used instead of the
 * object's own palette when a sprite has the fixed-palette flag. */
void SetSpritePaletteBase(void);

/* Give the 3D sprite palette row `paletteIndex` (the GX polygon attribute
 * register): its index goes into the attribute's alpha field together with
 * polygon id 63; palette 31 asks for the default attribute instead (id 0,
 * alpha 31). */
void SetSpritePaletteIndex(s32 paletteIndex);
#pragma optimization_level reset
/* Take a free sprite out of the sprite pool and start it on `script` as an
 * animation player with the given OAM priority and animation flags. */
s32 CreateSpriteAnim(M2C_UNK script, M2C_UNK priority, M2C_UNK flags);

/* Clear a sprite handle: forget the sprite reference the caller keeps in the
 * handle slot, when both the slot and the reference are there. */
void Sprite_ClearHandle(s32 *handle);

/* One frame of an animated 2D sprite: draw its quad at screen (x, y), tick its
 * animation timer and advance its script.  A sprite with no type is dead and is
 * skipped, reported as 0. */
s32 DrawSprite2D(s32 *sprite, s32 x, s32 y);

/* Draw the sprite as a plain 2D OBJ: submit its quad with the frame's template
   and priority, adjusting the tile id to the engine's tile numbering, and then
   draw the sprite's extra quad parts when it has any. */
void DrawSprite2DFrame(M2C_UNK sprite, M2C_UNK x, M2C_UNK y);

/* Advance a sprite's animation timer by one frame. */
void Sprite_TickTimer(void *sprite);

#pragma opt_if-conversion on
/* Runs one step of a sprite animation script: waits out the current frame
 * delay, then either executes a script command (loop, stop or set command),
 * skips the word, or resolves the frame index into a frame pointer and starts
 * its loop.  Returns SPRITE_ANIM_* and marks the frame as selected. */
M2C_UNK Sprite_UpdateAnimationScript(M2C_UNK spriteHandle);
#pragma opt_if-conversion reset
void func_02091570(M2C_UNK a);

/* Point a sprite at animation frame `frameIndex` and restart its script.  With
 * SPRITE_FLAG_OFFSET_TABLE set, the frame data is a table of byte offsets (its
 * u16 at +2 leads to the frame table); otherwise it is an array of frame
 * pointers whose entry frameIndex+1 is the frame.  Both the loop cursor and the
 * script cursor start at the selected frame. */
void SetSpriteAnimFrame(void *sprite,s32 frameIndex);

void DrawSprite3DParts(M2C_UNK a);

/* Install the sprite's animation data from the `script` block: when the sprite's
 * SPRITE_FLAG_OFFSET_TABLE is set the block's first words are byte offsets into
 * it, otherwise they are the data-base, loop and script pointers themselves. */
void Sprite_SetScriptData(M2C_UNK arg0, M2C_UNK arg1);

/* Restart the sprite's animation from its current script position at normal
 * speed: clear its pending frame delay, run one script step with SPRITE_SPEED
 * forced to 1.0 (Sprite_UpdateAnimationScript then also picks the new frame),
 * and put the sprite's own speed back afterwards. */
void Sprite_RestartAnimation(void *sprite);

/* Initialise a script-driven sprite: install its animation data, then set its
 * draw priority, flags and palette (the map sprite palette) and start the
 * animation from its first frame at normal speed. */
void Sprite_InitAnimation(M2C_UNK spriteArg, M2C_UNK script, M2C_UNK priority, M2C_UNK flags);

#pragma optimization_level 2
/* Look up a sprite-script record by the id stored in its first word: the table
 * holds 32 records of 0x34 bytes; returns a record's address, or 0 if no record
 * has the id. */
s32 FindSpriteByType(s32 id);
#pragma optimization_level reset
/* One frame of a child-sprite wrapper's 2D draw: draw the child at the wrapper's
 * screen position and delete the wrapper once the child sprite has stopped. */
void DrawChildSprite2D(void *wrapper);

#pragma scheduling off
/* Cleanup handler of the 2D child-sprite wrapper: clear the handle (the child
 * sprite's first word) of the child it holds at SPRITE_WRAPPER_CHILD. */
void ClearChildSprite2D(void *wrapper);
#pragma scheduling reset
/* Delete every child-sprite wrapper, both the 2D and the 3D kind. */
void DeleteAllSpriteWrappers(void);

/* Pop the sprite's pending animation-script command: return the command word
 * and clear it so it is handled only once. */
u16 Sprite_TakeCommand(void *sprite);

#pragma push
#pragma scheduling off
s32 GetSpriteScriptDuration(void *arg0);
#pragma pop
/* Intentionally empty sprite-animation-script stub (the first of a pair, next to
 * SpriteScriptNoOp2); nothing in this build calls it. */
void SpriteScriptNoOp1(void);

#pragma push
#pragma scheduling off
s32 GetSpriteScriptFrameCount(void *arg0);
#pragma pop
/* Intentionally empty sprite-animation-script stub (the second of a pair, next to
 * SpriteScriptNoOp1); nothing in this build calls it. */
void SpriteScriptNoop2(void);

/* Resolve the frame data a sprite script (per-tag timed frame entries) draws at
 * a given frame number: a looping script wraps the frame into its total, an
 * ended one clamps it, a stopped one draws nothing. */
s32 GetSpriteScriptFrameData(void *scripts,s32 tag,s32 frame);

/* Clear every accumulated record-value counter in gRecordValues. */
void ClearRecordValues(void);

/* Tick the total play-time record (gRecordValues[0], the word at
 * gOptionBits+0x74) up one frame, saturating at its counter maximum. */
void IncrementPlayTime(void);

#pragma peephole off
/* Add `amount` to the player's accumulated record counter `index`, saturating at
 * the six-digit display maximum (RECORD_VALUE_MAX) instead of overflowing. */
void AddRecordValue(s32 index, s32 amount);
#pragma peephole off
/* Add `value` to the record-funds counter at `index`, saturating at the
 * eight-digit maximum (RECORD_FUNDS_MAX) instead of overflowing. */
void AddRecordFunds(s32 index,s32 value);
#pragma peephole reset
/* Store `value` into the record counter at `index` in gRecordValues. */
s32 SetRecordValue(s32 index, s32 value);

/* Decompress the shared scene-panel graphics into the current 3D engine's texture
 * VRAM and upload the panel's palette to its OBJ palette slot. */
void LoadScenePanelGraphics(void);

/* Load the shared scene-panel graphics and palette for both 3D sprite engines:
 * make each engine current in turn (main screen, then sub screen), upload the
 * panel to it, and restore the previously current engine afterwards. */
void LoadScenePanelGraphicsOnBothEngines(void);

#pragma scheduling off
/* Upload the scene panel's 0x800-byte icon tile block from ROM to the current
 * 3D engine's texture VRAM, right after the panel graphics (at VRAM +0x800). */
void LoadScenePanelIconTiles(void);
#pragma scheduling reset
/* Copy the scene panel's palette into OBJ palette slot `palette` of the engine's
 * palette shadow. */
void LoadScenePanelPalette(s32 palette);

/* Load the scene-panel palette `palette` into the 3D engine's OBJ palette shadow
 * and dim it there unless the panel is highlighted. */
void ApplyScenePanelPalette(s32 palette, s32 highlighted);

/* Return the 3D sprite/panel manager state block (g3DSpriteManager), whose
 * DS3D_MANAGER_* fields drive the message panels, dialogs and screen modes. */
M2C_UNK *Get3DSpriteManager(void);

/* The 3D sprite/panel count the message layout is built for (0/1 single screen,
 * 2 both). */
u8 Get3DSpriteCount(void);

/* Return the screen mode the other screen shows for 3D sprite engine `engine`
 * (the manager's per-engine other-screen-mode byte). */
u8 GetOtherScreenMode(s32 engine);

/* Return the other of the two 3D-sprite screen modes used by the map background
 * layers: mode 2 becomes 3 and every other mode becomes 2.  The repeated getter
 * call is the original's. */
s32 GetOther3DSpriteScreenMode(M2C_UNK engine);

