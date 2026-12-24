/* Functions of the map's materials (names guessed): fn_80142C44 for those named map_trans, fn_80143054 for kbwater, the
 * water of the backgrounds, and fn_80143180 for the picture that the water mirrors. fn_801435E0.cpp puts them there. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern MapModel* fn_8013B9A8(void);
extern u8* fn_8000F470(void);
extern int fn_80011F38(void);
extern int fn_80011E28(void);
extern int fn_80011EB4(void);
extern int fn_80011FC4(void);
extern void fn_80019D9C(void*);
#if TARGET_PC
extern FE10_PROTO void fn_8000FEA0(p32arg, void*);
#else
extern void fn_8000FEA0(int, void*);
#endif
extern void fn_80312378(void*, void*, void*);
extern void fn_800F8810(void*);
extern void fn_80022254(void*, int);
extern void fn_80307F10(void*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021E20(int, int, int, int, int);
extern void fn_80021D18(int, int, int, int, int, int);
extern void fn_80021E8C(int, int, int, int, int);
extern void fn_80021D9C(int, int, int, int, int, int);
extern void fn_80021808(int, int, int, int, int);
struct GXC4 { u8 r, g, b, a; };
extern void* fn_80007F10(void*);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern int fn_80012170(void);
extern int fn_800121C8(int);
extern void fn_80306EA0(int, GXC4);
extern void fn_80021FF0(int, int);
#if TARGET_PC
extern FE10_PROTO void fn_80141334(p32arg);
#else
extern void fn_80141334(int);
#endif
extern int fn_80011E80(void);
#if TARGET_PC
extern FE10_PROTO void fn_800138B8(void*, void*, void*, p32arg, p32arg);
#else
extern void fn_800138B8(void*, void*, void*, int, int);
#endif
extern void fn_80313484(Vec*, Vec*, Vec*);
extern f32 fn_80313508(Vec*);
extern void fn_803134C4(Vec*, Vec*);
#if TARGET_PC
extern FE10_PROTO void fn_800125A8(void*, void*, void*, p32arg);
extern FE10_PROTO void fn_80013CF0(void*, void*, p32arg);
#else
extern void fn_800125A8(void*, void*, void*, int);
extern void fn_80013CF0(void*, void*, int);
#endif
extern void fn_800140A0(void*, void*);

void fn_80142C44(void) {
    u8 tex[0x20];
    u8 view[0x30];
    u8 cam[0x30];
    int b;
    int a;
    int c;
    int d;
    a = fn_80011F38();
    b = fn_80011E28();
    c = fn_80011EB4();
    d = fn_80011FC4();
    fn_80019D9C(cam);
    fn_8000FEA0(0, view);
    fn_80312378(view, cam, view);
    fn_800F8810(tex);
    fn_80022254(tex, c);
    fn_80307F10(view, d, 0);
    fn_80021F7C(a, 0, 0, d);
    fn_80021CB4(b, a, c, 4);
    fn_80021E20(b, 0xF, 0xF, 0xF, 0);
    fn_80021D18(b, 0, 0, 0, 1, 0);
    fn_80021E8C(b, 7, 6, 4, 0);
    fn_80021D9C(b, 1, 0, 0, 1, 0);
    fn_80021808(4, 0, 1, 0, 0);
}

void fn_80143054(void* a, void* b, int c, int d) {
    u8 m[0x30];
    void* e = fn_80007F10(a);
    MapModel* mm;
    fn_80019D9C(m);
    fn_800138B8(a, e, b, c, d);
    mm = fn_8013B9A8();
    if (mm && *(void**)((u8*)mm + 0x14)) {
        if (((u8*)mm)[0x60] & 1) {
            fn_80141334(fn_80011E80());
        }
        {
            u8* cam = fn_8000F470();
            Vec v = {0.0f, 1.0f, 0.0f};
            fn_80313484((Vec*)(cam + 0xE0), (Vec*)(cam + 0xD4), &v);
            if (fn_80313508(&v) > 0.0f) {
                fn_803134C4(&v, &v);
                if (v.y < 0.0f) v.y *= -1.0f;
            }
            fn_800125A8(a, e, b, c);
            fn_80013CF0(a, b, c);
            fn_800140A0(a, b);
        }
    }
}

void fn_80143180(void* arg) {
    u8 tex[0x20];
    u8 m0[0x30];
    u8 m1[0x30];
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        u8* o = (u8*)mm->x10;
        o = *(u8**)((u8*)mm + 0x14);
        if (o && ((u8*)mm)[0x57]) {
            int b, a, c, d, e, f;
            fn_80007F10(arg);
            fn_80019D9C(m0);
            fn_8000FEA0(0, m1);
            fn_80312378(m1, m0, m1);
            fn_80305A40(tex, *(void**)(o + 0x3C), 0x130, 0x1C0, 4, 0, 0, 0);
            fn_80305C94(tex, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            a = fn_80011F38();
            b = fn_80011E28();
            c = fn_80011EB4();
            d = fn_80011FC4();
            e = fn_80012170();
            f = fn_800121C8(e);
            {
                u8 v = ((u8*)mm)[0x57];
                GXC4 col;
                col.r = v;
                col.g = v;
                col.b = v;
                col.a = v;
                fn_80306EA0(e, col);
            }
            fn_80021FF0(b, f);
            fn_80307F10(m1, d, 0);
            fn_80021F7C(a, 0, 0, d);
            fn_80022254(tex, c);
            fn_80021CB4(b, a, c, 4);
            fn_80021E20(b, 0, 8, 0xE, 0xF);
            fn_80021D18(b, 0, 0, 0, 1, 0);
            fn_80021E8C(b, 7, 7, 7, 0);
            fn_80021D9C(b, 0, 0, 0, 1, 0);
            if (((u8*)mm)[0x60] & 2) fn_80141334(b);
        }
    }
}

} /* extern "C" */
