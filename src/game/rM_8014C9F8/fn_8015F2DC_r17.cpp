/* fn_8015F2DC: AI script command CP_ADJUSTIDO: adds c to the unit's move, or with option 8 makes it at most c. The move bonus
 * is Unit 0x116; what the scripts have added to it is kept in 0x3BA. Result a is the new move. (The file is named _r17 because
 * fn_8015F2DC.cpp holds the functions behind it.) */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#endif
extern void fn_80129550(Unit*, int);

#pragma use_lmw_stmw off
void fn_8015F2DC(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    int v;
    int t;
    lbl_804183F0.res[c->a] = 0;
    v = c->c;
    if (c->fl & 8) {
        if (fn_8012408C(u) < v) {
            v = fn_8012408C(u);
        } else if (v < 0) {
            v = 0;
        }
        v -= fn_8012408C(u);
    }
    if (v + fn_8012408C(u) < 0) {
        v = -fn_8012408C(u);
    }
    ((u8*)u)[0x116] = v + ((u8*)u)[0x116];
    t = v + (s8)*((u8*)u + 0x3BA);
    if (t > 0x7F) {
        t = 0x7F;
    }
    if (t < -0x80) {
        t = -0x80;
    }
    ((s8*)u)[0x3BA] = t;
    lbl_804183F0.res[c->a] = fn_8012408C(u);
    fn_80129550(u, lbl_804CB8B4);
}

}
