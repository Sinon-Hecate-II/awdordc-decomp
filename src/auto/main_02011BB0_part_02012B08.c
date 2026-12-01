/* Split from main_02011BB0.c; original range 0x02012B08–0x02012B70. */
#include "common.h"
#include "wfc.h"
#include "wfc_channel.h"
typedef struct {u8 kind,length; u16 pad; u8 *data;} ParsedItem;
typedef struct {u8 count; u8 pad[3]; ParsedItem items[16];} ParsedItems;
typedef struct { u32 flags; u16 a,b,c,d; u8 e,f,g,h; } PacketParams_02012a64;
/* Parameter block of a download-play (multiboot) session sent with WFC command 7. */
#define SESSION_PAYLOAD     0x00 /* void *: optional data copied to the child */
#define SESSION_PAYLOAD_LEN 0x04 /* u16: payload length in bytes */
#define SESSION_HEADER      0x14 /* u16: nonzero when the session carries an extra header */
#define SESSION_GROUP_ID    0x18 /* u16: the console's game group id (GetGameGroupId), MB_GROUP_ID_FIRST.. */
#define SESSION_PLAYER_COUNT 0x32 /* u16: players the session serves, 1..14 */
#define SESSION_SIZE_A      0x34 /* u16: transfer A size, header included (max 512) */
#define SESSION_SIZE_B      0x36 /* u16: transfer B size, header included (max 512) */

/* Smallest payload a download-play (multiboot) transfer may use, in bytes: it has
 * to hold a 12-word header plus WFC_LINK_BLOCK_WORDS per player, times
 * WFC_LINK_PLAYERS players, plus 41 words of fixed overhead, rounded down to
 * 32 words and converted to bytes (hence always a multiple of 64).  Only players
 * whose WFC_LINK_RESET word is clear get the per-player term.  Returns 0 while
 * the channel is not in state 7 or 8, or while the link is being torn down. */
s32 MultiBoot_GetMinPayloadSize(void);

/* Finds the multiboot command message that the ARM7's per-player batch `batch`
 * holds for player slot `player`: the batch's message count is at +4 and the
 * byte size of one nested message at +6, the messages start at +0xA and each
 * carries its player slot at +4.  Nothing is returned when the player's Wi-Fi
 * profile is not registered or the batch has no message for it. */
void *MultiBoot_FindPlayerMessage(void *batch, u32 player);

/* The WFC player bitmask (bit n-1 set for player slot n) from the ARM7's shared
 * work area; WFC_PLAYER_MASK_READY once the connection is established, and 0
 * while there is no session. */
u16 WFC_GetPlayerMask(void);

/* The status value of the WFC link: 0 unless the link is in state 9, 10 or 11;
 * in state 9 it also needs a connected player in WFC_LINK_CONNECTED_MASK, and
 * the value is WFC_LINK_STATUS_VALUE of the (re-read) link object. */
u16 WFC_GetLinkStatusValue(void);

/* The download-play game group id this console advertises: a value in
 * [MB_GROUP_ID_FIRST, MB_GROUP_ID_FIRST + MB_GROUP_ID_COUNT) picked from the sum
 * of the six MAC address bytes and the shared frame counter. */
u16 GetGameGroupId(void);

/* Derive the console's 16-bit local id for the outgoing WFC records: the sum of
 * the six MAC address bytes plus the handshake word at 0x027FFC3C, times 13,
 * reduced into 30..39. */
u16 GetConsoleLocalId(void);

/* Parse the item list embedded in the input buffer into *out (at most 16 items). */
void func_02011f2c(ParsedItems *out, void *in);

/* Returns the next wireless temporary group ID, seeding the counter from the RTC on first use. */
u16 WM_GetNextTgid(void);

/* Opens the WFC link (command 3): once the link is idle, installs
 * `commandHandler` as the command's callback and hands the firmware the info
 * block's three work buffers (first buffer, connection-data block and command
 * packet).  Returns 0 on success (2 once queued), 8 when no command block was
 * free, or a Wi-Fi error code. */
s32 WFC_OpenLink(s32 commandHandler);

/* Queue WFC command 4: once the command channel is idle, install `callback` as
 * the command's parameter and post it with no extra arguments.  Returns 0 on
 * success (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_SendCommand4(M2C_UNK callback);

/* Queue WFC command 5: once the command channel is idle, install `callback` as
 * the command's parameter and post it with no extra arguments.  Returns 0 on
 * success (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_SendCommand5(M2C_UNK callback);

/* Begin the WFC wireless link (command 6): once the command channel is idle,
 * install `callback` as the command's parameter and post it with no extra
 * arguments.  Returns 0 on success (WFC_CMD_OK once queued) or a Wi-Fi error
 * code. */
s32 WFC_StartWireless(M2C_UNK callback);

/* Start the WFC command channel: initialize its work area at `work` for `mode`,
 * install `callback` as the completion handler of the start command, then post
 * that command with the info block's three work buffers (first buffer, the
 * connection-data block and the command packet).  Returns 0 on success
 * (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_StartCommandChannel(void *work, void (*callback)(void *), s32 mode);

/* Post WFC command 1: fail while the command channel is not open yet, give the
 * command its single `param` and post it.  Returns WFC_CMD_OK (2) once the
 * command was queued, or a Wi-Fi error code. */
