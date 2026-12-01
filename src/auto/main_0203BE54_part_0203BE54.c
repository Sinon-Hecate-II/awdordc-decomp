/* Split from main_0203BE54.c; original range 0x0203BE54–0x0203C0B0. */
#include "common.h"
#include "qr2.h"

#pragma push
#pragma scheduling off
s8 func_0203be54(s8 arg0, s32 arg1, s32 arg2) {
    s32 HeapAlloc(M2C_UNK, s32);
    M2C_UNK HeapFree(M2C_UNK);
    M2C_UNK ReportConnectionError(M2C_UNK, s32);
    s8 FindFreeSessionPlayerKey(void);
    M2C_UNK StringLength(s32);
    M2C_UNK StringCopy(M2C_UNK, s32);
    s32 StringCompare(void);
    M2C_UNK Qr2_SetKeyName(s8, s32);
    extern u8 gSessionPlayers[];
    extern u8 gSessionPlayerIsString[];
    extern u8 data_0213d3be[];
    extern u8 data_0213d3c0[];
    extern u8 gSessionPlayerValue[];
    s32 var_r6 = arg1;
    s32 var_r5 = arg2;
    s8 var_r7 = arg0;
    s32 temp_r4;
    s32 temp_r0;

    if (var_r6 == 0 || var_r5 == 0) {
        return 0;
    }
    if ((u32) var_r7 >= 0x64U && gSessionPlayers[(var_r7 - 0x64) * 0xC] != 0) {
        s32 off = (var_r7 - 0x64) * 0xC;
        if (*((volatile s32 *)(data_0213d3c0 + off)) != 0 && StringCompare() != 0) {
            return 0;
        }
    } else {
        var_r7 = FindFreeSessionPlayerKey();
        if ((u32) var_r7 == 0) {
            return 0;
        }
    }
    temp_r4 = (var_r7 - 0x64) * 0xC;
    gSessionPlayers[temp_r4] = var_r7;
    gSessionPlayerIsString[temp_r4] = 0;
    *((u16 *)(data_0213d3be + temp_r4)) = 0;
    if (*((volatile s32 *)(data_0213d3c0 + temp_r4)) != 0) {
        HeapFree(4);
    }
    temp_r0 = HeapAlloc(4, StringLength(var_r6) + 1);
    *((volatile s32 *)(data_0213d3c0 + temp_r4)) = temp_r0;
    if (temp_r0 == 0) {
        ReportConnectionError(9, 0xFFFEC77F);
        return 0;
    }
    StringCopy(temp_r0, var_r6);
    *((volatile s32 *)(gSessionPlayerValue + temp_r4)) = var_r5;
    Qr2_SetKeyName(var_r7, *((volatile s32 *)(data_0213d3c0 + temp_r4)));
    return var_r7;
}
#pragma push
#pragma scheduling off
s8 func_0203bf80(s8 arg0, s32 arg1, s32 arg2) {
    s32 HeapAlloc(M2C_UNK, s32);
    M2C_UNK HeapFree(M2C_UNK);
    M2C_UNK ReportConnectionError(M2C_UNK, s32);
    s8 FindFreeSessionPlayerKey(void);
    M2C_UNK StringLength(s32);
    M2C_UNK StringCopy(M2C_UNK, s32);
    s32 StringCompare(void);
    M2C_UNK Qr2_SetKeyName(s8, s32);
    extern u8 gSessionPlayers[];
    extern u8 gSessionPlayerIsString[];
    extern u8 data_0213d3be[];
    extern u8 data_0213d3c0[];
    extern u8 gSessionPlayerValue[];
    s32 var_r6 = arg1;
    s32 var_r5 = arg2;
    s8 var_r7 = arg0;
    s32 temp_r4;
    s32 temp_r0;
    s32 oldName;

    if (var_r6 == 0 || var_r5 == 0) {
        return 0;
    }
    if ((u32) var_r7 >= 0x64U && gSessionPlayers[(var_r7 - 0x64) * 0xC] != 0) {
        s32 off = (var_r7 - 0x64) * 0xC;
        if (*((volatile s32 *)(data_0213d3c0 + off)) != 0 && ((s32 (*)(s32, s32))StringCompare)(*((volatile s32 *)(data_0213d3c0 + off)), var_r6) != 0) {
            return 0;
        }
    } else {
        var_r7 = FindFreeSessionPlayerKey();
        if ((u32) var_r7 == 0) {
            return 0;
        }
    }
    temp_r4 = (var_r7 - 0x64) * 0xC;
    ((volatile u8 *)gSessionPlayers)[temp_r4] = var_r7;
    ((volatile u8 *)gSessionPlayerIsString)[temp_r4] = 1;
    *((volatile u16 *)(data_0213d3be + temp_r4)) = 0;
    oldName = *((volatile s32 *)(data_0213d3c0 + temp_r4));
    if (oldName != 0) {
        ((M2C_UNK (*)(M2C_UNK, s32))HeapFree)(4, oldName);
    }
    temp_r0 = HeapAlloc(4, StringLength(var_r6) + 1);
    *((volatile s32 *)(data_0213d3c0 + temp_r4)) = temp_r0;
    if (temp_r0 == 0) {
        ReportConnectionError(9, 0xFFFEC77F);
        return 0;
    }
    StringCopy(temp_r0, var_r6);
    *((volatile s32 *)(gSessionPlayerValue + temp_r4)) = var_r5;
    Qr2_SetKeyName(var_r7, *((volatile s32 *)(data_0213d3c0 + temp_r4)));
    return var_r7;
}
#pragma pop
/* Read the integer value of `key` from the server at `index` in the current
 * connection's browsed server list, falling back to `defaultValue` when there is
 * no connection, the network is in error, or no server has that index. */
