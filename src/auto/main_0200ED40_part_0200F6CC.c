/* Split from main_0200ED40.c; original range 0x0200F6CC–0x0200F9C4. */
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
void CallbackList_Prepend(void **list, void *node);

#pragma scheduling off
/* Append callback node `node` at the tail of the singly linked list `list`
 * (a node's next pointer sits at +0x08), or make it the head when the list is
 * empty. */
void CallbackList_Append(M2C_UNK *list, M2C_UNK node);
/* Remove callback node `node` from the singly linked list `list` when it is in
 * it (a node's next pointer sits at +0x08). */
void CallbackList_Remove(M2C_UNK *list, M2C_UNK node);

/* Call every callback in the power-callback list starting at `head`: each node
 * holds its callback at +0x00 (called with the node's own argument at +0x04) and
 * the next node at +0x08. */
void CallbackList_Call(void *head);

/* Register `callback` to run before the system suspends: prepend it to the
 * pre-sleep callback list. */
void PM_AddPreSleepCallback(void *callback);

/* Append `callback` to the list of callbacks run after the system wakes from
 * sleep. */
void PM_AddPostSleepCallback(M2C_UNK callback);
#pragma scheduling reset
/* Unlinks a node from the global list rooted at gPreSleepCallbackList. */
void PM_DeletePreSleepCallback(M2C_UNK node);
#pragma peephole reset
#pragma scheduling reset
/* Remove `callback` from the list of callbacks run after the system wakes from
 * sleep. */
void PM_DeletePostSleepCallback(M2C_UNK callback);
/* Bring the RTC service up once: mark the state initialised, clear the pending
 * request, then install the reply handler on the RTC command FIFO. */
void RTC_Init(void);

/* Start an RTC read of the current date (request kind 0): refuses while another
 * request is in flight, marks the state busy, then stores the date result record,
 * the completion callback and its argument and queues the RTC's read-date command.
 * Returns 1 when busy, 0 once queued and 3 when it cannot be sent. */
s32 StartRtcDateRead(s32 dateOut, s32 callback, s32 callbackArg);

/* Read the current date from the RTC into `dateOut`: start the read with the
 * internal completion callback and, once it is queued, wait for the request to
 * finish; returns the result of the request. */
s32 GetRtcDate(s32 dateOut);

/* Starts an RTC read of the current time (request kind 1): refuses while another
 * request is in flight, marks the state busy, then stores the time result record,
 * the completion callback and its argument and queues the RTC's read-time
 * command. Returns 1 when busy, 0 once queued and 3 when it cannot be sent. */
s32 StartRtcTimeRead(s32 timeOut, s32 callback, s32 callbackArg);
#pragma opt_common_subs reset
/* Read the current time from the RTC into `timeOut`: start the read with the
 * internal completion callback and, once it is queued, wait for the request to
 * finish; returns the result of the request. */
s32 GetRtcTime(s32 timeOut);

/* Start an RTC read of the current date and time.  The reply fills dateOut and
 * timeOut and then calls callback(result, callbackArg).  Returns 1 when another
 * request is already in flight, 0 once the command is sent, 3 when sending the
 * command failed. */
s32 StartRtcDateTimeRead(s32 dateOut, s32 timeOut, s32 callback, s32 callbackArg);
#pragma opt_common_subs reset
/* Read the current date and time from the RTC into `dateOut` and `timeOut`:
 * start the read with the internal completion callback and, once it is queued,
 * wait for the request to finish; returns the result of the request. */
s32 GetRtcDateTime(s32 dateOut, s32 timeOut);

/* Handles RTC command callbacks and state machine updates */
void func_0200f0e4(s32 arg0, u32 arg1, s32 arg2);

/* Decodes a packed BCD value (8 nibbles, least significant digit first) into an
 * integer; returns 0 when any nibble is not a decimal digit. */
s32 RtcBcdToInt(u32 bcd);

/* Completion callback: record the finished RTC request's result. */
void RtcResultCallback(s32 result);

#pragma opt_common_subs off
s32 RtcWaitCompletion(void);
#pragma opt_common_subs reset
/* Ask the RTC to read the current date and time in one request. */
s32 SendRtcReadDateTimeCommand(void) {
    s32 SendRtcCommand(s32);
    return SendRtcCommand(RTC_COMMAND_READ_DATE_TIME);
}

/* Ask the RTC to read the current date. */
s32 SendRtcReadDateCommand(void) {
    return SendRtcCommand(RTC_COMMAND_READ_DATE);
}

/* Ask the RTC to read the current time. */
s32 SendRtcReadTimeCommand(void) {
    return SendRtcCommand(RTC_COMMAND_READ_TIME);
}

/* Ask the RTC to update its status word and return the refreshed status. */
s32 SendRtcStatusCommand(void) {
    return SendRtcCommand(RTC_COMMAND_STATUS);
}

/* Queue a one-frame RTC command over the RTC FIFO: the command byte travels in
 * bits 8-14 (RTC_COMMAND_SHIFT..RTC_COMMAND_MASK) of the payload.  Returns 1 when
 * the message was posted, 0 when the FIFO refused it. */
