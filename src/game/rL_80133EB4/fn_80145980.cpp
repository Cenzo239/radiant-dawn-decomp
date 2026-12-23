/* Weather particles, draw callback queued by fn_80146554: the eight sets of ground marks scattered over the last
 * frames as quads, each set with its own size and alpha, then the falling streaks as lines. Matching notes:
 *   - the vertices go through the SDK's inlines with their `const` parameters. MWCC appears to cut a long run of
 *     statements into separate scheduling blocks (about 34 each), and narrow parameter conversions count although they
 *     emit nothing: they decide in which vertex the dead `i--` ends up;
 *   - both colours are compound literals that repeat the alpha expression.
 */
#include "game/rL_80133EB4/types.h"

struct Mtx { f32 m[12]; };
struct Tex { u8 p[0x20]; };
struct Color { u8 r, g, b, a; };
struct Pt { s16 x, y, z; };
struct Streak { f32 rot, y; };
struct WeatherProc {
    u8 pad0[0x32];
    u8 x32;
    u8 pad33;
    u8 x34;                 /* 0x34 alpha */
    u8 pad35[0x54 - 0x35];
    f32 x54, x58, x5c;      /* 0x54 first corner */
    f32 x60, x64, x68;      /* 0x60 opposite corner */
};
struct Weather {
    u8 pad0[0x31];
    s8 x31;                 /* 0x31 scale */
    u8 x32;                 /* 0x32 number of streak groups */
    u8 pad33;
    u16 x34;                /* 0x34 marks per set */
    u16 x36;                /* 0x36 lines per streak group */
    u8 pad38[4];
    void* x3c;              /* 0x3C archive */
    Pt* x40;                /* 0x40 mark positions, eight sets */
    void* x44;              /* 0x44 streak vertices */
    Streak* x48;            /* 0x48 streak groups */
};
struct MapModel { u8 pad0[0xE4]; u8 xe4[0x30]; };

union Fifo { volatile s16 s; volatile u8 b; };
#define FIFO (*(Fifo*)0xCC008000)
#define WHITE(al) ((Color){0xFF, 0xFF, 0xFF, (al)})