s32 GetBrowsedServerValue(s32 index, void *key, s32 defaultValue);

/* Initialises the network connection object and makes it the active one: stores
   the socket, session and session data pointers plus the game name, password,
   user data and timeout, clears its state/counters/buffers, frees the cached
   session player buffers and resets the match manager flags. */
void InitConnection(s32 connection,s32 socket,s32 session,s32 sessionData,s32 gameName,s32 gamePassword,s32 userData,s32 timeout);

s32 StartQr2Reporting(s32 arg0);

/* Start hosting a Wi-Fi match: reserve the matchmaking-message buffer in the
 * connection manager, copy the player list into it, store the match type and the
 * event/result callbacks, create the peer connection and announce the match. */
void StartHostMatch(s32 matchType,s32 playerList,s32 eventCallback,s32 eventData,s32 resultCallback,s32 resultData);

#pragma push
#pragma scheduling off
/* Begin joining an online match: store the connection mode and player list, create the
   peer connection, register the match keys (player id/format/version) and connect. */
void StartJoinMatch(s32 playerList, s32 listLength, u8 matchType, s32 flag, s32 eventCallback, s32 eventData, s32 resultCallback, s32 resultData);
#pragma pop
/* Starts hosting a match in connection mode 2: stores the callbacks run when a
 * peer joins, makes our own player slot present, publishes the match status and
 * starts QR2 reporting when the connection has no QR2 record yet. */
void StartServingMatch(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 peerCallback, s32 peerCallbackData);

/* Join the match hosted by playerId: set up connection mode 3, store the player
   and the result callback, create the QR2 server/browser, publish the
   matchmaking status and send the join request. */
void StartMatchWithPlayer(s32 playerId,M2C_UNK eventCallback,M2C_UNK eventData,s32 resultCallback,s32 resultData);

/* Pump one frame of the QR2 record (keep-alive, timeouts, incoming queries) and,
 * once the connection has moved into a state that changes what the master should
 * report about this match, ask QR2 to report the state change - unless a report
 * is already pending. */
void Qr2_ServiceConnection(void *qr2);

