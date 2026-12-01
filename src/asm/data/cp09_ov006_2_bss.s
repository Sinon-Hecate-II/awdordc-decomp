/* ov006 .bss: 0x02218e00–0x02218e40 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gMapCodeString
.type gMapCodeString, %object
gMapCodeString:
.size gMapCodeString, 16
    .zero 16
.global gFriendCodeInput
.type gFriendCodeInput, %object
gFriendCodeInput:
.size gFriendCodeInput, 16
    .zero 16
.global gMapOfferState
.type gMapOfferState, %object
gMapOfferState:
.size gMapOfferState, 12
    .zero 12
.global gReceivedMapValue
.type gReceivedMapValue, %object
gReceivedMapValue:
.size gReceivedMapValue, 16
    .zero 16
.global data_ov006_02218e3c
.type data_ov006_02218e3c, %object
data_ov006_02218e3c:
.size data_ov006_02218e3c, 4
    .zero 4
