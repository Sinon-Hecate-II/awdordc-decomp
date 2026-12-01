# Function guide — checkpoint 07

This guide explains the newly linked functions and lists their source units. Some functions were already instruction-matching but were blocked from linkage; others needed corrected references. Existing source annotations are included as navigation aids and remain provisional where semantics have not been independently recovered. All listed units participate in the byte-identical hybrid build.

## Corrected function references

| Function or group | What it does / matching correction |
|---|---|
| `WFC_Init` | Initialises the WFC manager; use `gWfcManager` as the original relocation target. |
| `WebPrngNextByte` | Advances the request PRNG with multiplier, increment and modulus, then returns bits 16–23. Unsigned arithmetic is necessary to reproduce the original division/remainder instructions. |
| `gpiSendFramedMessage` | Frames a peer message using the original header-format symbol. |
| `gpiInfoProcessRecvData` | Walks complete received messages, installs the original XOR-key pointer, decodes each message, dispatches it and returns the number of bytes consumed. |
| `RefreshFaceSpritePalette` | Refreshes a portrait palette through the original sprite-buffer loader. |
| `GetUnitKindByte0` | Reads the original per-kind table byte using 0x70-byte record strides; the meaning of this particular byte remains uncertain. |
| Map-scroll and matching/voice-chat menu thunks | Preserve the exact intermediary entry point instead of bypassing the veneer. |
| `Ov001_LoadWifiMenuBackground` | Loads background tiles, palette and map in original call order. |

## Link/voice-chat subsystem

Overlay 009 contains local-link player records, peer-slot lifetime, download-play entry points and event callbacks. Overlay 010 contains online session state, voice-chat setup/shutdown, web request status, packet allocation/queues and player records. The new fragments preserve their compiler assignments. Four rejected fragments still emit duplicate interrupt-guard destructors; `DestroyArray` emits extra exception metadata. They remain on original fallback.

## Newly linked function index

The source links point to the owning fragment. A short description is taken from an immediately preceding existing comment where available; an absent comment is explicitly identified rather than inventing behavior.

### [main_0202E470_part_0202EF64](../src/auto/main_0202E470_part_0202EF64.c)

Compiler: `2.0/sp1p5`. 1 function, 424 bytes.

| Function | Description |
|---|---|
| `WFC_Init` | Initializes the networked voice-stream session: allocates its state block and working buffers through the caller-supplied allocator callback, clears them, copies the caller's settings into the global session and starts the WFC session. Returns 1 on success, or 0 after tearing the resources down again when the session cannot start. |

### [main_02046D38_part_020475CC](../src/auto/main_02046D38_part_020475CC.c)

Compiler: `2.0/sp1p6`. 1 function, 64 bytes.

| Function | Description |
|---|---|
| `WebPrngNextByte` | Advance the WFC request-body obfuscation PRNG (a linear congruential generator) one step and return the next byte, bits 16..23 of its state. |

### [main_020553C4_part_0205575C](../src/auto/main_020553C4_part_0205575C.c)

Compiler: `2.0/sp1p5`. 1 function, 236 bytes.

