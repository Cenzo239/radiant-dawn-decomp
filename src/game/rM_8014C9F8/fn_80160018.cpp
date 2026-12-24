/* fn_80160018: AI, one way to decide an action (table lbl_80386F60 in fn_8015F2DC.cpp): the unit's script runs until an
 * action is set. If none is, and the script moved on to another way to decide (AiCfg::b1), that is put back and the
 * script runs again.
 * What makes it match: the outer loop is written in the function itself, so `st` is a local of its own, coloured after
 * the counter of AiThink; and `st` is an s8 (as `int st = (s8)b1` it is coloured first). */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

extern "C" {
extern u32 fn_80159008(Unit*);
extern u8 fn_80158CA0(Unit*);
extern void fn_80163014(AiCfg*, Unit*);
extern void fn_80163080(AiCfg*, Unit*);
}

#pragma use_lmw_stmw off
extern "C" {
static inline void AiFinish(Unit* u) {
    if (!(u->b3BC & 2)) {
        lbl_804183F0.done = 0;
        fn_80163080(&lbl_804183F0, u);
    } else {
        fn_80163080(&lbl_804183F0, NULL);
    }
}

static inline u8 AiThink(AiCfg* cfg, Unit* u) {
    int i;
    if (cfg->flags & 4) {
        return 0;
    }
    i = 0;
    for (;;) {
        if (fn_80159008(u) == 1) {
            break;
        }
        if (i > 0xFF) {
            fn_80158CA0(u);
            break;
        }
        i++;
    }
    return cfg->done;
}

int fn_80160018(Unit* u) {
    s8 st = lbl_804183F0.b1;
    fn_80163014(&lbl_804183F0, u);
    for (;;) {
        if (AiThink(&lbl_804183F0, u)) {
            AiFinish(u);
            break;
        }
        if (st != lbl_804183F0.b1) {
            lbl_804183F0.b1 = st;
            continue;
        }
        fn_80163080(&lbl_804183F0, u);
        break;
    }
    return lbl_804183F0.done;
}
}
