/* Split from main_02093D9C.c; original range 0x020949F8–0x02094D8C. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"

void *Get3DSpriteManager(void);

/* Map-script command that restores the battle map view and/or the sub-screen UI,
 * depending on which 3D sprite engine the scene is drawn into: the main engine
 * gets the map view back, the sub engine its UI, and both get both.  Target
 * DS3D_TARGET_ACTIVE means whichever engine the current one is. */
s32 ScriptCmd_RestoreMapView(void *script);

/* Map-script command: queue a pulsating target-area rectangle (MAPORDER_EFFECT_AREA)
 * on the command's tile (s16 at +0x08, x in the low byte) with its size (s16 at
 * +0x0A, width in the low byte) and value (+0x0C), then advance the script. */
s32 ScriptCmd_AddEffectArea(void *script);

/* Map-script command: drop the pulsating target-area rectangle
 * (MAPORDER_EFFECT_AREA) from the command's tile (s16 at +0x08, x in the low
 * byte), then advance the script. */
s32 ScriptCmd_RemoveEffectArea(void *script);

/* Map-script command: place a map cursor on the command's tile - the s16 at +0x08
 * packs x and y and the word at +0x0C is the cursor kind.  Cursor kind 6 also
 * starts its repeating sound (0x10025, every 0x16 frames).  Advances the script. */
s32 ScriptCmd_PlaceMapCursor(void *script);

/* Map-script command: take the map cursor back off the command's tile (s16 at
 * +0x08, x in the low byte), dropping its MAPORDER_CURSOR order if one is there,
 * and stop the looping cursor sound.  Advances the script. */
s32 ScriptCmd_RemoveMapCursor(void *script);

/* Map-script command: stop every looping sound effect, then advance to the next command. */
s32 MapScriptStopLoopingSoundEffects(void *state);

/* Map-script command: queue a 3x3 area attack centred on the tile given by the
 * command's two s16 operands (x, y) for the player in its s32 operand, then
 * advance the script. */
s32 ScriptCmd_AddAreaAttack(void *script);

/* Map-script command: queue a point-attack area (MAPORDER_ATTACK_POINT) on the
 * command's tile (s16 at +0x08, x in the low byte) with its size (s16 at +0x0A,
 * width in the low byte) and value (+0x0C); the word at +0x04 picks the
 * player-facing variant.  Then advance the script. */
s32 ScriptCmd_AddPointAttackArea(void *script);

/* Map-script command: queue a line-attack area on the command's tile (s16 at
 * +0x08, x in the low byte) with its size (s16 at +0x0A, width in the low byte)
 * and value (+0x0C); the word at +0x04 picks the player-facing variant.  Then
 * advance the script. */
s32 ScriptCmd_AddLineAttackArea(void *script);

/* Map-script command: add the amount at MAP_SCRIPT_OPERAND2 to the funds of the
 * player named by MAP_SCRIPT_OPERAND0, then advance to the next command. */
s32 MapScriptAddFunds(void *state);

/* Map-script command: show the localized text the command names at
 * MAP_SCRIPT_OPERAND2 in the telop (caption) window, then advance the script. */
s32 ScriptCmd_ShowTelopText(void *script);

/* Map-script command: delete the caption (telop) window, advance to the next
 * command, and keep the script running. */
s32 MapScriptDeleteTelopWindow(void *state);

/* Map-script command: show the UI message whose text id is at +0x0C of the
 * command, in the message-box style at +0x08 (0..2), unless a message box is
 * already active; then advance the script. */
s32 ScriptCmd_ShowMessage(void *script);

/* Map-script command: forbid building the unit kind named by the command's +0x0C
 * operand by setting that kind's MAPCONFIG_UNBUILDABLE_KINDS bit, then advance
 * the script. */
s32 ScriptCmd_AddUnbuildableKind(void *script);

/* Map-script command: allow building the unit kind named by the command's +0x0C
 * again by clearing that kind's MAPCONFIG_UNBUILDABLE_KINDS bit, then advance the
 * script. */
