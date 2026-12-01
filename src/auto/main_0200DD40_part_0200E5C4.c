/* Split from main_0200DD40.c; original range 0x0200E5C4–0x0200E920. */
#include "common.h"
static inline u8 flagsDD(u32 mode,u32 enabled) { return enabled?(u8)(mode|16):(u8)mode; }

/* A transfer request handed to StartArm7Transfer: the type selects the ARM7
 * transfer mode, then the 32-byte-aligned source and destination, the byte size
 * (at least 1024) and a flag; user1/user2 are handed back to the completion
 * callback registered in gArm7Transfer. */
typedef struct Arm7TransferDesc {
    u32 type;  /* +0x00 transfer type (0..5) */
    u32 src;   /* +0x04 source address, a multiple of 32 */
    u32 dst;   /* +0x08 destination address, a multiple of 32 */
    u32 size;  /* +0x0C byte count, at least 1024 */
    u32 flag;  /* +0x10 nonzero to set bit 16 of the mode word */
    u32 user1; /* +0x14 value passed to the callback */
    u32 user2; /* +0x18 callback argument */
} Arm7TransferDesc;

/* Initialises the ARM7 IPC transfer service: marks it started, clears its busy
 * flag and completion callback, waits for its FIFO channel and installs the
 * transfer reply handler. */
void Arm7TransferInit(void);

/* Validate an ARM7 transfer descriptor and start it: the type picks the transfer
 * mode, the flag sets bit 4 of the mode byte, and user1/user2 are kept for the
 * progress callback.  cb(user) reports the result when the transfer finishes.
 * Returns 0 started, 1 already busy, 2 malformed descriptor, 3 rejected. */
s32 Arm7TransferStart(M2C_UNK a, void (*cb)(s32), s32 user);

/* Start an ARM7 transfer and wait for it to finish (synchronous form): the
 * start result is kept, and when the transfer did start, wait for its
 * completion reply; returns the result of the completed transfer. */
s32 Arm7TransferStartWait(Arm7TransferDesc *desc);

/* End the ARM7 transfer service's current operation: take the busy flag, remember
 * the completion callback and its argument, then post the transfer-end command.
 * Returns 1 when a transfer is already pending, 0 once ended, 3 if the command
 * could not be sent. */
s32 Arm7TransferEnd(s32 callback, s32 user);

/* End the ARM7 transfer service's current operation and wait for it to finish:
 * the completion callback stores the end result in the transfer state, and when
 * the end was accepted the wait polls until the operation is done.  Returns the
 * recorded result (ARM7_XFER_STATE_RESULT). */
s32 Arm7TransferEndWait(void);

/* Byte position the ARM7's transfer engine has reached so far. */
s32 Arm7TransferGetBytePosition(void);

#pragma scheduling off
void Arm7TransferFifoHandler(s32 a,u32 b,s32 c);
#pragma scheduling on
/* Post an ARM7 transfer request on the IPC FIFO: the transfer flags word, then
 * the source, destination and byte size as high/low 16-bit halves.  Each word
 * must be accepted by the FIFO; the last one marks the end of the request.
 * Returns 1 when all seven words went out, 0 when the FIFO rejected one. */
s32 Arm7TransferSubmit(u32 src, u32 dst, u32 size, u32 flags);

/* Post the ARM7 transfer service's one-word stop request (command index 48):
 * returns 1 when the FIFO took it, 0 when it was rejected. */
s32 Arm7TransferSendStopCommand(void);

/* Save the completed ARM7 transfer's result in the shared transfer state. */
void Arm7TransferResultCallback(s32 result);

s32 Arm7TransferWaitCompletion(void);

/* Take the ARM7 command service for one command: with interrupts disabled,
 * succeed only when no command is outstanding, and mark the service busy. */
s32 Arm7CommandAcquire(void);

/* Wait for the outstanding ARM7 command to finish, polling while the command
 * service's busy word stays set.  The IPC FIFO is serviced by hand whenever the
 * wait runs with interrupts disabled (the IRQ that normally services it cannot
 * fire then). */
void Arm7CommandWait(void);

/* ARM7 command completion callback that writes the reply value through the
 * command's user pointer. */
