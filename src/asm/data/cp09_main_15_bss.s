/* main .bss: 0x0213bbd4–0x0213bc5c (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundChannelSampleState
.type gSoundChannelSampleState, %object
gSoundChannelSampleState:
.size gSoundChannelSampleState, 4
    .zero 4
.global data_0213bbd8
.type data_0213bbd8, %object
data_0213bbd8:
.size data_0213bbd8, 124
    .zero 124
.global gStreamSoundState
.type gStreamSoundState, %object
gStreamSoundState:
.size gStreamSoundState, 8
    .zero 8
