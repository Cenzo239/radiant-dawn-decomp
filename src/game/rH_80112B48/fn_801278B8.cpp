/* Bonus struct returned in registers, 801278B8 (split from fn_801209D0.cpp: other TU). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {
struct Bon7 {
    s8 v[7];
};
extern void fn_80107864(Bon7*, u8*, f32);

Bon7 fn_801278B8(Unit* u, f32 bio) {
    Bon7 t;
    fn_80107864(&t, u->skills, bio);
    return t;
}

}
