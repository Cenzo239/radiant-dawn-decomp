#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern MapModel* fn_8013B9A8(void);
extern void fn_803128AC(void*, f32, f32, f32);
extern u8* fn_8000F470(void);
extern void fn_80313484(Vec*, Vec*, Vec*);
extern void fn_8001E6D0(void*, void*);
extern void fn_80312494(void*, void*);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void fn_803134C4(Vec*, Vec*);
extern f32 fn_80313508(Vec*);
extern f32 fn_8031354C(Vec*, Vec*);
f32 fn_80140BA4(void) {
    u8 m[0x30];
    Vec v;
    Vec a;
    u8* c = fn_8000F470();
    f32 r;
    fn_80313484((Vec*)(c + 0xE0), (Vec*)(c + 0xD4), &v);
    fn_8001E6D0((u8*)fn_8013B9A8() + 0xE4, m);
    fn_80312494(m, m);
    fn_80312DB4(m, &v, &v);
    fn_803134C4(&v, &v);
    *(u32*)&a.x = 0;
    *(u32*)&a.z = 0;
    *(u32*)&a.y = 0;
    a.x = v.x;
    a.z = v.y;
    r = fn_80313508(&a);
    if (r == 0.0f) return 0.0f;
    fn_803134C4(&a, &a);
    r = __fabs(fn_8031354C(&v, &a));
    if (r > 1.0f) r = 1.0f;
    if (r < 0.0f) r = 0.0f;
    return r;
}
}
