/* Split from main_020852F4.c; original range 0x020852F4–0x02085788. */
#include "common.h"

/* The link-status indicator sprite CreateLinkStatusSprite makes: it is drawn
 * either on the main 3D sprite engine or on whichever engine is current. */
typedef struct {
    u8  pad[0x34];
    s32 x;          /* +0x34 screen x */
    s32 y;          /* +0x38 screen y */
    u16 tile;       /* +0x3C tile index in the link-status sheet */
    u16 palette;    /* +0x3E palette row */
    u8  mainEngine; /* +0x40 nonzero: draw on the main engine */
    u8  unk41;      /* +0x41 cleared with mainEngine */
} LinkStatusSprite;

/* The link player-data listener objects of this file: each one is registered as
 * the link layer's message handler, remembers the handler that was installed
 * before it and forwards every message it does not handle on to it, and collects
 * each player's data block (one session data block per player) as it arrives. */
#define LINK_PLAYER_DATA_PREV_HANDLER 0x34 /* s32 (*)(u32, void *): previous message handler */
#define LINK_PLAYER_DATA_PTRS         0x38 /* void **: one data block per player */
#define LINK_PLAYER_OWN_DATA          0x3C /* void *: the block sent for this player */
#define LINK_PLAYER_DATA_SIZE         0x40 /* s32: bytes in one player's block */
#define LINK_PLAYER_DATA_RECEIVED     0x44 /* u16: bit of each player whose block has arrived */

/* Link messages it handles: one player's data block, then the acknowledgement
 * that the block arrived. */
#define LINK_MSG_PLAYER_DATA     0x86
#define LINK_MSG_PLAYER_DATA_ACK 0x87

/* A whole data block carried by one link message (payload at message +0xC). */
#define LINK_MSG_BLOCK           0x85
#define LINK_BLOCK_RECEIVED      0x38 /* u8: set once the block has been copied */
#define LINK_BLOCK_SENDER_DATA   0x34 /* void *: the whole block the sender broadcasts */
#define LINK_BLOCK_SENDER_SIZE   0x38 /* s32: bytes in the block */

static inline u16 StatusX(void *p) { return M2C_FIELD(p,s16 *,0x34)&511; }
static inline u8 StatusY(void *p) { return M2C_FIELD(p,s16 *,0x36); }
static inline u16 StatusTile(u16 state) {
 extern u16 **gCur3DSpriteEngine;
 return 1023&((s32)(state*4+32)>>((u32)(**gCur3DSpriteEngine<<17)>>30));
}
static inline u8 IsSpriteReady(void *p) { return M2C_FIELD(p,s16 *,0x4e)==0; }
static inline void DrawStatusIcon(s16 x,s16 y,u16 state) {
 extern u16 **gCur3DSpriteEngine; extern M2C_UNK gSpriteDesc16x16;
 void AppendSpriteDescToOam(s32, s32, s32, u16 *);
 AppendSpriteDescToOam((u16)(x&511),(u8)y,(u16)(1023&((s32)(state*4+32)>>((u32)(**gCur3DSpriteEngine<<17)>>30))),(u16 *)&gSpriteDesc16x16);
}

/* A small value interpolator (see UpdateSpriteAnimation/GetSpriteAnimValue). */
typedef struct SpriteAnim {
    u8  mode;       /* +0x00 interpolation curve */
    u8  done;       /* +0x01 nonzero: stop advancing */
    u16 current;    /* +0x02 frames elapsed */
    u16 start;      /* +0x04 value current is reset to */
    u16 step;       /* +0x06 frames added per update */
    s16 base;       /* +0x08 */
    s16 amplitude;  /* +0x0A */
    s16 duration;   /* +0x0C frames of the fade */
    s16 from;       /* +0x0E start value */
    s16 to;         /* +0x10 end value */
} SpriteAnim;

