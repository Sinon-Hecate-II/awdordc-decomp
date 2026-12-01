# Data catalog — checkpoint 07

This catalog records the **137 newly linked data allocations** in this checkpoint. The section, byte extent and placement passed the full ROM/module/symbol checks. For BSS, the declaration reconstructs zero-initialised storage, not necessarily its internal layout. Examples of referencing functions come from original code relocations; the list is not exhaustive and an absent reference does not imply unused data. Names are reverse-engineering labels.

## Data interpretation

AES forward and inverse lookup tables were generated from Rijndael GF(2^8) arithmetic, the S-box and MixColumns coefficients. The MD5 constants use `floor(2^32 * abs(sin(i)))` for i = 1 through 64. ASCII tables map the 128 ASCII codes to uppercase/lowercase. These initialised tables were independently checked against the original values before linking.

## Initialised data and read-only tables

| Symbol | Address | Section | Bytes | Meaning |
|---|---|---|---:|---|
| [`gAesTe0`](../src/auto/data_gAesTe0.c) | `0218D678` | `.rodata` | 1,024 | AES forward round table 0, generated from GF(2^8) and the Rijndael S-box. |
| [`gAesTe1`](../src/auto/data_gAesTe1.c) | `0218DA78` | `.rodata` | 1,024 | AES forward round table 1, generated from GF(2^8) and the Rijndael S-box. |
| [`gAesTe2`](../src/auto/data_gAesTe2.c) | `0218DE78` | `.rodata` | 1,024 | AES forward round table 2, generated from GF(2^8) and the Rijndael S-box. |
| [`gAesTe3`](../src/auto/data_gAesTe3.c) | `0218E278` | `.rodata` | 1,024 | AES forward round table 3, generated from GF(2^8) and the Rijndael S-box. |
| [`gAesSbox`](../src/auto/data_gAesSbox.c) | `0218E678` | `.rodata` | 1,024 | AES forward S-box replicated across four byte lanes. |
| [`gAesTd2`](../src/auto/data_gAesTd2.c) | `0218CA78` | `.rodata` | 1,024 | AES inverse round table Td2, generated using inverse S-box and inverse MixColumns. |
| [`gAesTd3`](../src/auto/data_gAesTd3.c) | `0218CE78` | `.rodata` | 1,024 | AES inverse round table Td3, generated using inverse S-box and inverse MixColumns. |
| [`gAesTd0`](../src/auto/data_gAesTd0.c) | `0218EA78` | `.rodata` | 1,024 | AES inverse round table Td0, generated using inverse S-box and inverse MixColumns. |
| [`gAesTd1`](../src/auto/data_gAesTd1.c) | `0218EE78` | `.rodata` | 1,024 | AES inverse round table Td1, generated using inverse S-box and inverse MixColumns. |
| [`gAesInvSbox`](../src/auto/data_gAesInvSbox.c) | `0218D278` | `.rodata` | 1,024 | AES inverse S-box replicated across four byte lanes. |
| [`gMd5Constants`](../src/auto/data_gMd5Constants.c) | `020FB0E4` | `.data` | 256 | MD5 RFC 1321 constants: floor(2^32 * abs(sin(i))), i=1..64. |
| [`gOv001Md5Padding`](../src/auto/data_gOv001Md5Padding.c) | `0218FE68` | `.data` | 64 | MD5 message padding block, one set bit followed by zeros. |
| [`gAsciiLower`](../src/auto/data_gAsciiLower.c) | `020EAC40` | `.rodata` | 128 | ASCII lowercase conversion lookup. |
| [`gAsciiUpper`](../src/auto/data_gAsciiUpper.c) | `020EACC0` | `.rodata` | 128 | ASCII uppercase conversion lookup. |

## Zero-initialised storage

