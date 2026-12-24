/* The result of a trial map: the title and the bar behind it. */
#include "game/rF_8017F400/u_801ADE00.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D68C) */
extern "C" {
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E374(void*, p32arg, int);
#else
extern void fn_8007E374(void*, int, int);
#endif
extern void fn_800800D4(int);
extern void fn_80080348(f32, f32, f32, f32);
extern void fn_80080368(f32, f32, f32, f32);
extern void fn_80080578(int);
extern void fn_80080308(void);
extern const char* fn_800D0864(const char*); /* text of a message */
extern int fn_800CA3DC(const char* s, int n, f32 scale); /* its width */
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
void fn_801AF104(TrialResult* r) {
    int b = 0x4A;
    int a = 0x12;
    fn_801BCA5C(-1.0f);
    fn_8007E154();
    fn_8007E374(r->arch, 1, 0x11);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080348(304.0f, a, 0.0f, 0.0f);
    fn_80080368(608.0f, b, 304.0f, 56.0f);
    fn_80080578(0);
    fn_80080308();
    fn_800800D4(1);
    fn_80080348(0.0f, a, 304.0f, 0.0f);
    fn_80080368(304.0f, b, 0.0f, 56.0f);
    fn_80080578(0);
    fn_80080308();
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    {
        const char* t = fn_800D0864("MTM_TRI_RES_TITLE");
        f32 w = fn_800CA3DC(t, -1, 1.2f);
        fn_800CB3A8(1.2f, 0.0f, 304.0f - 0.5f * w, 0x1E, 2, 0, 0, t);
    }
    fn_801BCA5C(2.0f);
}
}