void Arm7CommandStoreResult(s32 result, s32 *dest);

/* Finish the outstanding ARM7 command: clear the busy flag, then hand the result
 * and the command's user value to its completion callback, if one is registered
 * (clearing it so it runs only once). */
void Arm7FinishCommand(s32 result);

/* Bring the ARM7 command service up once: start the ARM7 link, wait for the
 * IPC FIFO handler tag, install the reply handler, clear the five pending reply
 * slots, create the reply mutex and record the current frame as the last LCD
 * power-off. */
void Arm7CommandInit(void);

/* Arm7CommandReply: the ARM7 command service's FIFO handler (tag 8) for one reply
   word — a command in bits 8..14 and a value in bits 0..7.  Commands 0x70..0x74
   store the value into the matching reply slot (gArm7CommandReplySlots/data_0212fd10: a
   u16 "written" flag and a u16 *destination per slot), 0x60/0x62 set the
   service's done flags and 0x67 stores it through the caller's pointer; the
   pending command is then finished with that value.  A non-zero error finishes
   it as error 2 without touching anything. */
void Arm7CommandReply(s32 tag, u32 word, s32 error);

/* Put the ARM7 side of the console to sleep: take the command service, ask the
 * ARM7 to prepare for a power-down (command 0x60) and wait for its answer, clear
 * the acknowledgement flags and switch the LCD off, then send the sleep command
 * 0x61 with the caller's flags and wake word.  Returns 1 when another command is
 * already outstanding, 0 once the ARM7 has been told to sleep. */
s32 Arm7EnterSleepMode(s32 flags, s32 wakeWord);

/* Send the ARM7 its power-state command (0x63): bits 16..23 of powerArg form the
 * command's argument byte and its low 16 bits the argument word, with callback
 * and user remembered for the reply.  Returns 1 when a command is already
 * outstanding, 0 once it has been sent. */
s32 Arm7SetPowerState(u32 powerArg, s32 callback, s32 user);

#pragma scheduling off
s32 Arm7GetValue(s32 arg0, s32 arg1, void (*arg2)(s32, s32 *), s32 *arg3);
#pragma scheduling reset
/* Read the ARM7's value register `index` into *value: start the read command
 * and, once it has been accepted, wait for the ARM7's reply.  Returns the
 * command service's start result (0 once the value has been read). */
s32 Arm7GetValueWait(u32 index, u16 *value) {
    void Arm7CommandWait(void);
    s32 Arm7GetValue(M2C_UNK, M2C_UNK, void (*)(s32, s32 *), s32 *);
    s32 reply;
    s32 result;
    result = Arm7GetValue(index, (M2C_UNK)value, Arm7CommandStoreResult, &reply);
    if (result != 0) return result;
    Arm7CommandWait();
    return reply;
}

/* Send the ARM7 a sound-amplifier parameter (command 0x64): the selector byte
 * picks the parameter and the 16-bit value its new setting, with the reply
 * callback and user remembered for when the ARM7 answers.  Returns 1 when a
 * command is already outstanding, 0 once it has been sent. */
s32 Arm7SetAmpParam(s32 param, M2C_UNK value, void (*callback)(s32, s32 *), s32 *user) {
    void Arm7SendCommand(s32);
    extern M2C_UNK gArm7CommandState;
    if (Arm7CommandAcquire() == 0) return 1;
    M2C_FIELD(&gArm7CommandState, void (**)(s32, s32 *), ARM7_CMD_CALLBACK) = callback;
    M2C_FIELD(&gArm7CommandState, s32 **, ARM7_CMD_USER) = user;
    Arm7SendCommand(ARM7_CMD_WORD(ARM7_CMD_SET_AMP, param));
    Arm7SendCommand(ARM7_CMD_ARG_WORD(value));
    return 0;
}

/* Synchronous form of Arm7SetAmpParam: send the amplifier parameter `param`
 * with `value` and wait for the ARM7 to answer; returns the command result. */
s32 Arm7SetAmpParamWait(M2C_UNK param, M2C_UNK value) {
    void Arm7CommandWait(void);
    s32 Arm7SetAmpParam(M2C_UNK, M2C_UNK, void (*)(s32, s32 *), s32 *);
    s32 reply;
    s32 result;
    result = Arm7SetAmpParam(param, value, Arm7CommandStoreResult, &reply);
    if (result != 0) return result;
    Arm7CommandWait();
    return reply;
}

