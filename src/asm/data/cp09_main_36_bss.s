/* main .bss: 0x02157718–0x02157880 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gEventFlagsLow
.type gEventFlagsLow, %object
gEventFlagsLow:
.size gEventFlagsLow, 4
    .zero 4
.global gEventFlagsMid
.type gEventFlagsMid, %object
gEventFlagsMid:
.size gEventFlagsMid, 8
    .zero 8
.global gSeenMapBackgroundFlags
.type gSeenMapBackgroundFlags, %object
gSeenMapBackgroundFlags:
.size gSeenMapBackgroundFlags, 16
    .zero 16
.global gRecordsMusicHeard
.type gRecordsMusicHeard, %object
gRecordsMusicHeard:
.size gRecordsMusicHeard, 8
    .zero 8
.global gListRowFlags
.type gListRowFlags, %object
gListRowFlags:
.size gListRowFlags, 8
    .zero 8
.global gMapListFlags
.type gMapListFlags, %object
gMapListFlags:
.size gMapListFlags, 35
    .zero 35
.global gCampaignMapPlayed
.type gCampaignMapPlayed, %object
gCampaignMapPlayed:
.size gCampaignMapPlayed, 35
    .zero 35
.global gCampaignMapCleared
.type gCampaignMapCleared, %object
gCampaignMapCleared:
.size gCampaignMapCleared, 35
    .zero 35
.global gCampaignMapSaved
.type gCampaignMapSaved, %object
gCampaignMapSaved:
.size gCampaignMapSaved, 7
    .zero 7
.global gResourceLoaded
.type gResourceLoaded, %object
gResourceLoaded:
.size gResourceLoaded, 12
    .zero 12
.global data_021577c0
.type data_021577c0, %object
data_021577c0:
.size data_021577c0, 32
    .zero 32
.global gEffectNarcOpenCount
.type gEffectNarcOpenCount, %object
gEffectNarcOpenCount:
.size gEffectNarcOpenCount, 4
    .zero 4
.global gSoundTimerState
.type gSoundTimerState, %object
gSoundTimerState:
.size gSoundTimerState, 4
    .zero 4
.global gSoundTimerTicks
.type gSoundTimerTicks, %object
gSoundTimerTicks:
.size gSoundTimerTicks, 36
    .zero 36
.global gSoundTimerElapsed
.type gSoundTimerElapsed, %object
gSoundTimerElapsed:
.size gSoundTimerElapsed, 36
    .zero 36
.global gSoundDriverState
.type gSoundDriverState, %object
gSoundDriverState:
.size gSoundDriverState, 4
    .zero 4
.global gSoundEffectPlayer
.type gSoundEffectPlayer, %object
gSoundEffectPlayer:
.size gSoundEffectPlayer, 4
    .zero 4
.global gMusicSoundPlayer
.type gMusicSoundPlayer, %object
gMusicSoundPlayer:
.size gMusicSoundPlayer, 4
    .zero 4
.global gMusicSequencePlayer
.type gMusicSequencePlayer, %object
gMusicSequencePlayer:
.size gMusicSequencePlayer, 20
    .zero 20
.global gSoundEffectSlotHandles
.type gSoundEffectSlotHandles, %object
gSoundEffectSlotHandles:
.size gSoundEffectSlotHandles, 16
    .zero 16
.global gSoundFrameIds
.type gSoundFrameIds, %object
gSoundFrameIds:
.size gSoundFrameIds, 32
    .zero 32