/* Push-to-talk voice-chat widget. */
typedef struct VoiceChatWidget {
    u8  filler_00[0x34];
    s16 x;               /* +0x34 */
    s16 y;               /* +0x36 */
    s32 enabled;         /* +0x38 nonzero while the widget is shown */
    s32 initialized;     /* +0x3C set on the first update */
    s32 lastVoice;       /* +0x40 last voice-data-ready value seen */
    u8  filler_44[4];
    s32 talkHeld;        /* +0x48 Y button was held last update */
    u8  filler_4c[2];
    s16 refreshTimer;    /* +0x4E cooldown before the fade may be re-targeted */
    SpriteAnim *anim;    /* +0x50 volume fade */
} VoiceChatWidget;

/* Show the link-status indicator sprite on the main screen: switch it to the main
 * engine, clear its sub-screen flag and load the scene-panel graphics it draws
 * with. */
void ShowLinkStatusSpriteOnMainScreen(void) {
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK LoadScenePanelGraphicsOnBothEngines(void *);
    extern M2C_UNK gLinkStatusSpriteClass;
    LinkStatusSprite *sprite;

    sprite = FindObjectByClass(&gLinkStatusSpriteClass);
    if (!sprite) return;
    sprite->mainEngine = 1;
    sprite->unk41 = 0;
    LoadScenePanelGraphicsOnBothEngines(sprite);
}

/* Hide the link-status indicator sprite: clear its main-engine flag and the
 * companion byte ShowLinkStatusSpriteOnMainScreen keeps in step with it. */
void HideLinkStatusSprite(void) {
    void *FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gLinkStatusSpriteClass;
    LinkStatusSprite *sprite;

    sprite = FindObjectByClass(&gLinkStatusSpriteClass);
    if (sprite != NULL) {
        sprite->mainEngine = 0;
        sprite->unk41 = 0;
    }
}

/* Broadcast a link command packet of `size` bytes from `command`: the message
 * type carries the local player's slot (LINK_MSG_COMMAND_BASE + slot), which the
 * receiver turns back into the command source's queue index. */
void SendLinkCommand(void *command, s32 size) {
    s32 GetLocalPlayerSlot();
    Link_BroadcastMessage((u8)(GetLocalPlayerSlot() + LINK_MSG_COMMAND_BASE), command, size);
}

/* Pop the oldest message of one link command queue into buf.  Returns 1 when a
 * message was copied, 0 when the queue was empty. */
u8 PopLinkCommand(s32 queue, void *buf) {
    s32 PopLinkQueueEntry(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK gLinkCommandQueues;
    u8 popped;

    if (PopLinkQueueEntry((LINK_COMMAND_QUEUE_STRIDE * queue) + (s32) &gLinkCommandQueues, (M2C_UNK) buf, 0) != 0) {
        popped = 1;
    } else {
        popped = 0;
    }
    return popped;
}

/* Queue an incoming command using the source encoded in its message type. */
s32 Link_HandleCommandMessage(s32 sender, void *messageData) {
    s32 MI_CpuCopy8();
    s32 QueueReceivedLinkCommand(u8, void *, s32);
    LinkReceivedMessage *message = messageData;
    u8 command[32];

    switch (message->type - LINK_MSG_COMMAND_BASE) {
    case 0:
    case 1:
    case 2:
    case LINK_COMMAND_QUEUE_COUNT - 1:
        command[0] = message->type;
        command[1] = 1;
        MI_CpuCopy8(message->payload, command + 2, message->payloadSize);
        QueueReceivedLinkCommand((u8)(command[0] - LINK_MSG_COMMAND_BASE), command, message->payloadSize + 2);
        break;
    }
    return 1;
}

/* Make the command-message handler the link layer's message handler, so incoming
 * link messages are queued as received game commands. */
void Link_InstallCommandHandler(void) {
    M2C_UNK Link_SetMessageHandler(M2C_UNK *);
    s32 Link_HandleCommandMessage(M2C_UNK, void *);

    Link_SetMessageHandler((M2C_UNK *)&Link_HandleCommandMessage);
}

/* Final script step of the Download Play data-block sender: create the match
 * start request tagged PTDS (the transfer barrier) with the sender as owner. */
void RequestDownloadPlayMatchStart(M2C_UNK owner) {
    M2C_UNK Link_CreateStartRequest(s32, M2C_UNK);
    Link_CreateStartRequest(MATCH_ID_PTDS, owner);
}

/* First update of a link data-block sender: broadcast its stored block to the
 * other players and go back to the sprite's regular animation. */
void BroadcastLinkBlock(void *sender) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    Link_BroadcastMessage(LINK_MSG_BLOCK, M2C_FIELD(sender, s32 *, LINK_BLOCK_SENDER_DATA), M2C_FIELD(sender, s32 *, LINK_BLOCK_SENDER_SIZE));
    Sprite_ResumeAnimation(sender);
}

