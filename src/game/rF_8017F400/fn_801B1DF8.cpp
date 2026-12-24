/* fn_801B1DF8: register five script commands with the 4-word state at lbl_803CAB38+0xF0 saved and restored around them.
 * Save (vtable lbl_8037F7E0 stored by hand, empty destructor keeps it in memory) and Refs stand in for the real saver class. */
#include "game/rF_8017F400/types.h"
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */
extern "C" {
/* Scaffolding, not game code: the pool offsets of the strings of the unit's other functions. */
#pragma push
#pragma force_active off
void StringPool_801B1DF8(const char** p) {
    p[0] = "TUT_CHAPTER";
    p[1] = "TUT_CATEGORY";
    p[2] = "TUT_INITIAL";
    p[3] = "TUT_DATA";
    p[4] = "MH_TUT_CHAPTER_TAB";
    p[5] = "MH_TUT_CATEGORY_TAB";
    p[6] = "MH_TUT_INITIAL_TAB";
    p[7] = "MH_TUT_TAG";
    p[8] = "MH_TUT_ITEM";
    p[9] = "SFX_SYS_CANCEL1";
    p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[11] = "SFX_SYS_MISS1";
    p[12] = "SFX_SYS_SELECT3";
    p[13] = "AllPush";
}
#pragma pop

typedef struct GSt { u8 pad[0xF0]; int v[4]; } GSt;
extern GSt lbl_803CAB38;
extern u8 lbl_8037F7E0[];
extern void* fn_800C3558(void);
extern void fn_801D0C88(void*, const char*);
struct Refs { int* a; int* b; int* c; int* d; };
struct Save {
    void* vt;
    int v[4];
    Save() { v[0] = 0; v[1] = 0; v[2] = 0; v[3] = 0; }
    ~Save() {}
};
void fn_801B1DF8(void) {
    Refs q; q.a = lbl_803CAB38.v; q.b = q.a + 1; q.c = q.a + 2; q.d = q.a + 3;
    Save s;
    s.vt = lbl_8037F7E0;
    s.v[0] = *q.a; s.v[1] = *q.b; s.v[2] = *q.c; s.v[3] = *q.d;
    fn_801D0C88(fn_800C3558(), "AllPop");
    fn_801D0C88(fn_800C3558(), "Startup");
    fn_801D0C88(fn_800C3558(), "MapReload");
    fn_801D0C88(fn_800C3558(), "UnitDispReload");
    fn_801D0C88(fn_800C3558(), "MapUpdate");
    *q.a = s.v[0]; *q.b = s.v[1]; *q.c = s.v[2]; *q.d = s.v[3];
}
}
