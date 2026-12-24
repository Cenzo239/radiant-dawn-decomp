#include "game/rP_80105B04/slot.h"
/* "BioParam" is in the string pool of the file, with the "BioData" of fn_80106F98.cpp. */
#pragma pool_strings on
#pragma readonly_strings on

struct BioParam { f32 v; u8 b[8]; };
struct Out7 { s8 v[7]; };
extern "C" {
extern void* lbl_804CA6CC;
extern void* lbl_804CA6D0;
void* fn_80077064(const char* name);
int fn_8011B77C(void* skills, void* id);

static inline void Tab(f32* out, f32 k) {
    BioParam* p = (BioParam*)fn_80077064("BioParam");
    out[0] = p[0].v * k;
    out[1] = p[1].v * k;
    out[2] = p[2].v * k;
    out[3] = p[3].v * k;
    out[4] = p[4].v * k;
}

void fn_80107864(Out7* o, void* u, f32 x) {
    BioParam* p;
    f32 t[5];
    o->v[4] = 0;
    o->v[3] = 0;
    o->v[2] = 0;
    o->v[1] = 0;
    o->v[0] = 0;
    o->v[6] = 0;
    o->v[5] = 0;
    p = (BioParam*)fn_80077064("BioParam");
    Tab(t, 1.0f);
    if (x < t[0]) p++;
    if (x < t[1]) p++;
    if (x <= t[3]) p++;
    if (x <= t[4]) p++;
    o->v[2] = p->b[0];
    o->v[3] = p->b[1];
    o->v[4] = p->b[2];
    o->v[5] = p->b[3];
    o->v[6] = p->b[4];
    if (fn_8011B77C(u, lbl_804CA6CC)) {
        o->v[0] = o->v[0] * 2;
        o->v[1] = o->v[1] * 2;
        o->v[2] = o->v[2] * 2;
        o->v[3] = o->v[3] * 2;
        o->v[4] = o->v[4] * 2;
        o->v[5] = o->v[5] * 2;
        o->v[6] = o->v[6] * 2;
    }
    if (fn_8011B77C(u, lbl_804CA6D0)) {
        o->v[0] = o->v[0] / 2;
        o->v[1] = o->v[1] / 2;
        o->v[2] = o->v[2] / 2;
        o->v[3] = o->v[3] / 2;
        o->v[4] = o->v[4] / 2;
        o->v[5] = o->v[5] / 2;
        o->v[6] = o->v[6] / 2;
    }
}
}
