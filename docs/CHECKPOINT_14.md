# Checkpoint 14 — C matching milestone work

## Verified results

- 9,361 matching C/C++ functions (+178 since checkpoint 13); 139 short of the 9,500 milestone.
- 1084 remaining C candidates after excluding 54 reviewed assembly routines and a zero-size marker. These are conservative exclusions, not claims that every other routine can necessarily be expressed in portable C.
- 2,325 source-linked objects, zero original-object fallbacks, all 10,500 tracked symbols and 1,035,416 tracked data bytes source-linked.
- All 178 new C objects recompiled from the actual final source paths and compared to the accepted trial objects. Incremental integrated Linux build, original module and symbol checks, and strict 67,108,864-byte ROM `cmp` and SHA-256 verification passed. Existing secure-area checksum normalization retained. No clean rebuild of unchanged objects or gameplay/Windows testing claimed.
- Fresh objdiff report: `objdiff_report_14.json`. ELF symbols and the function ledger are the authority for actual C coverage, not the aggregate objdiff score (which includes assembly and embedded data).

## Matching process

Mixed ARM/Thumb files were tested independently, preserving architecture pragmas and original instruction alignment. The source splitter handles old-style parameter declarations and nested statements; it keeps nonmatching neighboring functions as symbolic assembly. C candidates had to pass independent instruction and relocation comparison or demonstrated identical resolved relocation addresses, then the integrated ROM check. No instruction patching is used to force a C match. Compiler version assignments for already verified units remain unchanged; two newly promoted web-request functions use 2.0/sp2p3 rather than the earlier nonmatching 2.0/base draft. All 13 compiler versions remain supported. The configuration records the actual compiler and optimization settings per source.

Some recovered bodies are fresh readable C implementations, with comments explaining the operation. Others were already present in the C drafts but only matched after a compiler or source-unit isolation change. The latter are not claims of complete semantic recovery; unknown fields and names remain marked as such. Earlier assembly is preserved for reference outside the active build. The remaining matching blockers include instruction scheduling/register allocation, literal-pool layout, unresolved structure fields and generated C++ sections. Failed trials are not promoted.

## New matching functions

