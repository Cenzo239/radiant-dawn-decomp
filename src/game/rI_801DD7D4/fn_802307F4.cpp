/* fn_802307F4 (0x240): enters the "unit chosen" step of the shop: hides widget 5 if it is visible, slides
 * widget 0xb to x=0x149, formats the unit name line into the message buffer and plays voice cue a24.
 * Sibling of fn_80230A34 (fn_8022E2D0.cpp). Round m24: the formatter's case locals are declared at the top of
 * the inline in this order (u0, u1, n, k, u2, id0, id2), which gives case 0's id r30 like the default. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E4D1C(void*, void*, int);
f32 fn_801E33B4(void*);
void* fn_8014C2AC(void*);
void fn_800D0B38(int, void*);
void* fn_8024BC94(void);
const char* fn_8010F5E0(void*);
int fn_8010F64C(void*, int);
int sprintf(char*, const char*, ...);
struct XY { s16 x, y; };
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; };
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }
struct WN { WF w; s8 a40; int a44; u8 a48; };
struct Un { u8 p[0x16]; u16 a16; };
struct S9 { u8 p[0x74]; Wy* a74; u8 p78[0x10]; struct { u8 p[0x24]; void* a24; }* a88; };
static inline void fmtUnit(char* buf, WN* w) {
    Un* u0;
    Un* u1;
    const char* n;
    int k;
    Un* u2;
    int id0;
    int id2;

    switch (*((s8*)fn_8024BC94() + 0x1bc8)) {
    case 0:
        u0 = (Un*)w->a44;
        id0 = u0->a16;
        sprintf(buf, "#P%03x#C%02x%s#c", id0 + 0x80, 0x22, fn_8010F5E0(u0));
        break;
    case 1:
        u1 = (Un*)w->a44;
        n = fn_8010F5E0(u1);
        k = fn_8010F64C(u1, 0);
        sprintf(buf, "%s#C%02x%s#c#P%03x", k, 0x22, n, u1->a16 + 0x80);
        break;
    default:
        u2 = (Un*)w->a44;
        id2 = u2->a16;
        sprintf(buf, "#P%03x#C%02x%s#c", id2 + 0x80, 0x22, fn_8010F5E0(u2));
        break;
    }
}
void fn_802307F4(S9* s) {
    Wy* a;
    f32 v3, v2, v1, v0;
    char buf[0x40];
    FIND(a, 5, a74)
    CHAIN(a, a30, fn_801E33B4, v0, v1, v2, v3)
    if (1.0f != v0) fn_801E4D1C(s, a, 0);
    a = (Wy*)fn_801E5640(s, 0xb, 0);
    if (a->x != 0x149) mv(s, a, 0x149, a->y, 0);
    fmtUnit(buf, (WN*)a);
    fn_800D0B38(0, buf);
    fn_8014C2AC(s->a88->a24);
}
}