s32 ScriptCmd_RemoveUnbuildableKind(void *script);

s32 func_02094214(void *arg0);

/* Map-script command: while a message box is up, seek forward command by command
 * to the next message command (MAP_SCRIPT_OP_MESSAGE) or to the end of the script
 * (MAP_SCRIPT_OP_END); with no message box up, just advance one command. */
s32 ScriptCmd_SkipToNextMessage(void *script);

/* Map-script opcode: no-op command (a second opcode slot with the same body as
 * MapScriptNoOp), just advance to the next command and keep running. */
s32 MapScriptNoOp2(void *state);

/* Map-script command: close the message box when one is up, then advance the
 * script and keep running. */
s32 ScriptCmd_CloseMessageBox(void *script);

/* Map-script command: while no message box is showing, clear the box's state
 * (which also cancels its idle/closing animation), then advance the script and
 * keep running. */
s32 ScriptCmd_CancelMessageBoxClose(void *script);

/* Map-script command: mark the message box suppressed (MESSAGE_BOX_STATE_SUPPRESSED,
 * the text could not be shown), then advance the script and keep running. */
s32 ScriptCmd_SuppressMessageBox(void *script);

/* Point the menu cursor at message panel `panel` in the 3D sprite manager
 * (negative clears it); GetMenuCursor reads the same byte. */
void SetMenuCursor(s8 panel);

/* Choose the screen (DS3D_TARGET_*) the 3D sprite system creates its sprites on. */
void Set3DSpriteTargetMode(s8 target);

/* Draw the 3D sprites on the sub engine (DS3D_TARGET_SUB). */
void Set3DSpriteTargetSub(void);

/* Store the 3D sprite manager's byte at DS3D_MANAGER_UNK_48 (reset to 0 when the
 * dialog UI is reset); what the byte selects is not known yet. */
void SetManagerUnk48(s8 value);

/* Remember the screen mode the other screen shows for 3D sprite engine `engine`
 * in the manager's per-engine DS3D_MANAGER_OTHER_SCREEN_MODE bytes. */
void StoreOtherScreenMode(s32 engine, s8 mode);

/* Pick the palette style (FACE_PALETTE_*) applied to the CO face sprites. */
void SetFacePaletteStyle(s8 style);

/* Resets both 3D sprite engines (main and sub) and, for each, points the three
 * layer records at its tile memory and reinitialises the three layers. */
void Reset3DSpriteEngines(void);

void EnableTouchInput(void);
/* Resets the message/dialog overlay, e.g. when a message box or the map setup is
 * finished: clears every dialog sequence (gDialogSequences), empties the 3D sprite
 * manager's pending-message queue, resets the three scene panels and the menu
 * cursor, and reinitialises the 3D sprite engines. */
void ResetDialogUI(void);

/* Whether one of the game's dialog sequences (gDialogSequences) is running. */
s32 IsDialogActive(void);

/* Whether a dialog sequence running `sequence` occupies one of the dialog slots. */
u8 IsDialogSequenceActive(void *sequence);

/* Find the gDialogSequences slot whose script is `script` (0 finds a free slot),
 * or -1 when no slot matches. */
s32 FindDialogSequence(s32 script);

/* Raise the 3D sprite manager's dialog-suspend count: while it is nonzero the
 * message overlay stays suspended for the dialogs in flight. */
void SuspendDialogs(void);

/* Let the message overlay resume: drop the count of dialogs that suspended it. */
void ResumeDialogs(void);

/* Return the number of dialog sequences currently suspending the message overlay. */
u8 GetDialogSuspendCount(void);

/* Turn stylus input off: the map/touch handlers ignore the stylus until
 * EnableTouchInput clears the manager's flag again. */
void DisableTouchInput(void);

/* Turn stylus input back on after DisableTouchInput. */
void EnableTouchInput(void);

/* Return whether stylus input is currently disabled. */
u8 IsTouchInputDisabled(void);

/* End a dialog sequence: free its gDialogSequences slot and, once no other
 * dialog sequence is running, re-enable touch input, clear the message box, start
 * the next queued dialog, and drop this sequence's hold on the map view. */
