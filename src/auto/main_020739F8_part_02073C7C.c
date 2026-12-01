/* Split from main_020739F8.c; original range 0x02073C7C–0x02073EB8. */
#include "common.h"
#include "cpp_exception.h"
#pragma cplusplus on
extern "C" {
void StdUnexpected(void);
M2C_UNK StdTerminate(void);
void *DecodeExceptionValue(void *, s32 *);
void *DecodeExceptionSignedValue(void *, s32 *);
s32 ExceptionTypeMatches(M2C_UNK,void *);
void func_020746a4(void);
void func_0207465c(void *,void *,void *);
void BadExceptionDestructor(void);
extern u8 data_021009a4[],data_02100998[],data_021009bc[];
}
#pragma cplusplus off

typedef struct { s32 v[21]; } CtxTail_020739f8;
typedef struct { s32 f0, f1, f2, f3, f4, f5, f6; CtxTail_020739f8 tail; } CtxState_020739f8;
typedef struct { s32 t0, t1, t2, t3, t4, t5; } CtxToken_020739f8;
typedef struct { CtxToken_020739f8 token; CtxState_020739f8 state; } Ctx_020739f8;
typedef struct { s32 a,b,c,d; } CtxOperands_020739f8;

#pragma scheduling off
s32 func_020739f8(void *arg0, void *arg1);
#pragma scheduling reset
/* True when the catch type pattern in typePattern matches any of the thrown
 * type names listed in the decoded exception context. */
s32 ExceptionTypeMatches(M2C_UNK typePattern, void *exception);

#pragma cplusplus on
#pragma exceptions on
extern "C" void func_02073bd0(void *arg0);
#pragma exceptions off
#pragma cplusplus off

/* Complete-object destructor for std::bad_exception (vtable slot [0] at
 * data_02100998). Empty: neither std::bad_exception nor its std::exception
 * base owns any resources, so the destructor chain has nothing to do. */
void BadExceptionDestructor(void);

