/* Split from main_0203E908.c; original range 0x0203F20C–0x0203F31C. */
#include "common.h"
#include "qr2.h"
void *GetConnection(void);
typedef struct PacketTag5 { u8 a, b, c, d, e; } PacketTag5;
typedef struct SendPacket { u8 tag[4]; s32 kind; s8 command; u8 length; u16 id; s32 value; s32 state; u32 payload[32]; } SendPacket;
typedef M2C_UNK (*fmt_fn_t)(M2C_UNK, s32, M2C_UNK, M2C_UNK, s32, M2C_UNK);


/* Start a new match-making session: reset the connection, store its mode,
 * capacity, event callback and event data, clear the connect-attempt state, then
 * register the five DWC match-making query key names the session reports. */
void BeginMatchmakingSession(u8 mode, u8 capacity, s32 eventCallback, s32 eventData);

/* Tear the match-making connection session down: free the session's GameSpy
 * server browser (now, or through the think loop when a browser callback is
 * running), run the deferred-connection teardown, reset the connection state,
 * free the session's saved data buffer and drop the session players, then mark
 * the session closed. */
void TeardownConnectionSession(void);

/* Announces a match-making parameter (a "key = value" text built from the
 * connection state) to the match-making server and the session's players: the
 * recipients are the fixed system connection ids plus every occupied session
 * player slot. Retries the send up to five times; when it cannot be sent it
 * arms the connection's retry deadline. */
s32 SendMatchmakingParameter(s32 value);

/* Format the description of why a match-making parameter was rejected into
 * `text`: the reported player id, session capacity and connection mode against
 * the server's expected dwc_mver/dwc_pid/dwc_mtype/dwc_mresv key values. */
void FormatMatchmakingMessage(M2C_UNK text, s32 playerId, s32 capacity, s32 mode);

s32 func_0203ecb0(s32 mode, s32 sessionId, s32 data);

/* Send the socket connect described by the connection's in-flight attempt.  A join
 * attempt uses the address the master gave it; any other attempt first tells the
 * QR2 server browser the peer's address, port and NAT-negotiation session.
 * Retries the send up to five times while the NAT-negotiation helpers the
 * transport needs are not ready yet (3). */
s32 StartPeerConnect(void *arg0);

/* Send a connection command: build its payload from the value list and either
   hand it to the binary packet path (func_0203f20c) or format it as a text
   message and pass it to the connection's send callback; for commands 2, 6, 8
   and 9 record the command, peer, port, payload and time so it can be resent. */
s32 SendConnectionCommand(u8 command, s32 peerId, s32 address, u16 port, s32 *values, s32 count);

s32 func_0203f20c(s32 command, s32 dest, s32 mode, s32 payload, s32 count) {
    void MIi_CpuCopy32(s32, void *, s32);
    void *GetConnection(void);
    s32 gt2AddressToString(s32, s32, s32);
    s32 SBServerListSendToAddress(s32, s32, s32, void *, s32);
    extern PacketTag5 sQr2MatchCommandMagic;
    SendPacket packet;
    u8 e, d, c, b, a;
    u8 *tag;
    s32 i, result;
    void *context;
    if (payload != 0 && count != 0) {
        MIi_CpuCopy32(payload, packet.payload, count * 4);
    } else {
        count = 0;
    }
    count *= 4;
    tag = (u8 *)&packet;
    e = sQr2MatchCommandMagic.e;
    a = sQr2MatchCommandMagic.a;
    b = sQr2MatchCommandMagic.b;
    c = sQr2MatchCommandMagic.c;
    d = sQr2MatchCommandMagic.d;
    tag[4] = e;
    tag[0] = a;
    tag[1] = b;
    tag[2] = c;
    tag[3] = d;
    packet.kind = 3;
    packet.command = command;
    packet.length = count;
    packet.id = M2C_FIELD(GetConnection(), u16 *, 0x1a);
    packet.value = M2C_FIELD(GetConnection(), s32 *, 0x1c);
    packet.state = M2C_FIELD(GetConnection(), s32 *, 0x200);
    i = 0;
    do {
        context = GetConnection();
        result = SBServerListSendToAddress(M2C_FIELD(context, s32 *, 0xe4), gt2AddressToString(dest, 0, 0), mode, tag, packet.length + 20);
        if (result == 0) {
            return result;
        }
        if (result != 2) {
            return result;
        }
    } while (++i < 5);
    return result;
}

#pragma opt_common_subs off
#pragma opt_instruction_scheduling off
/* Text form of a connection command (the binary form is func_0203f20c): build the
 * peer message header from the tag, the protocol version and the kind, insert the
 * command byte and append the message text, then queue the message for the peer. */
void SendConnectionTextCommand(M2C_UNK gpi,s32 command,M2C_UNK peerId,u8 *text);
#pragma opt_instruction_scheduling reset
#pragma opt_common_subs reset
/* Copy the `index`-th '/'-separated field of `text` into `dest`, terminate it and
 * return its length; -1 when that field does not exist or is empty. */
s32 ExtractSlashField(u8 *dest, u8 *text, s32 index);

