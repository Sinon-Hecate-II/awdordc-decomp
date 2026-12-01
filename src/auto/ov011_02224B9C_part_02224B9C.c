/* Split from ov011_02224B9C.c; original range 0x02224B9C–0x02224E04. */
#include "common.h"
typedef struct { s32 a,b,c,d; } MenuRecord011;
static inline s32 *NextMenuRecord011(void *a) { s32 *p=M2C_FIELD(a,s32 **,0x4c); M2C_FIELD(a,s32 **,0x4c)=p+4; return p; }
static inline void ReadMenuRecord011(void *a,s32 *v,s32 *l) {
s32 *p=M2C_FIELD(a,s32 **,0x4c);
*v=p[2]; *l=p[3]; M2C_FIELD(a,s32 **,0x4c)=p+4;
}
typedef struct { u8 pad[0x35]; u8 count:4; u8 other:4; } MenuCount011;
typedef struct { s32 words[5]; } ContextTemplate;
extern ContextTemplate data_ov011_02227f3c;

/* Stages of the overlay 011 intro presentation object (stored at +0x3C by
 * InitIntroObject): the opening presentation, the title, then the sequence. */
enum {
    INTRO_PRESENTATION_OPENING  = 0,
    INTRO_PRESENTATION_TITLE    = 1,
    INTRO_PRESENTATION_SEQUENCE = 2
};
extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain, *data_027e01d8;

/* An entry of the intro menu built by func_ov011_0222588c: a 3D sprite object
   (fields at +0x34 and up) plus the animation state the intro menu drives. */
#include "intro_menu.h"

/* Submit a 2D sprite/quad to one of the two 3D sprite engines (screen 0 or 1,
   selected by arg1, or to the engine already active when arg1 is 3) using the
   geometry template data_ov011_02227f3c with its corner fields overwritten;
   arg2 picks the vertex list offset inside the active engine's state block. */
#pragma push
#pragma opt_common_subs off
void func_ov011_02224b9c(M2C_UNK arg0, u32 arg1) {
    M2C_UNK LoadOpeningScreenAssets(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK LoadOpeningAssetSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s16 EaseInterpolate(M2C_UNK, M2C_UNK, s16, u32, s32);
    M2C_UNK Set3DSpriteBlendLayers(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    void G3_SubmitSpriteQuad(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s16);
    extern M2C_UNK data_ov011_02227f08;
    extern M2C_UNK gIntroAnimState;
    const u8 values[5]={M2C_FIELD(&data_ov011_02227f08,u8 *,0),M2C_FIELD(&data_ov011_02227f08,u8 *,1),M2C_FIELD(&data_ov011_02227f08,u8 *,2),M2C_FIELD(&data_ov011_02227f08,u8 *,3),M2C_FIELD(&data_ov011_02227f08,u8 *,4)};
    register u8 *states=values;
    switch (arg1) {
    default:
        break;
    case 1:
        LoadOpeningScreenAssets(arg0, 5, 0);
        LoadOpeningAssetSet(arg0, 9, 0, 2);
        LoadOpeningAssetSet(arg0, 0xA, 1, 2);
        LoadOpeningAssetSet(arg0, 0xD, 0, 3);
        LoadOpeningAssetSet(arg0, 0xE, 1, 3);
        G3_SubmitSpriteQuad(arg0, 2, 2, 0x100, 0x80);
        G3_SubmitSpriteQuad(arg0, 2, 3, 0, 0x80);
        /* fallthrough */
    case 0:
        M2C_FIELD(&gIntroAnimState, u8 *, 0) = 0U;
        M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) = 0U;
        return;
    case 3:
        if ((M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) == states[M2C_FIELD(&gIntroAnimState, u8 *, 0)]) && ((u32) M2C_FIELD(&gIntroAnimState, u8 *, 0) > 4U)) {
            M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) = 0U;
            M2C_FIELD(&gIntroAnimState, u8 *, 0) = (u8) (M2C_FIELD(&gIntroAnimState, u8 *, 0) + 1);
        }
        if ((u32) M2C_FIELD(&gIntroAnimState, u8 *, 0) <= 4U) {
            u8 temp_ip = states[M2C_FIELD(&gIntroAnimState, u8 *, 0)];
            if ((s32)M2C_FIELD(&gIntroAnimState,u8 *,0) % 2 != 0) {
                Set3DSpriteBlendLayers(arg0, 2, 3, 2, (u16) EaseInterpolate(0, 0, (s16)0x10, M2C_FIELD(&gIntroAnimState, volatile u16 *, 2), (s32) temp_ip));
            } else {
                Set3DSpriteBlendLayers(arg0, 2, 3, 2, (u16) EaseInterpolate(0, (s16)0x10, 0, M2C_FIELD(&gIntroAnimState, volatile u16 *, 2), (s32) temp_ip));
            }
        }
        M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) = (u16) (M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) + 1);
        G3_SubmitSpriteQuad(arg0, 2, 2, 0x80, 0x60);
        G3_SubmitSpriteQuad(arg0, 2, 3, 0x80, 0x60);
        return;
    case 4:
        LoadOpeningAssetSet(arg0, 0xF, 0, 3);
        LoadOpeningAssetSet(arg0, 0x10, 1, 3);
        /* fallthrough */
    case 5:
        M2C_FIELD(&gIntroAnimState, u8 *, 0) = 0U;
        M2C_FIELD(&gIntroAnimState, volatile u16 *, 2) = 0U;
        /* fallthrough */
        return;
    }
}
#pragma pop
void G3_SubmitSpriteQuad(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3, s16 arg4);

