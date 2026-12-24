#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_80083DC4(void*, int);
void fn_801E5734(void*, void*);
void fn_8014C2AC(void*);
void fn_80253EE4(const char*, f32);
void fn_801E59A8(void*, void*, void*, int);
int fn_80060754(void*);
int* fn_801059B0(void);
void fn_801051D8(int*, void*);
void fn_802319E8(void);
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
struct XY { s16 x, y; };
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
struct Sm { u8 p[0x88]; u8* a88; };
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
struct RW { u8 p[0xa]; s16 x0, y0, x1, y1; u8 p12[0x16]; s16 a28; };
struct Roll { u8 p[0x28]; s16 a28; u8 p2a[6]; u8 a30; s8 a31; s8 a32; u8 p33[5]; u8* a38; };
}
/* The five cards slide back to their places (process "BaseForgeSlideCardProc", lbl_80390A38). An inline method in the
   original: the sound name is an object of its own (lbl_80390B28, see forge_shop.h). */
inline void slideCardsOpen(Roll* o) {
    int i;
    int x;
    u8* t = o->a38;
    i = 0;
    x = 0;
    do {
        RW* w = *(RW**)(t + 0x4c);
        if (i != o->a32) {
            XY p;
            w->a28 = 0x1e;
            p.x = x;
            p.y = 0;
            fn_801E59A8(o, w, &p, 0);
        }
        t += 4;
        i++;
        x += 0x78;
    } while (i < 5);
    fn_80253EE4("SFX_SYS_CARD_OPEN1", 0.0f);
    o->a28 = 0x1e;
}
extern "C" {
void fn_80231090(Roll* o) { slideCardsOpen(o); }
void fn_80233AF4(void* s) {
    void* p;
    void* w = fn_801E5640(s, 8, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        fn_801E5640(s, 6, 0);
        {
            p = (u8*)s + 0x40;
            if (fn_80060754(lbl_803CAB38) != 0) {
                fn_801051D8(fn_801059B0(), p);
            }
        }
        if (w != NULL) fn_801E5734(s, w);
        break;
    case 0x80:
        fn_80083DC4(s, 0x22);
        break;
    }
}
void fn_80231AF8(Sm* s) {
    u8* w = (u8*)fn_801E5640(s, 0xc, 0);
    u8* t = *(u8**)(w + *(s16*)(w + 0x6a) * 4 + 0x4c);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        w[0x68] = 0;
        t[0x40] = w[0x61];
        fn_802319E8();
        ((VO0N*)w)->v38();
        setHelpV(s, *(const char**)(s->a88 + 0xa4));
        break;
    case 0x80:
        fn_8014C2AC(*(void**)(s->a88 + 0x2c));
        fn_801E5734(s, w);
        fn_80083DC4(s, 0x16);
        break;
    }
}
}
