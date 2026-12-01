/* Split from main_0203514C.c; original range 0x02035244–0x0203538C. */
#include "common.h"
#include "wfc.h"

#pragma scheduling on
void Wfc_ReleaseNetwork(void);
/* Abort the network check: stop the HTTP client and the NAS login, join the
 * check's worker thread when one was started, and record the abort result. */
void Wfc_AbortNetworkSession(void) {
    M2C_UNK OS_JoinThread(void *);
    M2C_UNK NasAbort(void);
    M2C_UNK HttpClientAbort(void);
    extern void *gWfcNet;
    if (gWfcNet == NULL) return;
    if (M2C_FIELD(&gWfcNet, s32 *, WFC_NET_HTTP_CLIENT) != 0) {
        HttpClientAbort();
    }
    NasAbort();
    if (M2C_FIELD(gWfcNet, s32 *, WFC_NET_CHECK_TASK_ID) != 0) {
        OS_JoinThread(gWfcNet + WFC_NET_CHECK_TASK);
    }
    M2C_FIELD(gWfcNet, s32 *, WFC_NET_CHECK_RESULT) = WFC_NET_CHECK_ABORTED;
}

/* Read the network check's step state under WFC_NET_CHECK_MUTEX (the counterpart of
 * Wfc_SetNetCheckState). */
s32 Wfc_GetNetCheckState(void) {
    M2C_UNK LockMutex(void *);
    M2C_UNK UnlockMutex(void *);
    extern void *gWfcNet;
    s32 state;

    LockMutex(gWfcNet + WFC_NET_CHECK_MUTEX);
    state = M2C_FIELD(gWfcNet, s32 *, WFC_NET_CHECK_STATE);
    UnlockMutex(gWfcNet + WFC_NET_CHECK_MUTEX);
    return state;
}

/* The result code the WFC network check last published (negative on failure). */
s32 Wfc_GetNetResultCode(void) {
    extern void *gWfcNet;
    return M2C_FIELD(gWfcNet, s32 *, WFC_NET_CHECK_RESULT);
}

/* Create and wake the HTTP network-check worker unless its existing thread is still running. */
void Wfc_StartNetCheckTask(void) {
    M2C_UNK TaskCreate(void *, void (*)(void), void *, void *, s32, s32);
    s32 TaskIsFinished(void *);
    M2C_UNK TaskWake(void *);
    void Wfc_NetCheckTask(void);
    extern void *gWfcNet;

    if (M2C_FIELD(gWfcNet, s32 *, WFC_NET_CHECK_TASK_ID) != 0 && TaskIsFinished(gWfcNet + WFC_NET_CHECK_TASK) == 0) {
        return;
    }
    TaskCreate(gWfcNet + WFC_NET_CHECK_TASK, Wfc_NetCheckTask, gWfcNet, gWfcNet + WFC_NET_CHECK_STACK,
               WFC_NET_CHECK_STACK_SIZE, WFC_NET_CHECK_TASK_PRIORITY);
    TaskWake(gWfcNet + WFC_NET_CHECK_TASK);
}

