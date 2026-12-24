/* fn_801F243C: opens the menu of the chosen unit and shows its help text. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/u_801F17C4.h"
extern "C" {
extern char lbl_8036F03C[];
struct W;
W* fn_801E5640(void*, int, int);
void fn_801E518C(void*, W*, int, f32);
f32 fn_801E3468(W*);
int fn_80058718(void);
int fn_8002460C(void);
void* fn_800D5448(void*, void*, int);
}
struct W { u8 p[0x34]; f32 x34; u8 p38[4]; W* x3c; u8 p40[0xe]; u8 x4e; u8 p4f[0x15]; const char* x64; u8 x68; };
struct Sc { u8 p[0x40]; W* x40; u8 p44[8]; W* x4c; u8 p50[0xc]; void* x5c; };
#define CHAIN(res, W0, FN, F) {     W* w1 = (W0);     v1 = w1->F;     if (w1->x3c) {         W* w2 = w1->x3c;         v2 = w2->F;         if (w2->x3c) {             W* w3 = w2->x3c;             v3 = w3->F;             if (w3->x3c) {                 W* w4 = w3->x3c;                 v4 = w4->F;                 if (w4->x3c) v4 *= FN(w4->x3c);                 v3 *= v4;             }             v2 *= v3;         }         v1 *= v2;     }     res = v1; }
static inline void help(void* o, const char* const& s) {
    W* h = fn_801E5640(o, -0x1000, 0);
    if (h) h->x64 = s;
}
extern "C" void fn_801F243C(Sc* o) {
/*P*/
    f32 k;
    f32 v4;
    f32 v3;
    f32 v2;
    f32 v1;
    outfit::Menu* m;
/*E*/
    CHAIN(k, o->x40, fn_801E3468, x34);
    {
    f32 one = 0.5f;
    if (one != k) fn_801E518C(o, o->x40, 0, one);
    }
    {
    int t = 1;
    o->x4c->x68 = t;
    o->x4c->x4e = 0;
    }
    if (fn_80058718() || fn_8002460C()) { /* one of the two battle preparations processes runs */
        m = outfit::newSallyItemMenu();
    } else {
        m = outfit::newBaseItemMenu();
    }
    m->x = 0x148;
    m->y = 0xd8;
    m->w = 0xc8;
    m->x14 = 0;
    m->x18 = 200.0f;
    m->x1e = 4;
    o->x5c = fn_800D5448(m, o, 0);
    help(o, lbl_8036F03C + 0x4b);
}