| Symbol | Address | Bytes | Known role / example original references |
|---|---|---:|---|
| [`gBattleMapBuffer`](../src/auto/data_gBattleMapBuffer.c) | `02144F98` | 28,684 | Backing storage for the battle map; see battle_map.h. Do not assume every field in this allocation is typed. References: `ResetCurrentMapBlocks`. |
| [`g3DSpriteObjectPool`](../src/auto/data_g3DSpriteObjectPool.c) | `021583E0` | 14,848 | 3D sprite object backing pool. References: `ApplyToSpriteClass`, `ApplyToSpriteClassOnCurrentEngine`, `DeleteFrameCallbackTask`. |
| [`gCampaignMapHeaders`](../src/auto/data_gCampaignMapHeaders.c) | `02164D64` | 12,892 | Campaign map header storage; individual record layout requires further verification. References: `ClearCampaignMapHeaders`, `GetCampaignMapHeader`, `GetMapRecord`. |
| [`gSaveRecordList`](../src/auto/data_gSaveRecordList.c) | `0213F664` | 5,044 | Named storage; internal fields not yet verified. References: `GetSaveRecordList`. |
| [`gMapCellCornerA`](../src/auto/data_gMapCellCornerA.c) | `02142EBC` | 3,840 | First per-cell corner buffer; element format remains provisional. References: `ClearMapRenderBuffers`, `DrawMap`, `func_020778cc`. |
| [`gMapCellCornerB`](../src/auto/data_gMapCellCornerB.c) | `02143DBC` | 3,840 | Second per-cell corner buffer; element format remains provisional. References: `ClearMapRenderBuffers`, `DrawMap`, `func_0207843c`. |
| [`gMapMoveRangeFlags`](../src/auto/data_gMapMoveRangeFlags.c) | `02141008` | 1,920 | Map movement-range flag storage. References: `BuildMapCellShades`, `BuildMoveRangeFlags`, `ClearMapRenderBuffers`. |
| [`gMapCellShades`](../src/auto/data_gMapCellShades.c) | `02141788` | 1,920 | Named storage; internal fields not yet verified. References: `BuildMapCellShades`, `ClearMapRenderBuffers`, `DrawMap`. |
| [`gMapCellCodes`](../src/auto/data_gMapCellCodes.c) | `02141F08` | 1,920 | Named storage; internal fields not yet verified. References: `BuildMapCellCodes`, `ClearMapRenderBuffers`, `DrawMap`. |
| [`gMapCellCornerColors`](../src/auto/data_gMapCellCornerColors.c) | `02142688` | 2,100 | Named storage; internal fields not yet verified. References: `ClearMapRenderBuffers`, `Map_SubmitCellQuads`, `PinMapCellCorners`. |
| [`gSpriteSlots`](../src/auto/data_gSpriteSlots.c) | `0215C45C` | 5,100 | Named storage; internal fields not yet verified. References: `AddSpriteSlot`, `CloseAllActiveSpriteSlots`, `DrawSpriteSlots`. |
| [`gSoundCommandNodes`](../src/auto/data_gSoundCommandNodes.c) | `0212E300` | 3,360 | Sound command node pool. References: `InitSoundCommandQueue`, `Sound_FlushCommands`. |
| [`gSoundWork`](../src/auto/data_gSoundWork.c) | `0212F020` | 2,760 | Named storage; internal fields not yet verified. References: `InitSoundCommandQueue`. |
| [`gSaveManager`](../src/auto/data_gSaveManager.c) | `0213EA18` | 3,148 | Save manager storage; see callers for offsets before introducing a struct. References: `DeleteSaveRecord`, `GetSaveRecordSize`, `LoadSaveRecord`. |
| [`gSessionPlayerValue`](../src/auto/data_gSessionPlayerValue.c) | `0213D3C4` | 1,840 | Named storage; internal fields not yet verified. References: `Qr2AppendGameKey`, `func_0203be54`, `func_0203bf80`. |
| [`gSaveRecordBuffer`](../src/auto/data_gSaveRecordBuffer.c) | `0215DEEC` | 1,784 | Named storage; internal fields not yet verified. References: `GetSaveRecordBuffer`, `LoadGameSettings`, `SaveGameSettings`. |
| [`gWfcConnectionData`](../src/auto/data_gWfcConnectionData.c) | `02156E64` | 2,000 | Named storage; internal fields not yet verified. References: `IsWfcLinkActive`. |
| [`g3DSpriteLayerTilesSub`](../src/auto/data_g3DSpriteLayerTilesSub.c) | `0214ECDC` | 5,432 | Named storage; internal fields not yet verified. References: `Apply3DSpriteLayout`. |
| [`gAiInfluenceMap`](../src/auto/data_gAiInfluenceMap.c) | `021E0A58` | 1,288 | AI influence workspace. The score/coordinate interpretation needs further recovery. References: `AddUnitThreatInfluence`, `BuildAiInfluenceMaps`, `CellMoveScore`. |
| [`gAiRangeLayer`](../src/auto/data_gAiRangeLayer.c) | `021E0F60` | 1,288 | AI range workspace, separate from influence scores. References: `BuildAiRangeLayer`, `BuildAiThreatMap`, `ExpandAiRangeNode`. |
| [`gAiProductionSiteAreaBitmap`](../src/auto/data_gAiProductionSiteAreaBitmap.c) | `021DF918` | 164 | Named storage; internal fields not yet verified. References: `GetAiTargetScore`, `func_ov000_02181c88`. |
| [`gAiSafeDirectRangeBitmap`](../src/auto/data_gAiSafeDirectRangeBitmap.c) | `021DF9BC` | 164 | Named storage; internal fields not yet verified. References: `GetAiTargetScore`, `IsValidMoveCell`, `func_ov000_02181c88`. |
| [`gAiIndirectRangeBitmap`](../src/auto/data_gAiIndirectRangeBitmap.c) | `021DFBA8` | 164 | Named storage; internal fields not yet verified. References: `CellMoveScore`, `GetAiTargetScore`, `SelectDirectAttackAction`. |
| [`gAiSafeIndirectRangeBitmap`](../src/auto/data_gAiSafeIndirectRangeBitmap.c) | `021DFC4C` | 164 | Named storage; internal fields not yet verified. References: `GetAiTargetScore`, `IsValidMoveCell`, `func_ov000_02181c88`. |
| [`gAiRangeBitmap`](../src/auto/data_gAiRangeBitmap.c) | `021DFCF0` | 164 | Named storage; internal fields not yet verified. References: `CellMoveScore`, `GetAiTargetScore`, `ScoreMapCellNear`. |
| [`gUnitKindScores`](../src/auto/data_gUnitKindScores.c) | `021DF8AC` | 108 | Named storage; internal fields not yet verified. References: `SelectScoredUnitForTarget`, `SelectUnitForTargetCandidate`, `func_ov000_021a7610`. |
| [`gAiUnitList`](../src/auto/data_gAiUnitList.c) | `021DF824` | 68 | Named storage; internal fields not yet verified. References: `BuildAiRole1UnitList`, `BuildScoredAiRole1ResumeList`, `BuildScoredAiRole1UnitList`. |
| [`gAiUnitScores`](../src/auto/data_gAiUnitScores.c) | `021DF868` | 68 | Named storage; internal fields not yet verified. References: `ScoreAiUnitsByAttackRange`, `ScoreAiUnitsByHp`, `ScoreAiUnitsByHpAndTarget`. |
| [`gAiUnitActionContext`](../src/auto/data_gAiUnitActionContext.c) | `021DF604` | 64 | AI unit-action workspace. References: `AbortAiUnitAction`, `PickAiUnitAction`, `SetMapCursor`. |
| [`gAiUnitLoadCounts`](../src/auto/data_gAiUnitLoadCounts.c) | `021DF7E4` | 64 | Named storage; internal fields not yet verified. References: `ClearAiUnitLoadCounts`, `func_ov000_021895bc`, `func_ov000_02191970`. |
| [`gOv001RoomRecords`](../src/auto/data_gOv001RoomRecords.c) | `02191840` | 640 | Named storage; internal fields not yet verified. References: `Ov001_HandleRoomData`, `Ov001_HandleRoomSetup`. |
| [`gRoomRecord6`](../src/auto/data_gRoomRecord6.c) | `02192198` | 968 | Named storage; internal fields not yet verified. References: `BuildRoomSetupPacket`. |
| [`gRoomTeamA`](../src/auto/data_gRoomTeamA.c) | `02191EC8` | 304 | Named storage; internal fields not yet verified. References: `BuildRoomSetupPacket`. |
| [`gRoomTeamB`](../src/auto/data_gRoomTeamB.c) | `02191FF8` | 304 | Named storage; internal fields not yet verified. References: `BuildRoomSetupPacket`. |
| [`gWhConnRecord`](../src/auto/data_gWhConnRecord.c) | `02192620` | 192 | Named storage; internal fields not yet verified. References: `func_ov001_0216d394`. |
| [`gWhState`](../src/auto/data_gWhState.c) | `02192790` | 80 | Named storage; internal fields not yet verified. References: `Ov001_CloseWhSession`, `WhAdvanceConnectionState`, `WhBeginWirelessConnection`. |
| [`gOv001LocalizedPath`](../src/auto/data_gOv001LocalizedPath.c) | `02193CD0` | 64 | Named storage; internal fields not yet verified. References: `Ov001_GetLocalizedFileName`. |
| [`gVramBankGrants`](../src/auto/data_gVramBankGrants.c) | `02193E70` | 52 | Named storage; internal fields not yet verified. References: `GxReleaseAllBankGrants`, `func_ov001_0218c4c0`. |
| [`gWhConnTaskState`](../src/auto/data_gWhConnTaskState.c) | `02192740` | 40 | Named storage; internal fields not yet verified. References: `WhConnTaskAdvance`, `WhConnTaskBeginConnection`, `WhConnTaskProcessConnectStep`. |
| [`gWhConnTaskQueue`](../src/auto/data_gWhConnTaskQueue.c) | `02192600` | 32 | Named storage; internal fields not yet verified. References: `Ov001_StartWirelessWorker`, `WhConnTaskPostMessage`, `WhConnTaskPostMessage2`. |
| [`gOv001ScreenState`](../src/auto/data_gOv001ScreenState.c) | `02193D2C` | 32 | Named storage; internal fields not yet verified. References: `Ov001_GetConnectEntryId`, `Ov001_GetLanguage`, `Ov001_GetNameEntryMode`. |
| [`gOv001Tasks`](../src/auto/data_gOv001Tasks.c) | `02193EA4` | 28 | Named storage; internal fields not yet verified. References: `Ov001_AddTaskNode`, `Ov001_FreeTasks`, `Ov001_InitTasks`. |
| [`gLinkTransferData`](../src/auto/data_gLinkTransferData.c) | `022270E0` | 1,728 | Named storage; internal fields not yet verified. References: `StartLinkSession`, `StartLinkTransfer`. |
| [`gLinkCommandChannelWork`](../src/auto/data_gLinkCommandChannelWork.c) | `022277A0` | 1,284 | Named storage; internal fields not yet verified. References: `StartLinkCommandChannel`. |
| [`gLinkPlayers`](../src/auto/data_gLinkPlayers.c) | `02226B40` | 384 | Named storage; internal fields not yet verified. References: `ClearPlayerActive`, `GetActiveLinkPlayerSlot`, `GetLinkPlayerSlot`. |
| [`gLinkConnectionData`](../src/auto/data_gLinkConnectionData.c) | `02226A80` | 192 | Named storage; internal fields not yet verified. References: `StartDownloadPlayLinkConnection`, `func_ov009_02222f84`, `func_ov009_02223078`. |
| [`gLinkPeerSlots`](../src/auto/data_gLinkPeerSlots.c) | `02226CC0` | 192 | Link peer-slot storage; see ov009_link.h. References: `GetLinkPlayerUnit`, `PrepareLinkRequest`, `func_ov009_02222348`. |
| [`gLinkTransferExtra`](../src/auto/data_gLinkTransferExtra.c) | `02227000` | 176 | Named storage; internal fields not yet verified. References: `SendLinkChannelData`, `StartLinkSession`, `StartLinkTransfer`. |
| [`gLinkState`](../src/auto/data_gLinkState.c) | `022268E0` | 128 | Named storage; internal fields not yet verified. References: `AddLinkEventListener`, `BroadcastLinkPlayerInfo`, `ClearLinkAnnounceInFlight`. |
| [`gLinkDownloadHeader`](../src/auto/data_gLinkDownloadHeader.c) | `022269E0` | 64 | Named storage; internal fields not yet verified. References: `ResetLinkQueues`, `StageLinkLocalPlayerRecord`, `StartLinkDownloadPlay`. |
| [`gLinkLocalPlayerInfo`](../src/auto/data_gLinkLocalPlayerInfo.c) | `02226A20` | 32 | Named storage; internal fields not yet verified. References: `AnnounceLinkPlayer`, `GetLinkLocalPlayerInfo`, `StageLinkLocalPlayerRecord`. |
| [`gLinkConnectionExtraData`](../src/auto/data_gLinkConnectionExtraData.c) | `02226FE0` | 32 | Named storage; internal fields not yet verified. References: `PrepareLinkRequest`, `SetLinkPlayerName`, `StartDownloadPlayLinkConnection`. |
| [`gLinkPacketBuffers`](../src/auto/data_gLinkPacketBuffers.c) | `0222CFA0` | 1,816 | Online packet buffer storage; see online_link.h. References: `Link_BuildNextPacket`, `VoiceStream_SendAudio`. |
| [`gVoiceCodecSampleBuffer`](../src/auto/data_gVoiceCodecSampleBuffer.c) | `0222D974` | 1,088 | Voice codec sample workspace; exact element format remains provisional. References: `VoiceCodec_LoadSampleBuffer`, `VoiceCodec_NormalizePayload`. |
| [`gLinkChannelStates`](../src/auto/data_gLinkChannelStates.c) | `0222C998` | 444 | Named storage; internal fields not yet verified. References: `Link_PullChannelPacket`, `VoiceChat_AttachContext`, `VoiceChat_RemoveChannel`. |
| [`gOv010PlayerRecords`](../src/auto/data_gOv010PlayerRecords.c) | `0222F02C` | 432 | Named storage; internal fields not yet verified. References: `GetOnlinePlayerRecord`, `GetOnlinePlayerSlot`, `Ov010Online_InitSession`. |
| [`gStreamSoundPlayer`](../src/auto/data_gStreamSoundPlayer.c) | `0222EE14` | 92 | Named storage; internal fields not yet verified. References: `StartStreamSoundChannels`, `StartStreamedVoice`, `StopStreamedVoice`. |
| [`gLocalPlayerStatus`](../src/auto/data_gLocalPlayerStatus.c) | `0222EFC0` | 44 | Named storage; internal fields not yet verified. References: `GetLocalPlayerStatus`, `Ov010Online_InitSession`, `Ov010Online_LeaveMatch`. |
| [`gVoiceLinkState`](../src/auto/data_gVoiceLinkState.c) | `0222D8B4` | 36 | Named storage; internal fields not yet verified. References: `VoiceLink_AllocContext`, `VoiceLink_BroadcastPacket`, `VoiceLink_CheckTimeout`. |
| [`gStreamVoiceState`](../src/auto/data_gStreamVoiceState.c) | `0222EDD8` | 32 | Named storage; internal fields not yet verified. References: `DisableVoiceStream`, `EnableVoiceStream`, `IsVoiceDataReady`. |
| [`gOv010OnlineSession`](../src/auto/data_gOv010OnlineSession.c) | `0222EEE0` | 40 | Named global session storage; the pointed-to work block has separately documented offsets in online_link.h. References: `ClearOnlineEventFlags`, `GetOnlineEventFlags`, `GetOnlineLocalPlayerSlot`. |
| [`gIdleThread`](../src/auto/data_gIdleThread.c) | `0212DCB4` | 192 | Named storage; internal fields not yet verified. References: `SetThreadPriority`, `func_02005968`. |
| [`gSoundCommandBuffer`](../src/auto/data_gSoundCommandBuffer.c) | `0212E080` | 640 | Sound command staging buffer. References: `InitSoundCommandQueue`. |
| [`gSoundChannelCallbacks`](../src/auto/data_gSoundChannelCallbacks.c) | `0212FB00` | 96 | Eight 12-byte timer callback entries (callback, argument, generation); see sound.h. References: `ClearSoundChannelCallbacks`, `Sound_DispatchChannelCallback`, `Sound_InvalidateChannelCallback`. |
| [`gFifoMessageHandlers`](../src/auto/data_gFifoMessageHandlers.c) | `0212FB68` | 128 | Named storage; internal fields not yet verified. References: `FifoReceiveHandler`, `InitArm7Link`, `SetFifoMessageHandler`. |
| [`gCardArchive`](../src/auto/data_gCardArchive.c) | `0212FC14` | 92 | Named storage; internal fields not yet verified. References: `BuildFileRange`, `InitCardArchive`, `LoadCardArchiveIndex`. |
| [`gSaveDeviceCommand`](../src/auto/data_gSaveDeviceCommand.c) | `02130420` | 544 | Named storage; internal fields not yet verified. References: `SaveDevice_FinishTransfer`, `SaveDevice_StartTransferDma`, `StartCardArchiveRead`. |
| [`gWfcRequestBuffer`](../src/auto/data_gWfcRequestBuffer.c) | `02131100` | 128 | Named storage; internal fields not yet verified. References: `WFC_SubmitDownloadData`. |
| [`gDownloadSendState`](../src/auto/data_gDownloadSendState.c) | `021311A0` | 64 | Named storage; internal fields not yet verified. References: `DownloadBeginPacket`, `DownloadBeginRoster`, `DownloadQueueFile`. |
| [`gMbTask`](../src/auto/data_gMbTask.c) | `02136D80` | 232 | Named storage; internal fields not yet verified. References: `Mb_BootInit`. |
| [`gTcpResetSocket`](../src/auto/data_gTcpResetSocket.c) | `02137390` | 68 | Named storage; internal fields not yet verified. References: `TcpSendReset`. |
| [`gTcpResetConn`](../src/auto/data_gTcpResetConn.c) | `021373D4` | 100 | Named storage; internal fields not yet verified. References: `TcpSendReset`. |
| [`gNetworkTask`](../src/auto/data_gNetworkTask.c) | `02137438` | 192 | Named storage; internal fields not yet verified. References: `IsNetworkTaskFinished`, `NetworkStopWorkers`, `SetNetworkThreadPriority`. |
| [`gNetReceiveThread`](../src/auto/data_gNetReceiveThread.c) | `021374F8` | 192 | Named storage; internal fields not yet verified. References: `NetworkStopWorkers`, `SetNetworkThreadPriority`, `TcpSendSegment`. |
| [`gHostName`](../src/auto/data_gHostName.c) | `02138BBC` | 260 | Named storage; internal fields not yet verified. References: `ghiResolveHostname`. |
| [`gTlsSessionCache`](../src/auto/data_gTlsSessionCache.c) | `02138CC8` | 368 | Named storage; internal fields not yet verified. References: `ClearTlsSessionCache`, `TlsRestoreSession`, `TlsRestoreSessionById`. |
| [`gVoicePool`](../src/auto/data_gVoicePool.c) | `0213B2C4` | 1,088 | Named storage; internal fields not yet verified. References: `Sound_FadeOutAllVoices`, `Sound_InitVoices`. |
| [`gSoundChannelMixVolumes`](../src/auto/data_gSoundChannelMixVolumes.c) | `0213B724` | 1,120 | Named storage; internal fields not yet verified. References: `Sound_SetChannelMixVolume`. |
| [`gSoundSegmentOffsets`](../src/auto/data_gSoundSegmentOffsets.c) | `0213BB94` | 64 | Named storage; internal fields not yet verified. References: `Sound_StartSegment`. |
| [`gSoundCommandQueue`](../src/auto/data_gSoundCommandQueue.c) | `0213BC5C` | 64 | Named storage; internal fields not yet verified. References: `StopStreamVoice`. |
| [`gStreamVoice`](../src/auto/data_gStreamVoice.c) | `0213BC9C` | 1,460 | Named storage; internal fields not yet verified. References: `StopStreamChannels`, `StopStreamVoice`, `UpdateStreamVoiceVolume`. |
| [`gSoundRequestPool`](../src/auto/data_gSoundRequestPool.c) | `0213C2C0` | 384 | Named storage; internal fields not yet verified. References: `Sound_StartWorker`. |
| [`gSoundWorker`](../src/auto/data_gSoundWorker.c) | `0213C440` | 1,224 | Named storage; internal fields not yet verified. References: `Sound_QueueSegment`, `Sound_StartWorker`. |
| [`gSoundPlayerSlots`](../src/auto/data_gSoundPlayerSlots.c) | `0213C92C` | 1,492 | Four sound player slots, stride 0x174, with the surrounding pool storage. See sound.h; do not infer the trailing fields. References: `InitSoundPlayerSlots`, `Sound_AcquirePlayer`, `Sound_StartWorker`. |
| [`gSoundDecodeState`](../src/auto/data_gSoundDecodeState.c) | `0213CF00` | 512 | Named storage; internal fields not yet verified. References: `Sound_StartWorker`. |
| [`gPlayerConnections`](../src/auto/data_gPlayerConnections.c) | `0213D200` | 128 | Named storage; internal fields not yet verified. References: `FindFreePlayerSlot`, `FindPlayerConnection`, `GetPlayerConnectionSlot`. |
| [`gPlayerPeers`](../src/auto/data_gPlayerPeers.c) | `0213D280` | 256 | Named storage; internal fields not yet verified. References: `GetPlayerPeer`, `ResetPlayerSlots`. |
| [`gOverrideDnsName`](../src/auto/data_gOverrideDnsName.c) | `0213DBE0` | 64 | Named storage; internal fields not yet verified. References: `InitServiceAvailabilityQuery`. |
| [`gServiceNameBuffer`](../src/auto/data_gServiceNameBuffer.c) | `0213DC20` | 64 | Named storage; internal fields not yet verified. References: `InitServiceAvailabilityQuery`, `NatNeg_ResolveServerAddress`, `NatNeg_SendInitRequests`. |
| [`gGpiProfileScratch`](../src/auto/data_gGpiProfileScratch.c) | `0213DD10` | 512 | Named storage; internal fields not yet verified. References: `gpiGetInfoField`. |
| [`gSessionGameName`](../src/auto/data_gSessionGameName.c) | `0213DF10` | 256 | Named storage; internal fields not yet verified. References: `InitNetSession`. |
| [`gSessionGamePassword`](../src/auto/data_gSessionGamePassword.c) | `0213E010` | 256 | Named storage; internal fields not yet verified. References: `InitNetSession`. |
| [`gNatNegRecvBuffer`](../src/auto/data_gNatNegRecvBuffer.c) | `0213E158` | 512 | Named storage; internal fields not yet verified. References: `UpdateNatNegPeer`. |
| [`gMasterHostOverride`](../src/auto/data_gMasterHostOverride.c) | `0213E370` | 64 | Named storage; internal fields not yet verified. References: `Qr2_CreateConnection`. |
| [`gQr2RecvBuffer`](../src/auto/data_gQr2RecvBuffer.c) | `0213E3B0` | 256 | Named storage; internal fields not yet verified. References: `Qr2_ReadPackets`. |
| [`gSocketEventCallbacks`](../src/auto/data_gSocketEventCallbacks.c) | `0213E4D4` | 256 | Named storage; internal fields not yet verified. References: `FlushSocketCallbacks`. |
| [`gStreamMutexes`](../src/auto/data_gStreamMutexes.c) | `0213E61C` | 72 | Named storage; internal fields not yet verified. References: `FlushSocketCallbacks`, `GetFilePosition`, `ReadFileData`. |
| [`gStreamMutexStdout`](../src/auto/data_gStreamMutexStdout.c) | `0213E664` | 96 | Named storage; internal fields not yet verified. References: `StdoutPrintf`. |
| [`gSaveListState`](../src/auto/data_gSaveListState.c) | `02140A18` | 1,368 | Named storage; internal fields not yet verified. References: `GetSaveRecordCount`, `IsSaveArchiveUnusable`, `IsSaveListDirty`. |
| [`gMapViewProjection`](../src/auto/data_gMapViewProjection.c) | `02140F88` | 64 | Named storage; internal fields not yet verified. References: `ApplyMapViewProjection`, `UpdateMapView`, `func_02077ab8`. |
| [`gToonTable`](../src/auto/data_gToonTable.c) | `02140FC8` | 64 | Named storage; internal fields not yet verified. References: `Map_BeginFrame`, `UpdateToonTableBlend`. |
| [`gMapScrollSpeedRamp`](../src/auto/data_gMapScrollSpeedRamp.c) | `02144CE0` | 128 | Named storage; internal fields not yet verified. References: `InitMapScrollAnimation`, `StepMapScrollAnimation`. |
| [`gMapViewController`](../src/auto/data_gMapViewController.c) | `02144D64` | 100 | Named storage; internal fields not yet verified. References: `ResetCurrentMapBlocks`. |
| [`gMapEffectState`](../src/auto/data_gMapEffectState.c) | `02144DC8` | 464 | Named storage; internal fields not yet verified. References: `ResetCurrentMapBlocks`. |
| [`gDefaultMapCamera`](../src/auto/data_gDefaultMapCamera.c) | `0214BFAC` | 276 | Named storage; internal fields not yet verified. References: `InitDefaultMapCamera`. |
| [`gNarcArchive`](../src/auto/data_gNarcArchive.c) | `0214C0E4` | 104 | Named storage; internal fields not yet verified. References: `CloseNarcArchive`, `OpenNarcArchive`. |
| [`gNarcPathBuffer`](../src/auto/data_gNarcPathBuffer.c) | `0214C14C` | 64 | Named storage; internal fields not yet verified. References: `BuildNarcPath`. |
| [`gLocalPlayerName`](../src/auto/data_gLocalPlayerName.c) | `0214C1BC` | 80 | Named storage; internal fields not yet verified. References: `GetLocalPlayerName`. |
| [`gTextLabelSlotState`](../src/auto/data_gTextLabelSlotState.c) | `02156CDC` | 328 | Named storage; internal fields not yet verified. References: `Ov003_CreateCampaignMapListScene`, `Ov003_CreateMapList3Scene`, `Ov003_CreateMapList4Scene`. |
| [`gUiGraphicsBanks`](../src/auto/data_gUiGraphicsBanks.c) | `02157678` | 160 | Named storage; internal fields not yet verified. References: `FreeUiGraphicsBank`, `GetLocalizedText`, `InitUiGraphicsBanks`. |
| [`gSoundArchive`](../src/auto/data_gSoundArchive.c) | `02157880` | 144 | Named storage; internal fields not yet verified. References: `OpenSoundPlayer`. |
| [`gSpritePool`](../src/auto/data_gSpritePool.c) | `02157918` | 1,664 | Named storage; internal fields not yet verified. References: `FindSpriteByType`. |
| [`gCarriedUnitIconTable`](../src/auto/data_gCarriedUnitIconTable.c) | `021580A8` | 256 | Named storage; internal fields not yet verified. References: `GetCarriedUnitIcon`. |
| [`gDefaultMapListEntries`](../src/auto/data_gDefaultMapListEntries.c) | `0215BE10` | 1,208 | Named storage; internal fields not yet verified. |
| [`gMapProgressRecords`](../src/auto/data_gMapProgressRecords.c) | `0215D8A8` | 232 | Named storage; internal fields not yet verified. References: `AcknowledgeMapProgress`, `BeginMapRankReveal`, `LoadSaveSlotProgress`. |
| [`gRecordValues`](../src/auto/data_gRecordValues.c) | `0215DA2C` | 376 | Named storage; internal fields not yet verified. References: `AddRecordFunds`, `AddRecordValue`, `GetRecordValue`. |
| [`gCarriedUnitMenuStateStack`](../src/auto/data_gCarriedUnitMenuStateStack.c) | `02163EF0` | 64 | Named storage; internal fields not yet verified. References: `PopCarriedUnitMenuState`, `ResetCarriedUnitMenuStack`. |
| [`gPreviewRowOffset`](../src/auto/data_gPreviewRowOffset.c) | `02163FDC` | 80 | Named storage; internal fields not yet verified. References: `CopyMapPreviewBottomHalf`, `CopyMapPreviewTopHalf`, `DrawMapUnitMarkers`. |
| [`gPreviewColumnOffset`](../src/auto/data_gPreviewColumnOffset.c) | `0216402C` | 96 | Named storage; internal fields not yet verified. References: `CopyMapPreviewBottomHalf`, `CopyMapPreviewTopHalf`, `DrawMapUnitMarkers`. |
| [`gLocalizedFileName`](../src/auto/data_gLocalizedFileName.c) | `02168F90` | 64 | Named storage; internal fields not yet verified. References: `GetLocalizedFileName`. |
| [`gRoomRecord5`](../src/auto/data_gRoomRecord5.c) | `02192128` | 112 | Named storage; internal fields not yet verified. References: `BuildRoomSetupPacket`. |
| [`gMapMarkerGrid`](../src/auto/data_gMapMarkerGrid.c) | `02221A84` | 800 | Scratch grid used by the map generator; 30-column indexing, with reserved/path markers described in common.h. References: `DrawOrthogonalPath`, `Map_CountTileNeighbors`, `Map_GeneratePaths`. |
| [`gMapEditObjectList`](../src/auto/data_gMapEditObjectList.c) | `02221E10` | 80 | Named storage; internal fields not yet verified. References: `CreateMapEditList`, `DrawMapEditList`, `MapEditListInput`. |

## Remaining work

The `u8` declarations preserve storage ranges, but do not yet replace all raw field accesses with typed structs. Do not convert them wholesale: reconstruct field types from caller loads/stores, compare layout, and re-run full verification. The outstanding data total includes BSS and uninitialised gaps, not just stored ROM bytes. See `data_units_07.json` for the machine-readable catalog.

## Checkpoint 08 additions

The five assembly data-layout units add 356,140 bytes of verified storage and initialised data, including BSS. See [assembly and data guide](ASSEMBLY_AND_DATA.md) for exact address ranges and limitations.
