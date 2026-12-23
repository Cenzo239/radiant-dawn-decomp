#include "game/rA_800068A0/types.h"
/* Catmull-Rom subdivision of a Vec polyline. Returns the number of points written. */
extern "C" {
typedef struct Vec { f32 x, y, z; } Vec;
extern void fn_8001F0A4(Vec* a, Vec* b, Vec* c, Vec* d);
static inline f32 herm(f32 a, f32 b, f32 c, f32 d, f32 t) {
    f32 h00 = (2.0f * t + 1.0f) * ((t - 1.0f) * (t - 1.0f));
    f32 h01 = (3.0f - 2.0f * t) * (t * t);
    f32 h10 = t * ((1.0f - t) * (1.0f - t));
    f32 h11 = t * ((t - 1.0f) * t);
    return h00 * b + h01 * c + h10 * (0.5 * (c - a)) + h11 * (0.5 * (d - b));
}
int fn_8001F1D4(Vec* in0, Vec* out, int n, int seg, int smooth) {
    Vec* p0;
    Vec* in;
    f32 t;
    Vec* p2;
    int i;
    int k;
    Vec* o;
    Vec* p3;
    int j;
    f32 dt;
    Vec d;
    Vec c;
    Vec b;
    Vec a;
    in = in0;
    k = 0;
    dt = 1.0f / (f32)seg;
    { Vec* q = out; q += k++; q->x = in->x; q->y = in->y; q->z = in->z; }
    i = 0;
    for (; i < n - 1; in++, i++, k++) {
        p0 = in;
        p2 = in;
        p3 = in;
        if (i > 0) p0 = in - 1;
        if (i < n - 1) {
            p2 = in + 1;
            p3 = p2;
        }
        if (i < n - 2) p3 = p3 + 1;
        a.x = p0->x;
        a.y = p0->y;
        a.z = p0->z;
        b.x = in->x;
        b.y = in->y;
        b.z = in->z;
        c.x = p2->x;
        c.y = p2->y;
        c.z = p2->z;
        d.x = p3->x;
        d.y = p3->y;
        d.z = p3->z;
        if (smooth != 0) fn_8001F0A4(&a, &b, &c, &d);
        o = &out[k];
        for (j = 1; j < seg; j++, o++) {
            t = (f32)j * dt;
            o->x = herm(a.x, b.x, c.x, d.x, t);
            o->y = herm(a.y, b.y, c.y, d.y, t);
            o->z = herm(a.z, b.z, c.z, d.z, t);
            k++;
        }
        out[k].x = c.x;
        out[k].y = c.y;
        out[k].z = c.z;
    }
    return k;
}
}