/* Load the intro's fourth stage: asset sets 7 and 8 onto screen buffers 0 and 1,
 * set 4 on screen 0, then submit the stage's 2D sprite quad. */
void LoadIntroStage4Assets(M2C_UNK entry);

/* Entry thunk: initialize the intro scene, forwarding to InitIntroScene. */
void InitIntroSceneEntry(void);

/* Entry thunk: step the intro sequence, forwarding the intro object in r0 to
 * UpdateIntroSequence. */
void UpdateIntroSequenceEntry(void *scene);

/* Delete callback installed by the gIntroSpriteClass state script (DS3D state id
 * 5, SetDeleteCallback): the intro sprite owns nothing to release. */
void IntroSprite_DeleteCallbackNoOp(void);

/* VCOUNT interrupt handler for the intro's scanline fade: each line it writes
   BLDALPHA so the blended layer fades out over the top 160 scanlines, from a
   half mix (EVA 8, EVB 8) down to layer B alone (EVA 0, EVB 16). */
void IntroFadeScanlineHandler(void);

/* Load the opening's two company logos into screen buffer 0 of the main and sub
   screens: logo_is on the main screen and logo_nintendo on the sub screen. */
void LoadOpeningLogos(M2C_UNK unused);

/* Start the intro's opening stage: reset the logo object's animation, rebuild the
 * opening scene's sprites and switch the music to the intro theme. */
void Ov011_StartIntroOpening(void *intro);

/* Entry thunk: lay out the intro sequence's sprites and screen blend,
 * forwarding the intro object in r0 to func_ov011_022224a8. */
void IntroSpriteLayoutEntry(void *intro);

/* Entry thunk: advance the intro logo's phase, forwarding the logo object in r0
 * to AdvanceIntroLogo. */
void AdvanceIntroLogoEntry(void *logo);

/* Entry thunk: set up the intro's current stage (sprites, tiles and blend),
 * forwarding the intro object in r0 to func_ov011_02223cb8. */
void SetupIntroStageEntry(void *intro);

/* Entry thunk: run the intro presentation's per-frame stage update, forwarding the
 * intro object in r0 to Ov011_UpdateIntroStage. */
void Ov011_UpdateIntroStageEntry(void *intro);

/* Advance the intro presentation sprite to the next stage of the opening sequence. */
void IntroSprite_AdvanceStage(void *intro);

/* Intro script step: handle the intro object's input, then lay out the
 * sequence's sprites and screen blend (func_ov011_022224a8). */
void HandleIntroInputAndUpdateSprites(void *intro);

/* Install the intro's scanline fade as the HBlank (VCOUNT) interrupt handler. */
void Ov011_InstallIntroFadeScanlineHandler(void);

/* Tail-call thunk that removes the intro's scanline fade by stopping the HBlank
 * interrupt handler; counterpart of Ov011_InstallIntroFadeScanlineHandler. */
void Ov011_StopIntroFadeScanlineHandler(void);

/* Load the ESRB rating screen's image set (opening asset set 22) onto the main
 * screen; the owner handle is passed straight to the asset loader. */
void LoadEsrbScreenAssets(M2C_UNK owner);

/* Create the intro's opening presentation object as a child of `parent`: a sprite
 * of the intro class gIntroSpriteClass initialised with INTRO_MODE 0. */
void CreateIntroOpening(M2C_UNK parent);

/* Create the intro's title presentation object as a child of `parent`: a sprite
 * of the intro class gIntroSpriteClass initialised with INTRO_MODE 1. */
