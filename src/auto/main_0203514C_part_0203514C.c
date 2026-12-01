/* Split from main_0203514C.c; original range 0x0203514C–0x02035244. */
#include "common.h"
#include "wfc.h"

#pragma scheduling on
void Wfc_ReleaseNetwork(void){extern void *gWfcNet;extern M2C_UNK data_020fb800,data_020fb810,data_020fb82c,data_020fb84c;void (*cb)(void*,void*,s32); void *base=*(void *volatile *)&gWfcNet;void *condition=*(void *volatile *)((char *)&gWfcNet+20);cb=M2C_FIELD(base,void (**)(void*,void*,s32),0x110c);if(condition){HttpClientCleanup();cb(&data_020fb800,M2C_FIELD(&gWfcNet,void**,20),0);M2C_FIELD(&gWfcNet,void**,20)=0;}FreeNasConnection();if(!gWfcNet)return;if(M2C_FIELD(gWfcNet,void**,0x1114)){cb(&data_020fb810,M2C_FIELD(gWfcNet,void**,0x1114),0);M2C_FIELD(gWfcNet,void**,0x1114)=0;}if(M2C_FIELD(gWfcNet,void**,0x1118)){cb(&data_020fb82c,M2C_FIELD(gWfcNet,void**,0x1118),0);M2C_FIELD(gWfcNet,void**,0x1118)=0;}cb(&data_020fb84c,gWfcNet,0);gWfcNet=0;}
/* Abort the network check: stop the HTTP client and the NAS login, join the
 * check's worker thread when one was started, and record the abort result. */
void Wfc_AbortNetworkSession(void);

/* Read the network check's step state under WFC_NET_CHECK_MUTEX (the counterpart of
 * Wfc_SetNetCheckState). */
s32 Wfc_GetNetCheckState(void);

/* The result code the WFC network check last published (negative on failure). */
s32 Wfc_GetNetResultCode(void);

/* Create and wake the HTTP network-check worker unless its existing thread is still running. */
void Wfc_StartNetCheckTask(void);

