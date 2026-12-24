/* Snow (unit 8014D370-8014EE28): what the per-function files of the unit share. The variables are the whole
 * .sbss of the original file (0x804CB888..0x804CB8A2), defined here once so that the merged unit has one copy
 * of each; nothing outside the unit uses them. MWCC lays them out in the order of the definitions, which puts
 * InitFlake's static between the texture and the parameters of the snow. */
#ifndef U_8014D370_H
#define U_8014D370_H

#include "game/rM_8014C9F8/types.h"

struct Flake {
    s16 life;   /* 0x00 */
    s8 size;    /* 0x02 */
    u8 alpha;   /* 0x03 */
    int x;      /* 0x04 */
    int y;      /* 0x08 */
    int vx;     /* 0x0C */
    int vy;     /* 0x10 */
    u8* tint;   /* 0x14 */
};

struct FlakeProc : Proc {
    Flake f[3]; /* 0x30 */
};

struct Snow : Proc {
    f32 rate;   /* 0x30 */
    f32 acc;    /* 0x34 */
    u8* tint;   /* 0x38 */
};

extern "C" {

extern u32 fn_80089ED0(void);

extern u8* lbl_804CB888; /* texture of the flakes, of the emitter's particles and of the fog */
extern int lbl_804CB890; /* horizontal speed */
extern int lbl_804CB894; /* vertical speed */
extern int lbl_804CB898; /* spread of the horizontal speed */
extern int lbl_804CB89C; /* spread of the vertical speed */
extern u8 lbl_804CB8A0;  /* alpha of the slowest flake */
extern u8 lbl_804CB8A1;  /* alpha of the fastest flake */

#if !TARGET_PC /* the port takes the data objects from the dtk split */
u8* lbl_804CB888;
#endif

}

/* Life, tint, speed, size and alpha of flake i. The vertical speed is drawn once per process: it is a
 * function-local static, which the stores through p cannot alias. */
static inline void InitFlake(FlakeProc* p, int i, u8* tint) {
    static int lbl_804CB88C;

    p->f[i].life = fn_80089ED0() % 300 + 300;
    p->f[i].tint = tint;
    if (i == 0) {
        int w = lbl_804CB89C;
        lbl_804CB88C = lbl_804CB894 - w + fn_80089ED0() % (w * 2);
        if (lbl_804CB88C <= 0) {
            lbl_804CB88C = -lbl_804CB88C;
            if (lbl_804CB88C == 0) {
                lbl_804CB88C = 0x4000;
            }
        }
    }
    int w = lbl_804CB898;
    p->f[i].vx = lbl_804CB890 - w + fn_80089ED0() % (w * 2);
    p->f[i].vy = lbl_804CB88C;
    int lo = lbl_804CB894 - lbl_804CB89C;
    int range = lbl_804CB894 + lbl_804CB89C - lo;
    int d = p->f[i].vy - lo;
    p->f[i].size = (u8)(d * 7 / range) + 2;
    p->f[i].alpha = lbl_804CB8A0 + d * (lbl_804CB8A1 - lbl_804CB8A0) / range;
}

#if !TARGET_PC
extern "C" {
int lbl_804CB890;
int lbl_804CB894;
int lbl_804CB898;
int lbl_804CB89C;
u8 lbl_804CB8A0;
u8 lbl_804CB8A1;
}

/* The string pool of the original file (.rodata lbl_80369C30). The second string belongs to a function that the link
 * dropped. This is scaffolding, not game code: it only puts the strings in their original order. Nothing calls it, so
 * the linker drops it too. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
void SnowStringPool(const char** p) {
    p[0] = "zmap/common.tpl";   /* 0x00 */
    p[1] = "gmap/tpl/gmap.tpl"; /* 0x10 */
}
#pragma pop
#endif

#endif