void CreateIntroTitle(M2C_UNK parent);

/* Create the intro's sequence presentation object as a child of `parent`: a
 * sprite of the intro class initialised in the sequence stage. */
void CreateIntroSequence(M2C_UNK parent);

/* Initialize the DS 3D graphics hardware: reset the geometry engine, configure the LCD display control mode,
   program the viewport/projection matrix blocks, and set up the 3D command and capture registers. */
void Ov011_Init3DRendering(void);

/* Frame-callback task: ask the 3D engine to swap its front and back buffers. */
void Ov011_Swap3DBuffers(void);

/* Create the entry's main-screen sprite and reserve its texture and palette slots. */
void InitIntroMenuEntry(void *entry);

/* Advance a menu entry's slide from (fromX, fromY) to (toX, toY) over `frames`
 * frames: interpolate the entry's position for the current frame and move its
 * animated sprite there; once the last frame is reached the sprite is deleted. */
void IntroMenu_UpdateEntrySlide(void *arg0, M2C_UNK fromX, M2C_UNK fromY, s16 toX, s16 toY, register u32 frames);

/* Set where a menu entry's slide starts (slideFromX/Y) and where it ends
 * (slideToX/Y); IntroMenu_UpdateEntrySlide interpolates between them. */
void IntroMenu_SetEntrySlide(MenuEntry011 *entry, s16 fromX, s16 fromY, s16 toX, s16 toY);

/* Set a menu entry's index (its texture row and palette slot). */
void IntroMenu_SetEntryIndex(MenuEntry011 *entry, u8 index);

/* Set how many entries the highlight bar of this intro-menu entry is split into. */
void IntroMenu_SetEntryCount(MenuEntry011 *entry, u8 count);

/* Set the localized text id the intro-menu entry draws as its label. */
void IntroMenu_SetEntryLabelId(MenuEntry011 *entry, s32 labelId);

/* Set the base name of the .tex/.ctx files of this intro-menu entry. */
void IntroMenu_SetEntryName(MenuEntry011 *entry, const char *name);

/* Renders the entry's localized label into the sprite buffer and draws the
 * two-row highlight bar behind it, positioned from the entry's index. */
void DrawMenuEntryHighlight(MenuEntry011 *entry);

/* The intro-menu entry's class-script callback (the data of the id-7 CallCallback
 * entry of gIntroMenuEntryClass): the entry sprite has nothing to do when the
 * script reaches it, so it just returns. */
void IntroMenuEntry_CallCallbackNoOp(void);

/* Per-frame step of one intro-menu entry: count one more update of the entry's
 * age and advance its slide timer by its slide speed. */
void IntroMenu_AdvanceEntryTimers(MenuEntry011 *entry);

/* Per-frame update of one intro-menu entry: draw its label's highlight if it has
 * one, advance its slide from its from-point to its to-point, and delete the entry
 * once it has lived INTRO_MENU_ENTRY_LIFETIME updates. */
void UpdateIntroMenuEntry(MenuEntry011 *entry);

/* Initialise the intro-menu object before it starts walking the menu script:
   install its vtable, clear the flags, timers, entry sprites and shown label,
   point the cursor at the first gIntroMenuTable step and load its UI graphics. */
IntroMenu011 *InitIntroMenu(IntroMenu011 *menu);

/* Intro-menu vtable destroy entry: reset the object's vtable, delete its three
 * entry sprites and release UI graphics bank 10, without freeing the object. */
void *IntroMenu_Destroy(IntroMenu011 *menu);

/* Intro-menu vtable destroy-and-free entry: reset the object's vtable, delete its
 * three entry sprites, release UI graphics bank 10 and free the object. */
void *IntroMenu_DestroyAndFree(IntroMenu011 *menu);

/* Intro-menu script step: show the label of the current gIntroMenuTable step. */
void IntroMenu_ShowStepLabel(IntroMenu011 *menu);

/* Draw the intro-menu entry's localized label centred on the main screen:
 * measure the label's width and draw its two tile rows (shadow and text). */
void DrawIntroMenuLabel(void *entry);

#pragma opt_common_subs off
void func_ov011_0222588c(void *a);
#pragma opt_common_subs reset
/* Return the kind word of the intro menu's current entry record (a MenuRecord011
   at +0x4C), without advancing the record pointer. */
s32 IntroMenu_PeekEntryKind(void *menu);

/* Double the slide speed of every intro menu entry under the touch point. */
void IntroMenu_AccelerateTouchedEntry(void *menuObject, s32 touchX, s32 touchY);