/* Post the link match-start request ('PRDS') that opens the data-block transfer
 * session; the block-sender sprite script runs this as its first action. */
void SendBlockSenderStartRequest(M2C_UNK owner) {
    Link_CreateStartRequest(MATCH_ID_PRDS, owner);
}

/* Create the link task that sends one whole data block to the other players: it
 * remembers the block (`blockData`, `blockSize`) and broadcasts it as a
 * LINK_MSG_BLOCK message on its first update. */
void CreateLinkBlockSender(s32 blockData, s32 blockSize, M2C_UNK owner) {
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gLinkBlockSenderClass, gLinkBlockSenderVtbl;
    void *sender;

    sender = CreateSpriteForOwner(&gLinkBlockSenderClass, owner);
    if (sender == NULL) {
        return;
    }
    M2C_FIELD(sender, M2C_UNK **, 0) = &gLinkBlockSenderVtbl;
    M2C_FIELD(sender, s32 *, LINK_BLOCK_SENDER_DATA) = blockData;
    M2C_FIELD(sender, s32 *, LINK_BLOCK_SENDER_SIZE) = blockSize;
}

/* Final script step of the Download Play data-block receiver: post the match start
 * request tagged PTDS (the transfer barrier), the receiver's twin of the sender's
 * RequestDownloadPlayMatchStart. */
void ReplyDownloadPlayMatchStart(M2C_UNK owner) {
    Link_CreateStartRequest(MATCH_ID_PTDS, owner);
}

/* Resume the data-block receiver's (waiting) animation once its block has
 * arrived, or straight away when the network session reports a problem. */
void ResumeBlockReceiverAnimation(void *receiver) {
    s32 IsSessionInError();
    s32 GetOverlayEventFlags();
    if ((IsSessionInError() != 0) || (GetOverlayEventFlags() != 0)) {
        Sprite_ResumeAnimation(receiver);
        return;
    }
    if (M2C_FIELD(receiver, u8 *, LINK_BLOCK_RECEIVED) == 0) {
        return;
    }
    Sprite_ResumeAnimation(receiver);
}

/* Post the link start request that carries the ready barrier ('PRDS') for a
 * data-block exchange; the block-receiver sprite script runs this as its first
 * action, the same barrier the sender posts in SendBlockSenderStartRequest. */
void SendBlockReceiverStartRequest(M2C_UNK owner) {
    Link_CreateStartRequest(MATCH_ID_PRDS, owner);
}

/* Handles the link messages that carry a whole data block: a LINK_MSG_BLOCK
 * message copies its payload (message + 0xC) into the receiver object's block
 * buffer and marks the block as received; anything else goes to the handler
 * installed before this one.  Returns 1 unless a forwarded handler says
 * otherwise. */
