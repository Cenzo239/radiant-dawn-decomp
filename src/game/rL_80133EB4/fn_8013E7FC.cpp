/* The ranges on the map (the whole original file, 8013E7FC-8013F820; names guessed): the tiles the chosen unit can reach
 * and attack, drawn by the process E_MoveLimitView, and the outlined attack range of the marked enemies (fn_8013F3D8). */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

struct Color { u8 r, g, b, a; };

/* The map (struct Map of rH_80112B48/map.h): only the grids this file reads, all of 0x40 x 0x40 tiles. */
struct Map {
    s32 w;
    s32 h;
    u8 pad8[0x200D - 8];
    u8 sight[0x40 * 0x40];   /* 0x0200D: 0 in the fog of war */
    u8 pad300D[0x710E - 0x300D];
    s16 cost[0x40 * 0x40];   /* 0x0710E: movement cost, negative out of reach */
    u8 pad910E[0xD18E - 0x910E];
    u16 attack[0x40 * 0x40]; /* 0x0D18E: not 0 where the unit can attack */
    s8 taken[0x40 * 0x40];   /* 0x0F18E: the unit can cross the tile but not stop there */
    u8 pad1018E[0x1318E - 0x1018E];
    u16 outline[0x40 * 0x40]; /* 0x1318E: 0x2000 in the range of a marked enemy, bits 4-7 the sides where it ends
                                (fn_80117A84) */
};

/* E_MoveLimitView */
struct RangeProc {
    u8 pad0[0x30];
    int t;    /* 0x30 */
    f32 size; /* 0x34: of the tiles, grows from 0 to 1 in 8 frames */
};

