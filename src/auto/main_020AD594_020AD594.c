#include "common.h"
#include "ds3dsprite.h"
s32 *RecordsMenu_GetRecord(s32);

/* Returns the index in the records screen's music list (gRecordTracks) of the
 * entry playing track id `trackId`, or -1 when no entry has it. */
s32 RecordsMenu_FindTrackIndex(s32 trackId)
{
    s32 RecordsMenu_GetTrackCount();
    s32 *RecordsMenu_GetRecord(s32);
    s32 scan[2]; /* scan[0]: the entry's track id, scan[1]: its index */
    s32 count;

    count = RecordsMenu_GetTrackCount();
    for (scan[1] = 0; scan[1] < count; scan[1]++)
    {
        scan[0] = *((s32 *) (((s8 *) RecordsMenu_GetRecord(scan[1])) + 0));
        if (scan[0] == trackId)
        {
            return scan[1];
        }
    }

    return -1;
}
