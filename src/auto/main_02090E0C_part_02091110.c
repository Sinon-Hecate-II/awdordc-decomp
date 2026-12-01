/* Split from main_02090E0C.c; original range 0x02091110–0x02091570. */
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
void DrawSprite3DFrame(void *obj,s32 *pos,s32 attr,s32 extra) {
    void SetSpritePaletteBase(void);
    void SetSpritePaletteIndex(s32);
    s32 Modulo(s32, s32);
    s32 DrawSprite3DGeometry(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u8);
    void DrawSprite3DParts(M2C_UNK);
    M2C_UNK posArg;
    M2C_UNK attrArg;
    M2C_UNK extraArg;
    u8 flags;
    u8 palette;
    u8 geometryParam;

    posArg = (M2C_UNK)pos;
    attrArg = attr;
    extraArg = extra;
    if (!spriteValid02091110(obj)) {
        return;
    }
    flags = M2C_FIELD(obj, u8 *, SPRITE_FLAGS);
    if (flags & SPRITE_FLAG_DEFER) {
        M2C_FIELD(obj, u8 *, SPRITE_FLAGS) = (u8)(flags & ~SPRITE_FLAG_DEFER);
    } else {
        if (flags & SPRITE_FLAG_PALETTE_FIXED) {
            palette = M2C_FIELD(obj, u8 *, SPRITE_PALETTE);
            ((void (*)(s32))SetSpritePaletteBase)(palette);
        } else if (flags & SPRITE_FLAG_PALETTE_CYCLE) {
            SpriteLevels02091110 buf = *(const SpriteLevels02091110 *)gSpritePaletteCycle;
            {
                s32 idx = (s32)(M2C_FIELD(obj, s16 *, SPRITE_TIMER) >> 2);
                idx = Modulo(idx, SPRITE_PALETTE_CYCLE_LEN);
                SetSpritePaletteIndex(buf.v[idx]);
            }
        } else {
            palette = M2C_FIELD(obj, u8 *, SPRITE_PALETTE);
            SetSpritePaletteIndex(palette);
        }
        palette = M2C_FIELD(obj, u8 *, SPRITE_PALETTE);
        if (palette != 0) {
            geometryParam = (u8)(M2C_FIELD(obj, u8 *, SPRITE_FLAGS) & SPRITE_FLAG_GEOMETRY_PARAM);
            DrawSprite3DGeometry(M2C_FIELD(obj, M2C_UNK *, SPRITE_FRAME), posArg, M2C_FIELD(obj, M2C_UNK *, 0x28), M2C_FIELD(obj, M2C_UNK *, 0x2c), attrArg, extraArg, geometryParam);
        }
    }
    if (M2C_FIELD(obj, s32 *, 0x30) == 0) {
        return;
    }
    if (!(M2C_FIELD(obj, u8 *, SPRITE_FLAGS) & SPRITE_FLAG_FRAME_SET)) {
        return;
    }
    DrawSprite3DParts((M2C_UNK)obj);
}
/* Create a sprite driven by an animation script: allocate the scripted sprite
 * object and install its vtable, remember the script, then allocate and start
 * its first script player at (x, y).  ownsScript makes the script buffer be
 * freed together with the object; a mode of 0 selects the default mode 9. */
M2C_UNK CreateScriptedSprite(M2C_UNK script, M2C_UNK slot, M2C_UNK x, M2C_UNK y, u16 tile, s32 priority, s32 ownsScript, s32 mode);

/* Load an animation script from a file and create the scripted sprite that plays
 * it: the decompressed script buffer is owned by the sprite and freed with it. */
void CreateScriptedSpriteFromFile(M2C_UNK file, M2C_UNK slot, M2C_UNK x, M2C_UNK y, u16 tile, s32 priority, s32 mode);

/* Delete a scripted sprite: reset its vtable, tear down its player list and its
 * auxiliary sprite list, run its optional dispose callback, then free the
 * animation script (when the object owns it) and the object itself. */
