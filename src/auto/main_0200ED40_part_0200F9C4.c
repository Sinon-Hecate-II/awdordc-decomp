/* Split from main_0200ED40.c; original range 0x0200F9C4–0x0200FC58. */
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
void RtcSecondsToDateTime(void *date,s32 *clock,s64 seconds) {
void RtcDaysToDate(void *,s32);
if(seconds<0) seconds=0;
else if(seconds>RTC_SECONDS_LAST) seconds=RTC_SECONDS_LAST;
RtcSecondsToTime(clock,seconds%RTC_SECONDS_PER_DAY);
RtcDaysToDate(date,seconds/RTC_SECONDS_PER_DAY);
}

#pragma opt_instruction_scheduling off
s32 func_0200fa50(void *arg0) {
register s32 month=M2C_FIELD(arg0,s32 *,4)-2;
register s32 year=M2C_FIELD(arg0,s32 *,0)+2000;
s32 century,yy,days,day=M2C_FIELD(arg0,s32 *,8);
if(month<1) year--;
century=year/100; yy=year%100;
if(month<1) month+=12;
days=day+(month*26-2)/10+yy;
days=days+yy/4+century/4+century*5;
return days%7;
}
#pragma opt_instruction_scheduling reset
void func_0200fb0c(s32 arg0) {
void SetThreadPriority(void *,s32); void TaskWake(void *); extern M2C_UNK gSaveDeviceState;
void *p=&gSaveDeviceState; s32 flags; void *thread;
SetThreadPriority((u8 *)p+0x44,M2C_FIELD(p,s32 *,0x108));
flags=M2C_FIELD(p,s32 *,0x114)|8;
thread=(u8 *)p+0x44;
M2C_FIELD(p,s32 *,0x114)=flags;
M2C_FIELD(p,void **,0x104)=thread;
M2C_FIELD(p,s32 *,0x40)=arg0;
TaskWake(thread);
}

#pragma opt_common_subs off
void SaveDevice_Lock(s32 arg0,s32 arg1) {
void OS_SleepThread(void *); s32 OS_DisableInterrupts(void); void OS_RestoreInterrupts(s32); void SystemHalt(void);
extern M2C_UNK gSaveDeviceState;
void *p=&gSaveDeviceState; s32 state=OS_DisableInterrupts();
if(M2C_FIELD(p,s32 *,8)==arg0) {
if(M2C_FIELD(p,s32 *,0x18)!=arg1) SystemHalt();
} else {
goto check;
loop: OS_SleepThread((u8 *)p+0x10);
check: if(M2C_FIELD(p,s32 *,8)!=-3) {goto loop;}
M2C_FIELD(p,s32 *,8)=arg0; M2C_FIELD(p,s32 *,0x18)=arg1;
}
{ u32 count=M2C_FIELD(p,u32 *,12); u32 *out=M2C_FIELD(p,u32 **,0); M2C_FIELD(p,s32 *,12)=count+1; *out=0; }
OS_RestoreInterrupts(state);
}
#pragma opt_instruction_scheduling off
void SaveDevice_Unlock(s32 arg0, s32 arg1) {
s32 OS_DisableInterrupts(void); void OS_RestoreInterrupts(s32); void SystemHalt(void); void OS_WakeupThread(void *);
extern M2C_UNK gSaveDeviceState;
void *p=&gSaveDeviceState; s32 state=OS_DisableInterrupts();
if(M2C_FIELD(p,s32*,8)!=arg0 || M2C_FIELD(p,s32*,12)==0){SystemHalt();goto done;}
if(M2C_FIELD(p,s32*,0x18)!=arg1)SystemHalt();
if(--M2C_FIELD(p,s32*,12)==0){
M2C_FIELD(p,s32*,8)=-3;
M2C_FIELD(p,s32*,0x18)=M2C_FIELD(p,s32*,12);
OS_WakeupThread((u8*)p+0x10);
}
done:
*M2C_FIELD(p,s32**,0)=0;OS_RestoreInterrupts(state);
}
#pragma opt_instruction_scheduling reset
