/* The trial maps: draws the menu, the list of the maps with the picture of the chosen one and the window that asks about
 * it. */
#include "game/rF_8017F400/u_801ADE00.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D68C) */
extern "C" {
typedef struct GXColor2 { u8 r, g, b, a; } GXColor2;
typedef struct TexH { u16 x0, x2; } TexH; /* height, width */
extern void* fn_80006A0C(void*, int);
extern u8* fn_800CD204(int);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
extern FE10_PROTO void fn_8007E374(void*, p32arg, int);
#else
extern void fn_8007E174(int, int);
extern void fn_8007E374(void*, int, int);
#endif
extern void fn_8007E7DC(int);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_801BC88C(void* a, int b, GXColor2 c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern int fn_800CA3DC(const char*, int, f32); /* width of a text */
extern const char* fn_800D0864(const char*);   /* text of a message */
extern void fn_800800D4(int);
extern void fn_80080308(void);
extern void fn_80080348(f32, f32, f32, f32);
extern void fn_80080368(f32, f32, f32, f32);
extern void fn_800804F4(int);
extern void fn_800804D4(int, int, int, int);
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern f32 fn_8017F68C(int, f32, f32, f32, f32);
extern void fn_800712E8(int, int, int);                       /* the hand */
extern void fn_80072ACC(int, int, int, int, int, int, int);   /* the light bar */
extern void* fn_8010B094(int);                                /* record of a chapter */
extern const char* fn_80092D04(void*, int);
extern void fn_801C6D9C(void*, int, int, int);                /* the line of key help */
/* place of the map's picture */
static inline void Pic(void) {
    s16 x = 0xE2;
    s16 y = 0x6E;
    fn_80080348(x, y, 0.0f, 0.0f);
    {
    s16 x2 = 0x24A;
    s16 y2 = 0x17C;
    fn_80080368(x2, y2, 360.0f, 270.0f);
    }
}
static inline void TI(TrialMenu* d, int tile, u32 fl, f32 x, f32 y) {
    u8* p = fn_800CD204(1);
    GXColor2 c;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    {
    TexH** t = (TexH**)fn_80006A0C(d->arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    fn_801BC88C(d->arch, tile, c, 0x11, fl, x, y, x + tw, y + th, 0.0f, 0.0f, tw, th);
    }
}
void fn_801ADED4(TrialMenuProc* proc) {
    int y;
    TrialMenu* d;
    TrialMenu* q;
    TrialCursor* e;
    char* p2;
    int i;
    int mx;
    int yy;
    int w;
    char* s;
    int j2;
    int k;
    void* m;
    int j;
    int n;
    int j1;
    d = proc->menu;
    if ((s8)d->confirm == 0) {
        d->shade -= 0x1E;
        if (d->shade < 0) d->shade = 0;
        d->open -= 0.2f;
        if (d->open < 0.0f) d->open = 0.0f;
    }
    if ((int)d->confirm == 1) {
        d->shade += 0x1E;
        if (d->shade > 0x80) d->shade = 0x80;
        d->open += 0.2f;
        if (d->open > 1.0f) d->open = 1.0f;
    }
    d->picAlpha += 0x14;
    if (d->picAlpha > 0xFF) d->picAlpha = 0xFF;
    e = d->cursor;
    for (i = 0; i < 2; i++, e++) {
        if (e->moveTime > 0) {
            e->moveTime--;
            k = 4 - e->moveTime;
            n = 4;
            e->x = fn_8017F68C(n, e->fromX, e->toX, k, n);
            e->y = fn_8017F68C(n, e->fromY, e->toY, k, n);
        }
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 100.0f, 1.0f);
    fn_8007E7DC(0xFF);
    fn_8007E164();
    if (d->oldPic != -1) {
        fn_8007E154();
        fn_8007E374(d->arch, d->oldPic + 4, 0x11);
        fn_8007E164();
        fn_800800D4(1);
        Pic();
        fn_800804F4(0xFF);
        fn_80080308();
    }
    fn_801BCA5C(-1.0f);
    fn_8007E154();
    fn_8007E374(d->arch, d->pic + 4, 0x11);
    fn_8007E164();
    fn_800800D4(1);
    Pic();
    fn_800804F4((u8)d->picAlpha);
    fn_80080308();
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    {
    /* for (j = 0; j < d->count; j++) with d->name[j] and j * 0x18 + 0x78 gives the same code in other registers */
    q = d;
    j = 0;
    yy = 0x78;
    for (; j < d->count; j++) {
        fn_800CB3A8(1.0f, 0.0f, 0x38, yy, 1, 1, 0, fn_800D0864(q->name[0]));
        q = (TrialMenu*)((u8*)q + 4);
        yy += 0x18;
    }
    }
    fn_801BCA5C(1.0f);
    fn_801BCA5C(-5.0f);
    if (d->cursor[0].show != 0) {
        fn_800712E8(d->cursor[0].x, d->cursor[0].y, d->cursor[0].active);
        fn_80072ACC(d->cursor[0].x + 0x50, d->cursor[0].y + 0xE, 0xA0, 0x17, 0x19, 0x64, d->cursor[0].active);
    }
    fn_801BCA5C(-5.0f);
    fn_8007E154();
    fn_8007E174(0, 0x12);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080348(0.0f, 0.0f, 0.0f, 0.0f);
    fn_80080368(604.0f, 448.0f, 0.0f, 0.0f);
    fn_800804D4(0, 0, 0, (u8)d->shade);
    fn_80080308();
    fn_801BCA5C(-1.0f);
    fn_801BCA5C(-2.0f);
    TI(d, 0, 0, 23.0f, 18.0f);
    fn_801BCA5C(-1.0f);
    TI(d, 1, 0, 39.0f, 26.0f);
    fn_801BCA5C(2.0f);
    fn_801BCA5C(-1.0f);
    TI(d, 2, 0, 0.0f, 47.0f);
    TI(d, 2, 1, 304.0f, 47.0f);
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    if ((s8)d->confirm == 0) {
        fn_800CB3A8(1.0f, 0.0f, 0xF0, 0x3D, 2, 0, 0, fn_800D0864("MTM_NAVI_SELECT"));
    }
    if ((int)d->confirm == 1) {
        fn_800CB3A8(1.0f, 0.0f, 0x8C, 0x3D, 2, 0, 0, fn_800D0864("MTM_NAVI_OK"));
        fn_800CB3A8(1.0f, 0.0f, 0x1C2, 0x3D, 2, 0, 0, fn_800D0864("MTM_YES"));
        fn_800CB3A8(1.0f, 0.0f, 0x1FE, 0x3D, 2, 0, 0, fn_800D0864("MTM_NO"));
    }
    fn_801BCA5C(2.0f);
    fn_801BCA5C(-5.0f);
    if (d->cursor[1].show != 0) {
        fn_800712E8(d->cursor[1].x, d->cursor[1].y, d->cursor[1].active);
        fn_80072ACC(d->cursor[1].x + 0x1C, d->cursor[1].y + 0xC, 0x50, 0x18, 0x19, 0x4B, d->cursor[1].active);
    }
    fn_801BCA5C(8.0f);
    if (0.0f != d->open) {
        fn_8007E154();
        fn_8007E4E4(304.0f, 244.0f, 50.0f, d->open);
        fn_8007E164();
        {
        int tx = -0xE8, ty = -0x88;
        TI(d, 3, 0, tx, ty);
        }
        fn_801BCA5C(-1.0f);
        { s16 w1; w1 = fn_800CA3DC(fn_800D0864(d->name[d->cursor[0].sel]), -1, 1.0f);
        fn_800CB3A8(1.0f, 0.0f, -6 - w1 / 2, -0x68, 2, 0, 0, fn_800D0864(d->name[d->cursor[0].sel])); }
        m = fn_8010B094(d->map[d->cursor[0].sel] + 0x5B);
        if (fn_80092D04(m, 0) != 0) fn_800CB3A8(1.0f, 0.0f, -0x50, -0x42, 2, 0, 0, fn_800D0864(fn_80092D04(m, 0)));
        if (fn_80092D04(m, 1) != 0) fn_800CB3A8(1.0f, 0.0f, 0x28, -0x42, 2, 0, 0, fn_800D0864(fn_80092D04(m, 1)));
        s = d->line[0];
        mx = 0;
        {
        p2 = s;
        j1 = 0;
        for (; j1 < d->lineCount; p2 += 0x40, j1++) {
            w = fn_800CA3DC(p2, -1, 1.0f);
            if (w > mx) mx = w;
        }
        }
        mx = 0x1D0 - mx;
        n = -0xE8;
        j2 = 0;
        y = -0x16;
        for (; j2 < d->lineCount; s += 0x40, y += 0x18, j2++) {
            fn_800CB3A8(1.0f, 0.0f, 0.5f * mx + n, y, 0xF, 0, 0, s);
        }
        fn_801BCA5C(1.0f);
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 50.0f, 1.0f);
    fn_8007E164();
    fn_801C6D9C(d->help, 0xFF, 0xFF, 0);
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
