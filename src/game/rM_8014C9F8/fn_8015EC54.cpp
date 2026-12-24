/* fn_8015EC54: AI script command CP_CHECKHP: the unit's HP go into result c, their percentage into result d. What makes it
 * match: the second read of the HP is an inline of its own, which sets the order of the registers. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#endif
extern s16 fn_801237EC(Unit*); /* highest HP */
extern void fn_80129550(Unit*, int);

#pragma use_lmw_stmw off
static inline int hpOf(Unit* u) { return u->hp; }
void fn_8015EC54(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    lbl_804183F0.res[c->c] = u->hp;
    int h = hpOf(u);
    lbl_804183F0.res[c->d] = h * 100 / fn_801237EC(u);
    fn_80129550(u, lbl_804CB8B4);
}

}
