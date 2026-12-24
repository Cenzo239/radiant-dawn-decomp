#include "game/rF_8017F400/types.h"

extern "C" {

typedef struct CKey {
    f32 x, y, z;
    f32 tx, ty, tz; /* tangent */
} CKey;

typedef struct CData {
    u8 pad[0x1C];
    int len;    /* 0x1C */
    int n;      /* 0x20 */
    u8 pad24[8];
    CKey* keys; /* 0x2C */
} CData;

extern int fn_801D09F0(void); /* widescreen? */

/* cubic Hermite, without the start value */
static inline f32 Hermite(f32 u, f32 m1, f32 m0, f32 d) {
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 h = -2.0f * u3 + 3.0f * u2;
    f32 h1 = u + (u3 - 2.0f * u2);
    f32 h2 = u3 - u2;
    return h * d + h1 * m0 + h2 * m1;
}

/* gmap: evaluate a curve at distance t; returns 0 when t is off the curve */
int fn_80182B48(void* self, CData* d, f32 t, f32* out) {
    f32 x;
    f32 cx;
    int n;
    int i;
    f32 step;
    CKey* a;
    CKey* b;
    CKey* keys;
    f32 u;

    if (t < 0.0f) return 0;
    n = d->n;
    i = 0;
    step = (f32)d->len / (f32)(n - 1);
    for (; i < n; i++) {
        if ((f32)(i + 1) * step > t) break;
    }
    if (i == n) return 0;
    keys = d->keys;
    a = &keys[i];
    b = &keys[i + 1];
    cx = 304.0f;
    u = (t - step * (f32)i) / step;
    x = a->x + Hermite(u, b->tx, a->tx, b->x - a->x);
    out[0] = x;
    out[1] = a->y + Hermite(u, b->ty, a->ty, b->y - a->y);
    out[2] = a->z + Hermite(u, b->tz, a->tz, b->z - a->z);
    if (fn_801D09F0()) x = 0.7638191f * (x - cx) + cx;
    out[0] = x;
    return 1;
}

}
