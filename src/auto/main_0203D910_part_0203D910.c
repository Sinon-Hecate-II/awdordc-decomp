/* Split from main_0203D910.c; original range 0x0203D910–0x0203DB94. */
#include "common.h"

#pragma push
#pragma opt_common_subs off
void func_0203d910(s32 a, s32 b)
{
    s32 GetConnection(void);
    M2C_UNK AdvancePeerConnection(M2C_UNK);
    s32 StringFormatN(void *, s32, void *, s32);
    s32 gt2AddressToString(s32, s32, s32);
    s32 func_0205adcc(s32, s32, s32, void *, s32, s32, s32, s32);
    void ReportGt2ConnectResult(void);
    void ReportConnectionError(s32, s32);
    s32 FindFreePlayerSlot(void);
    s32 *GetPlayerConnectionSlot(s32);
    u8 *GetPlayerPeer(s32);
    void gt2SetConnectionData(s32, void *);
    M2C_UNK ProcessConnectionStateAction(M2C_UNK);

    extern M2C_UNK data_020fc908;

    char buf[12];
    s32 x, y, z, w, t, i, j;
    s32 r;
    s32 slot;
    s32 *out;
    u8 *p;

    if (!GetConnection())
        return;

    if (M2C_FIELD(GetConnection(), s32 *, 0x1a0) != 7 &&
        M2C_FIELD(GetConnection(), s32 *, 0x1a0) != 12)
        return;

    if (b != 0) {
        if (b == 5)
            return;

        if (b == 6) {
            M2C_FIELD(GetConnection(), u8 *, 0xc)++;

            if (M2C_FIELD(GetConnection(), u8 *, 0xc) > 5) {
                M2C_FIELD(GetConnection(), u8 *, 0xc) = 0;

                x = GetConnection();

                AdvancePeerConnection(
                    M2C_FIELD(
                        x + M2C_FIELD(GetConnection(), u8 *, 0x14) * 4,
                        s32 *,
                        0xf4
                    )
                );
                return;
            }

            StringFormatN(
                buf,
                12,
                &data_020fc908,
                M2C_FIELD(GetConnection(), s32 *, 0x200)
            );

            x = GetConnection();
            y = GetConnection();
            z = GetConnection();
            w = GetConnection();
            t = GetConnection();

            /* Experimental scheduling change */
            i = (s32)M2C_FIELD(z, u8 *, 0x14);
            j = (s32)M2C_FIELD(t, u8 *, 0x14);

            r = gt2AddressToString(
                M2C_FIELD(y + i * 4, s32 *, 0x210),
                M2C_FIELD(w + j * 2, u16 *, 0x290),
                0
            );

            r = func_0205adcc(
                *M2C_FIELD(x, s32 **, 4),
                0,
                r,
                buf,
                -1,
                5000,
                M2C_FIELD(GetConnection(), s32 *, 8),
                0
            );

            if (r == 1) {
                ReportGt2ConnectResult();
                return;
            }

            if (r == 0)
                return;

            x = GetConnection();

            if (AdvancePeerConnection(
                    M2C_FIELD(
                        x + M2C_FIELD(GetConnection(), u8 *, 0x14) * 4,
                        s32 *,
                        0xf4
                    )
                ) == 0)
                return;

            return;
        }

        x = GetConnection();

        if (AdvancePeerConnection(
                M2C_FIELD(
                    x + (M2C_FIELD(GetConnection(), u8 *, 0xd) + 1) * 4,
                    s32 *,
                    0xf4
                )
            ) == 0)
            return;

    } else {
        slot = FindFreePlayerSlot();

        if (slot == -1) {
            ReportConnectionError(6, 0xfffeabc4);
            return;
        }

        out = GetPlayerConnectionSlot(slot);
        p = GetPlayerPeer(slot);

        *out = a;

        M2C_FIELD(GetConnection(), u8 *, 0xd)++;

        p[0] = slot;
        M2C_FIELD(p, u16 *, 2) = 0;
        M2C_FIELD(p, s32 *, 4) = 0;

        x = GetConnection();

        p[1] = M2C_FIELD(
            x + M2C_FIELD(GetConnection(), u8 *, 0xd),
            u8 *,
            0x2d0
        );

        gt2SetConnectionData(a, p);

        if (M2C_FIELD(GetConnection(), s32 *, 0x1a0) == 12) {
            ProcessConnectionStateAction(0);
            return;
        }

        ProcessConnectionStateAction(1);
        return;
    }
}
#pragma pop
/* Decode the command byte and slash-separated decimal arguments in a MAT message. */
void HandleConnectionTextCommand(s32 unusedConnection, s32 peerId, u8 *message);

