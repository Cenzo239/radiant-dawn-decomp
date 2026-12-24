#include "game/rG_800A3D88/chr.h"
#include "game/rG_800A3D88/u_800A4420.h"

// Battle camera: hand the view over to the game's camera, mirrored if m70 is set; m14c (field of view, guessed) stays in 1..120.
extern "C" {
struct Cam { u8 p[0xD4]; Vec eye; Vec at; u8 pec[0x14C-0xEC]; f32 m14c; };
struct BO { u8 p[0x64]; f32 m64; u8 p68[8]; u8 m70; u8 p71; u16 m72; u8 p74[4]; u8* m78; };
Cam* fn_8000F470();
void fn_8001E6AC(u8*, void*);
void fn_80312DB4(void*, Vec*, Vec*);
void fn_80313484(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
void fn_803134C4(Vec*, Vec*);
void fn_80312654(void*, int, f32);
void fn_80175FF4(Vec*, Vec*, Vec*, Vec*, Vec*);
void fn_803128AC(void*, f32, f32, f32);
void fn_800A4D88(Vec*, BO*);
f32 fn_800A84A4(const char*);
#if TARGET_PC
FE10_PROTO void fn_8000F954(Cam*, p32arg, int);
#else
void fn_8000F954(Cam*, int, int);
#endif
void fn_8000FA98(Cam*);
void fn_800A59A4(BO* b) {
    Cam* c = fn_8000F470();
    if (b->m70) {
        u8 m0[0x30];
        u8 m1[0x30];
        Vec e;
        Vec a;
        Vec f;
        Vec q;
        Vec w;
        Vec l;
        fn_8001E6AC(b->m78 + 0x10, m0);
        fn_80312DB4(m0, &c->eye, &e);
        fn_80312DB4(m0, &c->at, &a);
        e.y = 0.0f;
        a.y = 0.0f;
        fn_80313484(&a, &e, &f);
        if (0.0f == fn_80313508(&f)) return;
        fn_803134C4(&f, &f);
        fn_80312654(m1, 0x79, 1.5707964f);
        fn_80312DB4(m1, &f, &q);
        *(u32*)&w.x = 0; *(u32*)&w.y = 0; *(u32*)&w.z = 0;
        fn_80175FF4(&w, &q, &e, &a, &l);
        fn_803128AC(m0, 2.0f * -l.x, 2.0f * -l.y, 2.0f * -l.z);
        fn_80312DB4(m0, &c->at, &c->at);
        fn_80312DB4(m0, &c->eye, &c->eye);
    }
    f32 g = b->m64;
    c->m14c = c->m14c * g;
    if (c->m14c < 1.0f) c->m14c = 1.0f;
    if (c->m14c > 120.0f) c->m14c = 120.0f;
    if (b->m72 & 0x20) {
        Vec v;
        fn_800A4D88(&v, b);
        c->at = v;
        c->at.y += fn_800A84A4(STR_CAM_HEIGHT);
    }
    fn_8000F954(c, 0, 1);
    fn_8000FA98(c);
}
}
