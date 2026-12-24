#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_801D5DC4.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void fn_80006A64(void *, void *, unsigned int);
FE10_PROTO void fn_801D60D0(int, int, int, int, int, void *, int);
#else
/* prototypes (the original calls set no cr6: compiled as C++, `f()` would become `f(...)`) */
void fn_80006A64(void *, void *, int);
void fn_801D60D0(int, int, int, int, int, Rect *, int);
#endif

/* The panel at the side of the screen (184 x 448) and its edge. */
void fn_801D7988(s16 arg0, s32 arg1, s32 arg2) {
    SPR(7);
    fn_801D60D0(arg0, arg1, RW(lbl_804CBAC8), RH(lbl_804CBAC8), arg2, &lbl_804CBAC8, 0);
    SPR(8);
    fn_801D60D0((s16) (arg0 + RW(lbl_804CBAC8)), arg1, RW(lbl_804CBAD0), RH(lbl_804CBAD0), arg2, &lbl_804CBAD0, 0);
}
