/* ov000 .bss: 0x021e1468–0x021e1500 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gAiCommandTimer
.type gAiCommandTimer, %object
gAiCommandTimer:
.size gAiCommandTimer, 4
    .zero 4
.global data_ov000_021e146c
.type data_ov000_021e146c, %object
data_ov000_021e146c:
.size data_ov000_021e146c, 8
    .zero 8
.global gAiEnemyKindHealth
.type gAiEnemyKindHealth, %object
gAiEnemyKindHealth:
.size gAiEnemyKindHealth, 54
    .zero 54
.global gAiFriendlyKindHealth
.type gAiFriendlyKindHealth, %object
gAiFriendlyKindHealth:
.size gAiFriendlyKindHealth, 54
    .zero 54
.global gAreaEffectCallbacks
.type gAreaEffectCallbacks, %object
gAreaEffectCallbacks:
.size gAreaEffectCallbacks, 32
    .zero 32
