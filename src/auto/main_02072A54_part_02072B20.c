/* Split from main_02072A54.c; original range 0x02072B20–0x02072DC0. */
#include "common.h"
#include "cpp_exception.h"
typedef struct { u8 type:5; } RuntimeType;

/* The exception-lookup context shared by __FindExceptionTable and the landing-pad
 * lookup.  __FindExceptionTable fills the table range; the lookup then records the
 * enclosing function, its language-specific data area (LSDA) and the landing pad,
 * which the unwinder walks from there. */
#define EXC_LOOKUP_FUNC_START  0x00 /* u32 address of the function containing the PC */
#define EXC_LOOKUP_LSDA        0x04 /* void *language-specific data area of that function */
#define EXC_LOOKUP_LANDING_PAD 0x08 /* void *landing pad the PC maps to */
#define EXC_LOOKUP_TABLE_START 0x0C /* u32 *start of the exception table */
#define EXC_LOOKUP_TABLE_END   0x10 /* u32 *end of the exception table */
#define EXC_TABLE_ENTRY_SIZE   12   /* bytes per exception table entry */
#define EXC_ENTRY_INLINE_LSDA  0x01 /* entry word 1 bit 0: the LSDA follows inline at entry+8 */

s32 SemihostingReadChar(void);

s32 func_02072a68(void);

/* Console input hook of the MSL stdio streams: read up to *count characters into
 * `buffer`, stopping after a carriage return or line feed, and store the number
 * of characters consumed back into *count.  `handle` is not used. */
s32 __read_console(s32 handle, u8 *buffer, u32 *count);

/* Console output hook of the MSL stdio streams: send each of the *count
 * characters in `buffer` through the per-character hook.  `handle` is not used. */
s32 __write_console(s32 handle, u8 *buffer, u32 *count);

/* Console close hook of the MSL stdio streams: the semihosting console needs no
 * teardown, so closing always succeeds.  `handle` is not used. */
s32 __close_console(s32 handle);

s32 SaveContext(void *buf);

#pragma opt_common_subs off
/* Decode one signed compact value of a CodeWarrior exception table: the same
 * encoding as DecodeExceptionValue, but the first byte is signed, so the value
 * is sign-extended and can be negative (it is used for offsets). Returns the
 * cursor just past the value. */
void *DecodeExceptionSignedValue(void *cursor, s32 *out) {
    s8 first;
    u8 second;
    u8 third;
    first = M2C_FIELD(cursor, s8 *, 0);
    if (!(first & CPP_EXCEPTION_VALUE_LONG2)) {
        *out = first >> 1;
        return cursor + 1;
    }
    second = M2C_FIELD(cursor, u8 *, 1);
    if (!(first & CPP_EXCEPTION_VALUE_LONG3)) {
        *out = second | ((first >> 2) << 8);
        return cursor + 2;
    }
    third = M2C_FIELD(cursor, u8 *, 2);
    if (!(first & CPP_EXCEPTION_VALUE_LONG4)) {
        *out = (first >> 3) << 16 | second << 8 | third;
        return cursor + 3;
    }
    *out = (first >> 3) << 24 | second << 16 | third << 8 | M2C_FIELD(cursor, u8 *, 3);
    return cursor + 4;
}
#pragma opt_common_subs off
/* Decode one compact value of a CodeWarrior exception table: bits 0..2 of the
 * first byte say how many bytes follow (none, one, two or three), the first
 * byte's other bits are the value's high bits and the following bytes are
 * little-endian. Returns the cursor just past the value. */
void *DecodeExceptionValue(u8 *cursor,u32 *out) {
    u32 first;
    u8 second;
    u8 third;
    first=*cursor;
    if(!(first&CPP_EXCEPTION_VALUE_LONG2)) { *out=first>>1; return cursor+1; }
    second=cursor[1];
    if(!(first&CPP_EXCEPTION_VALUE_LONG3)) { *out=second|((first>>2)<<8); return cursor+2; }
    third=cursor[2];
    if(!(first&CPP_EXCEPTION_VALUE_LONG4)) { *out=(first>>3)<<16 | second<<8 | third; return cursor+3; }
    *out=(first>>3)<<24 | second<<16 | third<<8 | cursor[3]; return cursor+4;
}
#pragma opt_common_subs reset
/* Binary-search the sorted C++ exception table of `count` entries for the entry
 * whose [start, start + (range & ~1)] covers `addr`; returns it, or NULL. */