void EndDialogSequence(DialogSequence *sequence);

/* Queue a dialog script: run it at once when no dialog sequence is active,
 * otherwise store it in the 3D sprite manager's first free pending-dialog slot. */
void QueueDialogSequence(s32 script);

/* Starts the script at the head of the 3D sprite manager's pending-dialog queue,
 * then shifts the rest of the queue down and clears its last slot. */
void StartNextQueuedDialog(void);

#pragma optimization_level 2
void *StartDialogSequence(s32 arg0);
#pragma optimization_level reset
void StepDialogSequence(void *arg0);
#pragma scheduling on
/* Per-frame update of the active dialog scripts: skipped while another dialog
 * update is suspended, the map view is scrolling or a UI mode change is running.
 * Each active sequence runs its wait callback and then steps its command script. */
void UpdateDialogSequences(void) {
    s32 IsMapViewScrolling();
    void StepDialogSequence(void *);
    s32 IsUiModeSwitchBusy();
    extern M2C_UNK gDialogSequences;
    DialogSequence *sequence;
    s32 i;

    if (IsDialogActive() == 0) {
        return;
    }
    if (GetDialogSuspendCount() != 0) {
        return;
    }
    if (IsMapViewScrolling() != 0) {
        return;
    }
    if (IsUiModeSwitchBusy() != 0) {
        return;
    }
    sequence = (DialogSequence *) &gDialogSequences;
    i = 0;
    do {
        if (sequence->script != 0) {
            if (sequence->wait != NULL) {
                sequence->wait(sequence);
            }
            StepDialogSequence(sequence);
        }
        i += 1;
        sequence += 1;
    } while (i < DIALOG_SEQUENCE_COUNT);
}

/* Bring scene panel `panelIndex` on screen, unless a message box is up: while one
 * is shown the panels belong to it. */
void ShowScenePanelUnlessMessageBox(s32 panelIndex) {
    s32 IsMessageBoxActive();
    s32 ShowScenePanel(s32);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    ShowScenePanel(panelIndex);
}

/* Close the scene panel `panelIndex`.  While a message box is up, close every
 * open panel instead, so the box is not left over panel contents. */
void CloseScenePanel(s32 panelIndex) {
    void *GetScenePanelState(s32);
    M2C_UNK HideScenePanel(s32);
    s32 index;

    if (IsMessageBoxActive() != 0) {
        index = 0;
        do {
            if (((ScenePanelState *) GetScenePanelState(index))->contentHeight != 0) {
                HideScenePanel(index);
            }
            index += 1;
        } while (index < SCENE_PANEL_CURRENT);
        return;
    }
    if (((ScenePanelState *) GetScenePanelState(panelIndex))->contentHeight == 0) {
        return;
    }
    HideScenePanel(panelIndex);
}

/* Set the face (identity and expression) shown by scene panel `panelIndex`,
 * unless a message box is up: while one is shown the panels belong to it. */