| Function | Description |
|---|---|
| `gpiSendFramedMessage` | Queues a gpi message to a peer: sends the "\len\<n>\msg\\n" header (the length being the string's when -1 is passed, an empty string when none), the message bytes themselves and the terminating NUL, then sets the peer's deadline to 300 ticks from now. Returns a nonzero error code on failure. |

### [main_02058CA4_part_020593C0](../src/auto/main_02058CA4_part_020593C0.c)

Compiler: `2.0/sp1p5`. 1 function, 136 bytes.

| Function | Description |
|---|---|
| `gpiInfoProcessRecvData` | Decrypt and dispatch complete \final\-terminated GameSpy info messages, preserving any incomplete tail. |

### [main_02098BD4_part_02098F10](../src/auto/main_02098BD4_part_02098F10.c)

Compiler: `2.0/sp2p4`. 1 function, 260 bytes.

| Function | Description |
|---|---|
| `RefreshFaceSpritePalette` | Reload the palette of the face sprite's texture on every display engine it is drawn on and, when no expression is set, darken its 32 colours by 6 steps. |

### [main_020A7738_part_020A7B0C](../src/auto/main_020A7738_part_020A7B0C.c)

Compiler: `2.0/sp1p6`. 1 function, 24 bytes.

| Function | Description |
|---|---|
| `GetUnitKindByte0` | Byte 0 of a unit kind entry: the kind's first stat byte (gUnitKindTable). |

### [main_020D8BB4_part_020D9514](../src/auto/main_020D8BB4_part_020D9514.c)

Compiler: `2.0/sp1p5`. 1 function, 12 bytes.

| Function | Description |
|---|---|
| `UpdateMainEngineMapScrollThunk` | Thunk forwarding to UpdateMainEngineMapScroll: run `scrollEffect` on the main sprite engine. |

### [main_020D8BB4_part_020D9714](../src/auto/main_020D8BB4_part_020D9714.c)

Compiler: `2.0/sp1p5`. 2 functions, 24 bytes.

| Function | Description |
|---|---|
| `SetupMatchingMenuThunk` | UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`, forwarded through SetupMatchingMenuEntry to SetupMatchingMenu. |
| `SetupMatchingMenuThunk2` | UI-mode dispatch tail-call thunk: create the matching/link menu for `entity`, forwarded through SetupMatchingMenuEntry2 to SetupMatchingMenu. |

### [main_020D8BB4_part_020D9744](../src/auto/main_020D8BB4_part_020D9744.c)

Compiler: `2.0/sp1p5`. 4 functions, 48 bytes.

| Function | Description |
|---|---|
| `SetupMatchingMenuAltThunk` | UI-mode dispatch tail-call thunk: create the alternate matching/link menu for `entity`, forwarded through SetupMatchingMenuAltEntry2 to SetupMatchingMenuAlt. |
| `SetupMatchingMenuAltThunk2` | UI-mode dispatch tail-call thunk: create the alternate matching/link menu for `entity`, forwarded through SetupMatchingMenuAltEntry3 to SetupMatchingMenuAlt. |
| `SetupMatchingMenuAltThunk3` | UI-mode dispatch tail-call thunk: create the alternate matching/link menu for `entity`, forwarded through SetupMatchingMenuAltEntryThunk (a thunk to SetupMatchingMenuAltEntry) to SetupMatchingMenuAlt. |
| `SetupMatchingMenuAltThunk4` | UI-mode dispatch tail-call thunk: create the alternate matching/link menu for `entity`, forwarded through SetupMatchingMenuAltEntryThunk2 (a thunk to SetupMatchingMenuAltEntry) to SetupMatchingMenuAlt. |

### [main_020D8BB4_part_020D99A8](../src/auto/main_020D8BB4_part_020D99A8.c)

Compiler: `2.0/sp1p5`. 1 function, 12 bytes.

| Function | Description |
|---|---|
| `SetupVoiceChatMenuThunk5` | UI-mode dispatch thunk: open the voice-chat menu, forwarding the menu object unchanged through SetupVoiceChatMenuEntry7 to SetupVoiceChatMenu. |

### [main_020D8BB4_part_020D99C0](../src/auto/main_020D8BB4_part_020D99C0.c)

Compiler: `2.0/sp1p5`. 1 function, 12 bytes.

| Function | Description |
|---|---|
| `UpdateMenuEntityThunk` | UI-mode dispatch thunk: advance the menu entity's child objects and input, forwarded through VoiceChatMenuUpdateEntry4 to VoiceChatMenuUpdate. |

### [ov001_02175F60_part_02176934](../src/auto/ov001_02175F60_part_02176934.c)

Compiler: `2.0/sp1p5`. 1 function, 236 bytes.

| Function | Description |
|---|---|
| `Ov001_LoadWifiMenuBackground` | Loads the step-screen background NCL file and registers its rendering callbacks, then selects VRAM banks 3 for the displays. |

### [ov009_022222D0_part_022222D0](../src/auto/ov009_022222D0_part_022222D0.c)

Compiler: `2.0/sp1p6`. 1 function, 120 bytes.

| Function | Description |
|---|---|
| `SendLinkPlayerInfo` | Sends the local player's player-info reply to one peer channel: link message 15, the 12-byte player record (when one is present) followed by the local player's NUL-padded name. |

### [ov009_022222D0_part_02222428](../src/auto/ov009_022222D0_part_02222428.c)

Compiler: `2.0/sp1p6`. 4 functions, 184 bytes.

| Function | Description |
|---|---|
| `IsLinkPeerSlotInUse` | Whether a link peer slot currently holds a peer. |
| `LinkRngSeed` | Seed the link overlay's pseudo-random generator with `seed`. |
| `LinkRngNext` | Advance the link overlay's pseudo-random generator one step and return the new state: state = ((4*state + 2) * (4*state + 3)) >> 2. |
| `ClearLinkSendQueue` | Empty a pending-send queue with interrupts held off: unlink and free every queued packet (its 16-byte header plus its payload), then reset the queue. |

### [ov009_022222D0_part_02222AC4](../src/auto/ov009_022222D0_part_02222AC4.c)

Compiler: `2.0/sp1p6`. 3 functions, 200 bytes.

| Function | Description |
|---|---|
| `StartLinkDownloadPlay` | Start the overlay's DS Download Play session: move the link to the pending phase and queue the start request, whose completion HandleLinkDownloadPlayResult takes. A failed queue signals the link error and aborts the session. |
| `HandleLinkDownloadPlayResult` | Completion callback of the DS Download Play start (WFC_StartDownloadPlay): a nonzero result signals the link event and moves the link to its error phase; otherwise the child-indication task is queued, and if that fails the link is put into the error phase too (StartLinkChildIndicate already signalled it). |
| `StartLinkChildIndicate` | See function body; detailed semantics still to be documented. |

### [ov009_022222D0_part_02222E1C](../src/auto/ov009_022222D0_part_02222E1C.c)

Compiler: `2.0/sp1p6`. 2 functions, 360 bytes.

| Function | Description |
|---|---|
| `StartLinkSession` | Starts the single-card link session: does nothing while a link is already up (phases 4/5), otherwise registers the event handler on tasks 4 and 12, enters phase 4 and starts the connect task; a failure signals a link error. |
| `HandleLinkConnectTaskEvent` | Report a connection error or announce the local player when the link comes up. |

### [ov009_022222D0_part_0222304C](../src/auto/ov009_022222D0_part_0222304C.c)

Compiler: `2.0/sp1p6`. 2 functions, 44 bytes.

| Function | Description |
|---|---|
| `UpdateLinkPeerSlotTimer` | Per-frame per-peer-slot callback: count the slot's frames-left timer down and release the slot when it runs out. |
| `ClearLinkPeerSlotInUse` | Release a link peer slot by clearing its in-use flag. |

### [ov009_022222D0_part_02223244](../src/auto/ov009_022222D0_part_02223244.c)

Compiler: `2.0/sp1p6`. 2 functions, 76 bytes.

| Function | Description |
|---|---|
| `SendLinkStepCommand` | Queue the link's WFC link-step command (command 11), whose completion HandleLinkStepResult takes; returns 1 once queued, or signals the link error and returns 0. |
| `HandleLinkStepResult` | Completion handler of the link step command: a nonzero task state is passed on as the link event, otherwise the link moves on to the READY phase so the next setup step can start. |

### [ov009_02224284_part_02224284](../src/auto/ov009_02224284_part_02224284.c)

Compiler: `2.0/sp2p2`. 2 functions, 68 bytes.

| Function | Description |
|---|---|
| `IsLinkAnnouncePending` | Whether the single-card link is still announcing its players: 1 until the link phase reaches LINK_PHASE_FOUND, the point where the local player is picked and the player-list panels may animate. |
| `PickLinkPlayerSlot` | Move the link into its ready phase and pick one of the announced players at random: the chosen slot (1-based, a random bit of LINK_STATE_PLAYER_MASK) is stored in LINK_STATE_SELECTED_PLAYER and returned. |

### [ov009_02224284_part_022244C0](../src/auto/ov009_02224284_part_022244C0.c)

Compiler: `2.0/sp2p2`. 6 functions, 160 bytes.

| Function | Description |
|---|---|
| `ClearLinkResultFlags` | Clear every player slot's handled-result bit: all link results are pending again. |
| `SetLinkResultFlagMask` | Replace the link's handled-result mask with only `playerSlot`'s bit: the slot that has already handled its result, every other one still pending. |
| `SetLinkResultFlag` | Mark player slot `player`'s link result as handled. |
| `IsLinkResultFlagSet` | Whether the link result of player slot `player` has already been handled. |
| `ClearLinkResultFlag` | Clears the link-result bit of player slot `playerIndex` in gLinkState. |
| `ClearLinkConnectionDataFlag` | Stop forwarding the peer's connection-data blocks to the link's callback; the name label calls this as it restarts the download-play link. |

### [ov009_02224284_part_0222496C](../src/auto/ov009_02224284_part_0222496C.c)

Compiler: `2.0/sp2p2`. 2 functions, 56 bytes.

| Function | Description |
|---|---|
| `InitLinkReceiveSlot` | Clear a link receive-assembly slot: no packet bytes assembled and no pending packet. |
| `FreeLinkReceiveSlot` | Reset a link receive-assembly slot: free the packet it was piecing together (LINK_RECEIVER_PACKET) and clear the slot. Returns the slot. |

### [ov009_02224284_part_02224B8C](../src/auto/ov009_02224284_part_02224B8C.c)

Compiler: `2.0/sp2p2`. 14 functions, 528 bytes.

| Function | Description |
|---|---|
| `func_ov009_02224b8c` | See function body; detailed semantics still to be documented. |
| `SetLinkPacketHandler` | Install `handler` as the callback the overlay hands each received link packet to (LINK_STATE_PACKET_HANDLER); return the handler it replaces. |
| `func_ov009_02224bbc` | Set the callback told about each link channel command (LINK_STATE_RECEIVE_CALLBACK); returns the previous callback, so a caller can put it back. |
| `SetLinkPeerEventHandler` | Install `handler` as the link's peer connection-event callback (LINK_STATE_PEER_EVENT); returns the callback it replaces. |
| `SetLinkSendHandler` | Install `handler` as the callback told about each packet the link actor prepares to send (LINK_STATE_SEND_HANDLER); returns the previous callback. |
| `SetLinkCommandCallback` | Install `callback` as the callback offered each received link command packet (LINK_STATE_COMMAND_CALLBACK); return the callback it replaces. |
| `SetLinkMessageHandler` | Install `handler` as the handler offered every assembled link message packet (LINK_STATE_MESSAGE_HANDLER); return the handler it replaces. |
| `RequestLinkDownloadMode` | Ask the link layer to switch the session being set up into download play (`download` != 0) or normal play. Returns 0 when a link request has already arrived or the WFC command could not be queued (which puts the link in LINK_PHASE_ERROR), 1 once it is queued. |
| `PublishLinkPlayerRecord` | Publish this console's player record as the link's download-play data: give up (0) when a link request has already arrived; otherwise submit the data and report 1 once WFC queues it, or put the link in LINK_PHASE_ERROR and 0. |
| `RequestAddLinkEventListener` | Ask the link layer to install its event notifications (the worker in ov009_02223290 does the work, this checks the request gate first): 0 when a link request has already arrived or the install failed (which raises LINK_PHASE_ERROR), 1 once the listener is installed. |
| `RequestRemoveLinkEventListener` | Ask the link layer to uninstall its event notifications (the worker in ov009_02223290 does the work, this checks the request gate first): 0 when a link request has already arrived or the uninstall failed (which raises LINK_PHASE_ERROR), 1 once the listener is removed. |
| `AllocLinkPacket` | Allocate a link packet buffer of `size` bytes, aligned to 0x20; the returned pointer is the packet the link layer fills in. |
| `FreeLinkPacket` | Free a link packet block: its 12-byte header plus the payload it carries. |
| `WriteLinkPacketHeader` | Fill in the 12-byte link packet header at `packet` (tag, message id, the two 4-bit flags, recipient mask and payload length) and copy the payload in behind it; returns `packet`. |

### [ov010_02225F60_part_02225F60](../src/auto/ov010_02225F60_part_02225F60.c)

Compiler: `2.0/sp1p5`. 2 functions, 256 bytes.

| Function | Description |
|---|---|
| `Ov010_InitVoiceChat` | Initializes/starts the overlay 010 subsystem: allocates its working buffers, sets callbacks and enables it. |
| `TickVoiceStream` | Per-frame entry thunk: advance the voice-chat stream by tail-calling VoiceChat_Tick. |

### [ov010_02225F60_part_022260B8](../src/auto/ov010_02225F60_part_022260B8.c)

Compiler: `2.0/sp1p5`. 34 functions, 2,512 bytes.

| Function | Description |
|---|---|
| `Ov010_ShutdownVoiceChat` | Shut down the ov010 voice-chat link: stop its streamed sound and voice stream, clear the online session's voice-chat callback, reset the voice-chat session, then free the link's work buffer and mark the link closed. |
| `AllocAlignedBuffer` | Allocate a size-byte buffer aligned to `alignment` from the game heap (tail-call thunk; forwards to AllocGameHeap). |
| `FreeBuffer` | Free an allocation made by AllocAlignedBuffer (a NULL block is left alone). |
| `SetWebRequestError` | Store `error` as the last web request error and return the error recorded before it (the accessor is read first by the original). |
| `PollWebTransactionEntry` | Entry thunk: poll the online web transaction (tail-call thunk). |
| `SubmitWebRegisterRequest` | Submit the NAS player-registration request for the local profile, create the waiting indicator sprite of sOv010RegisterSpriteClass and mark online step 5. Returns 1 once the request is under way (or was already submitted), 0 when it failed; the status codes other than 0 and 3 are recorded as the web error. |
| `GetWebRequestError` | Return the code of the last failed online web request (0 when the last one succeeded); SetWebRequestError records it. |
| `ClearWebRequestError` | Reset the last web request error to 0 (no error). |
| `SubmitWebPutRequest` | Refresh the clock from the server, then send a put.asp request with the given fields and record its error: returns 0 when the request failed (statuses 1, 2, 7, 8 and 9), 1 once it is on its way. |
| `CompleteWebPutRequest` | Poll the web transaction of a profile PUT upload: report 1 while the put is still in flight (WEB_TXN_PUT_SENT); when it completes, record the server's date/time as the profile's sync time. An idle, failed or other-request transaction reports 0. |
| `SubmitWebPutRequestAndCreateSprite` | Submit a profile PUT request with the given fields and create the request's waiting sprite, owned by `owner`: returns 0 when the request could not be sent, else the new sprite's id. |
| `IsProfileSyncOverdue` | Whether the local profile's sync time is out of date: the server's time must be known and lie at least a minute (SERVER_TIME_RESYNC_SECONDS) after the time the profile was last synced. |
| `SendWebGetForKind` | Fills the request payload's kind marker for `kind`, submits it as a web GET request, and records any error status. Returns 0 when the kind is unknown. |
| `IsWebGetRequestPending` | Step of the get.asp request sprite: returns 1 while the request is still on its way (status GET_SENT) and 0 once it has completed or failed. On completion it records the current server date/time in the profile save block, so the elapsed age of the stored snapshot can be measured before the next request. |
| `SubmitWebGetRequestAndCreateSprite` | Submit a web GET request of `kind` for `playerId` with `field2` and the `payload` buffer, then create the request's waiting sprite owned by `owner`. Returns 0 when the request could not be sent, else the new sprite's id. |
| `HasWebGetRequestTimedOut` | Returns 1 once the server clock has run WEB_REQUEST_STALE_SECONDS past the time stored when the last get.asp request was answered (the profile save's +0x74 record), so the sprite waiting on that request may resume; 0 while the server time is unavailable or the record is still fresh. |
| `SubmitWebSyncRequest` | Refresh the clock from the server, then send a sync web request for `kind`, `playerId` and `recordCount` with `payload` and record its error: returns 0 when the request failed (statuses 1, 2, 7, 8 and 9), 1 once it is on its way. |
| `CompleteWebSyncRequest` | Poll the web transaction of a record sync request: report 1 while the sync is still in flight (WEB_TXN_SYNC_SENT); when it completes, record the server's date/time as the profile's sync time. An idle, failed or other-request transaction reports 0. |
| `SubmitWebSyncRequestAndCreateSprite` | Submit a web sync request of `kind` for `playerId` over `recordCount` records with `payload`, then create its waiting sprite owned by `owner`. Returns 0 when the request could not be sent, else the new sprite's id. |
| `IsProfileSyncOverdueAlt` | Copy of IsProfileSyncOverdue used by the record-sync wait state: whether the profile's sync time is out of date, that is the server's time is known and lies at least a minute (SERVER_TIME_RESYNC_SECONDS) after the time of the last sync. |
| `Ov010_GetWebTransactionStatus` | Entry thunk: read the online web transaction's status (tail-call thunk). |
| `GetOnlinePlayerTotal` | Number of online players (the player records) reported by the last web response; -1 when the response is not usable, and its status is then recorded as the web error. |
| `Ov010_GetWebPlayerEntry` | Read player record `index` of the last get.asp reply into `entry`: returns 1 when it was read, 0 otherwise, recording any nonzero status as the web error. |
| `GetOnlinePlayerCount` | Read the number of players online from the current web response: return the count when the read succeeds (status 0), otherwise -1, recording the read's status as the web error. |
| `FinishWebRegisterRequest` | Tear down a submitted NAS player registration: if online step 5 is not pending, report it done; otherwise free the pending web request, drop the waiting-indicator sprite, record any teardown error and clear the step. Returns 1 on success, 0 when tearing the request down failed. |
| `Ov010RegisterSprite_Destructor` | Non-deleting destructor of the online register-waiting sprite (slot 0 of sOv010RegisterSpriteVtable): the sprite owns nothing, so this is empty. |
| `Ov010RegisterSprite_Delete` | Deleting destructor of the online register-waiting sprite (slot 1 of sOv010RegisterSpriteVtable): the sprite owns nothing, so only free it. |
| `Ov010_AllocBlock` | Heap-allocator callback: allocate `size` bytes aligned to `alignment` from the game heap (the callback's heap handle is unused). |
| `Ov010_FreeBlock` | Free the heap block `block`, ignoring a null pointer. |
| `ResetOnlinePlayerRecord` | Reinitialize a 0x6C-byte online player record: clear its name area, mark it not connected with no player id, default its rating to RATING_DEFAULT, set the per-slot state bytes to their unset values and clear its network panel record. The void-returning twin of InitOnlinePlayerRecord. |
| `InitOnlinePlayerRecord` | Prepare a 0x6C-byte online player record for a new player: mark it not connected with no player id, default its skill rating to RATING_DEFAULT, set the per-slot state bytes to their unset values, and clear the name area and the network panel record that follows it. |
| `CopyPlayerNameToStatus` | Copy the local player's name into the online local-player status record, ahead of the status flags the session fills in. |
| `CopyLocalPlayerPanel` | Copy `size` bytes of a network panel record from `source` into the local player status record's ONLINE_PLAYER_PANEL block. |
| `FreeOnlinePacketQueue` | Free every queued packet node of the outbound queue `queue`, then reset its head, tail and count, with interrupts disabled so a producer cannot enqueue while the list is being unlinked. |

### [ov010_02228D1C_part_02228D1C](../src/auto/ov010_02228D1C_part_02228D1C.c)

Compiler: `2.0/sp1p5`. 1 function, 44 bytes.

| Function | Description |
|---|---|
| `CreateOnlineSessionObject` | Create the online session's sprite object (owned by `owner`) once the session's work block has been allocated (OV010_FLAG_STARTED); do nothing before that. |

### [ov010_02228D1C_part_02229438](../src/auto/ov010_02228D1C_part_02229438.c)

Compiler: `2.0/sp1p5`. 13 functions, 464 bytes.

| Function | Description |
|---|---|
| `SetOnlineScoreCallback` | Install `callback` as the online session's matchmaking score callback (OV010_SESSION_SCORE_CALLBACK); returns the callback it replaces. |
| `Ov010_SetMatchEventCallback` | Install `callback` as the running online match's event callback (OV010_SESSION_CALLBACK) and return the callback it replaces. |
| `Ov010_SetMatchCallback` | Install `callback` as the online session's match event handler (OV010_SESSION_MATCH_CALLBACK) and return the callback it replaces. |
| `Ov010_SetPeerJoinedCallback` | Install `callback` as the online session's peer-joined callback (OV010_SESSION_PEER_JOINED_CALLBACK); returns the callback it replaces. |
| `Ov010_SetSendCallback` | Install `callback` as the online session's outgoing-packet callback (OV010_SESSION_SEND_CALLBACK); returns the callback it replaces. |
| `Ov010_SetReceiveHandler` | Install `handler` as the online session's received-packet handler (OV010_SESSION_RECEIVE_HANDLER, offered each packet from a channel's receive queue); returns the handler it replaces. |
| `SetOnlineMessageHandler` | Install `handler` as the online session's assembled-message handler (OV010_SESSION_MESSAGE_HANDLER); returns the handler it replaces. |
| `Ov010Online_CanLeaveSession` | See function body; detailed semantics still to be documented. |
| `Ov010Online_LeaveMatch` | Leave the running online match: clear the session's match flag, publish the local player's record to the peers and close the match connection. |
| `Ov010Online_RequestMatchStart` | Ask the network layer to start the online match from the ready screen: drop the previous match's running flag, publish the local player's record to the peers and request the start (the empty callback acknowledges nothing). |
| `Ov010_AllocBlock32` | Allocate `size` bytes from the online overlay's heap, 32-byte aligned: the block every queued online packet and session record is built in. |
| `Ov010Online_FreePacket` | Free a queued online packet: its payload bytes plus the 12-byte header. |
| `Ov010Online_InitPacketHeader` | Write a queued online packet's 12-byte header (magic, kind, channel/flags nibbles, id and payload size), then copy `size` payload bytes in after it. |

### [ov010_02228D1C_part_02229A08](../src/auto/ov010_02228D1C_part_02229A08.c)

Compiler: `2.0/sp1p5`. 19 functions, 772 bytes.

| Function | Description |
|---|---|
| `GetOnlineTransportPlayerId` | See function body; detailed semantics still to be documented. |
| `GetOnlineLocalPlayerSlot` | Player slot of this console in the online match, as recorded by the connection layer (0 until the peer link comes up). |
| `GetOnlinePeerMask` | One bit per player slot of the peers in the online session's active connection list, as a 16-bit mask; 0 when no session is running. |
| `GetLinkPlayerCount` | Number of players in a DS local/wireless link session (always two). |
| `GetConnectedPlayerCount` | Number of players in the current online session (see GetNetSessionPlayerCount), narrowed to its low byte. |
| `ClearOnlineEventFlags` | Clear the online session's pending event flags: one bit per player whose connection changed (OV010_SESSION_CHANGED_PLAYERS). |
| `GetOnlineEventFlags` | The online session's pending per-player change flags: one bit per player whose connection changed (OV010_SESSION_CHANGED_PLAYERS), cleared by ClearOnlineEventFlags once the app has handled them. |
| `StageOnlineLocalPlayerRecord` | Online overlay's Link_SendPacket path: stage a buffer of `size` bytes as this console's player panel in the online local-player record. |
| `PublishLocalPlayerStatus` | Publish the local player's status: while matchmaking has started, store it in the online player record array; once the session is running, also record it under the local player's id and broadcast it to every peer. |
| `GetLocalPlayerStatus` | The local player's online status record (gLocalPlayerStatus), a 44-byte ONLINE_PLAYER_RECORD. |
| `GetOnlinePlayerRecord` | Online player record of `playerId`: NULL when that player is not a connected peer or its record is not marked connected. |
| `GetOnlinePlayerSlot` | Address of the online player record kept for player slot `slotIndex`. |
| `CopyOnlineLocalPlayerRecord` | Copy the local player's network panel record (the ONLINE_PLAYER_PANEL block of the player status) into `buffer`, `length` bytes, and return `buffer`; 0 when there is no local player status. |
| `GetActiveOnlinePlayerRecord` | Network panel record of the active online player (the record of the player this console plays as), or NULL when that player has no connected record. |
| `CopyActiveOnlinePlayerRecord` | Copy the network panel record (the ONLINE_PLAYER_PANEL block) of player `playerId` into `buffer`, `length` bytes, and return `buffer`; 0 when that player has no connected record. |
| `IsOnlineSessionHost` | Whether this console is the online session's host: the host is the transport player with id 0 (see IsOnlineGuest for the other side of the check). |
| `IsOnlineGuest` | Whether this console joins the online session as a guest rather than hosting it: any transport player id other than 0 (see IsOnlineSessionHost). |
| `Ov010Online_SubmitStartRecord` | Fills the online match-start record for match `matchId`: marks this console's acknowledgement bit, records it as the session's start record and, when this console is the host, sends the start request to the peers. |
| `Ov010Online_IsStartAcknowledged` | Reports whether the online match-start request has been acknowledged by every connected player: there must be a start record whose ack mask covers the connected peers, the session must be running, there must be no network error and this console must be connected as player 0. When that is not the case, the session's host re-sends the pending start packet to everyone. |

## Checkpoint 08 additions

`VoiceChat_ConnectPeer` now links from matched C with the corrected original call target. The 1,002 additional assembly-linked functions are indexed by `assembly_code_map_08.json`; existing C drafts are retained and their semantic interpretation is not implied by an assembly match. See [assembly and data guide](ASSEMBLY_AND_DATA.md).
