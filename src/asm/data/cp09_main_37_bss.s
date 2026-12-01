/* main .bss: 0x02157910–0x02157918 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundEffectVolumeLevels
.type gSoundEffectVolumeLevels, %object
gSoundEffectVolumeLevels:
.size gSoundEffectVolumeLevels, 4
    .zero 4
.global gMusicVolumeLevels
.type gMusicVolumeLevels, %object
gMusicVolumeLevels:
.size gMusicVolumeLevels, 4
    .zero 4