s32 Link_HandleBlockMessage(u32 sender, void *message) {
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK MI_CpuCopy8();
    extern M2C_UNK gLinkBlockReceiverClass;
    s32 (*forward)(u32, void *);
    s32 result;
    void *receiver;

    receiver = FindObjectByClass(&gLinkBlockReceiverClass);
    result = 1;
    if (receiver != NULL) {
        if (M2C_FIELD(message, u8 *, 4) == LINK_MSG_BLOCK) {
            MI_CpuCopy8((u8 *)message + 0xC, M2C_FIELD(receiver, void **, LINK_PLAYER_OWN_DATA), M2C_FIELD(receiver, s32 *, LINK_PLAYER_DATA_SIZE));
            M2C_FIELD(receiver, u8 *, LINK_BLOCK_RECEIVED) = 1;
        } else {
            forward = M2C_FIELD(receiver, s32 (**)(u32, void *), LINK_PLAYER_DATA_PREV_HANDLER);
            if (forward != NULL) result = forward(sender, message);
        }
    }
    return result;
}

/* Create the link listener that transfers one whole data block: take over the
 * link layer's message handler (remembering the previous one), point at the block
 * buffer and its size, and clear the block-received flag. */
void CreateLinkBlockReceiver(s32 blockData, s32 blockSize, s32 owner) {
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gLinkBlockReceiverClass, gLinkBlockReceiverVtbl;
    void *receiver;

    receiver = CreateSpriteForOwner(&gLinkBlockReceiverClass, owner);
    if (!receiver) return;
    M2C_FIELD(receiver, void **, 0) = &gLinkBlockReceiverVtbl;
    M2C_FIELD(receiver, s32 *, LINK_PLAYER_DATA_PREV_HANDLER) = Link_SetMessageHandler((M2C_UNK *)&Link_HandleBlockMessage);
    M2C_FIELD(receiver, u8 *, LINK_BLOCK_RECEIVED) = 0;
    M2C_FIELD(receiver, s32 *, LINK_PLAYER_OWN_DATA) = blockData;
    M2C_FIELD(receiver, s32 *, LINK_PLAYER_DATA_SIZE) = blockSize;
}

/* Post the link start request carrying the transfer barrier ('PTCS') for the
 * multi-card/online player-data exchange; the player-data script runs it once
 * every player's data block is in. */
void RequestPlayerDataMatchStart(M2C_UNK owner) {
    Link_CreateStartRequest(MATCH_ID_PTCS, owner);
}

/* True while a connected player's data block has not arrived yet; false once every
 * ready player's block is in, or once the session reports an error. */
u8 IsPlayerDataIncomplete(void *listener) {
    s32 GetSessionPlayerMask(void);
    s32 IsSessionInError(void);
    s32 readyMask, receivedMask;
    s32 incomplete;

    readyMask = GetSessionPlayerMask();
    receivedMask = GetSessionPlayerMask();
    incomplete = readyMask != (M2C_FIELD(listener, u16 *, LINK_PLAYER_DATA_RECEIVED) & receivedMask);
    if (IsSessionInError()) incomplete = 0;
    return (u8)incomplete;
}

/* Broadcast this player's data block to the other players as a
 * LINK_MSG_PLAYER_DATA message; the player-data script runs it before it waits
 * for everyone else's blocks to arrive. */
void BroadcastPlayerData(void *listener) {
    M2C_UNK Link_BroadcastMessage(M2C_UNK, s32, s32);
    Link_BroadcastMessage(LINK_MSG_PLAYER_DATA, M2C_FIELD(listener, s32 *, LINK_PLAYER_OWN_DATA), M2C_FIELD(listener, s32 *, LINK_PLAYER_DATA_SIZE));
}

/* Post the link start request carrying the ready barrier ('PRCS') for the
 * multi-card/online player-data exchange; the player-data script runs it as its
 * first action, before it broadcasts this player's block. */
void SendPlayerDataStartRequest(M2C_UNK owner) {
    Link_CreateStartRequest(MATCH_ID_PRCS, owner);
}