void *DeleteScriptedSprite(void *sprite);

/* Tear down a scripted sprite (its out-of-line destructor): reset its vtable,
   destroy its script-player and auxiliary lists and run its dispose callback,
   then free the animation script it owns.  The object itself stays allocated
   (DeleteScriptedSprite releases it). */
void *DestroyScriptedSprite(void *sprite);

#pragma opt_propagation off
/* One frame of a child-sprite wrapper: draw the sprite it holds at the wrapper's
 * map position (x and y in cell units scaled by the map cell size, z from the
 * wrapper) and delete the wrapper once the child sprite has stopped. */
void DrawChildSprite3D(void *wrapper);
#pragma opt_propagation reset
/* Release method of the 3D child-sprite wrapper: drop the reference to the child
 * sprite it draws (SPRITE_WRAPPER_CHILD). */
void ClearChildSprite3D(void *wrapper);
/* Draw part `tag` of a sprite animation script at frame `frame`: look up that
 * part's frame quad data and, when it exists, submit its 3D geometry at `pos`
 * with the given graphics parameters.  Returns 1 when the frame was drawn, 0
 * when the script has no such frame. */
s32 DrawSpriteScript(void *scripts,s32 tag,s32 frame,const void *pos,s32 gfxAddr,s32 tileDataSize,s32 gfxSize,s32 extra,u8 geometryParam);
#pragma optimization_level reset
/* One frame of an animated 3D sprite: draw its current frame, tick its animation
 * timer and advance its script.  A sprite with no type is dead and is skipped,
 * reported as 0. */
M2C_UNK DrawSprite3D(void *sprite);

extern void DrawSprite3DFrame();

/* Set the 3D sprite engine's default polygon attribute (its palette base) in the
 * GX polygon attribute register: polygon id 8, alpha 30.  Used instead of the
 * object's own palette when a sprite has the fixed-palette flag. */
void SetSpritePaletteBase(void) {
    REG_GX_POLYGON_ATTR = 0x081E4080;
}

/* Give the 3D sprite palette row `paletteIndex` (the GX polygon attribute
 * register): its index goes into the attribute's alpha field together with
 * polygon id 63; palette 31 asks for the default attribute instead (id 0,
 * alpha 31). */
void SetSpritePaletteIndex(s32 paletteIndex) {
    s32 polygonId = paletteIndex == 31 ? 0 : 63;
    *(s32 *)0x040004A4 = (polygonId << 24) | 0x80 | (paletteIndex << 16);
}
#pragma optimization_level reset
/* Take a free sprite out of the sprite pool and start it on `script` as an
 * animation player with the given OAM priority and animation flags. */
