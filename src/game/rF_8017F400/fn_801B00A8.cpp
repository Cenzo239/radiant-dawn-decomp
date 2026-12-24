/* fn_801B00A8: draw callback of the tutorial menu: clips what follows to a rectangle (x, y, width, height). */
#include "game/rF_8017F400/types.h"

extern "C" {

extern void fn_803080DC(int x, int y, int w, int h); /* GXSetScissor */

void fn_801B00A8(void* unused, s16* r)
{
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

}