/* Handles the link messages that carry the players' data blocks: a
 * LINK_MSG_PLAYER_DATA message copies its payload (message + 0xC) into the
 * buffer of the player its header names (message + 5, low nibble) and answers
 * with LINK_MSG_PLAYER_DATA_ACK for that player; a LINK_MSG_PLAYER_DATA_ACK
 * marks the block as arrived.  Anything else goes to the handler installed
 * before this one.  Returns 1 unless a forwarded handler says otherwise. */
s32 Link_HandlePlayerDataMessage(u32 arg0, void *message) {
    void *FindObjectByClass(M2C_UNK *);
    void Link_SendMessage(s32, s32, s32, u16);
    extern M2C_UNK gLinkPlayerDataClass;
    void *listener;
    s32 result;
    s32 (*forward)(u32, void *);

    listener = FindObjectByClass(&gLinkPlayerDataClass);
    result = 1;
    if (listener) {
        arg0 = (u32)(M2C_FIELD(message, u8 *, 5) << 28) >> 28;
        switch (M2C_FIELD(message, u8 *, 4)) {
        case LINK_MSG_PLAYER_DATA:
            MI_CpuCopy8((u8 *)message + 12,
                        M2C_FIELD(M2C_FIELD(listener, void **, LINK_PLAYER_DATA_PTRS), void **, arg0 * 4),
                        M2C_FIELD(listener, s32 *, LINK_PLAYER_DATA_SIZE));
            Link_SendMessage(LINK_MSG_PLAYER_DATA_ACK, 0, 0, (u16)(result << arg0));
            break;
        case LINK_MSG_PLAYER_DATA_ACK:
            M2C_FIELD(listener, u16 *, LINK_PLAYER_DATA_RECEIVED) |= result << arg0;
            break;
        default:
            forward = M2C_FIELD(listener, s32 (**)(u32, void *), LINK_PLAYER_DATA_PREV_HANDLER);
            if (forward) result = forward(arg0, message);
            break;
        }
    }
    return result;
}

/* Creates the link listener that gathers the players' data blocks: it takes over
 * the link layer's message handler (remembering the previous one), keeps the
 * per-player block pointers, this player's own block and the size of one block,
 * and marks this player's block as already received. */
void CreateLinkPlayerDataListener(void **playerDataPtrs, void *ownData, s32 dataSize, void *owner) {
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    s32 GetLocalPlayerIdForOverlay(void);
    extern M2C_UNK gLinkPlayerDataClass, gLinkPlayerDataVtbl;
    void *p = CreateSpriteForOwner(&gLinkPlayerDataClass, owner);
    if (!p) return;
    M2C_FIELD(p, void **, 0) = &gLinkPlayerDataVtbl;
    M2C_FIELD(p, s32 *, LINK_PLAYER_DATA_PREV_HANDLER) = Link_SetMessageHandler((M2C_UNK *)&Link_HandlePlayerDataMessage);
    M2C_FIELD(p, void **, LINK_PLAYER_DATA_PTRS) = playerDataPtrs;
    M2C_FIELD(p, void **, LINK_PLAYER_OWN_DATA) = ownData;
    M2C_FIELD(p, s32 *, LINK_PLAYER_DATA_SIZE) = dataSize;
    M2C_FIELD(p, u16 *, LINK_PLAYER_DATA_RECEIVED) = 1 << GetLocalPlayerIdForOverlay();
}

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
void func_02085788(s32 arg0);
#pragma push
#pragma opt_scheduling off
void func_020859b4(M2C_UNK arg0);
#pragma pop
/* Record the current server date and time as the profile's last-synced stamp. */
void SaveProfileSyncTime(void);

/* Address of the date/time stamp of the profile's last sync. */
s32 GetProfileSyncTime(void);

/* Stamp the profile save with the current server date/time as its get-request
 * time, so the request's age can be measured later. */
void StoreGetRequestServerTime(void);

/* Return the profile save's Get-request server-time stamp: the date/time the last
 * web Get request was answered, whose age callers measure to time the request out. */