s32 SendRtcCommand(s32 command) {
    s32 SendFifoMessage(M2C_UNK, s32, M2C_UNK);
    if (SendFifoMessage(RTC_FIFO_TAG, (command << RTC_COMMAND_SHIFT) & RTC_COMMAND_MASK, 0) < 0) {
        return 0;
    }
    return 1;
}

/* Converts an RTC date record (year at +0, month at +4, day at +8, weekday at
 * +0xC) into the count of days since 2000/01/01, or -1 while a field is out of
 * range.  gMonthDaysBeforeMonth is indexed by the month itself (entry 0 unused),
 * so month 1 reads the zero entry before gMonthDayTable; a leap year adds the
 * extra February day from March on. */
s32 RtcDateToDays(void *date) {
extern M2C_UNK gMonthDaysBeforeMonth;
s32 days; u32 day,month,year;
year=M2C_FIELD(date,u32 *,0);
if(year>=100 || (month=M2C_FIELD(date,u32 *,4))<1 || month>12 || (day=M2C_FIELD(date,u32 *,8))<1 || day>31 || M2C_FIELD(date,s32 *,12)>=7 || month<1 || month>12) return -1;
days=day-1+M2C_FIELD(&gMonthDaysBeforeMonth,s32 *,month*4);
if(month>=3 && !(year&3)) days++;
return year*365+days+((year+3)>>2);
}

/* Seconds within the day for an RTC time record (via RtcSecondsToTime): the
 * record is hour, minute, second, so hour*60*60 + minute*60 + second. */
s32 RtcTimeToSeconds(void *time) {
    RtcTime *t = (RtcTime *)time;
    return ((t->hour * RTC_SECONDS_PER_MINUTE + t->minute) * RTC_SECONDS_PER_MINUTE) + t->second;
}

#pragma opt_propagation off
/* Combine an RTC date record (days since 2000/01/01, via RtcDateToDays) and a
 * time record (seconds within the day, via RtcTimeToSeconds) into the seconds
 * elapsed since 2000/01/01, or -1 when either record is out of range. */
s64 MakeTime(void *date, void *time) {
    s32 RtcTimeToSeconds(void *);
    s32 days = RtcDateToDays(date);
    s32 secondsOfDay;

    if (days == -1) return -1;
    secondsOfDay = RtcTimeToSeconds(time);
    if (secondsOfDay == -1) return -1;
    return (s64)days * RTC_SECONDS_PER_DAY + secondsOfDay;
}
/* Convert a count of days since 2000/01/01 into the RTC date record: year at
 * +0, month at +4, day at +8 and weekday (0 = Sunday) at +0xC.  The count is
 * clamped to 99 years and 365 days; leap years have 366 days. */
void RtcDaysToDate(void *date, s32 days) {
    extern s32 gMonthDayTable[];
    s32 d = days;
    u32 years;
    s32 month;
    s32 r;

    if (d < 0) {
        d = 0;
    }
    if (d > 0x8EAC) {
        d = 0x8EAC;
    }
    M2C_FIELD(date, s32 *, 0xC) = (d + 6) % 7;
    for (years=0;;) {
        s32 saved;
        s32 sub;
        if (!(years & 3)) {
            sub = 0x16E;
        } else {
            sub = 0x16D;
        }
        saved = d;
        d -= sub;
        if (d < 0) {
            d = saved;
            break;
        }
        years++;
        if (years >= 0x63) {
            break;
        }
    }
    M2C_FIELD(date, u32 *, 0) = (u32)years;
    if (d > 0x16D) {
        d = 0x16D;
    }
    if (!(years & 3)) {
        if (d < 0x3C) {
            if (d < 0x1F) {
                month = 1;
            } else {
                d -= 0x1F;
                month = 2;
            }
            M2C_FIELD(date, s32 *, 4) = month;
            M2C_FIELD(date, s32 *, 8) = d + 1;
            return;
        }
        d -= 1;
    }
    r = 0xB;
    while (1) {
        if (d >= gMonthDayTable[r]) {
            M2C_FIELD(date, s32 *, 4) = r + 1;
            d -= *(volatile s32 *)&gMonthDayTable[r];
            M2C_FIELD(date, s32 *, 8) = d + 1;
            return;
        }
        r--;
        if (r < 0) {
            return;
        }
    }
}

/* Split a second count within one day into the RTC time record
 * (hours, minutes, seconds), clamping it to the day's range. */
void RtcSecondsToTime(s32 *clock, s32 secondsOfDay) {
    s32 minutes;

    if (secondsOfDay < 0) secondsOfDay = 0;
    if (secondsOfDay > RTC_SECONDS_PER_DAY - 1) secondsOfDay = RTC_SECONDS_PER_DAY - 1;
    minutes = secondsOfDay / RTC_SECONDS_PER_MINUTE;
    clock[2] = secondsOfDay % RTC_SECONDS_PER_MINUTE;
    clock[1] = minutes % RTC_SECONDS_PER_MINUTE;
    clock[0] = minutes / RTC_SECONDS_PER_MINUTE;
}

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
