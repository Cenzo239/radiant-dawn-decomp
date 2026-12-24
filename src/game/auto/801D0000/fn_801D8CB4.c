#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_801D5DC4.h"
#if TARGET_PC
FE10_PROTO void fn_80006A64(void *, void *, unsigned int);
#else
/* prototypes (the original calls set no cr6: compiled as C++, `f()` would become `f(...)`) */
void fn_80006A64(void *, void *, int);
#endif
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E720(float);
FE10_PROTO void fn_801D60D0(int, int, int, int, int, void *, int);
#else
void fn_8007E720(f32);
void fn_801D60D0(int, int, int, int, int, Rect *, int);
#endif

void fn_801D8CB4(s32 arg0, s16 arg1, s32 arg2) {
    SPR(0x2D);
    fn_801D60D0(arg0, (s16) (arg1 - 0x1A), RW(lbl_804CBB98), RH(lbl_804CBB98), arg2, &lbl_804CBB98, 0);
    fn_8007E154();
    fn_8007E720(0.1f);
    fn_8007E164();
    SPR(0x24);
    fn_801D60D0(arg0, arg1, RW(lbl_804CBB50), RH(lbl_804CBB50), arg2, &lbl_804CBB50, 0);
    fn_8007E154();
    fn_8007E720(-0.1f);
    fn_8007E164();
}
