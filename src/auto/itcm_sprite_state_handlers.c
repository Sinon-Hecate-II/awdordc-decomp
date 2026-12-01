/* Animation opcode dispatch table, stored in ITCM .text in the original. */
typedef int (*SpriteStateHandler)();
extern int SpriteState_DeleteSelf();
extern int SpriteState_Stop();
extern int SpriteState_NoOp();
extern int SpriteState_SkipEntry();
extern int SpriteState_SetDeleteCallback();
extern int SpriteState_SetDrawCallback();
extern int SpriteState_CallCallback();
extern int SpriteState_CallCallbackWithParam();
extern int SpriteState_WaitForFalseCallback();
extern int SpriteState_WaitForCallbackWithParam();
extern int SpriteState_WaitForTrueCallback();
extern int SpriteState_WaitForTrueCallbackWithParam();
extern int SpriteState_SetUpdateCallback();
extern int SpriteState_WaitForObjectClassRemoved();
extern int SpriteState_CreateChildOfClass();
extern int SpriteState_CreateChildSprite();
extern int SpriteState_CreateSpriteOfClass();
extern int SpriteState_DeleteObjectsOfClass();
extern int SpriteState_ResumeObjectsOfClass();
extern int SpriteState_SkipEntry2();
extern int SpriteState_GotoLabel();
extern int SpriteState_GotoIfPredicate();
extern int SpriteState_GotoIfNotPredicate();
extern int SpriteState_SetClass();
extern int SpriteState_StartWaitForTimeout();
extern int SpriteState_StartWaitForInputOrTimeout();
extern int SpriteState_SetZ();
extern int SpriteState_DeleteSelfIfDuplicateAlt();
extern int SpriteState_DeleteSelfIfDuplicate();
extern int SpriteState_DeleteOtherIfDuplicate();
extern int SpriteState_StartSplitTransition();
extern int SpriteState_StartSplitFade();
extern int SpriteState_CreateDarkTransition();
extern int SpriteState_StartMainScreenFade();
extern int SpriteState_CreateBrightTransition();
extern int SpriteState_StartSubScreenFade();
extern int SpriteState_PlayMusicTrack();
extern int SpriteState_PlaySoundEffect();
extern int SpriteState_PlaySlotSound();
extern int SpriteState_StopSlotSound();
extern int SpriteState_FadeOutMusicOverFrames();
extern int SpriteState_LoadOrUnloadUiGraphicsBank();
extern int SpriteState_ShowMessage();
extern int SpriteState_LoadOrUnloadResource();
extern int SpriteState_ShowTextPanel();
extern int SpriteState_CreateHiddenTextPanel();
extern int SpriteState_ShowTextPanelMode2();
extern int SpriteState_ShowTextPanelMode1();
extern int SpriteState_ShowTextPanelMode3();
extern int SpriteState_CloseTextLayerWindow();
extern int SpriteState_WaitForTextLayerAnimation();

#pragma define_section TEXT_DATA ".text" abs32 RWX
#pragma section TEXT_DATA begin
SpriteStateHandler g3DSpriteStateHandlers[53] = {
    SpriteState_DeleteSelf, /* 0 */
    SpriteState_DeleteSelf, /* 1 */
    SpriteState_Stop, /* 2 */
    SpriteState_NoOp, /* 3 */
    SpriteState_SkipEntry, /* 4 */
    SpriteState_SetDeleteCallback, /* 5 */
    SpriteState_SetDrawCallback, /* 6 */
    SpriteState_CallCallback, /* 7 */
    SpriteState_CallCallbackWithParam, /* 8 */
    SpriteState_WaitForFalseCallback, /* 9 */
    SpriteState_WaitForCallbackWithParam, /* 10 */
    SpriteState_WaitForTrueCallback, /* 11 */
    SpriteState_WaitForTrueCallbackWithParam, /* 12 */
    SpriteState_SetUpdateCallback, /* 13 */
    SpriteState_WaitForObjectClassRemoved, /* 14 */
    SpriteState_CreateChildOfClass, /* 15 */
    SpriteState_CreateChildSprite, /* 16 */
    SpriteState_CreateSpriteOfClass, /* 17 */
    SpriteState_DeleteObjectsOfClass, /* 18 */
    SpriteState_ResumeObjectsOfClass, /* 19 */
    SpriteState_SkipEntry2, /* 20 */
    SpriteState_GotoLabel, /* 21 */
    SpriteState_GotoIfPredicate, /* 22 */
    SpriteState_GotoIfNotPredicate, /* 23 */
    SpriteState_SetClass, /* 24 */
    SpriteState_StartWaitForTimeout, /* 25 */
    SpriteState_StartWaitForInputOrTimeout, /* 26 */
    SpriteState_SetZ, /* 27 */
    SpriteState_DeleteSelfIfDuplicateAlt, /* 28 */
    SpriteState_DeleteSelfIfDuplicate, /* 29 */
    SpriteState_DeleteOtherIfDuplicate, /* 30 */
    SpriteState_SkipEntry2, /* 31 */
    SpriteState_StartSplitTransition, /* 32 */
    SpriteState_StartSplitFade, /* 33 */
    SpriteState_CreateDarkTransition, /* 34 */
    SpriteState_StartMainScreenFade, /* 35 */
    SpriteState_CreateBrightTransition, /* 36 */
    SpriteState_StartSubScreenFade, /* 37 */
    SpriteState_PlayMusicTrack, /* 38 */
    SpriteState_PlaySoundEffect, /* 39 */
    SpriteState_PlaySlotSound, /* 40 */
    SpriteState_StopSlotSound, /* 41 */
    SpriteState_FadeOutMusicOverFrames, /* 42 */
    SpriteState_LoadOrUnloadUiGraphicsBank, /* 43 */
    SpriteState_ShowMessage, /* 44 */
    SpriteState_LoadOrUnloadResource, /* 45 */
    SpriteState_ShowTextPanel, /* 46 */
    SpriteState_CreateHiddenTextPanel, /* 47 */
    SpriteState_ShowTextPanelMode2, /* 48 */
    SpriteState_ShowTextPanelMode1, /* 49 */
    SpriteState_ShowTextPanelMode3, /* 50 */
    SpriteState_CloseTextLayerWindow, /* 51 */
    SpriteState_WaitForTextLayerAnimation, /* 52 */
};
#pragma section TEXT_DATA end
