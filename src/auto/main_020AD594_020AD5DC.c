#include "common.h"
#include "ds3dsprite.h"
s32 *RecordsMenu_GetRecord(s32);

/* Returns how many entries the records screen's music list (gRecordTracks) has:
 * the index of its first zeroed entry, which terminates the table. */
s32 RecordsMenu_GetTrackCount(void) {
    s32 count;

    count = 0;
loop_1:
    if (((RecordTrack *) RecordsMenu_GetRecord(count))->length != 0) {
        count += 1;
        goto loop_1;
    }
    return count;
}