void SetScenePanelFaceUnlessMessageBox(s32 panelIndex, s32 faceId, s32 expression) {
    M2C_UNK SetScenePanelFace(M2C_UNK, M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetScenePanelFace(panelIndex, faceId, expression);
}

/* Scene-panel operation: give scene panel `panelIndex` the army (colour) `army`,
 * unless a message box is up: a dialog owns the panels, so the change is dropped.
 * Forwards to SetScenePanelArmy, a no-op stub in this build, so it changes nothing. */
void SetScenePanelArmyUnlessMessageBox(s32 panelIndex, s32 army) {
    M2C_UNK SetScenePanelArmy(s32, s32);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetScenePanelArmy(panelIndex, army);
}

/* Set scene panel `panelIndex` to `mode`, unless a message box is up: while one
 * is shown the panels belong to it. */
void SetScenePanelModeUnlessMessageBox(s32 panelIndex, s32 mode) {
    M2C_UNK SetScenePanelMode(M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetScenePanelMode(panelIndex, mode);
}

/* Hide or show the face of scene panel `panelIndex` according to `hidden`, unless
 * a message box is up: while one is shown the panels belong to it. */
void SetPanelFaceHiddenUnlessMessageBox(s32 panelIndex, s32 hidden) {
    M2C_UNK SetPanelFaceHidden(M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetPanelFaceHidden(panelIndex, hidden);
}

/* Clear the tile rows of scene panel `panelIndex`, unless a message box is up:
 * while one is shown the panels belong to it. */
void ClearScenePanelRowsUnlessMessageBox(s32 panelIndex) {
    void ClearScenePanelRows(s32);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    ClearScenePanelRows(panelIndex);
}

/* Show the face in slot `faceIndex` of the scene panel, unless a message box is
 * up: while one is shown the panels belong to it. */
void ShowPanelFaceUnlessMessageBox(s32 faceIndex) {
    void ShowPanelFace(s32);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    ShowPanelFace(faceIndex);
}

/* Hide the face in slot `faceIndex` of the scene panel, unless a message box is
 * up: while one is shown the panels belong to it. */
void HidePanelFaceUnlessMessageBox(s32 faceIndex) {
    void HidePanelFace(s32);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    HidePanelFace(faceIndex);
}

/* Dialog-script guard: while no message box is up, forward the script's four
 * operands to the scene-panel face operation ScenePanelFaceOpNoOp (a no-op stub in
 * this build, so this command does nothing). */
void CallScenePanelFaceOp(M2C_UNK faceIndex, M2C_UNK value1, M2C_UNK value2, M2C_UNK value3) {
    M2C_UNK ScenePanelFaceOpNoOp(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    ScenePanelFaceOpNoOp(faceIndex, value1, value2, value3);
}

/* Update one scene-panel face slot (portrait slot, face id, expression) through
 * SetScenePanelFaceSlot, unless a message box is up: a running dialog owns the
 * panels, so the face update is dropped. */
void SetScenePanelFaceSlotUnlessMessageBox(M2C_UNK faceSlot, M2C_UNK faceId, M2C_UNK expression) {
    M2C_UNK SetScenePanelFaceSlot(M2C_UNK, M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetScenePanelFaceSlot(faceSlot, faceId, expression);
}

/* Hide or show the face in slot `faceSlot` of the bottom scene panel according to
 * `hidden`, unless a message box is up: while one is shown the panels belong to it. */
void SetScenePanelFaceHiddenUnlessMessageBox(s32 faceSlot, s32 hidden) {
    M2C_UNK SetScenePanelFaceHidden(M2C_UNK, M2C_UNK);
    if (IsMessageBoxActive() != 0) {
        return;
    }
    SetScenePanelFaceHidden(faceSlot, hidden);
}

/* Builds a battle action entry for the given slot and submits it. */
void func_02094c90(s32 slot, s32 arg1) {
 extern s32 gCur3DSpriteEngine;
 s32 IsMessageBoxActive(); s32 HighlightScenePanel(); s32 GetMenuCursor(); s32 GetScenePanelTextLineX();
 void *GetScenePanelState(s32);
 s32 value; void *ptrA,*ptrB,*ptrC,*ptrD;
 if(IsMessageBoxActive()!=0)return;
 if(HighlightScenePanel(slot)!=1)return;
 HideMenuCursor(GetMenuCursor());
 if(GetMenuCursor()<0)return;
 if(GetMenuCursor()>=3)return;
 value=GetScenePanelTextLineX(3);
 ptrA=Get3DSpriteManager();ptrB=Get3DSpriteManager();ptrC=GetScenePanelState(3);ptrD=GetScenePanelState(3);
 SetTextObjectLine(arg1,(s16)value,1,M2C_FIELD(ptrA,u8*,0x4c),M2C_FIELD((u8*)gCur3DSpriteEngine+M2C_FIELD(ptrB,u8*,0x4c)*4,s32*,0xc),M2C_FIELD(ptrC,s32*,0),(u16)((M2C_FIELD(ptrD,u8*,6)&15)<<12),M2C_FIELD(GetScenePanelState(3),u16*,4));
}

