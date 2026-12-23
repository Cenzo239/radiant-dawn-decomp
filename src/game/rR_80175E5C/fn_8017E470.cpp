/* Light set fade process step, the two-colour version of fn_8017EE1C: optional delay, then an eased lerp of the
   ambient colour and of the colour of the set's light of type 1. When the time is up the process ends if both
   targets equal the rest colours, otherwise it leaves its loop. fn_8017E470, called through fn_8017E9DC.
   Proposed name: LightSetFade_Loop. */
#include "game/rR_80175E5C/types.h"

struct GXColor {
    u8 r, g, b, a;
};

/* GLight and GLightSet as in rA_800068A0/fn_8000F48C.cpp. */
struct GLight {
    u8 id;
    u8 type;
    u8 x2;
    s8 link;
    GXColor color;    /* 0x04 */
    u8 pad8[0x24 - 0x8];
};

struct GLightSet {
    u8 x0[2];
    GXColor ambient;  /* 0x02 */
    u8 x6[2];
    GLight lights[8]; /* 0x08 */
};

/* One faded colour. */
struct FadeColor {
    GXColor cur;
    GXColor to;
    GXColor from;
    GXColor rest;
};

struct LightSetFade {
    u8 pad0[0x30];
    s16 set;           /* 0x30: light set number */
    s16 dur;           /* 0x32 */
    s16 delay;         /* 0x34 */
    s16 t;             /* 0x36 */
    FadeColor ambient; /* 0x38 */
    FadeColor light;   /* 0x48 */
};

extern "C" {
f32 fn_8001EBC8(int, f32, f32, f32, f32);
f32 fn_8001EF30(f32, f32, f32, f32);
GLightSet* fn_80010BB0(int);          /* GLightSet_Get */
GLight* fn_80010DA4(GLightSet*, int); /* GLightSet_FindType */
void fn_80081A90(void*);              /* Proc_End */
void fn_80083B78(void*);              /* Proc_Break */
}

static inline GXColor Lerp(GXColor from, GXColor to, f32 k) {
    GXColor c;
    if (k < 0.0f) {
        k = 0.0f;
    }
    if (k > 1.0f) {
        k = 1.0f;
    }
    c.r = (int)fn_8001EF30(from.r, to.r, 1.0f, k);
    c.g = (int)fn_8001EF30(from.g, to.g, 1.0f, k);
    c.b = (int)fn_8001EF30(from.b, to.b, 1.0f, k);
    c.a = (int)fn_8001EF30(from.a, to.a, 1.0f, k);
    return c;
}

static inline f32 Ease(f32 t, f32 n) {
    return fn_8001EBC8(2, 0.0f, 1.0f, n, t);
}

static inline bool Eq(GXColor a, GXColor b) {
    if (a.r != b.r) return false;
    if (a.g != b.g) return false;
    if (a.b != b.b) return false;
    return a.a == b.a;
}

extern "C" void fn_8017E470(LightSetFade* o) {
    f32 k;
    GLightSet* set;
    GLight* light;
    if (o->delay > 0) {
        o->delay--;
        return;
    }
    o->t++;
    if (o->t >= o->dur) {
        o->t = o->dur;
    }
    k = Ease(o->t, o->dur);
    o->ambient.cur = Lerp(o->ambient.from, o->ambient.to, k);
    o->light.cur = Lerp(o->light.from, o->light.to, k);
    set = fn_80010BB0(o->set);
    set->ambient.r = o->ambient.cur.r;
    set->ambient.g = o->ambient.cur.g;
    set->ambient.b = o->ambient.cur.b;
    set->ambient.a = o->ambient.cur.a;
    light = fn_80010DA4(set, 1);
    if (light != NULL) {
        light->color.r = o->light.cur.r;
        light->color.g = o->light.cur.g;
        light->color.b = o->light.cur.b;
        light->color.a = o->light.cur.a;
    }
    if (o->t >= o->dur) {
        if (Eq(o->ambient.to, o->ambient.rest) && Eq(o->light.to, o->light.rest)) {
            fn_80081A90(o);
        } else {
            fn_80083B78(o);
        }
    }
}
