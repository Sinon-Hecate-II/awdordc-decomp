/* Split from main_0208FE7C.c; original range 0x02090CBC–0x02090E00. */
#include "common.h"
#include "sprite_script.h"
#include "sound.h"
static inline void CallNodeMethod(void *node) {
    M2C_FIELD(*(void **)node, void (**)(void *), 0)(node);
}

void UpdateStreamedMusicVolume(void);

/* Play sound effect `soundId` at `volume`: when the effect actually started, set
 * the sound-effect player's volume to that value. Returns 1 (success) even when
 * the effect did not play. */
s32 Sound_PlayEffectAtVolume(s32 soundId, s32 volume);

/* Set the current sound-effect player's volume at once, without a fade (the
 * shortcut Sound_PlayEffectAtVolume uses after starting a sound); it reports
 * success even when the sound system is off. */
s32 SetSoundEffectVolume(s32 volume);

/* Fade the sound-effect player's volume to targetVolume over frames frames; a
 * snapVolume other than -1 sets the volume at once before the fade starts.
 * Returns 0 while the sound system is off or the player is not ready. */
s32 Sound_FadeEffectVolume(s32 snapVolume, s32 targetVolume, s32 frames);

/* True once the sound driver reports its player ready to take commands. */
u8 IsSoundPlayerReady(void);

/* Returns 1 when the sound driver counted a sound within the last `frames` frames
 * (its SOUND_STATE_FRAME is within that many of gFrameCounter), 0 once that
 * window has passed or the sound player is not ready. */
u8 Sound_WasPlayedWithin(s32 frames);

/* Pan the sound-effect player (0xFFFF tells the driver to keep the volume it has).
 * Returns 0 while the sound system is off or the player is not ready, 1 once the
 * pan was handed to the driver. */
s32 SetSoundEffectPan(M2C_UNK pan);

/* Play packed sound `packedSoundId` (its low 16 bits name the sound, the high 16
 * bits its archive) on sound-effect slot `slot`, stopping the slot's current sound
 * first; `channel` -1 uses the slot's default channel. Returns 0 while the sound
 * system is off, 1 once the sound was handed to the slot. */
s32 PlaySlotPendingSound(s32 slot, M2C_UNK channel, M2C_UNK packedSoundId);

/* Stop the sound playing in effect slot `slot`: the slot's voice is released at
 * once when `fadeFrames` is 0, otherwise faded out over that many frames.  Returns
 * 0 while the sound system is off or the slot is already silent. */
s32 StopSlotSound(s32 slot, s32 fadeFrames);

/* Returns 1 while sound effect slot `slot` has a live player handle, 0 once the
 * slot is silent. */
u8 IsSlotSoundActive(s32 slot);

/* Hand a pending volume change for slot `slot` to the sound driver, but only
 * while the sound system is up and the slot's player is active. Returns 0 when
 * nothing was handed over, 1 once the driver took it. */
s32 SetSlotSoundPending(s32 slot, s32 volume, s32 frames);

/* Set the pan of the sound playing on effect slot `slot` (-0x80 hard left,
 * 0x7F hard right). Returns 0 while the sound system is off or the slot is
 * silent, 1 once the pan was handed to the driver. */
s32 SetSlotSoundPan(s32 slot, s32 pan);

/* Fade the scripted sound playing in effect slot `slot` to `volume` over
 * `frames` frames. Returns 0 while the sound system is off or the slot is
 * silent, 1 once the fade was handed to the driver. */
s32 PlaySlotScriptedSound(s32 slot, s32 volume, s32 frames);

/* Play packed sound `packedSoundId` on effect slot `slot` (`channel` -1 keeps
 * the slot's default channel) and set the played sound's volume to `volume`;
 * always returns 1. */
s32 PlaySlotScriptedSoundAtVolume(s32 slot, s32 channel, s32 packedSoundId, s32 volume);

/* Starts music track `trackId`: an id with bit 0x10000 names a sound-archive
 * entry played on the streamed music player, any other id a music sequence
 * played on the sequence player.  Returns 0 while the sound system is off or the
 * player could not start, 1 once it started. */
s32 StartMusicTrack(s32 trackId);

