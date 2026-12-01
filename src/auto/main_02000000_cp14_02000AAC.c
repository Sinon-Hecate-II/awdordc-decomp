/* AutoloadCallback: independently compiled from the existing reviewed source draft. */
/* 31 functions from 0x02000000 to 0x02001068 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 a; s32 b; } Pair_100c;

#pragma opt_strength_reduction off
void Boot_FillWords(s32 value, s32 *dest, s32 size);
#pragma opt_strength_reduction reset
/* Empty autoload callback. Mb_LoadProgramImage patches this function's address in
 * a loaded multiboot image with the ARM `bx lr` opcode, so the image's autoload
 * list entry does nothing and control returns to the caller. */
void AutoloadCallback(void) {

}

/* Empty function (a bare `bx lr`); no caller or patch site references it, so its
 * purpose is not recoverable -- kept as a placeholder. */
void Boot_NoopHook(void);

/* Empty boot-region stub: its shipped body is a single `bx lr`. Callers hand it
 * a code address that the no-op ignores. */
void Main_Noop(void);

extern void InitGameEngine(void);
extern void StartDisplay(void);
extern void Init3DSpriteScene(void);
extern void NitroMain(void);
/* Program entry point: turn on the displays and create the 3D sprite scene, then
 * run the game engine's startup in a loop. */
void main(void);

#pragma push
#pragma opt_strength_reduction off
s32 MTX_Inverse33(void *arg0,void *arg1);
#pragma pop
void MTX_Apply33(void *arg0, void *arg1, void *arg2);

#pragma push
#pragma opt_propagation off
void MTX_Identity43(Pair_100c *p);
#pragma pop
