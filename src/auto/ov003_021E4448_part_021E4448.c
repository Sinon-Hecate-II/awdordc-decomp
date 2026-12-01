/* Split from ov003_021E4448.c; original range 0x021E4448–0x021E450C. */
#include "common.h"
#include "battle_map.h"
#include "ov003_scene.h"

void func_ov003_021e4448(void *arg0){
M2C_UNK LoadSavedMapPickLists(void *);M2C_UNK SetOv003SceneState(M2C_UNK);M2C_UNK CountMapPicks(M2C_UNK,M2C_UNK *);M2C_UNK CreateMapTransferPanel(M2C_UNK,M2C_UNK,M2C_UNK);s32 LoadMapRecord(s32,s32);
extern M2C_UNK gMapPickSelectionIfaceVTable;
struct {void *data;u16 buf0[5];u16 buf1[5];}local;
u32 count;u8 i; void *block;void *base;u16 val;u8 zero;
local.data=&gMapPickSelectionIfaceVTable;
for(i=0;i<5;i++){local.buf1[i]=65535;local.buf0[i]=local.buf1[i];}
LoadSavedMapPickLists(&local);SetOv003SceneState(1);
i=0;zero=i;block=&local;
do{
count=CountMapPicks((M2C_UNK)block,local.buf0);
base=M2C_FIELD(arg0,void **,0x68);
if((u32)i>=count)M2C_FIELD((s32)base+i*0x6f8,u8 *,0x27)=zero;
else{
val=M2C_FIELD(block+i*2,u16 *,4);
LoadMapRecord(val,(s32)base+i*0x6f8);
}
i++;
}while(i<5);
CreateMapTransferPanel(arg0,M2C_FIELD(arg0,void **,0x68),M2C_FIELD(arg0,void **,0x6c));
}

/* Non-deleting destructor of the scene view's map-pick selection interface
 * (slot 0 of gMapPickSelectionIfaceVTable): the interface owns nothing, so this
 * is intentionally empty; its deleting twin frees the object. */
void MapPickSelectionIface_Destroy(void);

/* Drops downloaded map records that are identical to a campaign map: marks the
 * matching record empty, removes its id from the downloaded-map selection, and
 * packs the remaining records down. */
void RemoveDownloadedCampaignMaps(void *view);

/* Class-script action of the ov003 scene view: forward to the scene object's
 * virtual init method at vtable offset 0xC. */
void Ov003_SceneView_CallInit(void **scene);

/* Class-script action: redraw the scene view's unit-preview panel (tail-call thunk). */
void Ov003_RedrawSceneUnitPreview(void);

/* Class-script action of the ov003 scene view: forward to the scene object's
 * virtual show/enter method at vtable offset 0x14. */
void Ov003_SceneView_CallShow(void **scene);

/* Intro handler of the ov003 scene view (its +0x14 interface method): arms the
 * two slide tweens (the top from off-screen 0x100, the bottom from -0x20), shows
 * the view's sprites and marks the view visible. */
void Ov003_ShowSceneView(void *scene);

/* Class-script action of the ov003 map-transfer scene view: run the
 * map-select/confirm screen's per-frame handler on the carried scene object. */
void Ov003_SceneView_CallMapTransferConfirm(void);

/* Class-script action of the ov003 scene view: forward to the scene object's
 * virtual hide method at vtable offset 0x18. */
void Ov003_SceneView_CallHide(void **scene);

/* Starts the map-transfer panel's slide-out and hides its sprites when the panel is marked unavailable. */
u32 SlideOutMapTransferPanelWhenEmpty(void *panel);

/* Class-script action of the ov003 scene view: forward to the scene object's
 * virtual resume method at vtable offset 0x10, which restarts the view's sprite
 * animation after it was paused. */
void Ov003_SceneView_CallResume(void **scene);

/* Whether the scene view's top intro tween is still running (its frame counter
 * has not reached its duration); the iface method the state machine polls. */
u8 Ov003_IsSceneViewTweenRunning(void *view);

/* Class-script action of the ov003 map-transfer scene view: build the view by
 * forwarding the carried scene object to its init handler. */
void Ov003_SceneView_CallMapTransferBuild(void);

/* Class-script action: drop downloaded maps that duplicate campaign maps (tail-call thunk). */
void Ov003_RemoveDownloadedCampaignMapsAction(void);

/* Recompute the scene view's map-transfer-unavailable flag: mark the transfer
 * unavailable when neither side has a map picked and the matching five-record map
 * list is empty, then return the flag. */
u32 Ov003_UpdateMapTransferAvailability(void *view);

/* Class-script action of the ov003 scene view: mark the scene ready. */
void Ov003_SceneView_CallSetSceneReady(void);

/* Reset the map-select state after leaving the screen: keep map confirmation
 * enabled, put the scene phase back to map select (2) and clear the view's
 * state byte. */
void Ov003_ResetMapSelectState(void *view);

/* Create the ov003 scene view (class gOv003SceneViewClass): make the scene
 * object, install its vtables, then build its two intro slide tweens, the
 * 11-glyph label group, the two number labels, the map-pick selection child and
 * the two five-map record lists it switches between. */
void CreateOv003SceneView(void *owner);

/* Base (non-deleting) destructor of the ov003 battle-scene view: restores the
 * base vtables and releases the sub-objects, sprite handles and map-record
 * buffers it owns, then returns the object still allocated.  Its vtable
 * neighbour DestroyOv003SceneView frees the object as well. */
void *Ov003SceneView_Destructor(void *obj);

/* Deleting destructor of the scene view's map-pick selection child
 * (MapPickSelection, slot 1 of gMapPickSelectionVTable): free it and return it. */
s32 MapPickSelection_Delete(s32 selection);

/* Deleting destructor of a scene-view label group: restore the group's vtable,
 * delete its eleven glyph sprites, then free the group itself. */
SceneViewLabelGroup *DestroySceneViewLabelGroup(SceneViewLabelGroup *group);

/* Destructor of the ov003 battle-scene object: resets its two vtables, releases
 * the text sprites, child objects, sprite arrays and map-record buffers it owns,
 * then frees the object itself. */
void *DestroyOv003SceneView(void *obj);

/* Destructor core of the scene-view label group: reset its vtable to the base
 * one and delete each of its eleven glyph sprites (the deleting destructor then
 * frees the group itself). */
SceneViewLabelGroup *ReleaseSceneViewLabelGroup(SceneViewLabelGroup *group);

/* Non-deleting destructor of the scene view's map-pick selection child (slot 0 of
 * gMapPickSelectionVTable): its class has nothing to tear down.
 * MapPickSelection_Delete is its deleting twin. */
void MapPickSelection_Destroy(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_ov003_021e5034(s32 object);

void func_ov003_021e5048(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_ov003_021e504c(s32 object);

#pragma peephole off
#pragma interworking off
void func_ov003_021e5060(s32 arg0);
#pragma interworking reset
#pragma peephole reset
/* Whether the rectangle at (x, y) with the given width and height overlaps the
 * 256x192 screen at all (a rectangle entirely off any side does not). */
s32 Ov003_IsRectOnScreen(s32 x, s32 y, s32 width, s32 height);

