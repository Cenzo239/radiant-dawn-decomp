#include "game/rT_80026898/types.h"
#include "game/rT_80026898/sideset.h"
#pragma use_lmw_stmw on

/* Two resets that go over the units of some sides. They have a file of their own because the 0 of clearSides is an object
   (.sdata lbl_804CA0A0) of the link unit 0x80042AE8-0x80044B28: fn_80042914.cpp, where they were, also feeds other units. */
extern "C" {
extern GameState lbl_803CAB38;
extern u8* lbl_804CB810;
extern Unit** lbl_804CB814;
extern void* lbl_804CA58C;
int fn_8011B77C(void*, void*);
int fn_80060914(void*);
void fn_8010E770(Unit**);
void fn_800610A4(void*);
void fn_8011B430(void*, void*);
void fn_8011A36C(void*);
void fn_8012D620(void);
void fn_80068A58(void);

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}

void fn_80042AE8(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    if (fn_80060914(&lbl_803CAB38) == 0) fn_8010E770(lbl_804CB814);
    fn_800610A4(&lbl_803CAB38);
    u8 t[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
    clearSides(m);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            FLAGS(u) &= ~0x4400ULL;
            if (fn_8011B77C(u->x12c, lbl_804CA58C)) {
                fn_8011B430(u->x12c, lbl_804CA58C);
                fn_8011A36C(u->x12c);
            }
        }
    }
    {
        Unit* n;
        Unit* v;
        for (v = *lbl_804CB814; v;) {
            n = v->next;
            v->f38f++;
            v->f10c |= 0x400;
            v = n;
        }
    }
    fn_8012D620();
    fn_80068A58();
}

void fn_8004361C(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    lbl_803CAB38.fb4 = 0;
    lbl_803CAB38.fb0 = 0;
    lbl_803CAB38.fb8 = 0;
    lbl_803CAB38.fba = 0;
    lbl_803CAB38.fbc = 0;
    u8 t[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
    clearSides(m);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            FLAGS(u) &= ~0x88000ULL;
            u->f386 = 0;
        }
    }
}
}
