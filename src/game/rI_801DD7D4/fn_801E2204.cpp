/* fn_801E2204 (exact): position of an object in screen space: its own position + offset + *in, in the
 * space of its parent, recursively.
 * The original is one recursive function that MWCC inlines three levels deep; at the innermost level
 * it calls itself and the out-of-line copy of the point sum (fn_801E32C8, in fn_801E32C8.cpp), which
 * the outer levels inline. The link unit holds only this function, so the levels are written out:
 * ptAdd is that sum as an inline, fn_801E32C8 stays an external call. */
#include "game/rI_801DD7D4/types.h"
struct Pt { s16 x, y; };
struct Pu { u16 x, y; };
struct W { u8 p[0xa]; Pu pos; u8 pe[4]; Pt ofs; u8 p16[0x3c-0x16]; W* parent; };
extern "C" {
Pu fn_801E32C8(const Pu& a, const Pt& b);
Pu* fn_801E2204(const W* o, Pu* out, const Pu* in);
}
/* inline copy of fn_801E32C8 */
static inline Pu ptAdd(const Pu& a, const Pt& b) {
    Pu r = a;
    r.x = (s16)r.x + b.x;
    r.y = (s16)r.y + b.y;
    return r;
}
#pragma use_lmw_stmw on
/* third inlined level */
static inline Pu* absPos3(const W* o, Pu* out, const Pu* in) {
    Pu p;
    p.x = o->pos.x;
    p.y = o->pos.y;
    W* w = o->parent;
    if (w) fn_801E2204(w, &p, &p);
    Pu t = fn_801E32C8(fn_801E32C8(p, o->ofs), *(Pt*)in);
    out->x = (s16)t.x; out->y = (s16)t.y;
    return out;
}
static inline Pu* absPos2(const W* o, Pu* out, const Pu* in) {
    Pu p;
    p.x = o->pos.x;
    p.y = o->pos.y;
    W* w = o->parent;
    if (w) absPos3(w, &p, &p);
    Pu t = ptAdd(ptAdd(p, o->ofs), *(Pt*)in);
    out->x = (s16)t.x; out->y = (s16)t.y;
    return out;
}
static inline Pu* absPos1(const W* o, Pu* out, const Pu* in) {
    Pu p;
    p.x = o->pos.x;
    p.y = o->pos.y;
    W* w = o->parent;
    if (w) absPos2(w, &p, &p);
    Pu t = ptAdd(ptAdd(p, o->ofs), *(Pt*)in);
    out->x = (s16)t.x; out->y = (s16)t.y;
    return out;
}
#pragma push
#pragma inline_depth(3)
extern "C" Pu* fn_801E2204(const W* o, Pu* out, const Pu* in) {
    Pu p;
    p.x = o->pos.x;
    p.y = o->pos.y;
    W* w = o->parent;
    if (w) absPos1(w, &p, &p);
    Pu t = ptAdd(ptAdd(p, o->ofs), *(Pt*)in);
    out->x = (s16)t.x; out->y = (s16)t.y;
    return out;
}
#pragma pop
