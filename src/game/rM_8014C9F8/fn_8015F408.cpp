/* fn_8015F408: AI script command CP_ADJUSTTEAMIDO: takes the difference to the move of its group (fn_801725A0) from the unit's
 * move bonus, for the leader of a group (Unit 0x3C0), or with option 0x80 for any of its units. Result a is the new move.
 * What makes it match: the body is an inline with the unit and the command as parameters, which are coloured before v;
 * `v = f(); v -= g();` in two statements; the bonus stored before the clamped sum, both without named temporaries. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

extern "C" {

extern int lbl_804CB8B4;
extern void fn_80129550(Unit*, int);
extern u8 fn_801725A0(Unit*);

#pragma use_lmw_stmw off
static inline void body(Unit* w, AiCmd* c) {
    /*P*/
    int v;
    Unit* o;
    u32 b;
/*E*/
    lbl_804183F0.res[c->a] = 0;
    o = *(Unit**)((u8*)w + 0x3C0);
    b = (c->fl >> 7) & 1;
    if (o != NULL && (b != 0 || o == w)) {
        int t;
        v = fn_8012408C(w); v -= fn_801725A0(w);
        if (v + fn_8012408C(w) < 0) {
            v = fn_8012408C(w);
        }
        ((s8*)w)[0x116] = ((u8*)w)[0x116] - v;
        t = (s8)*((u8*)w + 0x3BA) - v;
        if (t > 0x7F) {
            t = 0x7F;
        }
        if (t < -0x80) {
            t = -0x80;
        }
        ((s8*)w)[0x3BA] = t;
    }
    lbl_804183F0.res[c->a] = fn_8012408C(w);
    fn_80129550(w, lbl_804CB8B4);
}
void fn_8015F408(Unit* u) { body(u, lbl_804CB8B8); }

}
