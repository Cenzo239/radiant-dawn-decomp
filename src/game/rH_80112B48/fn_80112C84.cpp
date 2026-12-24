/* The lists of bonds: names to persons, save and load, 80112C84, 801131D8, 80113274. */
#include "game/rH_80112B48/u_80112C84.h"
#pragma auto_inline off

extern "C" {

extern u8* fn_8010B1D8(void*);
extern void* fn_8010B1B4(int);
extern void fn_8008A5E4(void*, int);
extern void fn_8008A5C0(void*, int);
extern void fn_8008A5AC(void*, u8);
extern int fn_8008A1DC(void*);
extern int fn_8008A1B4(void*);
extern int fn_8008A1A0(void*);
extern void* fn_80244470(void*, int);
extern void* lbl_804CBFC8;

void fn_80112C84(void) {
    PairEnt* e;
    for (e = lbl_804CB7E4; e->a; e++) {
        e->a = fn_8010B1D8(e->a);
        e->b = fn_8010B1D8(e->b);
    }
}

void fn_801131D8(void* w) {
    PairEnt* e;
    int i;
    fn_8008A5E4(w, lbl_804CB800);
    e = lbl_803EC418;
    for (i = 0; i < lbl_804CB800; i++) {
        fn_8008A5C0(w, *(u16*)((u8*)e->a + 0x1c));
        fn_8008A5C0(w, *(u16*)((u8*)e->b + 0x1c));
        fn_8008A5AC(w, e->active);
        fn_8008A5AC(w, e->bonus);
        e++;
    }
}

static inline void* PairMap(void* map, int id) {
    return fn_8010B1D8(fn_80244470(map, (u16)id));
}

void fn_80113274(void* r) {
    PairEnt* e;
    void* map = lbl_804CBFC8;
    int i;
    lbl_804CB800 = fn_8008A1DC(r);
    e = lbl_803EC418;
    for (i = 0; i < lbl_804CB800; i++) {
        if (map) {
            e->a = PairMap(map, fn_8008A1B4(r));
            e->b = PairMap(map, fn_8008A1B4(r));
        } else {
            e->a = fn_8010B1B4((u16)fn_8008A1B4(r));
            e->b = fn_8010B1B4((u16)fn_8008A1B4(r));
        }
        e->active = fn_8008A1A0(r);
        e->bonus = fn_8008A1A0(r);
        e++;
    }
}

}