/* Switch the ARM7 driver to the power state for `command` (1 -> state 1,
 * 2 -> state 3, 3 -> state 2), handing `callback` and `user` over for the
 * reply.  Returns ARM7_POWER_INVALID for any other command. */
s32 SendPowerCommand(s32 command, void (*callback)(s32, s32 *), s32 *user) {
    s32 Arm7SetPowerState(u32, s32, s32);
    s32 state;

    switch (command) {                              /* irregular */
    case 1:
        state = 1;
        break;
    case 3:
        state = 2;
        break;
    case 2:
        state = 3;
        break;
    default:
        state = 0;
        break;
    }
    if (state == 0) {
        return ARM7_POWER_INVALID;
    }
    return Arm7SetPowerState(state, (s32)callback, (s32)user);
}

/* Synchronous form of SendPowerCommand: switch the ARM7 driver to the power
 * state for `command`, wait for the ARM7 to answer, and return the reply value.
 * A non-zero SendPowerCommand result (ARM7_POWER_INVALID, or another command
 * outstanding) is returned right away. */
s32 SendPowerCommandWait(s32 command) {
    void Arm7CommandWait(void);
    s32 sp0;
    s32 result;
    result = SendPowerCommand(command, Arm7CommandStoreResult, &sp0);
    if (result != 0) return result;
    Arm7CommandWait();
    return sp0;
}

/* Switch the backlight of a screen (0 main, 1 sub, 2 both) on (enabled = 1) or
 * off (enabled = 0) by sending the matching ARM7 power state; callback receives
 * the reply and user.  Returns ARM7_POWER_INVALID for an unknown combination. */
s32 Arm7SetBacklight(M2C_UNK screen, M2C_UNK enabled, void (*callback)(s32, s32 *), s32 *user) {
    s32 powerState;

    powerState = 0;
    if (screen == 0) {
        if (enabled == 1) powerState = 6;
        if (enabled == 0) powerState = 7;
    } else if (screen == 1) {
        if (enabled == 1) powerState = 4;
        if (enabled == 0) powerState = 5;
    } else if (screen == 2) {
        if (enabled == 1) powerState = 8;
        if (enabled == 0) powerState = 9;
    }
    if (powerState == 0) {
        return ARM7_POWER_INVALID;
    }
    return Arm7SetPowerState(powerState, (M2C_UNK)callback, (s32)user);
}

/* Synchronous form of Arm7SetBacklight: turn `screen`'s backlight on (`enabled`
 * 1) or off (0), wait for the ARM7 to acknowledge, and return the reply value.
 * A non-zero Arm7SetBacklight result (another command outstanding) is returned
 * right away. */
s32 Arm7SetBacklightWait(M2C_UNK screen, M2C_UNK enabled) {
    void Arm7CommandWait(void);
    s32 Arm7SetBacklight(M2C_UNK, M2C_UNK, void (*)(s32, s32 *), s32 *);
    s32 sp0;
    s32 result;
    result = Arm7SetBacklight(screen, enabled, Arm7CommandStoreResult, &sp0);
    if (result != 0) return result;
    Arm7CommandWait();
    return sp0;
}

/* Bring the display back up after the power service switched it off: give the
 * hardware time to settle, restore each screen's backlight state from the ARM7's
 * power flags, enable the LCD (the service refuses a re-enable within seven
 * frames of switching it off, so retry after a delay), then send ARM7 power
 * command 0x0E; its reply is handed to callback together with user. */
void WakeDisplay(s32 callback, s32 user) {
    void WaitCycles(M2C_UNK);
    s32 IsLcdEnabled(void);

    M2C_UNK Arm7SetBacklightWait(M2C_UNK, M2C_UNK);
    s32 SetLcdEnabled(s32);
    s32 Arm7SetPowerState(u32, s32, s32);
    s32 backlight0Off;
    s32 backlight1Off;

    WaitCycles(LCD_WAKE_DELAY_CYCLES);
    if (IsLcdEnabled() != 1) {
        ReadPowerFlags(&backlight0Off, &backlight1Off);
        if (backlight0Off != 0) {
            Arm7SetBacklightWait(0, 0);
        }
        if (backlight1Off != 0) {
            Arm7SetBacklightWait(1, 0);
        }
        while (SetLcdEnabled(1) == 0) {
            WaitCycles(LCD_WAKE_DELAY_CYCLES);
        }
    }
    Arm7SetPowerState(0xE, callback, user);
}

