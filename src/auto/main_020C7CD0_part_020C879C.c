/* Split from main_020C7CD0.c; original range 0x020C879C–0x020C8B0C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 bytes[6]; u16 value; u32 year:8,month:6,day:6,hour:6,minute:6; u32 second:6,code:12,rest:14; u32 tail; } CompareRecord;
typedef struct { u8 low:6, state:2; u8 pad[7]; u16 x:6,y:6,rest:4; u8 unkA; u8 kind:4, high:4; } RestoredUnit;
static inline void RestoreKind(RestoredUnit *p,u8 v) {p->kind=v;}
static inline void RestoreX(RestoredUnit *p,u16 v) {p->x=v;}
static inline void RestoreY(RestoredUnit *p,u16 v) {p->y=v;}
static inline void RestoreState(RestoredUnit *p,u8 v) {p->state=v;}
typedef struct { u8 pad0[0xa10]; u16 tiles[0x508]; u8 cells[0x2338]; u16 rows[0xcf6]; u16 width,height; } Map8484;
typedef union {u32 word; struct {u32 low:10;u32 kind:5;u32 gap:3;u32 mode:4;u32 high:10;} bits; struct {u32 x:5,y:5,kind:5,owner:3,mode:4,state:2,unused:8;} fields;} PackedEntry;

/* Expands a compact saved map record into the runtime map record: copies the
 * shared header and the terrain cells, then moves the packed unit entries from
 * +0x1E4 to +0x3D8. The source may be the destination, so a temporary copy of
 * the saved record is taken first in that case. */
void ExpandMapRecord(void *arg0, void *arg1);

/* Return the saved-record header at `slot` in the campaign map header table
 * (a raw table index, not a campaign map id). */
s32 GetCampaignMapHeader(s32 slot);

/* Return the campaign map's header record for a campaign map id: the
 * MapRecordHeader at the map's index in the gCampaignMapHeaders table. */
s32 GetMapRecord();

/* Pointer to the date/checksum/console-id stamp (MAP_RECORD_STAMP) of campaign
 * map record `mapId`. */
s32 GetMapRecordStamp(s32 mapId);

/* Pointer to the map settings block (MAP_RECORD_SETTINGS) of the campaign map
 * record for the map id the caller passes in r0. */
s32 GetMapRecordSettings(void);

/* The save-record type under which campaign map `mapId` is stored
 * (SAVE_TYPE_CAMPAIGN_MAP plus the map's index in the campaign table). */
s32 GetCampaignMapSaveType(s32 mapId);

/* Whether `mapId` is a campaign map id and its saved record is in use (it has a
 * name and a player count). */
u8 IsCampaignMapRecordValid(s32 mapId);

/* Whether a campaign map record can be played: it must be a campaign slot whose
 * record holds a real player count (0 = empty slot, 0xFF = count not set). */
s32 IsCampaignMapRecordPlayable(s32 mapId);

/* Whether a campaign map record may be shared: it must be a valid, playable,
 * locally saved record of a map the player has cleared, no larger than 10x10
 * cells and holding at most 50 units. */
u8 IsCampaignMapAvailable(s32 mapId);

/* Return the name of the campaign map record for `mapId` (its name field), or the
 * localized empty-name text when the record holds no player count (an empty slot). */
s32 GetCampaignMapName(s32 mapId);

/* Index of campaign map `mapId` in the campaign map header table. */
s32 GetCampaignMapIndex(s32 mapId);

/* How many players the campaign map `mapId` is saved for, or 0 when its slot
 * holds no record (no magic, or an empty name). */
s32 GetCampaignMapPlayerCount(s32 mapId);

/* Whether `mapId` is the last campaign map the player cleared, as recorded in the
 * versus battle record: true while that record holds a battle, the id is a
 * campaign map id and it matches the id saved in the record. */
s32 IsLastCampaignMap(s32 mapId);

/* Whether campaign map record `mapId` was created on this console: a valid
 * campaign record whose stored stamp (GetMapRecordStamp) carries the local
 * console's MAC address. */
s32 IsLocalCampaignMapRecord(s32 mapId);

/* Whether the current campaign map is one received over a link that is not stored
 * here yet: a valid campaign-map record that is not local, whose slot does not
 * already hold a saved user map, with no rating yet in its stamp and a nonzero
 * map code. */
u8 IsReceivedCampaignMap(s32 mapId);

/* Set a campaign map's star rating: reloads the map's saved record into the
 * map-record buffer, writes `mode` into the top three bits of its stamp word
 * (1..5, set by the map-rating screen), flags the map in the campaign map
 * bitmap, then saves the record back to its slot. */
s32 SetCampaignMapRating(s32 mapId, s32 mode);

/* Normalizes the AI action steps saved with the units of a map record that has
 * just been loaded: a unit still saved in step 0 or 1 drops back to step 0, and
 * the attack and capture steps are kept so the action the unit was in the middle
 * of is resumed.  Steps 2..5 and 7 are left alone, and the kinds whose unit-kind
 * record leaves UNIT_KIND_STATS_UNK_6C clear are skipped. */
s32 ResetSavedUnitActions(void *record);

/* Rebuild the battle-map units from a saved map record's packed entries, and
 * reselect the saved unit for every player that had one. */
