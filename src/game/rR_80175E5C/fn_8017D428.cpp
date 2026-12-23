/* fn_8017D428 (0x3B0): update of the "waveB" screen filter (proposed name: WaveBFilter::Update).
 * Takes the indirect scale, the tiling and the wave constant from the "waveB" joint of the effect model, steps a
 * 32x32 wave simulation of two height fields (neighbours wrap around, two opposite edges of each are held at 0),
 * writes them as the two channels of a 32x32 IA8 texture (4x4 texel blocks) and swaps the texture buffers. */
#include "game/rR_80175E5C/types.h"
#include "game/rR_80175E5C/u_80175E7C.h"

struct WVec { f32 x, y, z; };

struct WaveB {
    u8 pad00[0x30];
    void* model;    /* 0x30 */
    int scale;      /* 0x34: exponent of the indirect texture matrix */
    f32 tile;       /* 0x38: texture coordinate scale */
    f32 k;          /* 0x3C */
    f32* s;         /* 0x40: heights, 32x32 */
    f32* t;         /* 0x44 */
    f32* vs;        /* 0x48: speeds */
    f32* vt;        /* 0x4C */
    u8 pad50[8];
    u8* tex;        /* 0x58: texture being drawn */
    u8* back;       /* 0x5C: texture being written */
};

extern "C" {
extern const WVec lbl_8036B468;
int fn_80007630(void*, const char*);
u8* fn_800080B8(void*);
void fn_80312DB4(void*, WVec*, WVec*);
void fn_8017F4A0(void*, void*, int);
void DCFlushRange(void*, int);

/* Index of texel (x, y) in a texture of 4x4 blocks, w texels wide. */
static inline int TexelIndex(int x, int y, int w) {
    int bw = w >> 2;
    int by = y >> 2;
    int bx = x >> 2;
    int oy = y & 3;
    int ox = x & 3;
    return bx * 16 + ox + oy * 4 + by * bw * 16;
}

void fn_8017D428(WaveB* o) {
    f32 s[0x400];
    f32 t[0x400];
    int x;
    int y;
    int n = fn_80007630(o->model, STR_WAVEB);
    if (n >= 0) {
        WVec v = lbl_8036B468;
        fn_80312DB4(fn_800080B8(o->model) + n * 0x30, &v, &v);
        o->scale = (int)v.x;
        o->tile = 32.0f * v.y;
        o->k = v.z;
    }
    fn_8017F4A0(s, o->s, 0x1000);
    fn_8017F4A0(t, o->t, 0x1000);
    DCFlushRange(s, 0x1000);
    DCFlushRange(t, 0x1000);
    for (y = 0; y < 0x20; y++) {
        for (x = 0; x < 0x20; x++) {
            f32 as = 0.0f;
            f32 at = 0.0f;
            int i = x + y * 0x20;
            int ym = y - 1;
            int yp;
            int xm;
            int xp;
            if (ym < 0) ym = 0x1F;
            yp = y + 1;
            if (yp > 0x1F) yp = 0;
            xm = x - 1;
            if (xm < 0) xm = 0x1F;
            xp = x + 1;
            if (xp > 0x1F) xp = 0;
            as += o->k * s[x + ym * 0x20];
            at += o->k * t[x + ym * 0x20];
            as += o->k * s[xp + y * 0x20];
            at += o->k * t[xp + y * 0x20];
            as += o->k * s[xm + y * 0x20];
            at += o->k * t[xm + y * 0x20];
            as += o->k * s[x + yp * 0x20];
            at += o->k * t[x + yp * 0x20];
            as -= 4.0f * (o->k * s[i]);
            at -= 4.0f * (o->k * t[i]);
            o->vs[i] += as;
            o->vt[i] += at;
            o->s[i] += o->k * o->vs[i];
            o->t[i] += o->k * o->vt[i];
            if (x == 0 || x == 0x1F) o->s[i] = 0.0f;
            if (y == 0 || y == 0x1F) o->t[i] = 0.0f;
        }
    }
    {
        u8* old = o->tex;
        u8* tex = o->back;
        for (y = 0; y < 0x20; y++) {
            for (x = 0; x < 0x20; x++) {
                int i = x + y * 0x20;
                u8 a = 127.0f * (1.0f + o->s[i]);
                u8 b = 127.0f * (1.0f + o->t[i]);
                int ofs = TexelIndex(x, y, 0x20);
                tex[ofs * 2] = a;
                tex[ofs * 2 + 1] = b;
            }
        }
        DCFlushRange(tex, 0x800);
        o->back = old;
        o->tex = tex;
    }
}
}
