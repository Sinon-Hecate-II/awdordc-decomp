/* Split from main_0205342C.c; original range 0x02053FE4–0x02054330. */
#include "common.h"
extern M2C_UNK gAsciiUpper;
static inline s32 Upper534(s32 ch) { if(ch < 0 || ch >= 128) return ch; return ((u8 *)&gAsciiUpper)[ch]; }
typedef struct TextPair534 { u8 chars[2]; } TextPair534;
static inline void CopyPair534(void *dst, void *src) { *(TextPair534 *)dst = *(TextPair534 *)src; }
typedef struct RequestPair534 { s32 a,b; } RequestPair534;
typedef struct Unk02053e40 { u32 words[60]; } Unk02053e40;

/* The \field\ names gpiSetInfoField appends for each profile-info field. */
#define gGsKeyNick        data_020fe72c
#define gGsKeyUniqueNick  data_020fe734
#define gGsKeyEmail       data_020fe744
#define gGsKeyFirstName   data_020fe74c
#define gGsKeyLastName    data_020fe758
#define gGsKeyIcqUin      data_020fe764
#define gGsKeyHomepage    data_020fe770
#define gGsKeyZipCode     data_020fe77c
#define gGsKeyCountryCode data_020fe788
#define gGsKeySex         data_020fe7bc
#define gGsKeyAim         data_020fe7cc
#define gGsKeyPic         data_020fe7d4
#define gGsKeyOccupation  data_020fe7dc
#define gGsKeyIndustry    data_020fe7e4
#define gGsKeyIncome      data_020fe7ec
#define gGsKeyMarital     data_020fe7f4
#define gGsKeyChildren    data_020fe7fc
#define gGsKeyInterest1   data_020fe804
#define gGsKeyVideoCard1  data_020fe95c
#define gGsKeyVideoCard2  data_020fe970
#define gGsKeyOsString    data_020fe984
#define gGsKeyPassword    data_020fe938
/* \sex\ values: 0 male, 1 female, 2 unspecified. */
#define gGpiSexMaleCode     data_020fe880
#define gGpiSexFemaleCode   data_020fe884
#define gGpiSexUnknownCode  data_020fe888

#pragma opt_propagation off
/* Set one profile-info field of a GPI connection: `field` is 0x700 + the field
 * index (nick, uniquenick, email, password, ...), `value` is its text.  The
 * string is copied into the connection's local profile record and appended to
 * the outgoing profile-update request, with integer fields parsed instead. */
s32 gpiSetInfoField(s32 *connection, s32 field, s8 *value);
#pragma opt_propagation reset
/* Append the fields of a profile-info ("getprofile") server request to the
 * connection's outgoing command buffer: the session key, the profile id, the
 * operation id and the "\final\" terminator. */
s32 gpiAppendInfoRequest(void **connection, s32 profileId, s32 operationId);

/* Send a type-2 (set) operation for profile profileId. When useLocal is set
 * and the profile is cached, update the cached record first; callback and
 * callbackArg are delivered on completion, and doFinish waits for the result. */
s32 gpiGetInfoInternal(void **connection,s32 profileId,s32 useLocal,s32 doFinish,s32 callback,s32 callbackArg);

/* Allocates and initializes an object structure. */
s32 func_02053e40(void **arg0, void *arg1, Unk02053e40 *arg2);

/* Free the owned copy of a gpi profile-info response cached at record+0xC: its
 * seven owned strings and then the response itself. */
void gpiFreeInfo(void *record);

