/* HP gauge windows shown over the units in battle ("E_OnBtWinProc"): the name plate (fn_800EE798) and the
   drawing callback (fn_800EF25C). ShakeEnd stands before fn_800EE798 because the original has its 10.0f
   in the constant pool ahead of that function's constants (lbl_804CDA0C). */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80367458) */
typedef struct G { u8 pad[0x30]; f32 x; f32 y; Handle* h; void* font; u8 alpha; u8 t; u8 dur; u8 amp; u8 side; u8 t2; u8 dur2; u8 b47; } G;
extern "C" {
extern u8 lbl_803C8E80[];
extern void* fn_801CE670(Handle*);
extern int fn_801CE620(Handle*);
extern void* fn_800D0864(const char*);
extern f32 fn_8001EF30(f32, f32, f32, f32);
extern f32 fn_8001EF44(int, int, f32, f32);
extern double fn_80295940(f32);
extern double fn_80295534(f32);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
extern FE10_PROTO void fn_8007E374(void*, p32arg, int);
#else
extern void fn_8007E174(int, int);
extern void fn_8007E374(void*, int, int);
#endif
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(u8);
extern void fn_8007E7F4(void);
extern int fn_800CA3DC(void*, int, f32);
extern void fn_800CB3A8(s16, int, int, int, int, void*, f32, f32, ...);
extern void fn_800800D4(int);
extern void fn_80080430(f32, f32, f32, f32, f32, f32);
extern void fn_80080578(int);
extern void fn_80080308(void);
extern void fn_800EF0D8(f32, f32, G*, int, int);
extern void fn_800EEB3C(G*, int, int, int, int, f32, f32);
extern void fn_800EE910(G*, int, int, int, int, f32, f32, f32, f32);
extern void fn_800EEEC4(G*, int, int, int, f32, f32);

/* Angle at the end of a shake of dur frames (two units per frame). A plain static function, inlined below:
   a static inline would make its 10.0f only where it is expanded. */
#pragma push
#pragma auto_inline on
#pragma force_active off
static f32 ShakeEnd(f32 dur) {
    return 20.0f * dur / 10.0f;
}
#pragma pop

/* Only the per-function check needs this helper: it puts the string of the functions before into the pool. */
void pool_800EF25C(const char** s) {
    s[0] = "window/onbtlwin.cms";
}

/* Name plate: the plate of level n and the name centred on it. */
void fn_800EE798(G* p, int alpha, int n, void* name, f32 x, f32 y) {
    if (name) {
        int w;
        if (n > 4) n = 4;
        if (n < 0) n = 0;
        fn_8007E154();
        fn_8007E4E4(x, y, 402.0f, 1.0f);
        fn_8007E174(0, 0x13);
        fn_8007E7DC(alpha);
        fn_8007E164();
        w = fn_800CA3DC(name, -1, 1.0f);
        fn_800CB3A8((0xA4 - w) / 2 + 0x36, 2, 1, 1, 0, name, 1.0f, 0.0f);
        fn_8007E154();
        fn_8007E4E4(x, y, 403.0f, 1.0f);
        fn_8007E374(p->font, n, 0x11);
        fn_8007E7DC(alpha);
        fn_8007E164();
        fn_800800D4(2);
        fn_80080430(0.0f, 0.0f, 0.0f, 0.0f, 232.0f, 24.0f);
        fn_80080578(0);
        fn_80080308();
        fn_8007E7F4();
    }
}

void fn_800EF25C(G* p) {
    if (p->h && p->font && p->alpha) {
/*P*/
        s16 hp;
        s16 max;
        void* name;
        int lv;
        int ix;
        int iy;
/*E*/
        f32 a = 0.0f;
        f32 b = a;
        f32 c = a;
        f32 d = a;
        name = fn_801CE670(p->h);
        lv = fn_801CE620(p->h);
        hp = p->h->unk6;
        max = *(s16*)((u8*)p->h + 0xC);
        if (name == 0) {
            lv = 4;
            switch (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x180000) {
            case 0x80000:
                name = fn_800D0864("MT_\x94\xE0"); /* message id: door */
                break;
            case 0x100000:
                name = fn_800D0864("MT_\x95\xC7"); /* wall */
                break;
            case 0x180000:
                name = fn_800D0864("MT_\x93y\x94X"); /* sandbags */
                break;
            }
        }
        if (p->dur) {
            f32 s = fn_8001EF30(0.0f, ShakeEnd(p->dur), p->dur, ++p->t);
            if (p->side == 0) {
                { f32 t0 = fn_80295940(s); a = p->amp * (3.0f * t0); }
                { f32 t0 = fn_80295534(s); b = p->amp * (2.0f * t0); }
            } else {
                { f32 t0 = fn_80295940(s); c = p->amp * (3.0f * t0); }
                { f32 t0 = fn_80295534(s); d = p->amp * (2.0f * t0); }
            }
            if (p->t >= p->dur) p->dur = 0;
        }
        ix = p->x + a;
        iy = p->y + b;
        if (p->dur2) {
            f32 f = fn_8001EF44(p->dur2, ++p->t2, 0.0f, 255.0f);
            if (p->t2 >= p->dur2) {
                p->dur2 = 0;
            } else {
                fn_800EF0D8(ix, iy, p, p->alpha * f / 255.0f, 1);
            }
        }
        fn_800EE798(p, p->alpha, lv, name, ix, iy);
        fn_800EEB3C(p, p->alpha, hp, max, 0, ix, iy);
        fn_800EE910(p, p->alpha, hp, max, 0, ix, iy, c, d);
        fn_800EEEC4(p, p->alpha, lv, 0, ix, iy);
        fn_800EF0D8(ix, iy, p, p->alpha, 0);
    }
}
}
