#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_80062A7C(NameTable* t, s16 v) {
    t->hb8 += v;
}

extern "C" void fn_80062A8C(NameTable* t, s16 v) {
    t->hba += v;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern SideMark lbl_804CB558;
#else
/* The mark that fn_80062A9C gives for the sides without one in the game data: cleared for every call */
SideMark lbl_804CB558;
#endif

/* The mark of side k: the game data keep those of the sides 0 and 3 */
extern "C" void* fn_80062A9C(GameData* g, u32 k) {
    if (k == 0) {
        return (u8*)g + 0x134;
    }
    if (k == 3) {
        return (u8*)g + 0x13c;
    }
    fn_8010E7F4(&lbl_804CB558, 1);
    return &lbl_804CB558;
}
