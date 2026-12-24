/* 80127868, 801278B8 and the empty 80127A8C (split from fn_empty.cpp and fn_801209D0.cpp: one file per
   original TU). */
#include "game/rH_80112B48/unit.h"

extern "C" {

struct Bon7 {
    s8 v[7];
};
extern f32 fn_801070A4(void*);
extern void fn_80107864(Bon7*, u8*, f32);

f32 fn_80127868(void* u) {
    return fn_801070A4(u);
}

/* The skills' stat bonuses, returned in registers. */
#pragma push
#pragma auto_inline off
Bon7 fn_801278B8(Unit* u, f32 bio) {
    Bon7 t;
    fn_80107864(&t, u->skills, bio);
    return t;
}
#pragma pop

void fn_80127A8C(void) {
}

}