/* Fade the running music players out to silence over `frames` frames (0 stops
 * them at once): each of the sequence and streamed-sound players is left alone
 * when it is not active.  Returns 0 while the sound system is off. */
s32 FadeOutMusic(s32 frames);

/* Fade the volume of both of the game's sound players (the sequence player and
 * the effect player) to `targetVolume` over `frames` frames.  A `snapVolume`
 * other than -1 sets the volume to it at once before the fade starts. */
s32 Sound_FadeVolume(s32 snapVolume, s32 targetVolume, s32 frames);

/* True while the game's music sequence player is running, i.e. the sound driver
 * has SOUND_STATE_SEQUENCE_ACTIVE set. */
u8 IsMusicSequencePlayerActive(void);

/* True while the game's streamed music sound player is running, i.e. the sound
 * driver has SOUND_STATE_SOUND_ACTIVE set. */
u8 IsMusicSoundPlayerActive(void);

/* Run one frame of the sound driver, unless the sound system is off
 * (SOUND_STATE_ENABLED clear).  NitroMain calls it with the per-frame sprite
 * updates. */
void Sound_UpdateDriverIfEnabled(void);

/* Push a new heap section on the sound player, so the allocations made from here
 * on can be rolled back; nothing happens while the sound system is off. */
void Sound_PushPlayerHeapSection(void);

/* Load the game's main sound data into the sound player opened by
 * OpenSoundPlayer: sequence archive 1 and sound bank 0x24 (the archive that
 * holds the music and sound effects), then sound group 1, which lists the
 * resources the game plays from. */
void LoadMainSoundData(void);

/* Load a sequence archive and a sound bank into the sound player's heap: the two
 * loads run between the heap-access calls of Sound_GetPlayerFreeHeap.  Does nothing while
 * the sound system is off. */
void LoadSoundSequenceArchiveAndBank(s32 archiveId, s32 bankId);

/* Load sound group `groupId` into the sound player's heap; the player's free heap
 * is sampled before and after the group's items are loaded. */
s32 Sound_LoadGroup(s32 groupId);

/* Rewind the music player's recorded heap state by the requested frame count, clamping the new position to zero. */
void RewindMusicPlayerHeapByFrames(s32 frames);

/* Effective music volume: the channel's three 0..127 volume levels (master, the
 * player's music setting and the fade/duck level) multiplied together and scaled
 * back to the 0..127 range by dividing by full volume once per level. */
s32 GetMusicVolume(void);

/* Combine the SOUND_VOLUME_LEVELS volume factors of the sound-effect channels
 * (master, user setting and fade, each 0..SOUND_VOLUME_MAX) into their single
 * effective volume, kept within 0..SOUND_VOLUME_MAX. */
s32 Sound_GetEffectVolume(void);

/* Re-apply the current effective music volume to both voices of the streamed
 * music sound player, while that player is active. */
void UpdateStreamedMusicVolume(void);

/* Apply the current effective music volume to the music mix channel, then to the
 * streamed music player's voices. */
void Sound_ApplyMusicVolume(void);

/* Re-apply the current effective sound-effect volume to the mix volume of every
 * effect channel; channel 0 carries the music, so only channels 1..11 are set. */
void Sound_ApplyEffectVolume(void);

/* Reset every music and sound-effect volume level to full, then apply the new
 * effective volumes to the sound channels. */
void Sound_InitVolumes(void);

/* Set one of the music volume levels (0 = master, 1 = the player's music
 * setting, 2 = the fade/duck level) to `volume`, clamped to 0..SOUND_VOLUME_MAX,
 * and re-apply the resulting music volume to the mixer. */
void SetMusicVolumeLevel(s32 level, s32 volume);

/* Set sound-effect channel `channel`'s volume in the gSoundEffectVolumeLevels
 * table, clamped to 0..SOUND_VOLUME_MAX, then recompute the effect volumes. */
void SetSoundEffectVolumeLevel(s32 channel, s32 volume);

/* Read one music volume level (0 = master, 1 = the player's setting, 2 = fade/
 * duck; see SOUND_VOLUME_LEVEL_*), each stored 0..SOUND_VOLUME_MAX. GetMusicVolume
 * multiplies the three together, SetMusicVolumeLevel writes one. */