void *FindExceptionTableEntry(u32 *table,s32 count,u32 addr) {
    s32 mid;
    CppExceptionEntry *entry;
    s32 lo=0;
    s32 hi=count-1;
    while(lo<=hi) {
        mid=(lo+hi)>>1;
        entry=(CppExceptionEntry *)((u8 *)table+mid*EXC_TABLE_ENTRY_SIZE);
        if(addr<entry->start) hi=mid-1;
        else if(addr>entry->start+(entry->range&~1U)) lo=mid+1;
        else return entry;
    }
    return 0;
}

/* Find the exception table entry that covers the program counter `pc` and resolve
   its landing pad: record the enclosing function and its language-specific data
   area in the lookup context, then walk the LSDA's delta-encoded call-site table
   for the site containing the PC and set the landing pad to that site's offset. */
void FindExceptionTableHandler(s32 pc, void *ctx) {
    s32 __FindExceptionTable(void *, s32);
    void *DecodeExceptionValue(u8 *, u32 *);
    void *FindExceptionTableEntry(u32 *, s32, u32);
    s32 SkipExceptionDataHeader(void *);
    u32 siteOffset;
    u32 siteLength;
    u32 landingOffset;
    u32 *tableStart;
    u32 *entry;
    s32 tableEnd;
    u32 pcOffset;
    u32 cursorOffset;
    void *p;
    void *lsda;
    M2C_FIELD(ctx, s32 *, EXC_LOOKUP_LSDA) = 0;
    M2C_FIELD(ctx, s32 *, EXC_LOOKUP_LANDING_PAD) = 0;
    if (__FindExceptionTable(ctx, pc) == 0) {
        return;
    }
    tableStart = M2C_FIELD(ctx, u32 *, EXC_LOOKUP_TABLE_START);
    tableEnd = M2C_FIELD(ctx, s32 *, EXC_LOOKUP_TABLE_END);
    entry = FindExceptionTableEntry(tableStart, (tableEnd - (s32)tableStart) / EXC_TABLE_ENTRY_SIZE, (u32)pc);
    if (entry == NULL) {
        return;
    }
    if (M2C_FIELD(entry, s32 *, 4) & EXC_ENTRY_INLINE_LSDA) {
        lsda = (void *)((u8 *)entry + 8);
    } else {
        lsda = M2C_FIELD(entry, void **, 8);
    }
    M2C_FIELD(ctx, void **, EXC_LOOKUP_LSDA) = lsda;
    M2C_FIELD(ctx, s32 *, EXC_LOOKUP_FUNC_START) = M2C_FIELD(entry, s32 *, 0);
    pcOffset = (u32)(pc - M2C_FIELD(entry, s32 *, 0));
    p = SkipExceptionDataHeader(M2C_FIELD(ctx, void **, EXC_LOOKUP_LSDA));
    cursorOffset = 0;
loop:
    p = DecodeExceptionValue((u8 *)p, &siteOffset);
    if (siteOffset == 0) {
        return;
    }
    p = DecodeExceptionValue((u8 *)p, &siteLength);
    p = DecodeExceptionValue((u8 *)p, &landingOffset);
    {
        u32 siteStart = cursorOffset + siteOffset;
        if (pcOffset < siteStart) {
            return;
        }
        cursorOffset = siteStart + siteLength;
        if (pcOffset > cursorOffset) {
            goto loop;
        }
    }
    M2C_FIELD(ctx, void **, EXC_LOOKUP_LANDING_PAD) = (void *)((u8 *)M2C_FIELD(ctx, void **, EXC_LOOKUP_LSDA) + landingOffset);
    return;
}

/* The 5-bit opcode of the exception-handling token's current byte (the byte the
 * token's cursor at +0x08 points at); 0 when the token has no cursor. */
u8 GetExceptionOpcode(void *token) {
    u8 *p = M2C_FIELD(token, u8 **, 8);
    s32 code;
    if (p) code = *p & 0x1f;
    else code = 0;
    return (u8)code;
}

#pragma push
#pragma opt_common_subs off
s32 func_02072dc0(void *arg0);
#pragma pop
void func_02073148(s32 arg0, void *arg1, s32 arg2);

