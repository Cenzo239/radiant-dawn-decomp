/* Screen effects drawn with GX: fades, weather overlay, sunlight, reflections. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

struct Color { u8 r, g, b, a; };

extern u8 lbl_80386490[];

extern MapModel* fn_8013B9A8(void);
extern void* fn_80083B84(void*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_80011E28(void);
#else
extern void* fn_80011E28(void);
#endif
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_80012170(void);
extern FE10_PROTO ptr32<void> fn_800121C8(ptr32<const void>);
#else
extern void* fn_80012170(void);
extern void* fn_800121C8(void*);
#endif
#if TARGET_PC
extern FE10_PROTO void fn_80306EA0(ptr32<const void>, Color*);
#else
extern void fn_80306EA0(void*, Color*);
#endif
#if TARGET_PC
extern FE10_PROTO void fn_80021FF0(ptr32<const void>, ptr32<const void>);
extern FE10_PROTO void fn_80021CB4(ptr32<const void>, ptr32<const void>, ptr32<const void>, int);
extern FE10_PROTO void fn_80021E20(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void fn_80021D18(ptr32<const void>, int, int, int, int, int);
extern FE10_PROTO void fn_80021E8C(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void fn_80021D9C(ptr32<const void>, int, int, int, int, int);
#else
extern void fn_80021FF0(void*, void*);
extern void fn_80021CB4(void*, void*, void*, int);
extern void fn_80021E20(void*, int, int, int, int);
extern void fn_80021D18(void*, int, int, int, int, int);
extern void fn_80021E8C(void*, int, int, int, int);
extern void fn_80021D9C(void*, int, int, int, int, int);
#endif
extern void fn_80019D9C(void*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_80011F38(void);
extern FE10_PROTO ptr32<void> fn_80011EB4(void);
#else
extern void* fn_80011F38(void);
extern void* fn_80011EB4(void);
#endif
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_80011FC4(void);
#else
extern void* fn_80011FC4(void);
#endif
extern void fn_80312378(void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80307F10(void*, ptr32<const void>, int);
#else
extern void fn_80307F10(void*, void*, int);
#endif
extern void fn_80006A64(void*, void*, int);
#if TARGET_PC
extern FE10_PROTO void fn_80022254(void*, ptr32<const void>);
extern FE10_PROTO void fn_80021F7C(ptr32<const void>, int, int, ptr32<const void>);
#else
extern void fn_80022254(void*, void*);
extern void fn_80021F7C(void*, int, int, void*);
#endif

void fn_8014348C(void) {
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        void* a = fn_80011E28();
        void* b = fn_80012170();
        void* c = fn_800121C8(b);
        Color col;
        col = *(Color*)((u8*)mm + 0x66);
        fn_80306EA0(b, &col);
        fn_80021FF0(a, c);
        fn_80021CB4(a, (void*)0xFF, (void*)0xFF, 4);
        fn_80021E20(a, 0xC, 0, 0xE, 0xF);
        fn_80021D18(a, 0, 0, 0, 1, 0);
        fn_80021E8C(a, 7, 7, 7, 0);
        fn_80021D9C(a, 0, 0, 0, 1, 0);
    }
}

void fn_801444B8(void) {
    u8* o = (u8*)fn_80083B84(lbl_80386490);
    if (o) {
        u8 tex[0x20];
        u8 m1[0x30];
        u8 m0[0x30];
        void* a;
        void* b;
        void* c;
        void* d;
        fn_80019D9C(m0);
        b = fn_80011F38();
        a = fn_80011E28();
        c = fn_80011EB4();
        d = fn_80011FC4();
        fn_80312378(o + 0x3C, m0, m1);
        fn_80307F10(m1, d, 0);
        fn_80006A64(*(void**)(o + 0x38), tex, 4);
        fn_80022254(tex, c);
        fn_80021F7C(b, 0, 0, d);
        fn_80021CB4(a, b, c, 4);
        fn_80021E20(a, 0xF, 0, 8, 0xF);
        fn_80021D18(a, 0, 0, 0, 1, 0);
        fn_80021E8C(a, 7, 7, 7, 0);
        fn_80021D9C(a, 1, 0, 0, 1, 0);
    }
}

extern u8* fn_80010BB0(int);
extern u8* fn_80010DA4(u8*, int);
extern u8* fn_8000F470(void);
extern void fn_80313484(void*, void*, void*);
extern void fn_80011274(void);
extern void fn_80011280(u8*);
extern void fn_800218A8(int, void*);

void fn_80143390(void) {
    u8* l = fn_80010BB0(0);
    u8* d;
    if (l && (d = fn_80010DA4(l, 1)) != 0) {
        Vec save = *(Vec*)(d + 8);
        u8* cam;
        Vec dir;
        u32 z;
        cam = fn_8000F470();
        fn_80313484(cam + 0xE0, cam + 0xD4, &dir);
        *(Vec*)(d + 8) = dir;
        fn_80011274();
        fn_80011280(l);
        z = 0;
        fn_800218A8(4, &z);
        *(Vec*)(d + 8) = save;
    }
}

extern int fn_8013B664(MapModel*);
struct WQ { u8 pad0[0x31]; u8 x31; u8 pad32[2]; u8 x34; };

void fn_80146B40(WQ* w) {
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        int n = fn_8013B664(mm);
        switch (w->x31) {
        case 0x13:
            w->x34 = n * 0xFF / 100;
        }
    }
}

} /* extern "C" */
