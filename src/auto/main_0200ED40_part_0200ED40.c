/* Split from main_0200ED40.c; original range 0x0200ED40–0x0200F6B4. */
#include "common.h"

extern volatile s32 data_0212fd38;

typedef union RTCStatus {
    u16 value;
    struct {
        u16 mode : 4;
        u16 reserved : 2;
        u16 enabled : 1;
        u16 unused : 9;
    } bits;
} RTCStatus;

/* Prepend callback node `node` to the singly linked list `list` (a node's next
 * pointer sits at +0x08); a NULL list pointer is ignored. */
void CallbackList_Prepend(void **list, void *node) {
    if (list != NULL) {
        M2C_FIELD(node, void **, 8) = (void *) *list;
        *list = node;
    }
}

#pragma scheduling off
/* Append callback node `node` at the tail of the singly linked list `list`
 * (a node's next pointer sits at +0x08), or make it the head when the list is
 * empty. */
void CallbackList_Append(M2C_UNK *list, M2C_UNK node) {
    M2C_UNK *tail, *next;
    if (list == NULL) {
        return;
    }
    tail = (M2C_UNK *)*list;
    if (tail == NULL) {
        M2C_FIELD(node, M2C_UNK *, 8) = 0;
        *list = node;
        return;
    }
    next = M2C_FIELD(tail, M2C_UNK *, 8);
    if (next != NULL) {
        do {
            tail = next;
            next = M2C_FIELD(next, M2C_UNK *, 8);
        } while (next != NULL);
    }
    M2C_FIELD(node, M2C_UNK *, 8) = (M2C_UNK)next;
    M2C_FIELD(tail, M2C_UNK *, 8) = node;
}
/* Remove callback node `node` from the singly linked list `list` when it is in
 * it (a node's next pointer sits at +0x08). */
void CallbackList_Remove(M2C_UNK *list, M2C_UNK node) {
    M2C_UNK current;
    M2C_UNK previous;

    if (list != NULL) {
        current = *list;
        previous = current;
        if (current != 0) {
            do {
                if (current == node) {
                    if (current == previous) *list = M2C_FIELD(current, M2C_UNK *, 8);
                    else M2C_FIELD(previous, M2C_UNK *, 8) = M2C_FIELD(current, M2C_UNK *, 8);
                    return;
                }
                previous = current;
                current = M2C_FIELD(current, M2C_UNK *, 8);
            } while (current != 0);
        }
    }
}

/* Call every callback in the power-callback list starting at `head`: each node
 * holds its callback at +0x00 (called with the node's own argument at +0x04) and
 * the next node at +0x08. */
void CallbackList_Call(void *head) {
    void *node;

    node = head;
    if (node == NULL) {
        return;
    }
    do {
        M2C_FIELD(node, M2C_UNK (**)(s32), 0)(M2C_FIELD(node, s32 *, 4));
        node = M2C_FIELD(node, void **, 8);
    } while (node != NULL);
}

/* Register `callback` to run before the system suspends: prepend it to the
 * pre-sleep callback list. */
void PM_AddPreSleepCallback(void *callback) {
    extern M2C_UNK gPreSleepCallbackList;
    void (*prepend)(void **, void *) = CallbackList_Prepend;
    prepend((void **)&gPreSleepCallbackList, callback);
}

/* Append `callback` to the list of callbacks run after the system wakes from
 * sleep. */
