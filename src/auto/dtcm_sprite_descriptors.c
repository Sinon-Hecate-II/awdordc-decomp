/* DTCM, 0x027e005c–0x027e00bc. One OAM entry per sprite descriptor.
 * Words: entry count, ATTR0 shape, ATTR1 size, ATTR2 defaults.
 * Writable data is required to preserve the retail DTCM section placement. */
#include "common.h"
#define SPRITE_DESC(name, shape, size) u16 name[4] = {1, (shape) << 14, (size) << 14, 0}
/* CodeWarrior emits all but the final declaration in reverse order; keep this ordering. */
SPRITE_DESC(gSpriteDesc32x32, 0, 2);
SPRITE_DESC(gSpriteDesc16x8, 1, 0);
SPRITE_DESC(gSpriteDesc8x32, 2, 1);
SPRITE_DESC(gSpriteDesc32x64, 2, 3);
SPRITE_DESC(gSpriteDesc64x64, 0, 3);
SPRITE_DESC(gSpriteDesc8x8, 0, 0);
SPRITE_DESC(gSpriteDesc32x8, 1, 1);
SPRITE_DESC(gSpriteDesc16x32, 2, 2);
SPRITE_DESC(gSpriteDesc8x16, 2, 0);
SPRITE_DESC(gSpriteDesc16x16, 0, 1);
SPRITE_DESC(gSpriteDesc32x16, 1, 2);
SPRITE_DESC(gSpriteDesc64x32, 1, 3);
#undef SPRITE_DESC
