/* fn_80143908 (0x480): update of the map's water ripple texture (proposed name: WaterRipple::Update).
 * Steps a 32x32 wave simulation of two height fields (neighbours wrap around, two opposite edges of each are held
 * at 0), writes them as the two channels of a 32x32 IA8 texture (4x4 texel blocks) and swaps the texture buffers.
 * Same code as the "waveB" screen filter, fn_8017D428 (rR). */
#include "game/rL_80133EB4/types.h"

struct Ripple {
    u8 pad0[0x48];
    u8* tex;        /* 0x48: texture being drawn */
    u8* back;       /* 0x4C: texture being written */
    f32* s;         /* 0x50: heights, 32x32 */
    f32* t;         /* 0x54 */
    f32* vs;        /* 0x58: speeds */
    f32* vt;        /* 0x5C */
};

struct MapModel {
    u8 pad0[0x63];
    u8 ripple;      /* 0x63: 1 / wave constant, 0 = no ripples */
};

extern "C" {
extern MapModel* fn_8013B9A8(void);
extern void DCFlushRange(void*, u32);

/* Index of texel (x, y) in a texture of 4x4 blocks, w texels wide. */
static inline int TexelIndex(int x, int y, int w) {
    int bw = w >> 2;
    int by = y >> 2;
    int bx = x >> 2;
    int oy = y & 3;
    int ox = x & 3;
    return bx * 16 + ox + oy * 4 + by * bw * 16;
}

void fn_80143908(Ripple* r) {
    MapModel* mm;
    int x;
    int y;
    f32 s[0x400];
    f32 t[0x400];
    if (r->tex == 0) return;
    mm = fn_8013B9A8();
    if (mm == 0) return;
    if (mm->ripple == 0) return;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            int i = x + y * 32;
            s[i] = r->s[i];
            t[i] = r->t[i];
        }
    }
    DCFlushRange(s, 0x1000);
    DCFlushRange(t, 0x1000);
    f32 k = 1.0f / (f32)mm->ripple;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            f32 as = 0.0f;
            f32 at = as;
            int ym = y - 1;
            int i = x + y * 32;
            if (ym < 0) ym = 31;
            int yp = y + 1;
            if (yp > 31) yp = 0;
            int xm = x - 1;
            if (xm < 0) xm = 31;
            int xp = x + 1;
            if (xp > 31) xp = 0;
            as += k * s[x + ym * 32];
            at += k * t[x + ym * 32];
            as += k * s[xp + y * 32];
            at += k * t[xp + y * 32];
            as += k * s[xm + y * 32];
            at += k * t[xm + y * 32];
            as += k * s[x + yp * 32];
            at += k * t[x + yp * 32];
            as -= 4.0f * (k * s[i]);
            at -= 4.0f * (k * t[i]);
            r->vs[i] += as;
            r->vt[i] += at;
            r->s[i] += k * r->vs[i];
            r->t[i] += k * r->vt[i];
            if (x == 0 || x == 31) r->s[i] = 0.0f;
            if (y == 0 || y == 31) r->t[i] = 0.0f;
        }
    }
    u8* old = r->tex;
    u8* tex = r->back;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            int i = x + y * 32;
            u8 a = 127.0f * (1.0f + r->s[i]);
            u8 b = 127.0f * (1.0f + r->t[i]);
            int ofs = TexelIndex(x, y, 32);
            tex[ofs * 2] = a;
            tex[ofs * 2 + 1] = b;
        }
    }
    DCFlushRange(tex, 0x800);
    r->back = old;
    r->tex = tex;
}
}