| Symbol | Source | Explanation / matching evidence |
| --- | --- | --- |
| `AutoloadCallback` | `src/auto/main_02000000_cp14_02000AAC.c` | AutoloadCallback Compiler `2.0/sp2p2`; options `-O4,p`. |
| `Boot_NoopHook` | `src/auto/main_02000000_cp14_02000B98.c` | Boot_NoopHook Compiler `2.0/sp2p2`; options `-O4,p`. |
| `Main_Noop` | `src/auto/main_02000000_cp14_02000B9C.c` | Main_Noop Compiler `2.0/sp2p2`; options `-O4,p`. |
| `MTX_TransApply43` | `src/auto/main_02001068_cp14_02001068.c` | MTX_TransApply43 Compiler `2.0/base`; options `-O4,p`. |
| `MTX_LookAt` | `src/auto/main_02001068_cp14_0200141C.c` | MTX_LookAt Compiler `2.0/base`; options `-O4,p`. |
| `MTX_TransApply44` | `src/auto/main_02001068_cp14_0200154C.c` | MTX_TransApply44 Compiler `2.0/base`; options `-O4,p`. |
| `MatrixScale44` | `src/auto/main_02001068_cp14_02001624.c` | MatrixScale44 Compiler `2.0/base`; options `-O4,p`. |
| `FX_Div` | `src/auto/main_02001068_cp14_02001FB4.c` | FX_Div Compiler `2.0/base`; options `-O4,p`. |
| `FX_Reciprocal` | `src/auto/main_02001068_cp14_02001FC4.c` | FX_Reciprocal Compiler `2.0/base`; options `-O4,p`. |
| `Div_GetResult64` | `src/auto/main_02001068_cp14_02001FD4.c` | Div_GetResult64 Compiler `2.0/base`; options `-O4,p`. |
| `Div_GetResultRounded` | `src/auto/main_02001068_cp14_02001FF8.c` | Div_GetResultRounded Compiler `2.0/base`; options `-O4,p`. |
| `func_02003104` | `src/auto/main_02003058_part_02003058_cp14_02003104.c` | Return the selected VRAM banks to the available mask and release them. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `HmacSha1` | `src/auto/main_0200CD68_cp14_0200CD68.c` | HmacSha1 Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_Init` | `src/auto/main_0200CD68_cp14_0200D544.c` | TP_Init Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_GetFirmwareCalibration` | `src/auto/main_0200CD68_cp14_0200D5BC.c` | TP_GetFirmwareCalibration Compiler `2.0/sp1`; options `-O4,p`. |
| `SetTouchCalibration` | `src/auto/main_0200CD68_cp14_0200D650.c` | SetTouchCalibration Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_ReadTouchSample` | `src/auto/main_0200CD68_cp14_0200D80C.c` | TP_ReadTouchSample Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_StopSampling` | `src/auto/main_0200CD68_cp14_0200D95C.c` | TP_StopSampling Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_GetSampleIndex` | `src/auto/main_0200CD68_cp14_0200D9F4.c` | TP_GetSampleIndex Compiler `2.0/sp1`; options `-O4,p`. |
| `CalibrateTouchSample` | `src/auto/main_0200CD68_cp14_0200DBF0.c` | CalibrateTouchSample Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_WaitBusy` | `src/auto/main_0200CD68_cp14_0200DD14.c` | TP_WaitBusy Compiler `2.0/sp1`; options `-O4,p`. |
| `TP_CheckBusy` | `src/auto/main_0200CD68_cp14_0200DD2C.c` | TP_CheckBusy Compiler `2.0/sp1`; options `-O4,p`. |
| `RunTransferTask` | `src/auto/main_0200FC58_part_0200FE94_cp14_02010164.c` | RunTransferTask Compiler `2.0/sp1`; options `-O4,s`. |
| `SaveDevice_ReadChipId` | `src/auto/main_0200FC58_part_020106DC_cp14_02010A28.c` | SaveDevice_ReadChipId Compiler `2.0/sp1`; options `-O2,s`. |
| `func_0204063c` | `src/auto/main_02040340_part_0204063C_cp14_0204063C.c` | func_0204063c Compiler `2.0/sp2p4`; options `-O4,p -pragma opt_dead_assignments off`. |
| `BuildWebGetRequest` | `src/auto/main_02047B84_part_02047B84_cp14_02047B84.c` | BuildWebGetRequest Compiler `2.0/sp2p3`; options `-O4,p`. |
| `BuildWebSyncRequest` | `src/auto/main_02047B84_part_02047B84_cp14_02047DD4.c` | BuildWebSyncRequest Compiler `2.0/sp2p3`; options `-O4,p`. |
| `GetLocalHostAddresses` | `src/auto/main_STRINGTOLOWER_GHISETNONBLOCKING_part_02049584_cp14_02049584.c` | GetLocalHostAddresses Compiler `2.0/sp2p4`; options `-O4,p`. |
| `gpiSendOrBufferSingleChar` | `src/auto/main_0204FED0_part_0204FF08_cp14_0204FFF8.c` | gpiSendOrBufferSingleChar Compiler `2.0/sp2`; options `-O4,p`. |
| `StringStorageAssignRange` | `src/auto/main_0206FC18_cp14_0206FFC4.c` | StringStorageAssignRange Compiler `2.0/sp1p5`; options `-O4,p`. |
| `StringStorageReplaceRange` | `src/auto/main_0206FC18_cp14_0207000C.c` | StringStorageReplaceRange Compiler `2.0/sp1p5`; options `-O4,p`. |
| `ExceptionDestructor` | `src/auto/main_0206FC18_cp14_02070030.c` | ExceptionDestructor Compiler `2.0/sp1p5`; options `-O4,p`. |
| `DeleteException` | `src/auto/main_0206FC18_cp14_02070048.c` | DeleteException Compiler `2.0/sp1p5`; options `-O4,p`. |
| `LengthErrorDestructor` | `src/auto/main_0206FC18_cp14_02070068.c` | LengthErrorDestructor Compiler `2.0/sp1p5`; options `-O4,p`. |
| `DeleteLengthError` | `src/auto/main_0206FC18_cp14_02070080.c` | DeleteLengthError Compiler `2.0/sp1p5`; options `-O4,p`. |
| `OutOfRangeDestructor` | `src/auto/main_0206FC18_cp14_020700A0.c` | OutOfRangeDestructor Compiler `2.0/sp1p5`; options `-O4,p`. |
| `DeleteOutOfRange` | `src/auto/main_0206FC18_cp14_020700B8.c` | DeleteOutOfRange Compiler `2.0/sp1p5`; options `-O4,p`. |
| `ReleaseStringBuffer` | `src/auto/main_0206FC18_cp14_02070108.c` | ReleaseStringBuffer Compiler `2.0/sp1p5`; options `-O4,p`. |
| `SoftFloat_MaxInt` | `src/auto/main_02070B70_cp14_02071140.c` | SoftFloat_MaxInt Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_02072a3c` | `src/auto/main_02071A64_cp14_02072A3C.c` | func_02072a3c Compiler `2.0/sp2p2`; options `-O4,p`. |
| `func_ov001_0216b87c` | `src/auto/ov001_0216AD74_cp14_0216B87C.c` | func_ov001_0216b87c Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_FreeRoomBuffers` | `src/auto/ov001_0216AD74_cp14_0216B894.c` | Ov001_FreeRoomBuffers Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SetRoomError` | `src/auto/ov001_0216AD74_cp14_0216B918.c` | Store the room-protocol error code in its shared state. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216b924` | `src/auto/ov001_0216AD74_cp14_0216B924.c` | Return the last room-protocol error code. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `BuildRoomSetupPacket` | `src/auto/ov001_0216AD74_cp14_0216B930.c` | BuildRoomSetupPacket Compiler `2.0/sp1p5`; options `-O4,p`. |
| `IsPrintableString` | `src/auto/ov001_0216AD74_cp14_0216BB28.c` | IsPrintableString Compiler `2.0/sp1p5`; options `-O4,p`. |
| `InitBuiltinWifiAp` | `src/auto/ov001_0216AD74_cp14_0216BBC8.c` | InitBuiltinWifiAp Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_CopyTaggedRecords` | `src/auto/ov001_0216AD74_cp14_0216BC0C.c` | Ov001_CopyTaggedRecords Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SetRoomRequestType` | `src/auto/ov001_0216AD74_cp14_0216BC3C.c` | Change the pending room request type and invoke the registered callback when it changes; -1 clears it. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_DispatchRoomPacket` | `src/auto/ov001_0216AD74_cp14_0216BC68.c` | Ov001_DispatchRoomPacket Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_HandleRoomData` | `src/auto/ov001_0216BD08_cp14_0216BDE4.c` | Ov001_HandleRoomData Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_HandleRoomResult` | `src/auto/ov001_0216BD08_cp14_0216BEBC.c` | Ov001_HandleRoomResult Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216c098` | `src/auto/ov001_0216BD08_cp14_0216C098.c` | Scramble and compare a wireless token, then check its sequence number. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001UnpackPlayerStrings` | `src/auto/ov001_0216BD08_cp14_0216C1C4.c` | Ov001UnpackPlayerStrings Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001UnpackPlayerRecord` | `src/auto/ov001_0216BD08_cp14_0216C318.c` | Ov001UnpackPlayerRecord Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_UnpackUserDataPacket` | `src/auto/ov001_0216BD08_cp14_0216C3D0.c` | Ov001_UnpackUserDataPacket Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Wfc_IsConnectionCode` | `src/auto/ov001_0216BD08_cp14_0216C510.c` | Wfc_IsConnectionCode Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_DispatchRoomRequest` | `src/auto/ov001_0216BD08_cp14_0216C520.c` | Ov001_DispatchRoomRequest Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_WriteRoomPayload` | `src/auto/ov001_0216C794_cp14_0216C88C.c` | Ov001_WriteRoomPayload Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_WriteRoomPacketHeader` | `src/auto/ov001_0216C794_cp14_0216C8E0.c` | Ov001_WriteRoomPacketHeader Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SendRoomTransfer` | `src/auto/ov001_0216C794_cp14_0216C938.c` | Ov001_SendRoomTransfer Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_EncryptRoomData` | `src/auto/ov001_0216C794_cp14_0216C9A0.c` | Ov001_EncryptRoomData Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_DecryptRoomData` | `src/auto/ov001_0216C794_cp14_0216CA1C.c` | Ov001_DecryptRoomData Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001Rc4Init` | `src/auto/ov001_0216C794_cp14_0216CAA4.c` | Ov001Rc4Init Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001Rc4NextByte` | `src/auto/ov001_0216C794_cp14_0216CB34.c` | Ov001Rc4NextByte Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216cb74` | `src/auto/ov001_0216C794_cp14_0216CB74.c` | Compute the low byte of the complemented CRC32 of a message. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_Crc32Update` | `src/auto/ov001_0216C794_cp14_0216CB9C.c` | Ov001_Crc32Update Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_ScrambleToken` | `src/auto/ov001_0216C794_cp14_0216CC0C.c` | Ov001_ScrambleToken Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_BuildKeyMask` | `src/auto/ov001_0216C794_cp14_0216CC88.c` | Ov001_BuildKeyMask Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_XorSecondHalf` | `src/auto/ov001_0216C794_cp14_0216CCBC.c` | Ov001_XorSecondHalf Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SwapHalves` | `src/auto/ov001_0216CCE0_cp14_0216CCE0.c` | Ov001_SwapHalves Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_AllocRoomBuffer` | `src/auto/ov001_0216CCE0_cp14_0216CD10.c` | Ov001_AllocRoomBuffer Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_FreeRoomBuffer` | `src/auto/ov001_0216CCE0_cp14_0216CD28.c` | Ov001_FreeRoomBuffer Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhInitNetwork` | `src/auto/ov001_0216CCE0_cp14_0216CD38.c` | WhInitNetwork Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskShutdown` | `src/auto/ov001_0216CCE0_cp14_0216CD90.c` | WhConnTaskShutdown Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001CompareBytes` | `src/auto/ov001_0216CCE0_cp14_0216CDB4.c` | Ov001CompareBytes Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001MemCopy` | `src/auto/ov001_0216CCE0_cp14_0216CDD4.c` | Ov001MemCopy Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001MemClear` | `src/auto/ov001_0216CCE0_cp14_0216CDE4.c` | Ov001MemClear Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_RecvFromAddress` | `src/auto/ov001_0216CCE0_cp14_0216CDF0.c` | Ov001_RecvFromAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SendToAddress` | `src/auto/ov001_0216CCE0_cp14_0216CE58.c` | Ov001_SendToAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_Noop` | `src/auto/ov001_0216CCE0_cp14_0216CE68.c` | Ov001_Noop Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SocketCreate` | `src/auto/ov001_0216CCE0_cp14_0216CE6C.c` | Ov001_SocketCreate Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_BindAddress` | `src/auto/ov001_0216CCE0_cp14_0216CE74.c` | Ov001_BindAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SocketClose` | `src/auto/ov001_0216CCE0_cp14_0216CE80.c` | Ov001_SocketClose Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001SwapEndian32` | `src/auto/ov001_0216CCE0_cp14_0216CE88.c` | Ov001SwapEndian32 Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001SwapEndian16Alt` | `src/auto/ov001_0216CCE0_cp14_0216CEB0.c` | Ov001SwapEndian16Alt Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001SwapEndian32Alt` | `src/auto/ov001_0216CCE0_cp14_0216CEC8.c` | Ov001SwapEndian32Alt Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001SwapEndian16` | `src/auto/ov001_0216CCE0_cp14_0216CEF0.c` | Ov001SwapEndian16 Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001StringLength` | `src/auto/ov001_0216CCE0_cp14_0216CF08.c` | Ov001StringLength Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001GetRandomSeed` | `src/auto/ov001_0216CCE0_cp14_0216CF1C.c` | Ov001GetRandomSeed Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_ClearPollFd` | `src/auto/ov001_0216CCE0_cp14_0216CF8C.c` | Ov001_ClearPollFd Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_InitPollFdRead` | `src/auto/ov001_0216CCE0_cp14_0216CF98.c` | Ov001_InitPollFdRead Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SetConnectionCode` | `src/auto/ov001_0216CCE0_cp14_0216D02C.c` | Ov001_SetConnectionCode Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_StoreConnectionResult` | `src/auto/ov001_0216CCE0_cp14_0216D050.c` | Ov001_StoreConnectionResult Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskPostMessage` | `src/auto/ov001_0216CCE0_cp14_0216D060.c` | WhConnTaskPostMessage Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskPostMessage2` | `src/auto/ov001_0216CCE0_cp14_0216D074.c` | WhConnTaskPostMessage2 Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskReceiveLinkStatus` | `src/auto/ov001_0216CCE0_cp14_0216D1E4.c` | WhConnTaskReceiveLinkStatus Compiler `2.0/sp1p5`; options `-O1`. |
| `Ov001_SleepMilliseconds` | `src/auto/ov001_0216CCE0_cp14_0216D564.c` | Ov001_SleepMilliseconds Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_InvokeRoomCallback` | `src/auto/ov001_0216CCE0_cp14_0216D56C.c` | Ov001_InvokeRoomCallback Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_CopyPlayerRecords` | `src/auto/ov001_0216CCE0_cp14_0216D8A0.c` | Ov001_CopyPlayerRecords Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskProcessConnectStep` | `src/auto/ov001_0216CCE0_cp14_0216D9D4.c` | WhConnTaskProcessConnectStep Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskProcessLinkStep` | `src/auto/ov001_0216CCE0_cp14_0216DA10.c` | WhConnTaskProcessLinkStep Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskBeginConnection` | `src/auto/ov001_0216CCE0_cp14_0216DA48.c` | WhConnTaskBeginConnection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnTaskStartConnection` | `src/auto/ov001_0216CCE0_cp14_0216DAA0.c` | WhConnTaskStartConnection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhAdvanceConnectionState` | `src/auto/ov001_0216DBDC_cp14_0216DEE8.c` | WhAdvanceConnectionState Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhCopyPlayerRecords` | `src/auto/ov001_0216DBDC_cp14_0216DF50.c` | WhCopyPlayerRecords Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhProcessLinkStep` | `src/auto/ov001_0216DBDC_cp14_0216E07C.c` | WhProcessLinkStep Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhBeginWirelessConnection` | `src/auto/ov001_0216DBDC_cp14_0216E0B4.c` | WhBeginWirelessConnection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhStartConnection` | `src/auto/ov001_0216DBDC_cp14_0216E10C.c` | WhStartConnection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhStartSession` | `src/auto/ov001_0216DBDC_cp14_0216E190.c` | WhStartSession Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216e24c` | `src/auto/ov001_0216DBDC_cp14_0216E24C.c` | Read the wireless state word at offset 0x2c; its specific meaning remains under review. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216e258` | `src/auto/ov001_0216DBDC_cp14_0216E258.c` | Allocate a positive-sized wireless buffer under the cleanup mutex. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhCleanupContext` | `src/auto/ov001_0216DBDC_cp14_0216E288.c` | WhCleanupContext Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhResetEventQueue` | `src/auto/ov001_0216DBDC_cp14_0216E2B0.c` | WhResetEventQueue Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPopEvent` | `src/auto/ov001_0216DBDC_cp14_0216E2D8.c` | Remove one queued wireless event under the interrupt lock, wrapping the four-slot ring. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPushEvent` | `src/auto/ov001_0216DBDC_cp14_0216E310.c` | WhPushEvent Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhEventTimerCallback` | `src/auto/ov001_0216DBDC_cp14_0216E340.c` | WhEventTimerCallback Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhConnectWireless` | `src/auto/ov001_0216DBDC_cp14_0216E3F0.c` | WhConnectWireless Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhJoinSelectedHost` | `src/auto/ov001_0216DBDC_cp14_0216E448.c` | WhJoinSelectedHost Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhSendPacketToAddress` | `src/auto/ov001_0216DBDC_cp14_0216EA30.c` | WhSendPacketToAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhBroadcastLocalIp` | `src/auto/ov001_0216DBDC_cp14_0216EA48.c` | WhBroadcastLocalIp Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhBroadcastLocalIpThunk` | `src/auto/ov001_0216DBDC_cp14_0216EA84.c` | WhBroadcastLocalIpThunk Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_Unwrap` | `src/auto/ov001_0216DBDC_cp14_0216EA90.c` | WhPacket_Unwrap Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_ReadEntry` | `src/auto/ov001_0216DBDC_cp14_0216EB00.c` | WhPacket_ReadEntry Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_ReadFirstField` | `src/auto/ov001_0216DBDC_cp14_0216EB50.c` | WhPacket_ReadFirstField Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_AddField` | `src/auto/ov001_0216EB84_cp14_0216EC48.c` | WhPacket_AddField Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_BuildSingleField` | `src/auto/ov001_0216EB84_cp14_0216ECA8.c` | WhPacket_BuildSingleField Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhPacket_ExtractPayload` | `src/auto/ov001_0216EB84_cp14_0216EDA4.c` | WhPacket_ExtractPayload Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhReadMacAddress` | `src/auto/ov001_0216EB84_cp14_0216EE90.c` | WhReadMacAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `HexToBytes` | `src/auto/ov001_0216EB84_cp14_0216F16C.c` | HexToBytes Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216f78c` | `src/auto/ov001_0216EB84_cp14_0216F78C.c` | Finish the wireless task and publish its result and state. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhXor8Bytes` | `src/auto/ov001_0216EB84_cp14_0216FB34.c` | WhXor8Bytes Compiler `2.0/sp1p5`; options `-O4,p`. |
| `AES_KeyExpansion` | `src/auto/ov001_0216FB7C_cp14_0216FB7C.c` | AES_KeyExpansion Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_0216ffc4` | `src/auto/ov001_0216FB7C_cp14_0216FFC4.c` | func_ov001_0216ffc4 Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_MD5_Init` | `src/auto/ov001_0216FB7C_cp14_0217073C.c` | Ov001_MD5_Init Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_MD5_Update` | `src/auto/ov001_0216FB7C_cp14_02170764.c` | Ov001_MD5_Update Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_MD5_Final` | `src/auto/ov001_0216FB7C_cp14_021707DC.c` | Ov001_MD5_Final Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_StoreWordsBigEndian` | `src/auto/ov001_02170830_cp14_02171078.c` | Ov001_StoreWordsBigEndian Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_LoadWordsLittleEndian` | `src/auto/ov001_02170830_cp14_021710A4.c` | Ov001_LoadWordsLittleEndian Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_CopyBytes` | `src/auto/ov001_02170830_cp14_021710D0.c` | Ov001_CopyBytes Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_MemSet` | `src/auto/ov001_02170830_cp14_021710E8.c` | Ov001_MemSet Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_MD5Digest` | `src/auto/ov001_02170830_cp14_02171100.c` | Ov001_MD5Digest Compiler `2.0/sp1p5`; options `-O4,p`. |
| `WhGetTime` | `src/auto/ov001_02170830_cp14_02171128.c` | WhGetTime Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_02171144` | `src/auto/ov001_02170830_cp14_02171144.c` | Allocate and zero an array through the wireless allocator callback. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_02171168` | `src/auto/ov001_02170830_cp14_02171168.c` | Release wireless heap memory through the installed free callback. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_FormatMacAddress` | `src/auto/ov001_02170830_cp14_021711AC.c` | Ov001_FormatMacAddress Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_CopyLinkMatchSetup` | `src/auto/ov001_02170830_cp14_02171394.c` | Copy the 232-byte shared link-match setup to the caller. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov001_021713a8` | `src/auto/ov001_02170830_cp14_021713A8.c` | Build the wireless status report and call the installed status callback. Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_FreeOptionSprites` | `src/auto/ov001_02170830_cp14_02171494.c` | Ov001_FreeOptionSprites Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_AnimSpriteTask` | `src/auto/ov001_02170830_cp14_021714D0.c` | Ov001_AnimSpriteTask Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_CreateIconRow` | `src/auto/ov001_02170830_cp14_0217159C.c` | Ov001_CreateIconRow Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_StartIconRowSlideOut` | `src/auto/ov001_02170830_cp14_02171694.c` | Ov001_StartIconRowSlideOut Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_GetIconRowSelection` | `src/auto/ov001_02170830_cp14_021716C4.c` | Ov001_GetIconRowSelection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_LatchIconRowSelection` | `src/auto/ov001_02170830_cp14_021716D8.c` | Ov001_LatchIconRowSelection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_SetIconRowSelection` | `src/auto/ov001_02170830_cp14_021716F8.c` | Ov001_SetIconRowSelection Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_IsIconRowIdle` | `src/auto/ov001_02170830_cp14_0217170C.c` | Ov001_IsIconRowIdle Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_UnlockIconRow` | `src/auto/ov001_02170830_cp14_02171738.c` | Ov001_UnlockIconRow Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_LockIconRow` | `src/auto/ov001_02170830_cp14_02171750.c` | Ov001_LockIconRow Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_IconRow_Layout` | `src/auto/ov001_02170830_cp14_02171768.c` | Ov001_IconRow_Layout Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov001_KeypadCloseDone` | `src/auto/ov001_02175600_part_02175600_cp14_02175600.c` | Ov001_KeypadCloseDone Compiler `2.0/sp1p2`; options `-O4,p`. |
| `func_ov001_02184ff8` | `src/auto/ov001_02184960_part_02184FF8_cp14_02184FF8.c` | func_ov001_02184ff8 Compiler `2.0/sp2p4`; options `-O4,p`. |
| `Ov001_FreeTasks` | `src/auto/ov001_0218C228_part_0218C78C_cp14_0218C78C.c` | Ov001_FreeTasks Compiler `2.0/sp1p5`; options `-O4,p`. |
| `func_ov003_022059d0` | `src/auto/ov003_022056BC_part_022056BC_cp14_022059D0.c` | func_ov003_022059d0 Compiler `2.0/sp2p4`; options `-O4,p -pragma opt_common_subs off`. |
| `HistoryMenu_SetRecordText` | `src/auto/ov005_02211200_part_02211A8C_cp14_02211A8C.c` | HistoryMenu_SetRecordText Compiler `2.0/sp1p5`; options `-O4,p`. |
| `HandleLinkWfcEvent` | `src/auto/ov009_022222D0_part_02222638_cp14_022226B8.c` | HandleLinkWfcEvent Compiler `2.0/sp1p6`; options `-O1`. |
| `SignalLinkEvent` | `src/auto/ov009_022222D0_part_02222638_cp14_02222748.c` | SignalLinkEvent Compiler `2.0/sp1p6`; options `-O4,p`. |
| `StartLinkCommandChannel` | `src/auto/ov009_022222D0_part_02222638_cp14_02222790.c` | StartLinkCommandChannel Compiler `2.0/sp1p6`; options `-O1`. |
| `SignalLinkError` | `src/auto/ov009_022222D0_part_02222638_cp14_022227D4.c` | SignalLinkError Compiler `2.0/sp1p6`; options `-O4,p`. |
| `HandleLinkStartResult` | `src/auto/ov009_022222D0_part_02222638_cp14_0222281C.c` | HandleLinkStartResult Compiler `2.0/sp1p6`; options `-O1`. |
| `AnnounceNextLinkPlayer` | `src/auto/ov009_022222D0_part_02222638_cp14_0222287C.c` | AnnounceNextLinkPlayer Compiler `2.0/sp1p6`; options `-O4,p`. |
| `SignalLinkResult` | `src/auto/ov009_022222D0_part_02222638_cp14_02222910.c` | SignalLinkResult Compiler `2.0/sp1p6`; options `-O4,p`. |
| `HandleLinkAnnounceEvent` | `src/auto/ov009_022222D0_part_02222638_cp14_02222958.c` | HandleLinkAnnounceEvent Compiler `2.0/sp1p6`; options `-O4,p`. |
| `RequestLinkPlayerAnnounce` | `src/auto/ov009_022222D0_part_02222638_cp14_02222A00.c` | RequestLinkPlayerAnnounce Compiler `2.0/sp1p6`; options `-O1`. |
| `AdvanceLinkRequestToPending` | `src/auto/ov009_02224284_part_02224688_cp14_02224688.c` | AdvanceLinkRequestToPending Compiler `2.0/sp2p2`; options `-O4,p`. |
| `func_ov009_02224718` | `src/auto/ov009_02224284_part_02224688_cp14_02224718.c` | func_ov009_02224718 Compiler `2.0/sp2p2`; options `-O4,p`. |
| `TickOnlinePeerKeepAlive` | `src/auto/ov010_02225F60_part_02226BE8_cp14_02226C68.c` | TickOnlinePeerKeepAlive Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov010Connection_ResetPacket` | `src/auto/ov010_02225F60_part_02226BE8_cp14_02226D74.c` | Ov010Connection_ResetPacket Compiler `2.0/sp1p5`; options `-O4,p`. |
| `Ov010Online_IsSendQueueEmpty` | `src/auto/ov010_02228D1C_part_02229850_cp14_02229850.c` | Ov010Online_IsSendQueueEmpty Compiler `2.0/sp1p5`; options `-O4,p`. |