void PM_AddPostSleepCallback(M2C_UNK callback) {
    void CallbackList_Append(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gPostSleepCallbackList;

    CallbackList_Append(&gPostSleepCallbackList, callback);
}
#pragma scheduling reset
/* Unlinks a node from the global list rooted at gPreSleepCallbackList. */
void PM_DeletePreSleepCallback(M2C_UNK node) {
    extern M2C_UNK gPreSleepCallbackList;
    void (*unlinkNode)(M2C_UNK *, M2C_UNK) = CallbackList_Remove;
    unlinkNode(&gPreSleepCallbackList, node);
}
#pragma peephole reset
#pragma scheduling reset
/* Remove `callback` from the list of callbacks run after the system wakes from
 * sleep. */
void PM_DeletePostSleepCallback(M2C_UNK callback) {
    void CallbackList_Remove(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gPostSleepCallbackList;

    CallbackList_Remove(&gPostSleepCallbackList, callback);
}
/* Bring the RTC service up once: mark the state initialised, clear the pending
 * request, then install the reply handler on the RTC command FIFO. */
void RTC_Init(void) {
    M2C_UNK PXI_Init();
    M2C_UNK SetFifoMessageHandler(M2C_UNK, M2C_UNK *);
    s32 IsFifoMessageReady(M2C_UNK, M2C_UNK);
    extern M2C_UNK gRtcState;
    extern M2C_UNK func_0200f0e4;
    if (M2C_FIELD(&gRtcState, u16 *, RTC_STATE_READY) != 0) {
        return;
    }
    M2C_FIELD(&gRtcState, u16 *, RTC_STATE_READY) = 1;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_HANDLER) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT0) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT1) = 0;
    PXI_Init();
    do {
    } while (IsFifoMessageReady(RTC_FIFO_TAG, 1) == 0);
    SetFifoMessageHandler(RTC_FIFO_TAG, &func_0200f0e4);
}

/* Start an RTC read of the current date (request kind 0): refuses while another
 * request is in flight, marks the state busy, then stores the date result record,
 * the completion callback and its argument and queues the RTC's read-date command.
 * Returns 1 when busy, 0 once queued and 3 when it cannot be sent. */
s32 StartRtcDateRead(s32 dateOut, s32 callback, s32 callbackArg) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gRtcState;
    s32 interruptState;

    interruptState = OS_DisableInterrupts();
    if (M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) != 0) {
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) = 1;
    OS_RestoreInterrupts(interruptState);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_KIND) = RTC_KIND_DATE;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_STEP) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT0) = dateOut;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK) = callback;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK_ARG) = callbackArg;
    if (SendRtcReadDateCommand() != 0) return 0;
    return 3;
}

/* Read the current date from the RTC into `dateOut`: start the read with the
 * internal completion callback and, once it is queued, wait for the request to
 * finish; returns the result of the request. */
s32 GetRtcDate(s32 dateOut) {
    s32 StartRtcDateRead(s32, s32, s32);
    void RtcResultCallback(s32);
    s32 RtcWaitCompletion(void);
    extern M2C_UNK gRtcState;
    s32 result;
    result = StartRtcDateRead(dateOut, (s32)RtcResultCallback, 0);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT) = result;
    if (result == 0) RtcWaitCompletion();
    return M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT);
}

/* Starts an RTC read of the current time (request kind 1): refuses while another
 * request is in flight, marks the state busy, then stores the time result record,
 * the completion callback and its argument and queues the RTC's read-time
 * command. Returns 1 when busy, 0 once queued and 3 when it cannot be sent. */
s32 StartRtcTimeRead(s32 timeOut, s32 callback, s32 callbackArg) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gRtcState;
    s32 interruptState;

    interruptState = OS_DisableInterrupts();
    if (M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) != 0) {
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) = 1;
    OS_RestoreInterrupts(interruptState);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_KIND) = RTC_KIND_TIME;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_STEP) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT0) = timeOut;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK) = callback;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK_ARG) = callbackArg;
    if (SendRtcReadTimeCommand() != 0) return 0;
    return 3;
}
#pragma opt_common_subs reset
/* Read the current time from the RTC into `timeOut`: start the read with the
 * internal completion callback and, once it is queued, wait for the request to
 * finish; returns the result of the request. */
s32 GetRtcTime(s32 timeOut) {
    s32 StartRtcTimeRead(s32, s32, s32);
    void RtcResultCallback(s32);
    s32 RtcWaitCompletion(void);
    extern M2C_UNK gRtcState;
    s32 result;

    result = StartRtcTimeRead(timeOut, (s32)RtcResultCallback, 0);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT) = result;
    if (result == 0) RtcWaitCompletion();
    return M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT);
}

