/* main .bss: 0x0212fc70–0x02130420 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gTouchDriverState
.type gTouchDriverState, %object
gTouchDriverState:
.size gTouchDriverState, 28
    .zero 28
.global gTouchCalibration
.type gTouchCalibration, %object
gTouchCalibration:
.size gTouchCalibration, 32
    .zero 32
.global gArm7TransferState
.type gArm7TransferState, %object
gArm7TransferState:
.size gArm7TransferState, 4
    .zero 4
.global data_0212fcb0
.type data_0212fcb0, %object
data_0212fcb0:
.size data_0212fcb0, 28
    .zero 28
.global gArm7CommandState
.type gArm7CommandState, %object
gArm7CommandState:
.size gArm7CommandState, 12
    .zero 12
.global gPreSleepCallbackList
.type gPreSleepCallbackList, %object
gPreSleepCallbackList:
.size gPreSleepCallbackList, 8
    .zero 8
.global gPostSleepCallbackList
.type gPostSleepCallbackList, %object
gPostSleepCallbackList:
.size gPostSleepCallbackList, 4
    .zero 4
.global gArm7CommandBusy
.type gArm7CommandBusy, %object
gArm7CommandBusy:
.size gArm7CommandBusy, 16
    .zero 16
.global gArm7CommandMutex
.type gArm7CommandMutex, %object
gArm7CommandMutex:
.size gArm7CommandMutex, 24
    .zero 24
.global gArm7CommandReplySlots
.type gArm7CommandReplySlots, %object
gArm7CommandReplySlots:
.size gArm7CommandReplySlots, 4
    .zero 4
.global data_0212fd10
.type data_0212fd10, %object
data_0212fd10:
.size data_0212fd10, 36
    .zero 36
.global gRtcState
.type gRtcState, %object
gRtcState:
.size gRtcState, 4
    .zero 4
.global data_0212fd38
.type data_0212fd38, %object
data_0212fd38:
.size data_0212fd38, 40
    .zero 40
.global gSaveDeviceEnabled
.type gSaveDeviceEnabled, %object
gSaveDeviceEnabled:
.size gSaveDeviceEnabled, 32
    .zero 32
.global data_0212fd80
.type data_0212fd80, %object
data_0212fd80:
.size data_0212fd80, 96
    .zero 96
.global gSaveDeviceState
.type gSaveDeviceState, %object
gSaveDeviceState:
.size gSaveDeviceState, 545
    .zero 545
.global data_02130001
.type data_02130001, %object
data_02130001:
.size data_02130001, 15
    .zero 15
.global data_02130010
.type data_02130010, %object
data_02130010:
.size data_02130010, 1
    .zero 1
.global data_02130011
.type data_02130011, %object
data_02130011:
.size data_02130011, 2
    .zero 2
.global data_02130013
.type data_02130013, %object
data_02130013:
.size data_02130013, 16
    .zero 16
.global data_02130023
.type data_02130023, %object
data_02130023:
.size data_02130023, 221
    .zero 221
.global data_02130100
.type data_02130100, %object
data_02130100:
.size data_02130100, 1
    .zero 1
.global data_02130101
.type data_02130101, %object
data_02130101:
.size data_02130101, 16
    .zero 16
.global data_02130111
.type data_02130111, %object
data_02130111:
.size data_02130111, 16
    .zero 16
.global data_02130121
.type data_02130121, %object
data_02130121:
.size data_02130121, 15
    .zero 15
.global data_02130130
.type data_02130130, %object
data_02130130:
.size data_02130130, 1
    .zero 1
.global data_02130131
.type data_02130131, %object
data_02130131:
.size data_02130131, 224
    .zero 224
.global data_02130211
.type data_02130211, %object
data_02130211:
.size data_02130211, 1
    .zero 1
.global data_02130212
.type data_02130212, %object
data_02130212:
.size data_02130212, 494
    .zero 494
.global data_02130400
.type data_02130400, %object
data_02130400:
.size data_02130400, 32
    .zero 32