/* Wake the display and wait for the ARM7 power command to finish: the reply is
 * stored through Arm7CommandStoreResult into `reply`, which is returned once
 * the command has completed. */
s32 WakeDisplayWait(void) {
    void Arm7CommandWait(void);
    s32 reply;
    s32 result;

    result = ((s32 (*)(s32, s32))WakeDisplay)((s32)Arm7CommandStoreResult, (s32)&reply);
    if (result) return result;
    Arm7CommandWait();
    return reply;
}

/* Set sound-amplifier parameter 2 to `value` and wait for the ARM7 to answer. */
void Arm7SetAmpParam2(s32 value) {
    Arm7SetAmpParamWait(2, (u16)value);
}

/* Set sound-amplifier parameter 3 to `value` and wait for the ARM7 to answer
 * (the parameter-3 counterpart of Arm7SetAmpParam2). */
void func_0200e880(s32 value) {
    Arm7SetAmpParamWait(3, (u16)value);
}

/* Reads the ARM7's power-flags word and reports the two backlight-off bits:
   bit 3 into *backlight0Off (main screen) and bit 2 into *backlight1Off (sub
   screen).  Returns the command's result. */
s32 ReadPowerFlags(s32 *backlight0Off, s32 *backlight1Off) {
    u16 value;
    s32 result;
    result = Arm7GetValueWait(0, &value);
    if (result) return result;
    if (backlight0Off) *backlight0Off = (value & 8) ? 1 : 0;
    if (backlight1Off) *backlight1Off = (value & 4) ? 1 : 0;
    return result;
}

/* Queues one ARM7 command word, retrying until the FIFO accepts it. */
void Arm7SendCommand(s32 command) {
    do {

    } while (SendFifoMessage(ARM7_CMD_FIFO_TAG, command, 0) != 0);
}

#pragma push
#pragma optimization_level 3
void func_0200e920(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2);
#pragma pop
/* Power the LCD on or off.  Switching it off stores the shared frame counter so
 * that an immediate re-enable (a bouncing lid or power button) is ignored for
 * seven frames, and either way the given power state is handed to the ARM7
 * driver, waiting for its reply when wait is set.  Returns 0 when the re-enable
 * was debounced, 1 otherwise. */
s32 SetLcdPower(s32 on, s32 arm7State, s32 force, s32 wait);

/* Enable the LCD when on == 1, otherwise disable it, waiting for the ARM7 power
 * driver's reply; returns SetLcdPower's result. */
s32 SetLcdEnabled(s32 on);

/* Return 1 when the LCD is enabled (POWCNT1 bit 0), 0 when it is off. */
s32 IsLcdEnabled(void);

/* Send the ARM7 the value command (0x66) with `value` as its argument, remembering
 * `callback` and its user pointer for the reply.  Returns 1 when a command is
 * already outstanding, 0 once it has been sent. */
s32 Arm7SetValue(s32 value, void (*callback)(s32, s32 *), s32 *user);

/* Synchronous form of Arm7SetValue: set the ARM7 system value to `value` and
 * wait for it to answer; returns the command result. */
s32 Arm7SetValueWait(s32 value);

/* Take the ARM7 command service and ask the ARM7 for its system value (command
 * 0x67): the reply is stored through `valuePtr`, after which `callback` is called
 * with it and `user`.  Returns 1 when a command is already outstanding, 0 once
 * this one has been sent. */
s32 Arm7ReadValue(s32 valuePtr, s32 callback, s32 user);

/* Synchronous form of Arm7ReadValue: ask the ARM7 for its system value, store the
 * answer through `valuePtr` and wait for the command to finish; returns the
 * command result. */
s32 Arm7ReadValueWait(s32 valuePtr);

