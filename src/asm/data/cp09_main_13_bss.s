/* main .bss: 0x0213b704–0x0213b724 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundChannels
.type gSoundChannels, %object
gSoundChannels:
.size gSoundChannels, 24
    .zero 24
.global gSoundChannelVoiceLimits
.type gSoundChannelVoiceLimits, %object
gSoundChannelVoiceLimits:
.size gSoundChannelVoiceLimits, 4
    .zero 4
.global gSoundChannelVolumes
.type gSoundChannelVolumes, %object
gSoundChannelVolumes:
.size gSoundChannelVolumes, 4
    .zero 4
