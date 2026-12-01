/* Split from ov001_02175600.c; original range 0x02175600–0x021756C0. */
#include "common.h"
#include "ov001_wh.h"
typedef Ov001DeviceNameRecord MenuRecord;
extern struct { u8 state; u8 pad[3]; void *ptr; } gOv001WirelessSetup;

typedef struct { s32 x; u32 y; } Position;

void Ov001_KeypadCloseDone(int arg0) {
extern void *gOv001Keypad;
int i; unsigned int *ptr;
Ov001_PostTaskMessage(0,arg0);
for(i=0;i<4;i++){ptr=(unsigned int *)gOv001Keypad;Ov001_DestroySprite(((void **)ptr)[i+0x12]);ptr=(unsigned int *)gOv001Keypad;Ov001_ReleaseTextPanel(((void **)ptr)[i]);}
for(i=0;i<2;i++){ptr=(unsigned int *)gOv001Keypad;Ov001_DestroySprite(((void **)ptr)[i+0x10]);}
for(i=0;i<2;i++){ptr=(unsigned int *)gOv001Keypad;Ov001_ReleaseSprite(((void **)ptr)[i+0xe]);}
for(i=0;i<10;i++){ptr=(unsigned int *)gOv001Keypad;Ov001_ReleaseSprite(((void **)ptr)[i+4]);}
Ov001_FreeAlloc((void *)0x02193D20);
}

/* Prepare the default wireless setup request and start its worker. */
void Ov001_InitWirelessSetup(void);