/* Start an RTC read of the current date and time.  The reply fills dateOut and
 * timeOut and then calls callback(result, callbackArg).  Returns 1 when another
 * request is already in flight, 0 once the command is sent, 3 when sending the
 * command failed. */
s32 StartRtcDateTimeRead(s32 dateOut, s32 timeOut, s32 callback, s32 callbackArg) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    extern M2C_UNK gRtcState;
    s32 interruptState;
    interruptState = OS_DisableInterrupts();
    if (M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) != 0) {
        OS_RestoreInterrupts(interruptState);
        return 1;
    }
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_BUSY) = 1;
    OS_RestoreInterrupts(interruptState);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_KIND) = 2;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_STEP) = 0;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT0) = dateOut;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_OUT1) = timeOut;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK) = callback;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_CALLBACK_ARG) = callbackArg;
    if (SendRtcReadDateTimeCommand() != 0) return 0;
    return 3;
}
#pragma opt_common_subs reset
/* Read the current date and time from the RTC into `dateOut` and `timeOut`:
 * start the read with the internal completion callback and, once it is queued,
 * wait for the request to finish; returns the result of the request. */
s32 GetRtcDateTime(s32 dateOut, s32 timeOut) {
    s32 StartRtcDateTimeRead(s32, s32, s32, s32);
    void RtcResultCallback(s32);
    s32 RtcWaitCompletion(void);
    extern M2C_UNK gRtcState;
    s32 result;

    result = StartRtcDateTimeRead(dateOut, timeOut, (s32)RtcResultCallback, 0);
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT) = result;
    if (result == 0) RtcWaitCompletion();
    return M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT);
}