s32 GetGetRequestServerTime(void);

/* Empty every link command queue (one FIFO of incoming commands per command
 * source). */
void ClearLinkCommandQueues(void);

/* Queue a received command message on the queue of its source, skipping the
 * message's type/flag header so only its payload is copied. */
s32 QueueReceivedLinkCommand(u8 source, void *message, s32 messageSize);

/* Default per-frame update virtual of the base 3D-sprite class (vtable slot
 * +0x8); subclasses override it and most base classes that do not need an
 * update inherit this empty implementation. Shared by the link listener/
 * sender/receiver and scene-base vtables. */
void SpriteBase_EmptyUpdate(void);

/* Deleting destructor of the link player-data listener: restore the link layer's
 * previous message handler and free the listener.  (LinkPlayerData_Destroy is the
 * non-freeing twin.) */
void *LinkPlayerData_Delete(void *listener);

/* Non-freeing destructor of the link player-data listener: put the base vtable
 * back and restore the link layer's previous message handler, then hand the
 * listener back.  (LinkPlayerData_Delete is the deleting twin.) */
void *LinkPlayerData_Destroy(void *listener);

/* Deleting destructor of the link block receiver: restore the base vtable,
 * uninstall its link message handler (putting back the one it replaced) and free
 * the receiver.  (LinkBlockReceiver_Destroy is the non-deleting twin.) */
void *LinkBlockReceiver_Delete(void *receiver);

/* Non-freeing destructor of the link block receiver: put the base vtable back,
 * uninstall its link message handler (putting back the one it replaced) and hand
 * the receiver back.  (LinkBlockReceiver_Delete is the deleting twin.) */
void *LinkBlockReceiver_Destroy(void *receiver);

/* Deleting destructor of the link block sender (gLinkBlockSenderVtbl slot 1):
 * free the sender object and return it.  The vtable's slot 0 holds the
 * non-deleting twin. */
s32 LinkBlockSender_Delete(s32 sender);

/* Non-deleting destructor of the link block sender (gLinkBlockSenderVtbl slot
 * 0): the sender owns nothing to release, so it is empty. */
void LinkBlockSender_Destroy(void);

/* Deleting destructor of the scene base class (gSceneBaseVTable slot 1): free
 * the object and return it.  The vtable's slot 0 holds the non-deleting twin. */
s32 SceneBase_Delete(s32 object);

void func_02085d78(void);

/* Empty a queue-like object: clear its head, its tail and its count. */
void ClearQueueState(void *queue);

/* Append a copy of a command's data (with its extra s16) as a new entry on a
 * link command queue's tail; returns 0 when the entry could not be allocated. */
s32 AppendLinkCommand(void *queue, M2C_UNK data, u16 size, s16 unk22);

/* Remove the queue head, copy its payload to the caller, optionally return its extra value, and free the entry. */
s32 PopLinkQueueEntry(s32 queue, s32 destination, s32 extraValue);

/* Empty one link command queue: free every queued entry and reset its head and
 * tail to empty. */
void ClearLinkCommandQueue(void *queue);

/* Sprite-script step that opens the voice chat, doing nothing while the
 * push-to-talk widget is hidden (its enabled flag is clear). */
void StartVoiceChatIfEnabled(VoiceChatWidget *widget);

/* Sprite-script step that closes the voice chat, doing nothing while the
 * push-to-talk widget is hidden (its enabled flag is clear). */
void StopVoiceChatIfEnabled(VoiceChatWidget *widget);

#pragma optimization_level 3
void func_02085ebc(void *arg0);
#pragma optimization_level reset
/* Push-to-talk voice chat: while Y is held the voice stream runs; incoming voice
 * ducks the game's channel-2 volume to 0x20, and it fades back to 0x7F when the
 * voice stops.  This updates the button state and drives the widget's fade. */
void UpdateVoiceChatWidget(VoiceChatWidget *obj);