u8 GetMusicVolumeLevel(s32 level);

/* Initialise a freshly allocated script player for `object`: attach the script and the
 * slot's entries, set the position, tile and priority, and make it the object's first
 * player.  x carries its upper bits in SPRITE_PLAYER_X_HIGH, y likewise. */
void SpritePlayer_Init(void *player, void *object, u8 *script, u8 slot, u16 x, u16 y, u16 tile, s32 priority);

/* Appends a new script player to the end of `parent`'s list and starts it on the
 * same script at the given slot: it copies the position, tile, priority and flags
 * of the list's last player (whose script and owner it inherits), resets its wait
 * counter and links it in after that player. */
void SpritePlayer_SpawnChild(void *player, void *parent, s32 slot);

/* Move `player` and every player linked after it in the list to (x, y). */
void SpritePlayer_SetListPosition(void *player, s32 x, s32 y);

/* Unlink a script player from its owner's list and free it. */
void SpritePlayer_Remove(void *player);

/* Free every script player in the list headed by `players`, then clear the owning
 * sprite's player-list head so it no longer points at the freed players. */
void SpritePlayer_FreeList(void **players);

/* Advances one frame of a script player: while its delay counter is nonzero it
   only counts down; otherwise it walks the 0x10-byte script entries at the
   cursor - executing command entries (stop, relative jump, linear search, spawn
   a child player) and arming the next wait from a delay entry - then recurses
   into the next player in the list. */
void func_020908dc(void *player);

/* Walk every script player in the list forward past its wait entries to the next
 * control command, spawning the child players a SPRITE_SCRIPT_SPAWN command asks
 * for; the owning sprite's auxiliary object list is released first.  Recurses
 * into the next player in the list. */
void SpritePlayer_AdvanceToCommand(void *player);

/* Draw one script player into the 3D sprite engine, then every player after it
 * on the same owner's list (SPRITE_PLAYER_NEXT).  Hidden players are skipped and
 * the draw helper is picked by SPRITE_PLAYER_FLAG_3D. */
void SpritePlayer_DrawList(void *player);

/* Tear down the auxiliary sprite-object list hung off a scripted sprite: call
 * each node's deleting destructor, then clear the owner's aux-list pointer. */
void Sprite_DestroyAuxList(void *aux);

s32 UpdateScriptedSprite(void *p) {
void func_020908dc(void *);void func_02090d84(void *);void DeleteSpriteObject(void *);void SpritePlayer_DrawList(void *);
void *q;
if(M2C_FIELD(p,void **,0x38))func_020908dc(M2C_FIELD(p,void **,0x38));
q=M2C_FIELD(p,void **,0x3C);
if(q) {
Call02090Node(q);q=M2C_FIELD(q,void **,0xC);
if(q) {
Call02090Node(q);q=M2C_FIELD(q,void **,0xC);
if(q) {
Call02090Node(q);q=M2C_FIELD(q,void **,0xC);
if(q) {
Call02090Node(q);q=M2C_FIELD(q,void **,0xC);
if(q)func_02090d84(q);
}}}}
if(!M2C_FIELD(p,void **,0x38) && !M2C_FIELD(p,void **,0x3C))DeleteSpriteObject(p);
else if(M2C_FIELD(p,void **,0x38))SpritePlayer_DrawList(M2C_FIELD(p,void **,0x38));
}

#pragma optimization_level 4
void func_02090d84(void *arg0) {
void *node;
CallNodeMethod(arg0); node=arg0;
node=M2C_FIELD(node,void **,12); if(!node)return;
CallNodeMethod(node);
node=M2C_FIELD(node,void **,12); if(!node)return;
CallNodeMethod(node);
node=M2C_FIELD(node,void **,12); if(!node)return;
CallNodeMethod(node);
node=M2C_FIELD(node,void **,12); if(!node)return;
func_02090d84(node);
}
#pragma optimization_level reset
/* Tail-call thunk: run one update frame of the scripted sprite `sprite`. */
void UpdateScriptedSpriteThunk(void *sprite);