/* Handles RTC command callbacks and state machine updates */
void func_0200f0e4(s32 arg0, u32 arg1, s32 arg2) {
 extern M2C_UNK gRtcState;
 s32 func_0200fa50(void *);
 s32 SendRtcStatusCommand(void);
 u8 command;
 u8 status;
 s32 result;
 s32 *out;
 void (*callback)(s32, s32);
 if (arg2) {
  if (M2C_FIELD(&gRtcState, s32 *, 0x1c)) M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0;
  if (M2C_FIELD(&gRtcState, s32 *, 4)) M2C_FIELD(&gRtcState, s32 *, 4) = 0;
  callback = M2C_FIELD(&gRtcState, void (**)(s32, s32), 8);
  if (callback) { M2C_FIELD(&gRtcState, s32 *, 8) = 0; callback(6, M2C_FIELD(&gRtcState, s32 *, 0x14)); }
  return;
 }
 command = (u8)((arg1 & 0x7f00) >> 8);
 status = (u8)arg1;
 if (command == 0x30) {
  if (M2C_FIELD(&gRtcState, void (**)(void), 0x20)) M2C_FIELD(&gRtcState, void (**)(void), 0x20)();
  return;
 }
 if (status == 0) {
  result = 0;
  switch (M2C_FIELD(&gRtcState, u32 *, 0x18)) {
   case 0:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    out[0] = RtcBcdToInt((*(volatile u32 *)0x27ffde8 << 24) >> 24);
    out[1] = RtcBcdToInt((*(volatile u32 *)0x27ffde8 << 19) >> 27);
    out[2] = RtcBcdToInt((*(volatile u32 *)0x27ffde8 << 10) >> 26);
    out[3] = func_0200fa50(out);
    break;
   case 1:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    out[0] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 26) >> 26);
    out[1] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 17) >> 25);
    out[2] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 9) >> 25);
    break;
   case 2:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    out[0] = RtcBcdToInt(*(volatile u32 *)0x27ffde8 & 255);
    out[1] = RtcBcdToInt((*(volatile u32 *)0x27ffde8 << 19) >> 27);
    out[2] = RtcBcdToInt((*(volatile u32 *)0x27ffde8 << 10) >> 26);
    out[3] = func_0200fa50(out);
    out = M2C_FIELD(&gRtcState, s32 **, 0x10);
    out[0] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 26) >> 26);
    out[1] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 17) >> 25);
    out[2] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 9) >> 25);
    break;
   case 6:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    switch (((RTCStatus *)0x27ffdea)->bits.mode) {
     case 4: out[0] = 1; break;
     default: out[0] = 0; break;
    }
    break;
   case 7:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    if (((u32)*(u16 *)0x27ffdea << 25) >> 31) out[0] = 1; else out[0] = 0;
    break;
   case 8:
    out = M2C_FIELD(&gRtcState, s32 **, 0xc);
    out[0] = (*(volatile u32 *)0x27ffdec << 29) >> 29;
    out[1] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 18) >> 26);
    out[2] = RtcBcdToInt((*(volatile u32 *)0x27ffdec << 9) >> 25);
    out[3] = 0;
    if ((*(volatile u32 *)0x27ffdec << 24) >> 31) out[3] += 1;
    if ((*(volatile u32 *)0x27ffdec << 16) >> 31) out[3] += 2;
    if ((*(volatile u32 *)0x27ffdec << 8) >> 31) out[3] += 4;
    break;
   case 9:
    if (M2C_FIELD(&gRtcState, s32 *, 0x1c) == 0) {
     if (*M2C_FIELD(&gRtcState, s32 **, 0xc) == 1) {
      if ((((RTCStatus *)0x27ffdea)->bits.mode) != 4) {
       M2C_FIELD(&gRtcState, s32 *, 0x1c)++;
       *(u16 *)0x27ffdea = (*(u16 *)0x27ffdea & ~15) | 4;
       if (!SendRtcStatusCommand()) { M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0; result = 3; }
      }
     } else if ((((RTCStatus *)0x27ffdea)->bits.mode) != 0) {
      M2C_FIELD(&gRtcState, s32 *, 0x1c)++;
      *(u16 *)0x27ffdea = *(u16 *)0x27ffdea & ~15;
      if (!SendRtcStatusCommand()) { M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0; result = 3; }
     }
    } else M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0;
    break;
   case 10:
    if (M2C_FIELD(&gRtcState, s32 *, 0x1c) == 0) {
     if (*M2C_FIELD(&gRtcState, s32 **, 0xc) == 1) {
      if ((((u32)*(u16 *)0x27ffdea << 25) >> 31) == 0) {
       M2C_FIELD(&gRtcState, s32 *, 0x1c)++;
       *(u16 *)0x27ffdea = *(u16 *)0x27ffdea | 64;
       if (!SendRtcStatusCommand()) { M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0; result = 3; }
      }
     } else if (((u32)*(u16 *)0x27ffdea << 25) >> 31) {
      M2C_FIELD(&gRtcState, s32 *, 0x1c)++;
      *(u16 *)0x27ffdea = *(u16 *)0x27ffdea & ~64;
      if (!SendRtcStatusCommand()) { M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0; result = 3; }
     }
    } else M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0;
    break;
   case 3: case 4: case 5: case 11: case 12: case 13: case 14: case 15: break;
   default: M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0; result = 4; break;
  }
 } else {
  M2C_FIELD(&gRtcState, s32 *, 0x1c) = 0;
  switch (status) {
   case 1: result = 4; break;
   case 2: result = 5; break;
   case 3: result = 1; break;
   case 0: case 4: default: result = 6; break;
  }
 }
 if (M2C_FIELD(&gRtcState, s32 *, 0x1c) == 0) {
  if (M2C_FIELD(&gRtcState, s32 *, 4)) M2C_FIELD(&gRtcState, s32 *, 4) = 0;
  callback = M2C_FIELD(&gRtcState, void (**)(s32, s32), 8);
  if (callback) { M2C_FIELD(&gRtcState, s32 *, 8) = 0; callback(result, M2C_FIELD(&gRtcState, s32 *, 0x14)); }
 }
}