s32 CreateSpriteAnim(M2C_UNK script, M2C_UNK priority, M2C_UNK flags) {
    void Sprite_InitAnimation(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 FindSpriteByType(M2C_UNK);
    s32 sprite;

    sprite = FindSpriteByType(0); /* type 0: a free pool slot */
    Sprite_InitAnimation(sprite, script, priority, flags);
    return sprite;
}

/* Clear a sprite handle: forget the sprite reference the caller keeps in the
 * handle slot, when both the slot and the reference are there. */
void Sprite_ClearHandle(s32 *handle) {
    if (handle != NULL && *handle != 0) {
        *handle = 0;
    }
}

/* One frame of an animated 2D sprite: draw its quad at screen (x, y), tick its
 * animation timer and advance its script.  A sprite with no type is dead and is
 * skipped, reported as 0. */
s32 DrawSprite2D(s32 *sprite, s32 x, s32 y) {
    void DrawSprite2DFrame(M2C_UNK, M2C_UNK, M2C_UNK);
    void Sprite_TickTimer(void *);
    M2C_UNK Sprite_UpdateAnimationScript(M2C_UNK);

    if (sprite != (void *)0 && M2C_FIELD(sprite, s32 *, SPRITE_TYPE) != 0) {
        DrawSprite2DFrame((M2C_UNK)sprite, (M2C_UNK)x, (M2C_UNK)y);
        Sprite_TickTimer((void *)sprite);
        return Sprite_UpdateAnimationScript((M2C_UNK)sprite);
    }
    return 0;
}

/* Draw the sprite as a plain 2D OBJ: submit its quad with the frame's template
   and priority, adjusting the tile id to the engine's tile numbering, and then
   draw the sprite's extra quad parts when it has any. */
void DrawSprite2DFrame(M2C_UNK sprite, M2C_UNK x, M2C_UNK y) {
void func_02091570(M2C_UNK);
void DrawSprite3DParts(M2C_UNK);
void AddSprite(u16,u16,u16,s32,s32);
extern void *gCur3DSpriteEngine;
void *p=(void *)sprite;
u32 paletteBits=0, v;
if (!p || !*(s32 *)p) return;
if (M2C_FIELD(p,s32 *,SPRITE_LOOP_FRAME)) {
func_02091570(sprite);
paletteBits=(M2C_FIELD(p,u8 *,SPRITE_TILE_BASE)&31)<<9;
}
v=M2C_FIELD(p,u32 *,SPRITE_OAM_ATTR2);
AddSprite((u16)(x|paletteBits),(u16)y,(u16)((v&0xfc00)|(((v&0x3ff)>>((u32)(**(u16 **)gCur3DSpriteEngine <<17)>>30))&0x3ff)),M2C_FIELD(p,s32 *,SPRITE_FRAME),M2C_FIELD(p,s8 *,SPRITE_PRIORITY));
if (M2C_FIELD(p,s32 *,SPRITE_PARTS) && (M2C_FIELD(p,u8 *,SPRITE_FLAGS)&SPRITE_FLAG_FRAME_SET)) DrawSprite3DParts(sprite);
}

/* Advance a sprite's animation timer by one frame. */
void Sprite_TickTimer(void *sprite) {
    M2C_FIELD(sprite, s16 *, SPRITE_TIMER) = (s16) (M2C_FIELD(sprite, s16 *, SPRITE_TIMER) + 1);
}

#pragma opt_if-conversion on
/* Runs one step of a sprite animation script: waits out the current frame
 * delay, then either executes a script command (loop, stop or set command),
 * skips the word, or resolves the frame index into a frame pointer and starts
 * its loop.  Returns SPRITE_ANIM_* and marks the frame as selected. */
M2C_UNK Sprite_UpdateAnimationScript(M2C_UNK spriteHandle) {
    void Sprite_ClearHandle(s32 *);
    void *sprite = (void *)spriteHandle;
    M2C_UNK *cursor;
    u16 value;
    u16 command;
    void *dataBase;
    void *frame;
    u16 header;
    u32 offset;

    if (sprite == (void *)0 || *(s32 *)sprite == 0) {
        return SPRITE_ANIM_STOPPED;
    }
    if (M2C_FIELD(sprite, u16 *, SPRITE_SPEED) == 0) {
        return SPRITE_ANIM_RUNNING;
    }

    if (M2C_FIELD(sprite, s16 *, SPRITE_DELAY) != 0) {
        M2C_FIELD(sprite, s16 *, SPRITE_DELAY) = (s16)(M2C_FIELD(sprite, s16 *, SPRITE_DELAY) - 1);
        if (M2C_FIELD(sprite, s16 *, SPRITE_DELAY) > 0) {
            return SPRITE_ANIM_RUNNING;
        }
        M2C_FIELD(sprite, s16 *, SPRITE_DELAY) = 0;
        M2C_FIELD(sprite, M2C_UNK **, SPRITE_SCRIPT) = M2C_FIELD(sprite, M2C_UNK **, SPRITE_SCRIPT) + 1;

    }

        cursor = M2C_FIELD(sprite, M2C_UNK *, SPRITE_SCRIPT);
        value = *(u16 *)cursor;
        if (value == 0) {
            command = *((u16 *)cursor + 1);
            switch (command) {
            case SPRITE_CMD_LOOP:
                M2C_FIELD(sprite, M2C_UNK **, SPRITE_SCRIPT) = M2C_FIELD(sprite, M2C_UNK **, SPRITE_LOOP_PTR);
                return Sprite_UpdateAnimationScript(spriteHandle);
            case SPRITE_CMD_STOP:
                Sprite_ClearHandle((s32 *)sprite);
                return SPRITE_ANIM_STOPPED;
            case SPRITE_CMD_END:
                return SPRITE_ANIM_DONE;
            default:
                M2C_FIELD(sprite, u16 *, SPRITE_COMMAND) = command;
                M2C_FIELD(sprite, M2C_UNK **, SPRITE_SCRIPT) = M2C_FIELD(sprite, M2C_UNK **, SPRITE_SCRIPT) + 1;
                return Sprite_UpdateAnimationScript(spriteHandle);
            }
        }

        {
            u16 speed = M2C_FIELD(sprite, u16 *, SPRITE_SPEED);
            M2C_FIELD(sprite, u16 *, SPRITE_FRACTION) = (u16)(value * speed + M2C_FIELD(sprite, u16 *, SPRITE_FRACTION));
            if (M2C_FIELD(sprite, u16 *, SPRITE_FRACTION) >= 0x100) {
                M2C_FIELD(sprite, s16 *, SPRITE_DELAY) = (s16)(M2C_FIELD(sprite, u16 *, SPRITE_FRACTION) >> 8);
                M2C_FIELD(sprite, u16 *, SPRITE_FRACTION) = (u16)(M2C_FIELD(sprite, u16 *, SPRITE_FRACTION) & 0xFF);
            } else {
                M2C_FIELD(sprite, s16 *, SPRITE_DELAY) = 1;
                return Sprite_UpdateAnimationScript(spriteHandle);
            }
        }

    if (M2C_FIELD(sprite, u8 *, SPRITE_FLAGS) & SPRITE_FLAG_OFFSET_TABLE) {
        dataBase = M2C_FIELD(sprite, void **, SPRITE_DATA_BASE);
        offset = *(u16 *)((u8 *)dataBase + *((u16 *)M2C_FIELD(sprite, M2C_UNK *, SPRITE_SCRIPT) + 1) * 2) & ~1U;
        M2C_FIELD(sprite, void **, SPRITE_FRAME) = (void *)((u8 *)dataBase + offset);
    } else {
        M2C_FIELD(sprite, void **, SPRITE_FRAME) = (void *)(((void **)M2C_FIELD(sprite, void **, SPRITE_DATA_BASE))[*((u16 *)M2C_FIELD(sprite, M2C_UNK *, SPRITE_SCRIPT) + 1)]);
    }

    frame = M2C_FIELD(sprite, void **, SPRITE_FRAME);
    header = *(u16 *)frame;
    if (!(header & 0x8000)) {
        M2C_FIELD(sprite, void **, SPRITE_LOOP_FRAME) = (void *)0;
    } else {
        M2C_FIELD(sprite, void **, SPRITE_LOOP_FRAME) = frame;
        offset = *(u16 *)M2C_FIELD(sprite,void **,SPRITE_LOOP_FRAME) & 0x7FFF;
        M2C_FIELD(sprite, void **, SPRITE_FRAME) = (void *)((u8 *)M2C_FIELD(sprite,void **,SPRITE_FRAME) + (offset * 3 + 1) * 2);
    }
    M2C_FIELD(sprite, u8 *, SPRITE_FLAGS) |= SPRITE_FLAG_FRAME_SET;
    return SPRITE_ANIM_RUNNING;
}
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

