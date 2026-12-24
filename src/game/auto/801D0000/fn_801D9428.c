#include "game/auto/m2c_prelude.h"
#include "game/rR_80175E5C/u_801D5DC4.h"
#if TARGET_PC
FE10_PROTO void fn_80006A64(void *, void *, unsigned int);
FE10_PROTO void fn_8006E610(int, int, int, int, int, int);
#else
/* prototypes (the original calls set no cr6: compiled as C++, `f()` would become `f(...)`) */
void fn_80006A64(void *, void *, int);
void fn_8006E610(int, int, int, int, int, int);
#endif
void fn_8007E154(void);
void fn_8007E164(void);
#if TARGET_PC
FE10_PROTO void fn_8007E478(float, void *);
#else
void fn_8007E478(void *, f32);
#endif
#if TARGET_PC
FE10_PROTO float * fn_8007E4C4(float *);
FE10_PROTO void fn_8007E720(float);
FE10_PROTO void fn_801D60D0(int, int, int, int, int, void *, int);
#else
void *fn_8007E4C4(f32 *);
void fn_8007E720(f32);
void fn_801D60D0(int, int, int, int, int, Rect *, int);
#endif

void fn_801D9428(
#if TARGET_PC
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, M2C_UNK arg_sp0
#endif
) {
    f32 spC;
    f32 sp8;
#if TARGET_PC
    f32 *temp_r27;
    f32 *temp_r31;
#else
    void *temp_r27;
    void *temp_r31;
#endif

    temp_r31 = fn_8007E4C4(&spC);
    temp_r27 = fn_8007E4C4(&sp8);
    fn_8007E154();
    fn_8007E720(1.0f);
    fn_8007E164();
    fn_8006E610(arg0, arg1, arg2, arg3, 0, 1);
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E164();
#if TARGET_PC
    fn_8007E478(sp8, temp_r27);
#else
    fn_8007E478(temp_r27, sp8);
#endif
    fn_8007E154();
    fn_8007E720(-0.1f);
    fn_8007E164();
    SPR(0x36);
    fn_801D60D0((s16) (arg0 + 3), (s16) (arg1 + 6), RW(lbl_804CBBE0), RH(lbl_804CBBE0), arg4, &lbl_804CBBE0, 0);
    fn_8007E154();
    fn_8007E720(-0.1f);
    fn_8007E164();
    SPR(0x37);
    fn_801D60D0((s16) (arg0 + 0x20), (s16) (arg1 + 2), RW(lbl_804CBBE8), RH(lbl_804CBBE8), arg4, &lbl_804CBBE8, 0);
#if TARGET_PC
    fn_8007E478(spC, temp_r31);
#else
    fn_8007E478(temp_r31, spC);
#endif
}
