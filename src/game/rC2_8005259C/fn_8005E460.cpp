#include "game/rC2_8005259C/decls.h"
#include "game/rC2_8005259C/u_80057D44.h"
#pragma use_lmw_stmw on

extern "C" void fn_8005E460(SallyTalkItem* a, MenuEntry* m) {
    Color4 c;
    if (m->active == 2) {
        c = *fn_800CD204(0);
        fn_80080508(&c);
    } else if (a->talk) {
        Color4 c2 = *fn_800CD204(0x13);
        fn_80080508(&c2);
    } else {
        Color4 c3 = *fn_800CD204(1);
        fn_80080508(&c3);
    }
}
