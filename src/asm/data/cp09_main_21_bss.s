/* main .bss: 0x0213dc60–0x0213dd10 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gGhiSocketState
.type gGhiSocketState, %object
gGhiSocketState:
.size gGhiSocketState, 8
    .zero 8
.global data_0213dc68
.type data_0213dc68, %object
data_0213dc68:
.size data_0213dc68, 16
    .zero 16
.global data_0213dc78
.type data_0213dc78, %object
data_0213dc78:
.size data_0213dc78, 20
    .zero 20
.global data_0213dc8c
.type data_0213dc8c, %object
data_0213dc8c:
.size data_0213dc8c, 24
    .zero 24
.global gHttpPortOverride
.type gHttpPortOverride, %object
gHttpPortOverride:
.size gHttpPortOverride, 4
    .zero 4
.global gHttpServerOverride
.type gHttpServerOverride, %object
gHttpServerOverride:
.size gHttpServerOverride, 4
    .zero 4
.global gGhiConnectionList
.type gGhiConnectionList, %object
gGhiConnectionList:
.size gGhiConnectionList, 16
    .zero 16
.global gGhiInitCount
.type gGhiInitCount, %object
gGhiInitCount:
.size gGhiInitCount, 4
    .zero 4
.global ghiPostLengthCache
.type ghiPostLengthCache, %object
ghiPostLengthCache:
.size ghiPostLengthCache, 16
    .zero 16
.global gGpiBucketScratchState
.type gGpiBucketScratchState, %object
gGpiBucketScratchState:
.size gGpiBucketScratchState, 8
    .zero 8
.global gGpiBucketTmpDouble
.type gGpiBucketTmpDouble, %object
gGpiBucketTmpDouble:
.size gGpiBucketTmpDouble, 8
    .zero 8
.global gGpiInfoState
.type gGpiInfoState, %object
gGpiInfoState:
.size gGpiInfoState, 48
    .zero 48
