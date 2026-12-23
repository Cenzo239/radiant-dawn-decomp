/* fn_801478F4 (0x204): packs the 8-bit shadow image `src` (proposed name: UploadShadowTexture).
 * The image is lbl_804CB872 x lbl_804CB874 pixels. Its high nibbles go into the I4 texture of the current buffer,
 * lbl_80413F00[lbl_804CB871]: one 8x8 tile at a time, one u32 of eight texels per tile row. src == 0 clears the
 * texture. Either way its 0x2000 bytes are flushed from the data cache.
 *
 * Loop shape: the pixel loop counts down (`while (n--)`) and indexes with its own `i`. The IR unroller skips that form
 * and the code generator unrolls it 8x, so all texels share the same registers. The extra index also makes the row body
 * long enough (18 instructions, limit 70 per unrolled loop) for the row loop to unroll 2x and not 4x. */
#include "game/rL_80133EB4/types.h"

extern "C" {
extern u8 lbl_804CB871;     /* index of the texture being written, 0..2 */
extern s16 lbl_804CB872;    /* width */
extern s16 lbl_804CB874;    /* height */
extern u8* lbl_80413F00[];  /* I4 textures */
extern void fn_8017F464(void*, int, int);
extern void DCFlushRange(void*, u32);

void fn_801478F4(u8* src) {
    if (src == 0) {
        fn_8017F464(lbl_80413F00[lbl_804CB871], 0, 0x2000);
    } else {
        int w = lbl_804CB872;
        int h = lbl_804CB874;
        u8* tile;
        u8* row;
        u32* d = (u32*)lbl_80413F00[lbl_804CB871];
        u32 v = 0;
        int y;
        int x;
        int r;
        for (y = 0; y < h; y += 8) {
            for (x = 0; x < w; x += 8) {
                tile = src + x;
                for (r = 0; r < 8; r++) {
                    int i = 0;
                    int n = 8;
                    row = tile + w * (y + r);
                    while (n--) {
                        v <<= 4;
                        v |= (row[i++] >> 4) & 0xF;
                    }
                    *d++ = v;
                }
            }
        }
    }
    DCFlushRange(lbl_80413F00[lbl_804CB871], 0x2000);
}
}