s32 WFC_SendCommand1(s32 param);

/* End the WFC link (command 2, WFC_CMD_SHUTDOWN): once the command channel is in
 * state 2, install `callback` as the command's parameter and post the shutdown
 * command.  Returns 0 on success (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_EndLink(M2C_UNK callback);

/* Starts a download-play (multiboot) session on the ARM7: checks the parameters,
 * installs `handler` as the command-7 callback, writes the parameter block back to
 * memory and queues it.  Returns 0 on success (2 once queued), 6 for bad parameters,
 * or a Wi-Fi error code. */
s32 WFC_StartDownloadPlay(s32 handler, void *params);

/* Check the download-play session start parameters: the payload length, the
 * advertised game group id and the player count must lie in their allowed
 * ranges.  Returns 1 when they do, 0 otherwise. */
s32 WFC_ValidateStartParams(void *params);

/* Begin watching for child connections (WFC command 8): with the link idle,
 * clear the info block's player-id bookkeeping (the local aid and the aid mask),
 * install `handler` as the command's completion callback and queue the command
 * with `param`.  Returns 0 on success (2 once queued) or a Wi-Fi error code. */
s32 WFC_StartChildIndication(s32 handler, s32 param);

/* Watch for child clients connecting to this host over WFC: install `handler` as
 * the child-indication (command 8) completion callback, queued with argument 1.
 * Returns WFC_StartChildIndication's result, LINK_TASK_QUEUED (2) once queued. */
s32 WFC_WatchForChildConnections(M2C_UNK handler);

/* Queue WFC command 9: once the command channel is in state 7, install `callback`
 * as the command's parameter and post it with no extra arguments.  Returns 0 on
 * success (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_SendCommand9(M2C_UNK callback);

/* Sends this player's multiboot match profile (command 10): validates the
 * profile block (match id, 1..14 players in the group and up to 14 info bytes)
 * and queues it in a 16-byte command-10 packet carrying the command handler,
 * match id, player count, info word and the info bytes.  Returns 0 on success
 * (2 once handed to the queue), 6 for a bad profile. */
s32 Mb_SendMatchProfile(s32 commandHandler,void *profile);

/* Wraps params into a packet and dispatches it to the host. */
s32 WFC_SendRequestPacket(s32 sendCode, void *params);

/* Queue WFC command 11: once the command channel is in state 5, install
 * `callback` as the command's parameter and post it with no extra arguments.
 * Returns 0 on success (WFC_CMD_OK once queued) or a Wi-Fi error code. */
s32 WFC_SendCommand11(M2C_UNK callback);

/* Sends this player's connection data to the ARM7 as WFC command 12: cleans
 * `connData` (a 16-bit word count followed by the data), clears the info block's
 * link fields, stores `commandHandler` as the command's completion callback, then
 * queues a 40-byte packet carrying the data pointer, a 24-byte `extraData` block
 * (zeroed when null) and the `option`/`flag` words. Returns 0 on success (2 once
 * queued), 6 for bad parameters, or a Wi-Fi error code. */
s32 WFC_SendConnectionData(s32 commandHandler,u16 *connData,void *extraData,s32 option,u16 flag);

/* Register connection profile number `b` of type `a` in the Wi-Fi info block: check
 * the block is a connected (kind 7 or 9) one, then record the profile's bit.  Returns
 * 0 on success, or a Wi-Fi error code (2 = add failed, 6 = bad profile number,
 * 7 = profile not in the block's list). */
s32 func_0201280c(s32 a,u32 b);

s32 MultiBoot_SubmitLinkTask(s32 index, s32 peer, s32 payloadSize, s32 param, u16 tag, void *data);

void Mb_SubmitLinkDataTask(M2C_UNK a,M2C_UNK b,M2C_UNK c,M2C_UNK d,u16 e,u16 f,u16 g,s32 h,s32 i,s32 j,s32 k);

/* Queue a multiboot link task over a data buffer and an extra buffer, with
 * `flag` set in the 16-byte task spec; `handler` receives its completion
 * events.  Returns the submit result (2 once queued). */
s32 MultiBoot_StartLinkTask(s32 handler, void *data, s32 dataSize, void *extraData, u16 extraSize, u16 flag) {
    void CpuFill();
    s32 MultiBoot_SubmitLinkTask(s32, s32, s32, s32, u16, void *);
    u32 taskSpec[4];

    CpuFill(0, taskSpec, 16);
    taskSpec[0] = 3;
    M2C_FIELD(taskSpec, u16 *, 4) = flag;
    M2C_FIELD(taskSpec, u16 *, 6) = flag;
    return MultiBoot_SubmitLinkTask(handler, (s32)data, dataSize, (s32)extraData, extraSize, taskSpec);
}
typedef struct { u32 flags; u16 a,b,c,d; u8 e,f,g,h; } Packet_02012a64;