s32 gpiFinishOperation(void **arg0, void *arg1) {
    void *gpiMalloc(s32);
    void MemSet(void *, s32, s32);
    M2C_UNK gpiSetErrorString(void **, M2C_UNK *);
    M2C_UNK AssertFailed(M2C_UNK, M2C_UNK *, M2C_UNK *, s32);
    s32 gpiAddCallback(void **, RequestPair534, void *, void *, s32);
    extern M2C_UNK data_020fe9ec;
    extern M2C_UNK data_020fe9c4;
    extern M2C_UNK sGpiOperationSourceFile;
    extern M2C_UNK data_020fea10;
    extern M2C_UNK data_020fea24;
    extern M2C_UNK data_020fea38;
    extern M2C_UNK sGpiAssertZero;

    void *base = *arg0;
    void *operation = arg1;
    RequestPair534 pair;
    s32 result;
    void *buffer;

    if (arg0 == NULL) {
        AssertFailed((M2C_UNK)&data_020fe9ec, (M2C_UNK)&sGpiOperationSourceFile, (M2C_UNK)&data_020fe9c4, 0x22);
    }
    if (*arg0 == NULL) {
        AssertFailed((M2C_UNK)&data_020fea10, (M2C_UNK)&sGpiOperationSourceFile, (M2C_UNK)&data_020fe9c4, 0x23);
    }
    if (operation == NULL) {
        AssertFailed((M2C_UNK)&data_020fea24, (M2C_UNK)&sGpiOperationSourceFile, (M2C_UNK)&data_020fe9c4, 0x24);
    }

    pair.a = M2C_FIELD(operation, s32 *, 0xC);
    pair.b = M2C_FIELD(operation, s32 *, 0x10);
    if (pair.a != 0) {
        switch (M2C_FIELD(operation, s32 *, 0x00)) {
            case 0:
                buffer = gpiMalloc(0x20);
                if (buffer == NULL) {
                    gpiSetErrorString(arg0, &data_020fea38);
                    return 1;
                }
                MemSet(buffer, 0, 0x20);
                M2C_FIELD(buffer, s32 *, 0x00) = M2C_FIELD(operation, s32 *, 0x1C);
                if (M2C_FIELD(base, s32 *, 0x418) == 0x201) {
                    M2C_FIELD(buffer, s32 *, 0x04) = M2C_FIELD(base, s32 *, 0x1A0);
                    M2C_FIELD(base, s32 *, 0x1A0) = 0;
                }
                result = gpiAddCallback(arg0, pair, buffer, operation, 0);
                if (result != 0) {
                    return result;
                }
                break;
            case 1:
                buffer = gpiMalloc(8);
                if (buffer == NULL) {
                    gpiSetErrorString(arg0, &data_020fea38);
                    return 1;
                }
                {
                    u8 *p = buffer;
                    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
                    p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
                }
                M2C_FIELD(buffer, s32 *, 0x00) = M2C_FIELD(operation, s32 *, 0x1C);
                result = gpiAddCallback(arg0, pair, buffer, operation, 0);
                if (result != 0) {
                    return result;
                }
                break;
            case 2:
                buffer = gpiMalloc(0x204);
                if (buffer == NULL) {
                    gpiSetErrorString(arg0, &data_020fea38);
                    return 1;
                }
                MemSet(buffer, 0, 0x204);
                M2C_FIELD(buffer, s32 *, 0x00) = M2C_FIELD(operation, s32 *, 0x1C);
                result = gpiAddCallback(arg0, pair, buffer, operation, 0);
                if (result != 0) {
                    return result;
                }
                break;
            case 3:
                buffer = gpiMalloc(0x10);
                if (buffer == NULL) {
                    gpiSetErrorString(arg0, &data_020fea38);
                    return 1;
                }
                {
                    register s32 zero = 0;
                    register unsigned long count = 4;
                    register u8 *ptr = buffer;
                    do {
                        ptr[0] = zero;
                        ptr[1] = zero;
                        ptr[2] = zero;
                        ptr[3] = zero;
                        ptr += 4;
                    } while (--count != 0);
                }
                M2C_FIELD(buffer, s32 *, 0x00) = M2C_FIELD(operation, s32 *, 0x1C);
                M2C_FIELD(buffer, s32 *, 0x0C) = 0;
                result = gpiAddCallback(arg0, pair, buffer, operation, 0);
                if (result != 0) {
                    return result;
                }
                break;
            case 4:
                buffer = gpiMalloc(4);
                if (buffer == NULL) {
                    gpiSetErrorString(arg0, &data_020fea38);
                    return 1;
                }
                {
                    u8 *p = buffer;
                    p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
                }
                M2C_FIELD(buffer, s32 *, 0x00) = M2C_FIELD(operation, s32 *, 0x1C);
                result = gpiAddCallback(arg0, pair, buffer, operation, 0);
                if (result != 0) {
                    return result;
                }
                break;
            default:
                AssertFailed((M2C_UNK)&sGpiAssertZero, (M2C_UNK)&sGpiOperationSourceFile, (M2C_UNK)&data_020fe9c4, 0x6B);
                break;
        }
    }
    return 0;
}

/* Creates a gpi operation of `type` working on `data`, prepends it to the
 * connection's pending operation list and returns it through `operationOut`.
 * A type-0 operation gets id 1; every other type gets the next connection-wide
 * id.  Returns 0, or 1 when the operation could not be allocated. */
s32 gpiAddOperation(void **connection, s32 type, s32 data, void **operationOut, s32 blocking, s32 callback, s32 callbackParam);

