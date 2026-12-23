/* fn_8017C40C (0x974): update of the "wave" (heat haze) screen filter (proposed name: WaveFilter::Update).
 * Builds the 32x32 two-channel displacement texture lbl_804CB8CC (4x4 texel blocks, 2 bytes per texel, 0x80 = no
 * displacement) from the "wave" joint of the effect model:
 *   prm[0], prm[1]  amplitude in s and t (x 127)
 *   prm[2]          radius of the effect around the joint's screen position (x 256), negative = whole screen
 *   prm[3], prm[4]  phase in degrees for the rows / columns (x 8)
 *   prm[5]          degrees covered by the 32 texels (x 8)
 * Each texel gets 128 + fall * amplitude * sin(phase + n * frequency), where fall goes from 1 at the joint to 0 at the
 * radius. Then the outer ring is reset: t on the left and right columns, s on the top and bottom rows.
 * TexelOfs needs the block column from an inline of its own and named in a local (col): that computes it before x & 3
 * and keeps it as the left operand of their sum in the loop over the top and bottom rows. */
#include "game/rR_80175E5C/types.h"
#include "game/rR_80175E5C/u_80175E7C.h"

struct WVec { f32 x, y, z; };

extern "C" {
extern s8 lbl_804CB8CA;
extern u8* lbl_804CB8CC;
extern s16 lbl_803B7878[0x4000];    /* sine, 0x4000 steps per turn */
int fn_80007630(void*, const char*);
void* fn_800078E4(void*, int);
void fn_8000DD0C(void*, void*, f32*, f32);
WVec fn_800076E8(void*, int);
void fn_80011B90(int, WVec*, WVec*);
void fn_80313484(WVec*, WVec*, WVec*);
f32 fn_80313508(WVec*);
u32 fn_8028C1A0(f32);
void fn_8017F464(void*, u32, int);
void DCFlushRange(void*, int);

/* Index of the first texel of the block column that holds x (16 texels per block). */
static inline int BlockColumn(int x) {
    return (x >> 2) * 16;
}

/* Byte offset of texel (x, y) in a 2-byte texture of 4x4 blocks, w texels wide. */
static inline int TexelOfs(int x, int y, int w) {
    int bw = w >> 2;
    int by = y >> 2;
    int col = BlockColumn(x);
    int oy = y & 3;
    int ox = x & 3;
    return (col + (oy * 4 + ox) + by * bw * 16) * 2;
}

static inline f32 Sin16(f32 a) {
    return 0.000061035156f * lbl_803B7878[fn_8028C1A0(2607.5945f * a) & 0x3FFF];
}

void fn_8017C40C(void* mdl) {
    f32 prm[0x2C];
    f32 xs[0x20];
    f32 ys[0x20];
    int j;
    int i;
    int n = fn_80007630(mdl, STR_WAVE);
    if (n >= 0 && lbl_804CB8CA != 0) {
        f32 inv, ax, ay, rad, phx, phy, frq;
        fn_8000DD0C(mdl, fn_800078E4(mdl, n), prm, -1.0f);
        f32 p0 = prm[0];
        f32 p1 = prm[1];
        f32 p2 = prm[2];
        f32 p3 = prm[3];
        f32 p4 = prm[4];
        f32 p5 = prm[5];
        ax = 127.0f * p0;
        ay = 127.0f * p1;
        rad = 256.0f * p2;
        inv = 0.0f == rad ? 0.0f : 1.0f / rad;
        phx = 8.0f * (0.017453292f * p3);
        phy = 8.0f * (0.017453292f * p4);
        frq = 8.0f * (0.017453292f * p5) / 32.0f;
        if (0.0f == ax && 0.0f == ay) {
            fn_8017F464(lbl_804CB8CC, 0x80808080, 0x800);
        } else {
            WVec c = fn_800076E8(mdl, n);
            fn_80011B90(0, &c, &c);
            c.z = 0.0f;
            for (j = 0; j < 0x20; j++) {
                ys[j] = j * 448 / 32;
            }
            for (i = 0; i < 0x20; i++) {
                xs[i] = i * 608 / 32;
            }
            for (j = 0; j < 0x20; j++) {
                f32 aj = j * frq + phx;
                for (i = 0; i < 0x20; i++) {
                    f32 ai = i * frq + phy;
                    int o = TexelOfs(i, j, 0x20);
                    f32 fall = 1.0f;
                    if (rad >= 0.0f) {
                        WVec t = {0.0f, 0.0f, 0.0f};
                        t.x = xs[i];
                        t.y = ys[j];
                        fn_80313484(&c, &t, &t);
                        fall = inv * (rad - fn_80313508(&t));
                    }
                    if (fall < 0.0f) {
                        lbl_804CB8CC[o] = 0x80;
                        lbl_804CB8CC[o + 1] = 0x80;
                    } else {
                        f32 va = fall * (ax * Sin16(aj));
                        f32 vb = fall * (ay * Sin16(ai));
                        lbl_804CB8CC[o] = (int)(128.0f + va);
                        lbl_804CB8CC[o + 1] = (int)(128.0f + vb);
                    }
                }
            }
            for (j = 0; j < 0x20; j++) {
                lbl_804CB8CC[TexelOfs(0, j, 0x20) + 1] = 0x80;
                lbl_804CB8CC[TexelOfs(0x1F, j, 0x20) + 1] = 0x80;
            }
            for (i = 0; i < 0x20; i++) {
                lbl_804CB8CC[TexelOfs(i, 0, 0x20)] = 0x80;
                lbl_804CB8CC[TexelOfs(i, 0x1F, 0x20)] = 0x80;
            }
        }
        DCFlushRange(lbl_804CB8CC, 0x800);
    }
}
}
