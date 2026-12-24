/* Talk window: draw the background bar and the text lines. 80150F0C, called for each open window by fn_8014B45C.
   Proposed name: TalkWindow_Draw. */
#include "game/rM_8014C9F8/u_80150AC0.h"

struct Rgb {
    u8 r, g, b;
};

/* a Color made of a record and an alpha (same layout as Color) */
struct RgbA {
    Rgb rgb;
    u8 a;
    RgbA(const Rgb& c, u8 alpha) : rgb(c), a(alpha) {}
};

extern "C" {

/* end colours of the translucent bar; the alpha is chosen when it is drawn. The code copies r, g and b straight from
   the two records, which are .sdata: not constant parts of an initialiser, those would be .sdata2. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Rgb lbl_804CA7A0, lbl_804CA7A4;
#else
Rgb lbl_804CA7A0 = {0x06, 0x09, 0x14}; /* left */
Rgb lbl_804CA7A4 = {0x0A, 0x0D, 0x45}; /* right */
#endif

extern void* fn_800C409C(int);
extern u8 fn_8014C83C(void);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E174(void*, int);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E74C(void*, void*);
extern void fn_8007E780(void*, void*);
extern void fn_8007E7DC(u8);
extern void fn_8007E7E8(u8);
extern void fn_8007E7F4(void);
extern void fn_8007E84C(int);
extern int fn_8007E9BC(int);
extern void fn_800800D4(int);
extern void fn_80080308(void);
extern void fn_80080330(f32, f32);
extern void fn_800804D4(u8, u8, u8, u8);
extern void fn_80080ABC(int, f32);
extern void fn_80080B00(int, void*, f32);
extern void fn_80080B70(int, f32);
extern void fn_80080C24(const char*);
extern void* fn_800CD204(int);
extern void fn_80150CC4(u32 flag);
extern void fn_80151328(void* unused, s16* r);
/* Horizontal gradient bar, both colours by value. */
extern void fn_802291A8(int x, int y, int n, Color left, Color right);
typedef void (*DrawBarRgbA)(int x, int y, int n, RgbA left, RgbA right);

static inline void SetRect(s16* r, s16 x0, s16 y0, s16 x1, s16 y1) {
    r[0] = x0;
    r[1] = y0;
    r[2] = x1;
    r[3] = y1;
}

/* Gradient bar behind the text; b83 picks the translucent version. */
static inline void DrawBack(Win* w) {
    if (w->b83 != 0) {
        u8 a = 0xB2;
        if (lbl_804CB878.has(0x1000)) {
            a = 0xFF;
        }
        ((DrawBarRgbA)fn_802291A8)(w->bx, w->by, w->bw,
                                   RgbA(lbl_804CA7A0, a),
                                   RgbA(lbl_804CA7A4, a));
    } else {
        fn_802291A8(w->bx, w->by, w->bw,
                    (Color){0x0E, 0x12, 0x0E, 0xFF},
                    (Color){0x1C, 0x27, 0x1C, 0xFF});
    }
}

void fn_80150F0C(Win* w) {
    int i;
    if (w->parentNo >= 0) {
        u8* o = (u8*)fn_800C409C(w->parentNo);
        if (o != NULL) {
            w->bright = o[0x41] + fn_8014C83C();
        }
        if (w->alpha != 0) {
            fn_8007E154();
            fn_8007E4E4(0.0f, 0.0f, w->bz, 1.0f);
            if (lbl_804CB878.has(0x200000)) {
                fn_8007E84C(1);
            }
            fn_8007E7DC(w->alpha);
            fn_8007E7E8(w->bright / 2);
            fn_8007E164();
            DrawBack(w);
        }
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 61.0f, 1.0f);
    if (lbl_804CB8A8 != NULL) {
        fn_8007E780((void*)fn_80150CC4, NULL);
        fn_8007E7DC(w->alpha);
    } else {
        fn_8007E174(NULL, 0x13);
        fn_8007E7DC(w->alpha);
        if (w->reveal != 0) {
            fn_8007E74C((void*)fn_80151328, w->scissor);
            SetRect(w->scissor, w->x, w->y, w->x + w->w, w->y + w->h);
        }
    }
    fn_8007E164();
    for (i = 0; i < w->rows; i++) {
        int x;
        fn_800800D4(6);
        switch (w->style) {
        case 3:
            break;
        case 1:
            fn_80080ABC(1, 2.0f);
            fn_80080B70(0, 1.0f);
            break;
        case 2:
            fn_80080ABC(0, 2.0f);
            fn_80080B70(1, 1.0f);
            break;
        case 4:
            fn_80080B00(1, fn_800CD204(0x2A), 1.0f);
            fn_80080B70(0, 1.0f);
            break;
        }
        x = w->x;
        if (lbl_804CB878.has(0x200000)) {
            x = fn_8007E9BC(x);
        }
        fn_80080330(x, w->y + i * w->lineH - w->reveal);
        fn_800804D4(w->bright * w->col.r / 0xFF, w->bright * w->col.g / 0xFF,
                    w->bright * w->col.b / 0xFF, w->col.a);
        fn_80080C24(w->lines[(w->head + i) % w->rows]->text);
        fn_80080308();
    }
    fn_8007E7F4();
}

}
