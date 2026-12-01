/* ov003 .bss: 0x022111c0–0x02211200 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gOv003SceneState
.type gOv003SceneState, %object
gOv003SceneState:
.size gOv003SceneState, 20
    .zero 20
.global gDownloadedMapIds
.type gDownloadedMapIds, %object
gDownloadedMapIds:
.size gDownloadedMapIds, 10
    .zero 10
.global gSelectedMapIds
.type gSelectedMapIds, %object
gSelectedMapIds:
.size gSelectedMapIds, 10
    .zero 10
.global data_ov003_022111e8
.type data_ov003_022111e8, %object
data_ov003_022111e8:
.size data_ov003_022111e8, 24
    .zero 24