#pragma scheduling on
#pragma peephole off
void func_02073c7c(s32 *arg0, s32 *arg1, void *arg2, s32 arg3) {
 M2C_UNK func_02073148(void *, s32 *, s32);
 M2C_UNK func_0207462c(void *, s32 *, s32);
 void *base; s32 offset; void *entry;
 register s32 value=arg3;
 func_02073148(arg0,arg1,value);
 base=M2C_FIELD(arg0,void **,0x18); offset=M2C_FIELD(arg2,s32 *,8); entry=(u8*)base+offset;
 M2C_FIELD(entry,s32 *,0)=M2C_FIELD(arg0,s32 *,4);
 M2C_FIELD(entry,s32 *,4)=M2C_FIELD(arg0,s32 *,0);
 M2C_FIELD(entry,s32 *,8)=M2C_FIELD(arg0,s32 *,8);
 M2C_FIELD(entry,s32 *,0x14)=value;
 func_0207462c(arg0,arg1,*arg1+M2C_FIELD(arg2,s32 *,4));
}
#pragma peephole reset
#pragma scheduling reset
u8 *func_02073cdc(void *arg0, void *arg1, s32 *arg2) {
    u8 GetExceptionOpcode(CtxToken_020739f8 *);
    s32 func_02072dc0(Ctx_020739f8 *);
    void *DecodeExceptionValue(void *, M2C_UNK *);
    void *DecodeExceptionSignedValue(void *, s32 *);
    M2C_UNK StdTerminate(void);
    s32 func_02074330(M2C_UNK, s32, M2C_UNK *);
    s32 ExceptionTypeMatches(M2C_UNK, void *);
    void func_02073c7c(s32 *, s32 *, void *, s32);
    s32 code;
    Ctx_020739f8 ctx;
    s32 values[3];
    CtxOperands_020739f8 operands;

    ctx.token.t0 = ((s32 *)arg1)[0];
    ctx.token.t1 = ((s32 *)arg1)[1];
    ctx.token.t2 = ((s32 *)arg1)[2];
    ctx.token.t3 = ((s32 *)arg1)[3];
    ctx.token.t4 = ((s32 *)arg1)[4];
    ctx.token.t5 = ((s32 *)arg1)[5];
    ctx.state.f0 = ((CtxState_020739f8 *)arg0)->f0;
    ctx.state.f1 = ((CtxState_020739f8 *)arg0)->f1;
    ctx.state.f2 = ((CtxState_020739f8 *)arg0)->f2;
    ctx.state.f3 = ((CtxState_020739f8 *)arg0)->f3;
    ctx.state.f4 = ((CtxState_020739f8 *)arg0)->f4;
    ctx.state.f5 = ((CtxState_020739f8 *)arg0)->f5;
    ctx.state.f6 = ((CtxState_020739f8 *)arg0)->f6;
    ctx.state.tail = ((CtxState_020739f8 *)arg0)->tail;

    code = GetExceptionOpcode(&ctx.token);
    for (;;) {
        switch (code) {
        case 12: {
            u8 *node = (u8 *)ctx.token.t2;
            values[0] = node[1] | (node[2] << 8) | (node[3] << 16) | (node[4] << 24);
            {
                u8 *r = (u8 *)DecodeExceptionValue(node + 5, &values[1]);
                DecodeExceptionSignedValue(r, &values[2]);
            }
            if (func_02074330(((CtxState_020739f8 *)arg0)->f0, values[0], arg2) != 0) {
                goto done;
            }
            break;
        }
        case 15: {
            u8 *node = (u8 *)ctx.token.t2;
            u8 *r;
            r = (u8 *)DecodeExceptionValue(node + 1, &operands.a);
            r = (u8 *)DecodeExceptionValue(r, &operands.b);
            r = (u8 *)DecodeExceptionSignedValue(r, &operands.c);
            operands.d = (s32)r;
            if (ExceptionTypeMatches(((CtxState_020739f8 *)arg0)->f0, &operands.a) != 0) {
                    break;
            }
            func_02073c7c((s32 *)arg0, (s32 *)arg1, (void *)&operands.a, (s32)node);
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        case 1:
        case 14:
        default:
            StdTerminate();
            goto done;
        }
        func_02072dc0(&ctx);
        code = GetExceptionOpcode(&ctx.token);
    }
done:
    return (u8 *)ctx.token.t2;
}
#pragma opt_common_subs reset
/* Fill the running exception frame record's handler entry, at stack address
 * record[0x18] + stackOffset: copy the record's three saved pointers and store the
 * resume address record[4] + resume.  When the record's type pattern starts with a
 * '*' the entry holds a pointer to the address instead of the address itself. */
void Js_BuildHandlerEntry(void *record, s32 stackOffset, s32 resume);

/* Execute the handler of the record whose frame is frame: decode the handlers of the
 * record's data block (JsRecordRef.data) into the handler and the record's data, then
 * run the block's opcodes until one continues or ends execution.  Returns 0 when the
 * block runs to its end (or the record has no handler). */
void Js_RunHandler(void *a);

/* Run the deleting destructor of the object described by `record`: when the record
 * holds an object pointer (+0x00) and a destructor (+0x08), call destructor(object, -1)
 * to destroy and free it. */
void DeleteScopedObject(void *record);

/* std::bad_exception deleting destructor (vtable data_02100998): free the
 * exception object and return it. */
s32 DeleteBadException(s32 exception);

/* std::bad_exception::what(): return the exception's message string. */
char *BadExceptionWhat(void);

/* Run the C++ static constructors the linker collected in the ARM9 program's
 * .ctor table (ARM9_CTOR_START): the table is a null-terminated array of
 * function pointers, called in order. */
void RunStaticInitializers(void);

/* Run and unlink every function on the C++ exit-function list, handing each its
 * stored argument and -1, until the list is empty. */
void RunExitFunctions(void);

#pragma cplusplus on
#pragma exceptions on
extern "C" void DestroyPartialArray(u32 arg0,u32 arg1,s32 arg2,M2C_UNK (*arg3)(u32));
extern "C" void DestroyPartialArray(u32, u32, s32, M2C_UNK (*)(u32));
/* Construct `count` array elements starting at `first`, `stride` bytes apart, by
 * calling `constructor` on each.  If a constructor throws, destroy the elements
 * already built (in reverse order, through `destructor`) and rethrow. */
extern "C" void ConstructArray(s32 first, s32 count, s32 stride, M2C_UNK (*constructor)(s32), s32 destructor);
#pragma cplusplus on
#pragma exceptions on
/* Destroy `count` array elements in reverse, `stride` bytes apart: `first` is the
 * base and the elements end at first + count * stride, so each step subtracts the
 * stride and calls `destructor` on the element.  Does nothing without a
 * destructor. */
extern "C" void DestroyArray(s32 first, s32 count, s32 stride, M2C_UNK (*destructor)(s32));
#pragma exceptions off
#pragma cplusplus off
/* Destructor of a class with no user-defined destructor body: nothing to
 * destroy, so it returns to the caller unchanged (a bare `bx lr`). */
void DestroyEmptyBase(void);

/* True when two C++ type_info objects are equal (the comparison dynamic_cast
 * relies on): the same object, or the same mangled type name. */
s32 TypeInfoEquals(TypeInfo *typeInfo, TypeInfo *other);

/* Non-deleting destructor of std::detail::default_delete<char[]> (its RTTI
 * record's vtable, data_02100a2c): run the class's empty destructor and return
 * the object still allocated. */
s32 DestroyDefaultDeleteCharArray(s32 object);

/* CodeWarrior's deleting-destructor helper for an empty class: run the class's
 * (empty) destructor, free the object and leave its address in r0, which is what
 * a delete expression expects back. */
s32 func_02074268(s32 object);

/* Non-deleting destructor of a runtime object whose class has an empty
 * destructor: run the empty base destructor and return the object still
 * allocated. */
s32 DestroyEmptyObject(s32 object);

/* Complete-object (non-deleting) destructor of the empty object: run its
 * base-object destructor and return the object still allocated. */
s32 DestroyEmptyObjectComplete(s32 object);

/* Deleting destructor of an object whose class has an empty destructor: run the
 * class's destructor (DestroyEmptyObject), free the object and return its
 * address, which is what the caller's delete expression expects back. */
s32 DeleteEmptyObject(s32 object);

/* Default std::terminate handler: flush the pending socket events. */
void DefaultTerminateHandler(void);

/* Forward to the standard terminate routine (which calls the installed
 * terminate handler). */
s32 DefaultUnexpectedHandler(void);

/* std::terminate: dispatch to the installed terminate handler, whose default
 * (DefaultTerminateHandler) flushes the pending socket events. */
M2C_UNK StdTerminate(void);

/* std::unexpected: dispatch to the current unexpected handler.  Its default
 * handler calls std::terminate, which dispatches to the terminate handler. */
void StdUnexpected(void);

/* Push an exit-function record (a node for __cxa_atexit) onto gExitFunctionList:
 * it stores the callback and its argument, then becomes the new list head. */
void RegisterExitFunction(s32 argument, s32 callback, void *node);

#pragma opt_common_subs off
s32 func_02074330(M2C_UNK arg0,s32 arg1,M2C_UNK *arg2);
#pragma opt_common_subs reset
/* Restore one frame's saved registers while unwinding: pop the registers the
 * block marked in JS_FRAME_SAVE_MASK from below JS_FRAME_TOP + JS_FRAME_SAVE_SIZE
 * (16 bytes higher when the block is ID4) into the frame, point JS_FRAME_PREV at
 * the previous frame, and return the restored link register (JS_FRAME_SAVED_LR)
 * the caller looks the exception handler up for. */
s32 Js_RestoreFrameRegisters(void *frame);

/* Decode a handler's data block (state->data) into the unwinder's frame record:
 * copy which JS_KIND_* bits the block's header sets into the record, take the
 * block's register count into the record's save mask, decode the block's two
 * values, then pick the frame pointer the handler's operands are read from. */
void Js_DecodeFrameData(void *frame, void *state);

/* The default exception-table lookup: point the lookup context at the game's
 * whole C++ exception table and report that the table covers every address. */
s32 __FindExceptionTable(void *arg0);

/* Skip the header of a CodeWarrior exception data block: decode the first value
 * at +2 (the register mask) and, when the block's flags mark an immediate
 * operand (JS_KIND_IMMEDIATE), the value that operand takes from the frame.
 * Returns the cursor just past the header. */
u8 *SkipExceptionDataHeader(u8 *data);

/* Forward to the semihosting system-call wrapper func_02072a68. */
s32 func_020746f0(void);

/* Checksum of an archive block: the sum of its bytes from SAVE_ARCHIVE_SUMMARY
 * up to its SAVE_ARCHIVE_LENGTH, stored at SAVE_ARCHIVE_CHECKSUM.  A block that
 * claims to be longer than SAVE_ARCHIVE_MAX_SIZE has no valid checksum (0). */
s32 SaveArchive_ComputeChecksum(s32 unused,u8 *block);

/* True when `header` is a plausible block header of the card save archive: the
 * block magic, a length within the block, a known block type, version 1, and
 * (except for the save-list head, whose two words are a timestamp) two block
 * links that are within range or empty.  The first argument is unused. */
s32 IsSaveArchiveBlockValid(s32 unused,void *header);

/* True when a save-archive block's stored checksum matches the checksum computed
 * over its contents. The first argument is the save context, unused here. */
u8 SaveArchive_IsChecksumValid(s32 unused, u8 *block);

/* Check that a save-list record's link chain is consistent: walk its forward (+0x08)
 * and backward (+0x0A) links, and at each step require the linked record to point back
 * at the record it came from, be in use (rank 3), and share the record's kind (+0x06).
 * Returns 1 when the whole chain is consistent, 0 on a cycle or a bad link. */
s32 IsNodeChainValid(s32 table, s32 index);

