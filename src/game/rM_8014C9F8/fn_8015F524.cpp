/* AI scripts: the last command handlers, 8015F524..8015F65C (the table of the commands is lbl_8036A780). CP_RESTOREIDO
 * (fn_8015F524) takes back the move bonus of CP_ADJUSTIDO and leaves the unit's move in a result variable of the script;
 * CP_YIELD (fn_8015F5E8), CP_RET (fn_8015F604) and CP_END (fn_8015F62C) stop the script for now; CP_LABEL (fn_8015F654)
 * only goes on to the next command. */
#include "game/rM_8014C9F8/ai.h"
#include "game/rM_8014C9F8/u_80158C8C.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#endif
extern void fn_80129550(Unit*, int);
extern void fn_8015960C(Unit*);

#pragma use_lmw_stmw off
void fn_8015F524(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s8 v;
    lbl_804183F0.res[c->a] = 0;
    v = (s8)*((u8*)u + 0x3BA);
    if (v != 0) {
        if (fn_8012408C(u) - v < 0) {
            v = fn_8012408C(u);
        }
        s8 m = ((s8*)u)[0x116];
        ((s8*)u)[0x3BA] = 0;
        ((s8*)u)[0x116] = m - v;
    }
    lbl_804183F0.res[c->a] = fn_8012408C(u);
    fn_80129550(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void fn_8015F5E8(Unit* u) {
    lbl_804CB8B0 = 1;
    u->w3B4 |= 0x8000;
    fn_80129550(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void fn_8015F604(Unit* u) {
    fn_8015960C(u);
    lbl_804CB8B0 = 1;
}

#pragma use_lmw_stmw off
void fn_8015F62C(Unit* u) {
    fn_8015960C(u);
    lbl_804CB8B0 = 1;
}

#pragma use_lmw_stmw off
void fn_8015F654(Unit* u) { fn_80129550(u, lbl_804CB8B4); }

}
