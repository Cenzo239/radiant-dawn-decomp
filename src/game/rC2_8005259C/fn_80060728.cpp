#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" Opt44* fn_80060728(GameData* g) {
    return (Opt44*)((u8*)fn_8024BCA0() + 0x44);
}

extern "C" NamedThing* fn_8006074C(GameData* g) {
    return fn_8010B094(g->b10);
}

extern "C" int fn_80060754(void* p) {
    return fn_801059B0(p) != 0;
}

extern "C" int fn_80060780(GameData* g) {
    return g->b10 >= 4 || g->b10 == 0;
}

/* Tests for one chapter (all its parts) by the start of its name. The names begin the string pool of this file
 * (lbl_803620E4, see u_800607A0.h). It has those of chapters 1 and 3 too: nothing calls these two tests, so the link
 * dropped them from the DOL. */
#pragma pool_strings on
#pragma readonly_strings on
#if !TARGET_PC
#pragma push
#pragma force_active off
extern "C" int IsChapterC01(GameData* g);
extern "C" int IsChapterC01(GameData* g) {
    return fn_802912A4(fn_8010B094(g->b10)->name, "C01", 3) == 0;
}
#pragma pop
#endif

extern "C" int fn_800607A0(GameData* g) {
    return fn_802912A4(fn_8010B094(g->b10)->name, "C02", 3) == 0;
}

#if !TARGET_PC
#pragma push
#pragma force_active off
extern "C" int IsChapterC03(GameData* g);
extern "C" int IsChapterC03(GameData* g) {
    return fn_802912A4(fn_8010B094(g->b10)->name, "C03", 3) == 0;
}
#pragma pop
#endif

extern "C" int fn_800607E4(GameData* g) {
    return fn_802912A4(fn_8010B094(g->b10)->name, "C04", 3) == 0;
}