/* Decodes a packed BCD value (8 nibbles, least significant digit first) into an
 * integer; returns 0 when any nibble is not a decimal digit. */
s32 RtcBcdToInt(u32 bcd) {
    s32 value;
    s32 place;
    s32 digit;
    s32 shift;
    s32 decShift;
    s32 i;

    value = 0;
    digit = 0;
    shift = 0;
loop_1:
    if ((u32) ((bcd >> shift) & 0xF) >= 0xAU) {
        return 0;
    }
    digit += 1;
    shift += 4;
    if (digit >= 8) {
        i = 0;
        decShift = 0;
        place = 1;
        do {
            value += place * ((bcd >> decShift) & 0xF);
            i += 1;
            place *= 0xA;
            decShift += 4;
        } while (i < 8);
        return value;
    }
    goto loop_1;
}

/* Completion callback: record the finished RTC request's result. */
void RtcResultCallback(s32 result) {
    extern M2C_UNK gRtcState;
    M2C_FIELD(&gRtcState, s32 *, RTC_STATE_RESULT) = result;
}

#pragma opt_common_subs off
s32 RtcWaitCompletion(void);
#pragma opt_common_subs reset
/* Ask the RTC to read the current date and time in one request. */
s32 SendRtcReadDateTimeCommand(void);

/* Ask the RTC to read the current date. */
s32 SendRtcReadDateCommand(void);

/* Ask the RTC to read the current time. */
s32 SendRtcReadTimeCommand(void);

/* Ask the RTC to update its status word and return the refreshed status. */
s32 SendRtcStatusCommand(void);

/* Queue a one-frame RTC command over the RTC FIFO: the command byte travels in
 * bits 8-14 (RTC_COMMAND_SHIFT..RTC_COMMAND_MASK) of the payload.  Returns 1 when
 * the message was posted, 0 when the FIFO refused it. */
s32 SendRtcCommand(s32 command);

/* Converts an RTC date record (year at +0, month at +4, day at +8, weekday at
 * +0xC) into the count of days since 2000/01/01, or -1 while a field is out of
 * range.  gMonthDaysBeforeMonth is indexed by the month itself (entry 0 unused),
 * so month 1 reads the zero entry before gMonthDayTable; a leap year adds the
 * extra February day from March on. */
s32 RtcDateToDays(void *date);

/* Seconds within the day for an RTC time record (via RtcSecondsToTime): the
 * record is hour, minute, second, so hour*60*60 + minute*60 + second. */
s32 RtcTimeToSeconds(void *time);

#pragma opt_propagation off
/* Combine an RTC date record (days since 2000/01/01, via RtcDateToDays) and a
 * time record (seconds within the day, via RtcTimeToSeconds) into the seconds
 * elapsed since 2000/01/01, or -1 when either record is out of range. */
s64 MakeTime(void *date, void *time);
/* Convert a count of days since 2000/01/01 into the RTC date record: year at
 * +0, month at +4, day at +8 and weekday (0 = Sunday) at +0xC.  The count is
 * clamped to 99 years and 365 days; leap years have 366 days. */
void RtcDaysToDate(void *date, s32 days);

/* Split a second count within one day into the RTC time record
 * (hours, minutes, seconds), clamping it to the day's range. */
void RtcSecondsToTime(s32 *clock, s32 secondsOfDay);

/* Split a second count since 2000/01/01 into the RTC date record (year, month, day,
 * weekday) and time record (hours, minutes, seconds), clamping the count to the one
 * century the clock can name. */
void RtcSecondsToDateTime(void *date,s32 *clock,s64 seconds);

#pragma opt_instruction_scheduling off
s32 func_0200fa50(void *arg0);
#pragma opt_instruction_scheduling reset
void func_0200fb0c(s32 arg0);

#pragma opt_common_subs off
void SaveDevice_Lock(s32 arg0,s32 arg1);
#pragma opt_instruction_scheduling off
void SaveDevice_Unlock(s32 arg0, s32 arg1);
#pragma opt_instruction_scheduling reset
