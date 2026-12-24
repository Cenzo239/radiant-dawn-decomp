/* fn_80198CC0: draws a slot of the save file menu. Its texts are methods of SaveSlot (u_801945C0.h). */
#include "game/rF_8017F400/u_801945C0.h"
#pragma inline_depth(30)
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" {
typedef struct TexH { u16 x0, x2; } TexH;
extern void* lbl_804CB92C;
extern void* fn_80006A0C(void*, int);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_8007E7E8(int);
extern void fn_801BCA5C(f32);
extern void fn_801BC88C(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern f32 fn_8017F68C(int, f32, f32, f32, f32);
extern void* fn_8010B094(int);
extern const char* fn_8009285C(void*);
extern const char* fn_80092904(void*);
extern const char* fn_80092958(void*);
static inline void Refresh(SaveSlot* e) {
    e->flags &= ~4;
    e->flags &= ~8;
    e->flags &= ~0x10;
    e->flags &= ~0x40;
    e->read();
}
static inline void Sprite(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    u8* p = fn_800CD204(col);
    GXColor c;
    TexH** t;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = alpha;
    t = (TexH**)fn_80006A0C(lbl_804CB92C, tile);
    {
    f32 tw = (*t)->x2, th = (*t)->x0;
    fn_801BC88C(lbl_804CB92C, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
    }
}
static inline void A0(SaveSlot* e, int ox, int oy) {
    s16 y, u, v, x;
    s16 fr;
    e->frame += 0.35f;
    y = e->y + oy;
    x = e->x + ox;
    if (e->frame >= 32.0f) e->frame -= 32.0f;
    fr = (int)e->frame;
    u = (fr % 16) * 32;
    v = (fr / 16) * 32;
    fn_801BC88C(lbl_804CB92C, 0x10, *(GXColor*)fn_800CD204(1), 0x11, 0, x, y, x + 0x20, y + 0x20, u, v, u + 0x20, v + 0x20);
}
static inline void B0(SaveSlot* e, int ox, int oy) {
    s16 y2, u2, v2, x2;
    s16 fr;
    e->frame += 0.35f;
    y2 = e->y + oy;
    x2 = e->x + ox;
    if (e->frame >= 32.0f) e->frame -= 32.0f;
    fr = (int)e->frame;
    u2 = (fr % 16) * 32;
    v2 = (fr / 16) * 32;
    fn_801BC88C(lbl_804CB92C, 0x10, *(GXColor*)fn_800CD204(1), 0x11, 0, x2, y2, x2 + 0x20, y2 + 0x20, u2, v2, u2 + 0x20, v2 + 0x20);
}
#define WA(N,B) static inline void N(SaveSlot* e, int ox, int oy) { B(e, ox, oy); }
WA(B1,B0) WA(B2,B1) WA(B3,B2) WA(B4,B3) WA(B5,B4) WA(B6,B5) WA(B7,B6) WA(B8,B7) WA(B9,B8) WA(Anim2,B9)
WA(A1,A0) WA(A2,A1) WA(A3,A2) WA(A4,A3) WA(A5,A4) WA(A6,A5) WA(A7,A6) WA(A8,A7) WA(A9,A8) WA(Anim,A9)
#define TextAt(S, X, Y) fn_800CB278(X, Y, 1, S)
static inline void TextP(SaveSlot* e, const char* const& s, int ox, int oy) {
    if (s) fn_800CB278(e->x + ox, e->y + oy, 1, fn_800D0864(s));
}
static inline void S0(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { Sprite(col, alpha, tile, fl, x, y, w, h); }
#define WW(N,B) static inline void N(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { B(col, alpha, tile, fl, x, y, w, h); }
WW(S1,S0) WW(S2,S1) WW(S3,S2) WW(S4,S3) WW(S5,S4) WW(S6,S5) WW(S7,S6) WW(S8,S7)
static inline void Tile(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y) {
    TexH** t = (TexH**)fn_80006A0C(lbl_804CB92C, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    S8(col, alpha, tile, fl, x, y, w, h);
}
static inline void Fade(SaveSlot* e, int a) {
        fn_801BCA5C(-2.0f);
        { f32 x, y; y = e->y; x = e->x; S7(1, a, 0x11, 0, x, y, 8.0f, 56.0f); }
        { f32 x, y; y = e->y; x = e->x + 8; S6(1, a, 0x12, 0, x, y, 503.0f, 56.0f); }
        { f32 x, y; y = e->y; x = e->x + 0x1ff; S5(1, a, 0x13, 0, x, y, 8.0f, 56.0f); }
        fn_801BCA5C(2.0f);
}
static inline void Frame(SaveSlot* e) {
    int tile;
    tile = 4;
    if (e->flags & 4) {
        if (e->kind == 0) {
            switch (e->difficulty) {
            case 0: tile = 4; break;
            case 1: tile = 5; break;
            case 2: tile = 6; break;
            default: tile = 4; break;
            }
        } else if (e->kind == 1) {
            switch (e->difficulty) {
            case 3: tile = 4; break;
            case 0: tile = 5; break;
            case 1: tile = 6; break;
            case 2:
            default: tile = 4; break;
            }
        }
    } else {
        tile = 7;
    }
    { f32 x, y; y = e->y + 3; x = e->x + 0xc; S4(1, 0xFF, tile, 0, x, y, 496.0f, 48.0f); }
    fn_801BCA5C(-1.0f);
    { f32 x, y; y = e->y; x = e->x; S3(1, 0xFF, 9, 0, x, y, 16.0f, 56.0f); }
    { f32 x, y; y = e->y; x = e->x + 0x1fb; S2(1, 0xFF, 0xa, 0, x, y, 16.0f, 56.0f); }
    { f32 x, y; y = e->y; x = e->x + 0xc; S1(1, 0xFF, 0xb, 0, x, y, 495.0f, 8.0f); }
    { f32 x, y; y = e->y + 0x30; x = e->x + 0xc; S0(1, 0xFF, 0xc, 0, x, y, 495.0f, 8.0f); }
}
void fn_80198CC0(SaveSlot* e) {
    /*P*/
    int a;
    /*E*/
    char buf[0x40];
    if (!(e->flags & 1)) return;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 120.0f, 1.0f);
    fn_8007E164();
    fn_8007E154();
    fn_8007E7DC((u8)e->alpha);
    if (e->flags & 2) fn_8007E7E8(0x80);
    else if (e->kind == 0) fn_8007E7E8(0x40);
    else if (e->kind == 1) {
        if (e->flags & 0x10) fn_8007E7E8(0x40);
        else fn_8007E7E8(0x14);
    }
    fn_8007E164();
    fn_801BCA5C(-1.0f);
    Frame(e);
    fn_801BCA5C(1.0f);
    if (e->flags & 0x20) {
        if (e->flash >= 0x23) a = fn_8017F68C(0, 172.0f, 0.0f, e->flash - 0x23, 35.0f);
        else a = fn_8017F68C(0, 0.0f, 172.0f, e->flash, 35.0f);
        Fade(e, a);
        e->flash--;
        if (e->flash == 0x23) Refresh(e);
        if (e->flash <= 0) e->flags &= ~0x20;
    }
    if (e->kind == 0) {
        fn_801BCA5C(-2.0f);
        if (e->flags & 4) {
            Tile(1, 0xFF, 0xd, 0, e->x + 0x54, e->y + 6);
            Tile(1, 0xFF, 0xe, 0, e->x + 0x6c, e->y + 0x1e);
            Tile(1, 0xFF, 0xf, 0, e->x + 0x128, e->y + 0x1e);
            if (e->flags & 8) {
                Anim(e, 0x188, 0x14);
                e->drawSuspended();
            }
            fn_801BCA94();
            {
            void* p = fn_8010B094(e->chapter);
            if (!(e->flags & 0x10)) {
                fn_800800D4(5);
                fn_80080330(e->x + 0x14, e->y + 4);
                fn_800804D4(0xd8, 0xb8, 0x80, 0xff);
                fn_80080C24(fn_8009285C(p));
                fn_80080308();
                TextAt(fn_80092904(p), e->x + 0x6c, e->y + 4);
                if (!(e->flags & 0x40)) TextAt(fn_80092958(p), e->x + 0xd4, e->y + 4);
            } else {
                e->drawCompleted();
            }
            }
            fn_800800D4(5);
            fn_80080330(e->x + 0x1a7, e->y + 4);
            fn_80080A94(0.8f);
            fn_800804D4(0xff, 0xbc, 0x75, 0xff);
            fn_80080C24(fn_800D0864(e->place));
            fn_80080308();
            e->drawTime(buf);
        }
        fn_801BCA5C(2.0f);
    } else if (e->kind == 1) {
        fn_801BCA5C(-2.0f);
        if (e->flags & 4) {
            Tile(1, 0xFF, 0xe, 0, e->x + 0x148, e->y + 0xa);
            Tile(1, 0xFF, 0xf, 0, e->x + 0x148, e->y + 0x1e);
            if (e->flags & 8) {
                Anim2(e, 0x1a7, 0x16);
                e->drawCardSuspended();
            }
            fn_801BCA94();
            e->printCardChapter(buf);
            TextP(e, buf, 0xf, 4);
            e->printCardTitle(buf);
            TextP(e, buf, 0x6a, 4);
            fn_800800D4(5);
            fn_80080330(e->x + 0x6a, e->y + 0x1c);
            fn_80080A94(0.8f);
            e->drawCardMode();
            fn_80080308();
            e->drawCardTime(buf);
        }
        fn_801BCA5C(2.0f);
    }
    fn_801BCA5C(1.0f);
    fn_8007E154();
    fn_8007E7DC(0xff);
    fn_8007E7E8(0x80);
    fn_8007E164();
}
}
