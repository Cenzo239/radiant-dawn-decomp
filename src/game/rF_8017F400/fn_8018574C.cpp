/* The moving background of the menus: fn_8018574C draws it every frame, fn_80185874 frees it (script lbl_80388070). */
#include "game/rF_8017F400/u_8018574C.h"

#pragma auto_inline off

extern "C" {

extern void fn_80006A2C(void* handle); /* release resource handle */
extern int fn_8017FA1C(void); /* frame counter */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32 a, f32 b, f32 c, f32 d);
#if TARGET_PC
extern FE10_PROTO void fn_8007E374(void* tex, p32arg, int b);
#else
extern void fn_8007E374(void* tex, int a, int b);
#endif
extern void fn_800800D4(int a);
extern void fn_80080388(f32 x0, f32 y0, f32 x1, f32 y1);
extern void fn_80080410(f32 u0, f32 v0, f32 u1, f32 v1);
extern void fn_8008031C(f32 z);
extern void fn_80080308(void);
extern void fn_800804D4(int r, int g, int b, int a);

/* draw scrolling full-screen background (608x480) */
void fn_8018574C(BackDraw* p)
{
    p->scroll = fn_8017FA1C() & 0x3FF;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 900.0f, 1.0f);
    fn_8007E374(p->arch, 0, 0);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(0.0f, 0.0f, 608.0f, 480.0f);
    fn_80080410(0.0f, (1.0f / 1024.0f) * p->scroll, 1.0f, (1.0f / 1024.0f) * p->scroll + 0.9375f);
    fn_8008031C(8.0f);
    fn_80080308();
    fn_8007E154();
    fn_8007E374(p->arch, 1, 0x30);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(0.0f, 0.0f, 608.0f, 480.0f);
    fn_800804D4(0x32, 0x32, 0x32, 0);
    fn_8008031C(-2.0f);
    fn_80080308();
}

void fn_80185874(BackDraw* p)
{
    fn_80006A2C(&p->arch);
}

}
