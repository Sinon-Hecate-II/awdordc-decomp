/* ov001 .bss: 0x02192560–0x02192600 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global data_ov001_02192560
.type data_ov001_02192560, %object
data_ov001_02192560:
.size data_ov001_02192560, 8
    .zero 8
.global gOv001CryptSeed
.type gOv001CryptSeed, %object
gOv001CryptSeed:
.size gOv001CryptSeed, 2
    .zero 2
.global gOv001CryptKeyTail
.type gOv001CryptKeyTail, %object
gOv001CryptKeyTail:
.size gOv001CryptKeyTail, 118
    .zero 118
.global gRoomHooks
.type gRoomHooks, %object
gRoomHooks:
.size gRoomHooks, 12
    .zero 12
.global gRoomFreeHook
.type gRoomFreeHook, %object
gRoomFreeHook:
.size gRoomFreeHook, 4
    .zero 4
.global data_ov001_021925f0
.type data_ov001_021925f0, %object
data_ov001_021925f0:
.size data_ov001_021925f0, 16
    .zero 16