extern "C" {
extern u8 lbl_80386540[];
extern WeatherProc* fn_80083B84(void*);
extern void fn_80006A64(void*, void*, int);
extern u32 fn_8017FA1C(void);
extern MapModel* fn_8013B9A8(void);
extern void fn_80312344(void*, void*);
extern void fn_80312318(void*);
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312654(void*, int, f32);
extern void* fn_8000FB88(void);
extern void fn_80307E48(void*, int);
extern void fn_80021784(int);
extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void fn_80021C34(int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80022254(void*, int);
extern void fn_80021B2C(int);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021BF4(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021EF8(int, int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021860(int, int, int);
extern void fn_80021B68(int);
extern void fn_80304314(int, int, int);
extern void fn_803035E4(int, void*, int);
extern void fn_80021958(int, Color);
extern void fn_800218A8(int, Color);
extern void fn_80304538(int, int);

static inline void GXPosition3s16(const s16 x, const s16 y, const s16 z) {
    FIFO.s = x;
    FIFO.s = y;
    FIFO.s = z;
}
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    FIFO.b = r;
    FIFO.b = g;
    FIFO.b = b;
    FIFO.b = a;
}
static inline void GXTexCoord2u8(const u8 s, const u8 t) {
    FIFO.b = s;
    FIFO.b = t;
}

void fn_80145980(Weather* p) {
    Mtx mB;
    Mtx mR;
    Mtx mG;
    Mtx mF;
    Mtx mE;
    Mtx mC;
    Mtx mD;
    Tex tex;
    int a;
    int b;
    int c;
    int dx;
    int dz;
    int al;
    int fr;
    int n;
    int n2;
    s16 sz;
    u8 ca;
    Pt* e;
    int k;
    int i;
    Streak* en;
    int j;
    int cnt;
    WeatherProc* w;

    w = fn_80083B84(lbl_80386540);
    if (w == 0) return;
    a = w->x54;
    b = w->x58;
    c = w->x5c;
    dx = w->x60 - w->x54;
    dz = w->x68 - w->x5c;
    al = w->x34;
    fn_80006A64(p->x3c, &tex, 7);
    fr = fn_8017FA1C() & 7;
    n = p->x34;
    n2 = p->x36;
    cnt = p->x32;
    switch (w->x32) {
    case 0:
        fn_80312344(fn_8013B9A8()->xe4, &mG);
        break;
    default:
        fn_80312318(&mG);
        break;
    }
    fn_8031292C(&mB, p->x31, p->x31, p->x31);
    fn_80312378(&mG, &mB, &mB);
    fn_80312378(fn_8000FB88(), &mB, &mB);
    fn_8031292C(&mC, 0.00390625f, -0.00390625f, 0.00390625f);
    fn_803128AC(&mD, a, b, c);
    fn_80312378(&mD, &mC, &mE);
    fn_80312378(&mB, &mE, &mE);
    fn_80307E48(&mE, 0);
    fn_80021784(0);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 3, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80303200(0, 0xD, 1, 0, 0);
    fn_80021C34(1);
    fn_80021F7C(0, 1, 4, 0x3C);
    fn_80022254(&tex, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 1, 1, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021EF8(0, 0);
    fn_80021BA4(1, 4, 5, 0);
    fn_80021860(1, 3, 0);
    fn_80021B68(0);
    fn_80304314(0x80, 0, (u16)(n * 0x20));
    for (k = 7; k >= 0; k--) {
        sz = (k + 1) * 4;
        ca = al * (u8)(0xFF - k * 0x1F) / 0xFF;
        e = p->x40 + n * fr;
        for (i = n - 1; i >= 0; i--) {
            GXPosition3s16(e->x - sz, e->y, e->z - sz);
            GXColor4u8(0xFF, 0xFF, 0xFF, ca);
            GXTexCoord2u8(0, 0);
            GXPosition3s16(e->x + sz, e->y, e->z - sz);
            GXColor4u8(0xFF, 0xFF, 0xFF, ca);
            GXTexCoord2u8(1, 0);
            GXPosition3s16(e->x + sz, e->y, e->z + sz);
            GXColor4u8(0xFF, 0xFF, 0xFF, ca);
            GXTexCoord2u8(1, 1);
            GXPosition3s16(e->x - sz, e->y, e->z + sz);
            GXColor4u8(0xFF, 0xFF, 0xFF, ca);
            GXTexCoord2u8(0, 1);
            e++;
        }
        fr = (fr + 1) & 7;
    }
    fn_803031CC();
    fn_80302B80(9, 3);
    fn_80303200(0, 9, 1, 3, 0);
    fn_803035E4(9, p->x44, 6);
    fn_80021B2C(1);
    fn_80021958(4, WHITE(al * 0x20 / 0xFF));
    fn_800218A8(4, WHITE(al * 0x20 / 0xFF));
    fn_80021A08(4, 0, 0, 0, 0, 0, 2);
    fn_80021C34(0);
    fn_80021BF4(1);
    fn_80021CB4(0, 0, 0xFF, 4);
    fn_80021EF8(0, 4);
    en = p->x48;
    fn_8031292C(&mC, 0.00390625f, -0.00390625f, 0.00390625f);
    fn_803128AC(&mF, -(dx / 2.0f), 0.0f, -(dz / 2.0f));
    fn_803128AC(&mG, dx / 2.0f, 0.0f, dz / 2.0f);
    fn_80304538(6, 0);
    for (j = 0; j < cnt; j++, en++) {
        if (!(en->y < 0.0f)) {
            fn_803128AC(&mD, a, b + en->y, c);
            fn_80312654(&mR, 0x59, 0.017453292f * en->rot);
            fn_80312378(&mF, &mC, &mE);
            fn_80312378(&mR, &mE, &mE);
            fn_80312378(&mG, &mE, &mE);
            fn_80312378(&mD, &mE, &mE);
            fn_80312378(&mB, &mE, &mE);
            fn_80307E48(&mE, 0);
            fn_80021784(0);
            fn_80304314(0xA8, 0, (u16)(n2 * 2));
            for (int q = n2 * 2 - 1; q >= 0; q--) FIFO.s = q;
            en->y -= 1.0f;
        }
    }
}
}