extern "C" {

extern Map lbl_803EC898;
extern u8 lbl_803CAB38[];   /* the state of the map */
extern u32 lbl_804CB700;    /* 0x400: the range is shown; 0x1000: the outlined range is not */
extern void* lbl_804CB580;  /* window/route.tpl; pictures 1 to 16 are the outlines */

extern int fn_80068D74(void);               /* is the map shown? */
extern u8* fn_8006074C(void*);              /* the data of the chapter */
extern void fn_80010788(int layer, int priority, void* draw, void* arg); /* queue a draw function */
extern f32 fn_8017F68C(f32 from, f32 to, f32 now, f32 total, int curve);
extern void fn_8017F480(void* to, void* from, int size); /* memcpy */
extern u8 fn_801147E4(Map*, int x, int y);               /* is the tile flat? */
extern f32 fn_80114728(Map*, int x, int y);              /* height of its middle */
extern f32 fn_801146A8(Map*, int x, int y, int corner);  /* height of a corner */
extern void fn_80006A64(void* tpl, void* tex, int i);
extern void fn_800846BC(void* script);                   /* end the processes of a script */
#if TARGET_PC
extern FE10_PROTO void* fn_80081050(void* script, p32arg parent);
#else
extern void* fn_80081050(void* script, int parent);      /* start a process */
#endif

/* GX, most of it through the wrappers of rA_800068A0/fn_80021754.c */
extern void fn_803031CC(void);                                   /* GXClearVtxDesc */
extern void fn_80302B80(int attr, int type);                     /* GXSetVtxDesc */
extern void fn_80303200(int fmt, int attr, int cnt, int type, int frac); /* GXSetVtxAttrFmt */
extern void fn_80304314(int prim, int fmt, int n);               /* GXBegin */
extern void fn_80306EA0(int id, Color);                          /* GXSetTevKColor */
extern void fn_80306FD8(int table, int r, int g, int b, int a);  /* GXSetTevSwapModeTable */
extern void fn_80307E48(void* mtx, int id);                      /* GXLoadPosMtxImm */
extern void fn_80312378(void*, void*, void*);                    /* PSMTXConcat */
extern void fn_803128AC(void*, f32, f32, f32);                   /* PSMTXTrans */
extern void* fn_8000FB88(void);                                  /* view matrix */
extern void fn_80011838(int);                                    /* with -1: apply the drawing mode again */
extern void fn_80021784(int);
extern void fn_800218A8(int chan, Color);                        /* ambient colour */
extern void fn_80021958(int chan, Color);                        /* material colour */
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021B2C(int);
extern void fn_80021B68(int);
extern void fn_80021BA4(int, int, int, int);                     /* blend mode */
extern void fn_80021BF4(int);
extern void fn_80021C34(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021D18(int, int, int, int, int, int);
extern void fn_80021D9C(int, int, int, int, int, int);
extern void fn_80021E20(int, int, int, int, int);
extern void fn_80021E8C(int, int, int, int, int);
extern void fn_80021EF8(int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80021FF0(int, int);
extern void fn_80022050(int, int);
extern void fn_80022158(int, int, int);
extern void fn_80022254(void* tex, int map);

extern Color lbl_803863A8[4][4];
extern void* lbl_803863E8[11];

/* Sets up the drawing of coloured tiles. In some chapters they cover the map instead of brightening it. */
void fn_8013E7FC(void) {
    u8 m[0x30];
    u8* chapter;
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 0, 1, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021EF8(0, 4);
    fn_80021CB4(0, 0xFF, 0xFF, 4);
    fn_80021C34(0);
    fn_80021F7C(0, 1, 4, 0x3C);
    fn_80021B68(0);
    fn_803128AC(m, 0.0f, 0.0f, -0.0125f);
    fn_80312378(fn_8000FB88(), m, m);
    fn_80307E48(m, 0);
    fn_80021784(0);
    chapter = fn_8006074C(lbl_803CAB38);
    if (chapter && (chapter[0x8E] & 0x80)) {
        Color c = {0xC0, 0xC0, 0xC0, 0x60};
        fn_80306EA0(0, c);
        fn_80021FF0(0, 0xC);
        fn_80022050(0, 0x1C);
        fn_80021E20(0, 0xF, 0xA, 0xE, 0xF);
        fn_80021D18(0, 0, 0, 1, 1, 0);
        fn_80021E8C(0, 7, 5, 6, 7);
        fn_80021D9C(0, 0, 0, 1, 1, 0);
        fn_80021BA4(1, 4, 5, 0);
    } else {
        fn_80021BA4(1, 4, 1, 0);
    }
}

static inline void Pos(f32 x, f32 z, f32 y) {
    volatile f32* p = (volatile f32*)0xCC008000;
    *p = x;
    *p = z;
    *p = y;
}
static inline void Col(u8 r, u8 g, u8 b, u8 a) {
    volatile u8* p = (volatile u8*)0xCC008000;
    *p = r;
    *p = g;
    *p = b;
    *p = a;
}

/* Draws one coloured tile, r wide: a quad when it is flat, otherwise a fan around its middle. */
void fn_8013EA08(s8 x, s8 y, Color* c, f32 r) {
    f32 ax = (f32)x;
    f32 az = 1.0f + (f32)y - r;
    f32 bx = ax + r;
    f32 bz = (f32)(y + 1);
    if (fn_801147E4(&lbl_803EC898, x, y)) {
        fn_80304314(0x98, 0, 4);
        Pos(ax, az, fn_801146A8(&lbl_803EC898, x, y, 0));
        Col(c[0].r, c[0].g, c[0].b, c[0].a);
        Pos(bx, az, fn_801146A8(&lbl_803EC898, x, y, 1));
        Col(c[1].r, c[1].g, c[1].b, c[1].a);
        Pos(ax, bz, fn_801146A8(&lbl_803EC898, x, y, 2));
        Col(c[2].r, c[2].g, c[2].b, c[2].a);
        Pos(bx, bz, fn_801146A8(&lbl_803EC898, x, y, 3));
        Col(c[3].r, c[3].g, c[3].b, c[3].a);
    } else {
        f32 mx = 0.5f * (ax + bx);
        f32 mz = 0.5f * (az + bz);
        f32 my = fn_80114728(&lbl_803EC898, x, y);
        int cr = (c[0].r + c[1].r + c[2].r + c[3].r) >> 2;
        int cg = (c[3].g + c[2].g + (c[0].g + c[1].g)) >> 2;
        int cb = (c[3].b + c[2].b + (c[0].b + c[1].b)) >> 2;
        int ca = (c[3].a + c[2].a + (c[0].a + c[1].a)) >> 2;
        fn_80304314(0xA0, 0, 6);
        Pos(mx, mz, my);
        Col(cr, cg, cb, ca);
        Pos(ax, az, fn_801146A8(&lbl_803EC898, x, y, 0));
        Col(c[0].r, c[0].g, c[0].b, c[0].a);
        Pos(bx, az, fn_801146A8(&lbl_803EC898, x, y, 1));
        Col(c[1].r, c[1].g, c[1].b, c[1].a);
        Pos(bx, bz, fn_801146A8(&lbl_803EC898, x, y, 3));
        Col(c[3].r, c[3].g, c[3].b, c[3].a);
        Pos(ax, bz, fn_801146A8(&lbl_803EC898, x, y, 2));
        Col(c[2].r, c[2].g, c[2].b, c[2].a);
        Pos(ax, az, fn_801146A8(&lbl_803EC898, x, y, 0));
        Col(c[0].r, c[0].g, c[0].b, c[0].a);
    }
}

/* Draws a tile in one colour (the targets of fn_800599C4 and fn_800D6D10). */
void fn_8013EE5C(
#if TARGET_PC
int x, int y, fe10_rgba srcv
#else
int x, int y, Color* src
#endif
) {
#if TARGET_PC
    void* src = &srcv;
#endif
    Color c[4];
    int i;
    for (i = 0; i < 4; i++) fn_8017F480(&c[i], src, 4);
    fn_8013EA08((s8)x, (s8)y, c, 1.0f);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Colours of the four corners of a tile, in the order of fn_801146A8, for each kind of range. */
Color lbl_803863A8[4][4] = {
    /* white, not used */
    {{0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}},
    /* movement: blue */
    {{0x50, 0x50, 0xFF, 0x80}, {0x00, 0x00, 0xFF, 0x80}, {0x00, 0x00, 0xFF, 0x80}, {0x00, 0x00, 0xB0, 0x80}},
    /* attack: red */
    {{0xFF, 0xA4, 0x64, 0x80}, {0xA0, 0x40, 0x00, 0x80}, {0xA0, 0x40, 0x00, 0x80}, {0x3C, 0x00, 0x00, 0x80}},
    /* tiles to cross but not to stop on: green */
    {{0x50, 0xFF, 0x50, 0x40}, {0x00, 0xFF, 0x00, 0x40}, {0x00, 0xFF, 0x00, 0x40}, {0x00, 0xB0, 0x00, 0x40}},
};
#endif

/* Draws the range. Tiles in sight come first; the ones the fog of war hides follow in a second pass with another blend
 * mode, when there are any.
 * Shape: the grids are flat arrays indexed x + y * 0x40 with s8 loop variables and read directly through the global,
 * so the walking pointers, the row offsets and the hoisted addresses are all compiler temporaries. */
#define TILE(grid) lbl_803EC898.grid[x + y * 0x40]

void fn_8013EED0(RangeProc* p) {
    if (fn_80068D74()) {
        BOOL fog = 0;
        fn_8013E7FC();
        for (s8 y = lbl_803EC898.h - 1; y >= 0; y--) {
            for (s8 x = lbl_803EC898.w - 1; x >= 0; x--) {
                if (TILE(sight) == 0) {
                    fog = 1;
                } else if (TILE(taken)) {
                    if (TILE(cost) >= 0) fn_8013EA08(x, y, lbl_803863A8[3], p->size);
                } else if (TILE(cost) >= 0) {
                    fn_8013EA08(x, y, lbl_803863A8[1], p->size);
                } else if (TILE(attack)) {
                    fn_8013EA08(x, y, lbl_803863A8[2], p->size);
                }
            }
        }
        if (fog) {
            fn_80021BA4(1, 4, 5, 0);
            for (s8 y = lbl_803EC898.h - 1; y >= 0; y--) {
                for (s8 x = lbl_803EC898.w - 1; x >= 0; x--) {
                    if (TILE(sight) == 0) {
                        if (TILE(taken)) {
                            if (TILE(cost) >= 0) fn_8013EA08(x, y, lbl_803863A8[3], p->size);
                        } else if (TILE(cost) >= 0) {
                            fn_8013EA08(x, y, lbl_803863A8[1], p->size);
                        } else if (TILE(attack)) {
                            fn_8013EA08(x, y, lbl_803863A8[2], p->size);
                        }
                    }
                }
            }
        }
        fn_80011838(-1);
    }
}

void fn_8013F138(void) {}

void fn_8013F13C(RangeProc* p) {
    p->t++;
    if (p->t <= 8) p->size = fn_8017F68C(0.0f, 1.0f, p->t, 8.0f, 6);
    fn_80010788(3, 0x91, fn_8013EED0, p);
}

/* Script words: 0x2003 name, 0x1007 end if already running, 0x2004 end callback, 0x1001 label, 0x100A sleep until the
 * next frame, 0x200F call, 0x100C go to the label, 0 end. */
#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_803863E8[11] = {
    (void*)0x2003, (void*)"E_MoveLimitView",
    (void*)0x1007,
    (void*)0x2004, (void*)fn_8013F138,
    (void*)0x1001,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8013F13C,
    (void*)0x100C,
    0
};
#pragma pop
#endif

/* Shows the range. */
void fn_8013F1C4(void) {
    RangeProc* p = (RangeProc*)fn_80081050(lbl_803863E8, 4);
    p->t = 0;
    lbl_804CB700 |= 0x400;
}

/* Hides the range. */
void fn_8013F204(void) {
    fn_800846BC(lbl_803863E8);
    lbl_804CB700 &= ~0x400;
}

/* Sets up the drawing of the outlined range. */
void fn_8013F238(void) {
    u8 m[0x30];
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 0, 0, 0, 0, 2);
    {
        Color c = {0xFF, 0x60, 0, 0xFF};
        fn_80021958(4, c);
    }
    {
        Color c = {0xFF, 0xFF, 0xFF, 0xFF};
        fn_800218A8(4, c);
    }
    fn_80021BF4(1);
    fn_80021EF8(0, 0);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021C34(1);
    fn_80021F7C(0, 1, 4, 0x3C);
    fn_803128AC(m, 0.0f, 0.0f, -0.0125f);
    fn_80312378(fn_8000FB88(), m, m);
    fn_80307E48(m, 0);
    fn_80021784(0);
    fn_80021BA4(1, 4, 5, 0);
    fn_80022158(0, 0, 3);
    fn_80306FD8(3, 0, 1, 2, 0);
}

#define FIFO (*(volatile f32*)0xCC008000)

static inline void DrawAll(Map* m, u8* tex) {
    s8 x;
    s8 y;
    f32 fy1;
    u16* p;
    f32 fx1;
    f32 fy;
    f32 fx;
    for (y = m->h - 1; y >= 0; y--) {
        x = lbl_803EC898.w - 1;
        p = (u16*)(x * 2 + ((u8*)m + y * 0x80));
        for (; x >= 0; p--, x--) {
            u16 v = *(u16*)((u8*)p + 0x1318E);
            if (!(v & 0x2000)) continue;
            fn_80022254(tex + (v << 1 & 0x1E0), 0);
            fx = x;
            fy = y;
            fx1 = 1.0f + fx;
            fy1 = 1.0f + fy;
            if (fn_801147E4(&lbl_803EC898, x, y)) {
                fn_80304314(0x98, 0, 4);
                f32 z = fn_801146A8(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 1);
                FIFO = fx1; FIFO = fy; FIFO = z; FIFO = 1.0f; FIFO = 0.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 2);
                FIFO = fx; FIFO = fy1; FIFO = z; FIFO = 0.0f; FIFO = 1.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 3);
                FIFO = fx1; FIFO = fy1; FIFO = z; FIFO = 1.0f; FIFO = 1.0f;
            } else {
                f32 cy;
                f32 cx = 0.5f * (fx + fx1);
                cy = 0.5f * (fy + fy1);
                f32 cz = fn_80114728(&lbl_803EC898, x, y);
                fn_80304314(0xA0, 0, 6);
                FIFO = cx; FIFO = cy; FIFO = cz; FIFO = 0.5f; FIFO = 0.5f;
                f32 z = fn_801146A8(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 1);
                FIFO = fx1; FIFO = fy; FIFO = z; FIFO = 1.0f; FIFO = 0.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 3);
                FIFO = fx1; FIFO = fy1; FIFO = z; FIFO = 1.0f; FIFO = 1.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 2);
                FIFO = fx; FIFO = fy1; FIFO = z; FIFO = 0.0f; FIFO = 1.0f;
                z = fn_801146A8(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
            }
        }
    }
}

/* Draws the outlined range. */
void fn_8013F3D8(void) {
    if (fn_80068D74() == 0) return;
    if (lbl_804CB700 & 0x1000) return;
    u8 tex[0x200];
    u8* t;
    void* src;
    int i;
    fn_8013F238();
    {
        src = lbl_804CB580;
        t = tex;
        for (i = 0; i < 16; i++, t += 0x20) fn_80006A64(src, t, i + 1);
    }
    DrawAll(&lbl_803EC898, tex);
    fn_80022158(0, 0, 0);
    fn_80306FD8(3, 0, 1, 2, 3);
    fn_80011838(-1);
}

/* Queues it; called every frame by the script of the map. */
void fn_8013F808(void) { fn_80010788(3, 0x91, fn_8013F3D8, 0); }

} /* extern "C" */
