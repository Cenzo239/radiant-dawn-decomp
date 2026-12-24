/* fn_801AA1CC: draws the movie room: the list with its cursor and scroll bar, the picture of the chosen movie, the help. */
#include "game/rF_8017F400/u_801AA1B4.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D4B8) */

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
#pragma push
#pragma pool_strings off /* the strings of the table are objects of their own, in front of the pool */

/* The movies in the order of the list: those of the story, then the three previews ("yokoku") */
MovieEntry lbl_80389010[] = {
    { "movie/s1.thp", "MMR_S01", 7 },
    { "movie/s3.thp", "MMR_S02", 8 },
    { "movie/s4.thp", "MMR_S03", 9 },
    { "movie/s6.thp", "MMR_S04", 10 },
    { "movie/s6_2.thp", "MMR_S05", 11 },
    { "movie/s7.thp", "MMR_S06", 12 },
    { "movie/s8.thp", "MMR_S07", 13 },
    { "movie/s9.thp", "MMR_S08", 14 },
    { "movie/yokoku2.thp", "MMR_S09", 15 },
    { "movie/yokoku3.thp", "MMR_S10", 16 },
    { "movie/yokoku4.thp", "MMR_S11", 17 },
};
#pragma pop
}
#endif

extern "C" {
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
/* the rectangle that fn_801AA1B4 gives to GXSetScissor */
struct ClipRect {
    s16 x, y, w, h;
    ClipRect() {}
};
extern void fn_803080DC(int x, int y, int w, int h); /* GXSetScissor */
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern void* fn_80006A0C(void*, int);
extern const u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void fn_800CB278(int, s16, int, const char*, ...);
extern const char* fn_800D0864(const char*);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_8007E7B4(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
extern void fn_8007E74C(void (*)(void*, s16*), void*);
#endif
extern f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);
extern void fn_80070688(f32, f32, f32, f32);
extern int fn_801D09F0(void);
extern void fn_80072ACC(int, int, int, int, int, int, int);
extern void fn_800712E8(int, int, int);
#if TARGET_PC
extern FE10_PROTO char * fn_800CEB4C(void);
extern FE10_PROTO char * fn_800CEC24(void);
extern FE10_PROTO char * fn_800CF3A4(void);
#else
extern int fn_800CEB4C(void);
extern int fn_800CEC24(void);
extern int fn_800CF3A4(void);
#endif
extern int fn_80290DDC(char*, const char*, ...);
extern void fn_801C6D9C(char*, int, int, int);
extern void fn_80179888(void*, int);
extern void fn_8017985C(void*, int);
extern void fn_80179864(void*, int);
extern void fn_80179854(void*, f32);
extern void fn_80179A84(void*);

#define COL1(c) { const u8* cp = fn_800CD204(1); c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF; }
static inline void A1(int tile, f32 x, f32 y) {
    C4 t;
    C4 c;
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 w = q->x2;
    f32 h = q->x0;
    COL1(c);
    q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB98C->arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void A2(int tile, int x, int y) {
    C4 t;
    C4 c;
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 w = q->x2;
    f32 h = q->x0;
    COL1(c);
    q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB98C->arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void F1(int tile, int x, int y, f32 w, f32 h) {
    C4 c;
    C4 t;
    COL1(c);
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB98C->arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void F0(int tile, int xi, int yi, int w, int h) {
    f32 y = yi;
    f32 x = xi;
    C4 c;
    C4 t;
    COL1(c);
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB98C->arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void Last(int x, int y) {
    C4 c;
    C4 t;
    f32 sc, h, w;
    int tile;
    TexH* q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, lbl_80389010[lbl_804CB98C->sel].pic);
    w = q->x2;
    h = q->x0;
    if (fn_801D09F0()) sc = 0.764f; else sc = 1.0f;
    tile = lbl_80389010[lbl_804CB98C->sel].pic;
    COL1(c);
    q = *(TexH**)fn_80006A0C(lbl_804CB98C->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    fn_801BC88C(lbl_804CB98C->arch, tile, &t, 0x11, 0, 0.5f * (w * (1.0f - sc)) + x, y, w * sc + (0.5f * (w * (1.0f - sc)) + x), y + h, 0.0f, 0.0f, tw, th);
}

/* draw callback: clips what follows to a rectangle */
void fn_801AA1B4(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

void fn_801AA1CC(void) {
/*P*/
    int t;
    int xx;
    int yy;
    int i;
    int bx;
    int by;
    const char* s;
/*E*/
    static ClipRect clip; /* lbl_804CB998; its guard, lbl_804CB990, is what the empty constructor leaves */
    if (lbl_804CB98C->flags & 1) return;
    if (lbl_804CB98C->scrollTime > 0) {
        lbl_804CB98C->scrollTime--;
        lbl_804CB98C->scroll = fn_8017F68C(0, lbl_804CB98C->scrollFrom, lbl_804CB98C->scrollTo, lbl_804CB98C->scrollLength - lbl_804CB98C->scrollTime, lbl_804CB98C->scrollLength);
    }
    if (lbl_804CB98C->moveTime > 0) {
        int k = 4;
        lbl_804CB98C->moveTime--;
        t = k - lbl_804CB98C->moveTime;
        lbl_804CB98C->x = (int)fn_8017F68C(k, lbl_804CB98C->fromX, lbl_804CB98C->toX, t, k);
        lbl_804CB98C->y = (int)fn_8017F68C(k, lbl_804CB98C->fromY, lbl_804CB98C->toY, t, k);
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 100.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E164();
    A1(0, 0.0f, 0.0f);
    fn_801BCA5C(-1.0f);
    A1(1, 18.0f, 16.0f);
    A1(2, 0.0f, 62.0f);
    fn_801BCA5C(-1.0f);
    s = fn_800D0864("MMR_NAVI_SELECT");
    fn_801BCA94();
    fn_800CB3A8(0.8f, 0.0f, 0x130 - fn_800CA3DC(s, -1, 0.8f) / 2, 0x43, 0x3E, 0, 0, s);
    fn_801BCA5C(2.0f);
    bx = lbl_804CB98C->listX;
    by = lbl_804CB98C->listY;
    fn_801BCA5C(-1.0f);
    {
    int w = 0x18A, h = 0xFA;
    F0(3, lbl_804CB98C->listX + 3, lbl_804CB98C->listY + 3, w, h);
    }
    fn_801BCA5C(-1.0f);
    {
    int w = 0x190, h = 0x100;
    fn_80070688(lbl_804CB98C->listX, lbl_804CB98C->listY, w, h);
    }
    fn_801BCA5C(-1.0f);
    clip.x = 0;
    clip.y = by + 6;
    clip.w = 0x260;
    clip.h = 0xF4;
    fn_8007E154();
    fn_8007E74C(fn_801AA1B4, &clip);
    fn_8007E164();
    for (i = 0; i < 11; i++) {
        int x = lbl_804CB98C->pos[i].x;
        int y = (int)((f32)lbl_804CB98C->pos[i].y - 30.0f * lbl_804CB98C->scroll);
        fn_801BCA94();
        fn_800CB278(x, y, 1, fn_800D0864(lbl_80389010[i].title));
        fn_801BCA5C(1.0f);
        A2(4, x - 8, y + 0x14);
        F1(5, x - 5, y + 0x14, 212.0f, 8.0f);
        A2(6, x + 0xCF, y + 0x14);
        fn_801BCA5C(-1.0f);
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
    Last(bx + 0xF8, by + 0x10);
    fn_801BCA5C(3.0f);
    fn_801BCA5C(-2.5f);
    fn_80072ACC(lbl_804CB98C->x + 0x68, lbl_804CB98C->y + 0xC, 0xE4, 0x17, 0x28, 0x4B, 1);
    fn_801BCA5C(2.5f);
    fn_801BCA5C(-5.0f);
    fn_800712E8(lbl_804CB98C->x, lbl_804CB98C->y, 1);
    fn_801BCA5C(5.0f);
    fn_80290DDC(lbl_804CB98C->help, "%s%s %s%s %s%s", fn_800CF3A4(), fn_800D0864("MMR_SELECT"), fn_800CEC24(), fn_800D0864("MMR_END"), fn_800CEB4C(), fn_800D0864("MMR_PLAY"));
    fn_801C6D9C(lbl_804CB98C->help, 0xFF, 0xFF, 0);
    fn_80179888(lbl_804CB98C->bar, (int)lbl_804CB98C->scroll);
    fn_8017985C(lbl_804CB98C->bar, 0xB);
    fn_80179864(lbl_804CB98C->bar, 8);
    fn_80179854(lbl_804CB98C->bar, 95.0f);
    fn_80179A84(lbl_804CB98C->bar);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
