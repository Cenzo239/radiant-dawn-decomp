/* fn_800D5DC4: exact. World position of a selection (its actor's own position call, else fn_800D5B4C) passed
 * through fn_80011B90. The original inlines fn_800D5C44, which inlines fn_800D5B4C; both are repeated here as
 * inlines.
 * Lever for the stack order (v, call result, copy, work vector from low to high): the zeroed work vector of the
 * fn_800D5B4C copy is a `Vec()` temporary passed by reference. Temporaries of one inline ascend in creation
 * order above its locals; a named local of the inner inline would take the lowest slot. */
#include "game/rK_800CF8BC/types.h"
#include "game/rH_80112B48/map.h"

extern Map lbl_803EC898;

struct Actor {
    u8 pad0[4];
    Vec pos; /* 0x04 */
};

struct BUnit {
    u8 pad0[0x102];
    s8 x; /* 0x102 */
    s8 y; /* 0x103 */
    u8 pad104[0x3F0 - 0x104];
    Actor* actor; /* 0x3F0 */
};

struct Sel {
    BUnit* u;
};

extern "C" {
f32 fn_801142F0(Map*, f32, f32);
Vec fn_800F7790(Actor*);
void fn_80011B90(int, Vec*, Vec*);
Vec fn_800D5DC4(Sel* s);
}

static inline Actor* SelActor(Sel* s) {
    if (s->u) {
        return s->u->actor;
    }
    return 0;
}

#pragma inline_max_size(1000)

/* Body of fn_800D5B4C, working in the zeroed temporary the caller passes. */
static inline Vec SquarePos(Sel* s, const Vec& tmp) {
    Vec& w = (Vec&)tmp;
    BUnit* u = s->u;
    Actor* a = SelActor(s);
    if (a) {
        f32 az;
        f32 ay;
        f32 ax;
        ax = a->pos.x;
        ay = a->pos.y;
        az = a->pos.z;
        w.x = ax;
        w.y = ay;
        w.z = az;
    } else if (u) {
        w.x = 0.5f + u->x;
        w.y = 0.5f + u->y;
        w.z = fn_801142F0(&lbl_803EC898, w.x, w.y);
    }
    return w;
}

/* Body of fn_800D5C44. */
static inline Vec SelPos(Sel* s) {
    Vec v = {0.0f, 0.0f, 0.0f};
    Actor* a = SelActor(s);
    if (a) {
        v = fn_800F7790(a);
    } else {
        v = SquarePos(s, Vec());
    }
    return v;
}

Vec fn_800D5DC4(Sel* s) {
    Vec r = SelPos(s);
    fn_80011B90(0, &r, &r);
    return r;
}
