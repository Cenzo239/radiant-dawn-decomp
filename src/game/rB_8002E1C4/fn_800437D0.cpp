/* fn_800437D0: end-of-phase clean-up of the map units (names guessed). The list cursor q is scoped to
   each walk; e, p, o, s are declared before the counters, which decides the saved registers. */
#include "game/rT_80026898/types.h"
#include "game/rT_80026898/sideset.h"
#include "game/rT_80026898/u_80042AE8.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern u8* lbl_804CB810;
extern Unit** lbl_804CB814;
int fn_8011B77C(void*, void*);
u8* fn_8024BCA0(void);
u32* fn_80060728(void*);
void fn_8011E300(Unit*, int, int, int);
void fn_80109078(void*);
s16 fn_801237EC(Unit*);
void fn_80126D9C(Unit*, int);
void fn_80128E14(Unit*, int);
void fn_801283F8(Unit*);
void fn_80060580(void*, u8);
void fn_800434A0(void);

static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}


void fn_800CD4A4(int);
void fn_8011FDD8(Unit*, int);
void fn_8012AB70(Unit*);
void fn_8012CC80(void);
Unit* fn_8012CE54(const char*);
void fn_80067EE8(void);
char** fn_8006074C(void*);
int fn_80291188(const char*, const char*);
extern void* lbl_804CA4D8;
/* Name of the last chapter (fn_8009C47C reads it too). */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
char lbl_804CA0A4[] = "CFINAL";
#else
extern char lbl_804CA0A4[7];
#endif
static inline bool streq(const char* a, const char* const* b) { return fn_80291188(a, *b) == 0; }
#pragma push
#pragma opt_common_subs off
void fn_800437D0(void) {
    u8 m[0xC];
    u8 m2[0xC];
    Unit* u;
    Unit* e;
    Unit* p;
    int o;
    int s;
    int i;
    int i2;
    Unit* u2;
    u8* b;
    Unit* w;
    Unit* nx;
    b = fn_8024BCA0();
    *(u32*)(b + 0x40) &= ~0x38;
    if ((*fn_80060728(&lbl_803CAB38) & 3) == 1) {
        fn_800CD4A4(0x24);
        return;
    }
    w = *(Unit**)((u8*)lbl_804CB814 + 0x40);
    while (w) {
        nx = *(Unit**)((u8*)w + 0xE4);
        if ((w->f10c & 0x4000) && (w->f10c & 0x10000)) fn_8011FDD8(w, 0);
        w = nx;
    }
    {
        u8 t[7] = {0, 5, 7, 8, 9, 0xa, 0xff};
        clearSides(m);
        markAll(m, t);
    }
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            if ((u->f10c & 2) && !(u->f10c & 0x100000)) {
                fn_8011E300(u, u->x102, (s8)*(u8*)&u->y103, 0);
            }
            FLAGS(u) &= 0xFFFFFF92E688C53EULL;
            fn_80109078(u->x110);
            fn_80126D9C(u, fn_801237EC(u));
            fn_80128E14(u, 0);
            fn_801283F8(u);
        }
    }
    {
        u8 t2[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
        clearSides(m2);
        markAll(m2, t2);
    }
    for (i2 = 1; i2 <= 0xfe; i2++) {
        u2 = unitAt(i2);
        if (u2->ec && m2[u2->f4[8]]) fn_8012AB70(u2);
    }
    fn_8012CC80();
    for (s = 0, o = 0; s < 0xB; s++, o += 0xC) {
        switch (s) {
        default:
            {
                Unit* q;
                e = *(Unit**)(o + (int)lbl_804CB814);
                q = *(Unit**)((u8*)lbl_804CB814 + o + 4);
                while (q) {
                    p = *(Unit**)((u8*)q + 0xE4);
                    if (q->f10c & 0x400) fn_8011FDD8(q, s);
                    if (q == e) break;
                    q = p;
                }
            }
            {
                Unit* q;
                e = *(Unit**)(o + (int)lbl_804CB814);
                q = *(Unit**)((u8*)lbl_804CB814 + o + 4);
                while (q) {
                    p = *(Unit**)((u8*)q + 0xE4);
                    if (fn_8011B77C(q->x12c, lbl_804CA4D8)) fn_8011FDD8(q, s);
                    if (q == e) break;
                    q = p;
                }
            }
            break;
        case 0: case 1: case 2: case 3: case 4: case 6:
            break;
        }
    }
    {
        Unit* z = fn_8012CE54("PID_IKE");
        if (z) fn_8011FDD8(z, z->f4[8]);
    }
    fn_80060580(lbl_803CAB38.x554, 0);
    fn_80067EE8();
    if (streq(lbl_804CA0A4, fn_8006074C(&lbl_803CAB38))) fn_800434A0();
}
#pragma pop
}