/* Forget the connection command the session last handled: mark that none is
 * remembered and clear its retry count, so a later command starts its attempt
 * count from scratch. */
void ResetLastConnectionCommand(void);

/* Report a match-making error to the game's connection-event callback - with
 * whether this side was serving and whether the connect target is already
 * cleared, plus the target's player slot - and tear the session down. */
void ReportConnectionError(s32 errorCode, s32 errorDetail);

/* A client session has ended: forget the match's peer-slot count and capacity
 * and have QR2 re-report the connection state.  A hosting session keeps them. */
void ResetClientSession(void);

/* Receive handler for the connection handshake packets (types 2..4), the
 * counterpart of SendConnectionPacket.  Type 2 (join) records the peer's player
 * slot and answers with type 3; type 3 (ready) collects the peers' ready mask
 * and, once every connected player is ready, tells them type 4 and moves the
 * connection to its running state; type 4 (start) advances the joiner. */
void ReceiveConnectionPacket(u8 fromPlayer, s32 packetType, void *payload);

/* Handles deferred battle/action state transitions after the active phase check. */
s32 func_0203dee8(s32 command, s32 parameter);

/* Continue the connection session with playerId (the peer just finished
 * connecting, or was dropped): start the next handshake step with it.  Once the
 * session is tearing its peers down that work would be undone, so skip it. */
void ContinueConnectionSession(M2C_UNK playerId);

#pragma opt_strength_reduction off
/* Removes the connection peer whose id is `playerId`: finds its slot among the
 * first `slotCount` peer-id slots and shifts the rest of the session down over
 * it.  Returns 1 when the peer was found, 0 otherwise. */
s32 RemovePlayerFromConnection(s32 playerId,s32 slotCount);
#pragma opt_strength_reduction reset
/* Removes the peer at peer slot index `slotIndex` from the connection's per-peer tables
 * (player id + port, peer id, IPv4 address + port, and player slot): clears the
 * player's presence bit, shifts the later entries down, clears the last entry and
 * recomputes the active player count.  Returns the removed peer's connection id. */
s32 RemoveConnectionPeer(s32 slotIndex, s32 peerCount);

/* The number of peers in the current connection (0 when there is none). */
s32 GetConnectionPeerCount(void);

/* The highest active player slot (the count of present slots minus one), or 0
 * when there is no connection. */
s32 GetConnectionActivePlayerMax(void);

/* Store the number of present player slots (the set bits of CONN_SESSION_PLAYER_MASK,
 * minus one; 0 when there is none) as CONN_SESSION_ACTIVE_MAX. */
void UpdateConnectedPlayerCount(void);

/* Fill `slotList` with the connection's per-peer slot ids and return how many
 * entries the list has (the connected peer count plus the slot-0 entry); 0 when
 * there is no connection. */
s32 GetPeerSlotList(u8 **slotList);

/* Copies the slot ids of the session's present players (those whose bit is set in
 * CONN_SESSION_PLAYER_MASK) into gActivePlayerSlots, up to the first absent one,
 * and returns how many were written (0 when there is no connection); *slots is
 * left pointing at the buffer. */
s32 GetActivePlayerSlots(u8 **slots);

/* Report the connected session's match type and player count to the master as
 * gpi status 6: "/SCM/<match type>/SCN/<player count>/VER/3".  Only a fully
 * connected session (mode 2) reports anything. */
s32 ReportGpiSessionStatus(void);

/* Shut the connection manager down: drop the active connection, free the
 * manager's matchmaking-message and player-list buffers, clear the cached
 * session players and forget whether a match was started and has finished. */
void ShutdownConnection(void);

/* Whether no connection session exists (the counterpart of GetConnection). */
s32 IsConnectionMissing(void);

/* Reset matchmaking context: mode 2 preserves a session, copying byte 0xD to 0x14 and
   selecting state 0x01 (mode 3) or 0x0A (mode 2); mode 1 keeps mode but selects state
   0x03 (mode 0) or 0x04 (mode 1); mode 0 clears mode callbacks too. */
void ResetConnection(s32 resetMode);

