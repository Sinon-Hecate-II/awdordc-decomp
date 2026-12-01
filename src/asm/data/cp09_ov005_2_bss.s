/* ov005 .bss: 0x02221300–0x02221320 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gHistoryMenu
.type gHistoryMenu, %object
gHistoryMenu:
.size gHistoryMenu, 4
    .zero 4
.global gRecordsMenuState
.type gRecordsMenuState, %object
gRecordsMenuState:
.size gRecordsMenuState, 12
    .zero 12
.global gOv005MenuState
.type gOv005MenuState, %object
gOv005MenuState:
.size gOv005MenuState, 16
    .zero 16
