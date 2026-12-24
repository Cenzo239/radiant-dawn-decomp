/* fn_8015D768: AI script command CP_RETURNMOVE: go to the tile in lbl_803CA870 + 0xF (guessed: where the unit stood before its
 * action). Result 0 is 8 when the unit gets within a tiles of it. What makes it match: |v| is an inline ternary, not the
 * __abs intrinsic. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#endif
extern void fn_80129550(Unit*, int);
extern int fn_8016D11C(Unit*);

#pragma use_lmw_stmw on
static inline int iab(int v) { return v < 0 ? -v : v; }
void fn_8015D768(Unit* u) {
    AiCfg* cfg = &lbl_804183F0;
    AiAct* act;
    u32 fl;
    AiCmd* c = lbl_804CB8B8;
    cfg->res[0] = 0;
    if (!(cfg->flags & 2) && !(u->w3B4 & 0x7000000)) {
        fl = c->fl;
        int x = ((s8*)&lbl_803CA870)[0xF];
        int y = ((s8*)&lbl_803CA870)[0x10];
        fn_8016F94C(u, x, y, 1, fn_8016D11C(u), !(fl & 4), (fl >> 1) & 1, -1);
        act = &lbl_803CA870;
        if (cfg->done != 0) {
            s8 ay = act->y;
            s8 ax = act->x;
            int dy = iab(y - ay);
            int dx = iab(x - ax);
            if (dx + dy <= c->a) {
                cfg->res[0] = 8;
            }
        }
    }
    fn_80129550(u, lbl_804CB8B4);
}

}
