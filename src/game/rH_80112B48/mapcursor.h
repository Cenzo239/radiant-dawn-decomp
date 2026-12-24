#ifndef RH_MAPCURSOR_H
#define RH_MAPCURSOR_H
/* The map cursor of 0x80131AEC..0x80133EB4 (names guessed): the pointer that floats over the chosen tile
   ("zmap/cur_t") and the four corner pieces that lie on the ground around it (copies of "zmap/cur_b").
   Everything here belongs to one original file; the objects keep their symbols.txt names.

   The methods have their bodies in the class because the original has: the strings of a class's inline methods are
   separate, writable objects, one per use (in the order of the methods, the last string of each first), while those of
   plain functions would be one read-only pool. */
#include "game/rH_80112B48/types.h"
#pragma pool_strings on
#pragma readonly_strings on

typedef f32 Mtx[3][4];
struct Quat { f32 x, y, z, w; };

/* a model on the map, with the files it was loaded from */
struct CurModel {
    u32 flags;                  /* 0x00 */
    u8 pad4[0x10 - 4];
    Mtx mtx;                    /* 0x10 */
    void* p40;                  /* 0x40: .g */
    void* p44;                  /* 0x44: .ga */
    void* p48;                  /* 0x48: .gs */
    void* p4C;                  /* 0x4C: .tpl, when there is one */
    u8 pad50[0x9c - 0x50];
};

extern "C" {
extern void fn_80006E94(CurModel*);             /* clear */
extern void fn_80006EE0(CurModel*);             /* free */
extern void fn_80006F20(CurModel*);
extern void fn_80008F10(CurModel*, int, int, int);
extern void fn_80008F20(CurModel*, int);
extern void fn_80008F4C(CurModel*, CurModel*);  /* use the files of another model */
extern void fn_80008F54(CurModel*, int);
extern void* fn_8000BD3C(const char*);          /* load a .ga, .g, .gs, .tpl */
extern void* fn_8000EB68(const char*);
extern void* fn_80017F10(const char*);
extern void* fn_8001D3B4(const char*);
extern int fn_8023F9F4(const char*);            /* 0x40000: no such file */
extern void fn_80253EE4(const char*, f32);      /* play a sound */
}

struct MapCursor {
    f32 f0, f4;                 /* 0x000: cleared when the stick is let go */
    CurModel a;                 /* 0x008: cur_b, only the source of c and d */
    CurModel b;                 /* 0x0A4: cur_t, the pointer */
    CurModel c[4];              /* 0x140: the corner pieces */
    CurModel d[4];              /* 0x3B0: the same again, tinted */
    u8 pad620[0x658 - 0x620];
    f32 f658, f65C;             /* 0x658: tile the corners stand on */
    f32 f660[4];                /* 0x660: height of each corner */
    Quat q[4];                  /* 0x670: slope of each corner */
    int i6B0;                   /* 0x6B0: frame of the last update */
    u8 b6B4;                    /* 0x6B4: moved with the d-pad, not with the stick */
    u8 pad6B5[0x6d4 - 0x6b5];
    u8 b6D4;                    /* 0x6D4: placed since it last moved */
    u8 b6D5;                    /* 0x6D5: loaded */

    void load() {
        int i;
        fn_80006E94(&b);
        b.p40 = fn_8000EB68("zmap/cur_t.g");
        b.p48 = fn_80017F10("zmap/cur_t.gs");
        b.p44 = fn_8000BD3C("zmap/cur_t.ga");
        if (fn_8023F9F4("zmap/cur_t.tpl") != 0x40000) {
            b.p4C = fn_8001D3B4("zmap/cur_t.tpl");
        }
        fn_80008F54(&b, 0x99);
        fn_80006F20(&b);
        fn_80006E94(&a);
        a.p40 = fn_8000EB68("zmap/cur_b.g");
        a.p48 = fn_80017F10("zmap/cur_b.gs");
        a.p44 = fn_8000BD3C("zmap/cur_b.ga");
        if (fn_8023F9F4("zmap/cur_b.tpl") != 0x40000) {
            a.p4C = fn_8001D3B4("zmap/cur_b.tpl");
        }
        fn_80008F54(&a, 0x99);
        fn_80006F20(&a);
        for (i = 0; i < 4; i++) {
            fn_80006E94(&c[i]);
            fn_80008F54(&c[i], 0x99);
            fn_80008F4C(&c[i], &a);
            c[i].flags |= 0x10000;
            fn_80006E94(&d[i]);
            fn_80008F54(&d[i], 0x99);
            fn_80008F4C(&d[i], &a);
            fn_80008F20(&d[i], 0xf0);
            fn_80008F10(&d[i], 0x80, 0x20, 0x80);
            d[i].flags |= 0x80010000;
        }
        f65C = 0.0f;
        f658 = 0.0f;
        for (i = 0; i < 4; i++) {
            f660[i] = 0.0f;
            q[i].x = 0.0f;
            q[i].y = 0.0f;
            q[i].z = 0.0f;
            q[i].w = 1.0f;
        }
        i6B0 = -2;
        b6D4 = 0;
        b6D5 = 1;
    }

    void unload() {
        int i;
        for (i = 0; i < 4; i++) {
            fn_80006EE0(&d[i]);
            fn_80006EE0(&c[i]);
        }
        fn_80006EE0(&a);
        fn_80006EE0(&b);
        b6D5 = 0;
    }

    void playMove() { fn_80253EE4("SFX_SYS_CURSOR_MAP_MOVE1", 0.0f); }
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const s8 lbl_80369430[16][2];
extern f32 lbl_80385F58[4];
extern f32 lbl_80385F68[4];
extern int lbl_804CB828;
extern MapCursor lbl_80413510;
#else
/* step in tiles for the d-pad bits: 1 left, 2 right, 4 down, 8 up */
const s8 lbl_80369430[16][2] = {
    {0, 0}, {-1, 0}, {1, 0}, {0, 0},
    {0, 1}, {-1, 1}, {1, 1}, {0, 0},
    {0, -1}, {-1, -1}, {1, -1}, {0, 0},
};

/* the corners of a tile, just inside its edges */
f32 lbl_80385F58[4] = {0.01f, 0.99f, 0.99f, 0.01f}; /* x */
f32 lbl_80385F68[4] = {0.01f, 0.01f, 0.99f, 0.99f}; /* y */

int lbl_804CB828;               /* frames the d-pad was held in fast movement */
MapCursor lbl_80413510;
#endif
}

#endif