void RestoreMapUnits(s32 record);

/* Set the battle map up from a saved map record: its name, player count and the
 * five player-slot ids, then its width and height. */
void ApplyMapHeader(MapRecordHeader *record);

/* Applies a saved map record's terrain bytes to the runtime map: for every cell it
 * stores the byte as the cell's terrain and sets the cell's tile id from it. */
s32 ApplyMapTerrain(s32 terrain);

/* Install a saved map record on the battle map: its header (name, players,
 * size), then its terrain area, which starts right after the 0x54-byte header. */
void ApplyMapRecord(MapRecordHeader *record);

/* Apply a saved map record's units to the battle map: normalize the AI action
 * steps saved with them, then rebuild the units and the selected unit per player. */
void RestoreSavedMapUnits(s32 record);

/* Load the saved record of map `mapId` into the map-record buffer and install it
 * on the battle map: its header and terrain, its units, the property-cell list
 * and the map view.  Returns 0 when the record could not be loaded. */
s32 LoadMapById(s32 mapId);

/* Load campaign map `mapId`'s newest saved record into `buffer` and report
 * whether that record still matches the map's own record. */
s32 LoadMapRecord(s32 mapId, s32 buffer);

/* Store a campaign map's record: take the map's save slot and, when `record` is
 * a valid map record, write the full-size runtime record into it. Returns 1 when
 * it was written. */
s32 StoreCampaignMapRecord(s32 mapId, s32 record);

/* Whether `buffer` holds a valid map record that matches campaign map `mapId`'s
 * own stored record (used to check a loaded save record still fits the map). */
u8 DoesMapRecordMatchBuffer(s32 mapId, s32 buffer);

/* Pack the current system date/time and a CRC of the record data into its header. */
void func_020c86a8(void *p);

void PackCurrentMapRecord(void *arg0){
extern void **gCurrentMap;extern s8 gTerrainPropertyFlags[];
void MI_CpuFill32(s32,s32,s32);void StringCopy(void *,void *);s32 GetPlayerTeam(s32);s32 GetPlayerIdForSlot(s32);void MI_CpuCopy32(void *,void *,s32);void func_020c86a8(void *);void *GetMapSettings(void);
u8 counts[6];u8 *out=arg0;
u8 *cursor=out+0x54;
u16 i;
MI_CpuFill32(0,(s32)out,0x6f8);*(u32 *)out=0x20070731;
StringCopy(out+6,(u8 *)*gCurrentMap+0x5120);
out[4]=((Map8484 *)*gCurrentMap)->width;out[5]=((Map8484 *)*gCurrentMap)->height;
{s32 y,x;
y=0;x=0;do{if(GetPlayerTeam(x))y=(u16)(y+1);x=(u16)(x+1);}while((u32)x<5);
if((u32)y<2)out[0x27]=255;else out[0x27]=y;
x=0;do{out[0x28+x]=GetPlayerIdForSlot(x);x=(u16)(x+1);}while((u32)x<5);
i=0;do{counts[i]=0;i++;}while(i<6);
y=0;while(y<M2C_FIELD(*gCurrentMap,u16 *,0x5146)){
x=0;while(x<M2C_FIELD(*gCurrentMap,u16 *,0x5144)){
Map8484 *map=*gCurrentMap;
s32 row=map->rows[y];
s32 cell=M2C_FIELD((u8 *)map+x+row,u8 *,0x1420);
*cursor++=cell;if(gTerrainPropertyFlags[cell&31]){counts[5]++;counts[cell>>5]++;}
x++;
}y++;
}
}
{s32 k;RestoredUnit *unit;u16 used;
used=0;
for(k=1;k<256;k++){
unit=(RestoredUnit *)((u8 *)*gCurrentMap+0x59a4+k*14);
if(unit->low){
((PackedEntry *)(out+0x3d8))[used].fields.x=M2C_FIELD(unit,u8 *,1);
((PackedEntry *)(out+0x3d8))[used].fields.y=M2C_FIELD(unit,u8 *,2);
((PackedEntry *)(out+0x3d8))[used].fields.owner=unit ? (unit ? (((s32)((u8 *)unit-((u8 *)*gCurrentMap+0x59a4))/14)>>6):0)+1:0;
((PackedEntry *)(out+0x3d8))[used].fields.kind=unit->low;
((PackedEntry *)(out+0x3d8))[used].fields.mode=unit->kind;
((PackedEntry *)(out+0x3d8))[used].fields.state=unit->state;
((PackedEntry *)(out+0x3d8))[used].fields.unused=0;
used++;
}
}
out[0x2f]=used;
}
i=0;do{if(counts[0]<counts[i])counts[0]=counts[i];i++;}while(i<5);
out[0x2d]=counts[5];out[0x2e]=counts[0]+1;
MI_CpuCopy32(GetMapSettings(),out+0x30,16);func_020c86a8(out);
}

/* Returns 1 if the two save/checkpoint record blobs compare equal field-by-field. */
u8 MapRecordsMatch(u8 *lhs, u8 *rhs);

/* Return whether a stored six-byte hardware address matches this console's MAC address. */
s32 IsLocalMacAddress(s32 storedAddress);

