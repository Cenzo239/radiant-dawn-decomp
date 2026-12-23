/* Clouds of the map weather (process "E_MapCloud"): moves the cloud texture with the wind and rebuilds the matrix
   that projects it onto the map from straight above. 80144324, the main callback in the process table lbl_80386490.
   Proposed name: MapCloud_Main.

   MapCloud_UpdateMtx is a plain function, not `inline`: -inline auto expands it below, and its own copy, which
   nothing calls, would be dropped by the linker. This is inferred from the templates of its literals at
   lbl_80369A08. A literal with variables has one template for all copies of the code (target +0x00, eye +0x0C), a
   constant literal has one per copy (up: +0x18 in the function itself, +0x24 in the expansion). */
#include "game/rL_80133EB4/types.h"

typedef f32 Mtx[3][4];

struct MapCloud {
    u8 pad0[0x30];
    f32 x, y;  /* 0x30: texture offset */
    void* tpl; /* 0x38: weather textures */
    Mtx mtx;   /* 0x3C: texture matrix, used by the TEV setup in fn_801444B8 */
};

struct MapWeather {
    u8 pad0[0x30];
    u8 active; /* 0x30 */
    u8 pad31[0x3C - 0x31];
    f32 speed; /* 0x3C */
    u8 pad40[0x48 - 0x40];
    Vec wind;  /* 0x48 */
};

extern "C" {
extern u8 lbl_80386540[];                        /* process table of "E_MapWeather" */
extern MapWeather* fn_80083B84(void* table);     /* finds a running process */
extern int fn_80068D74(void);                    /* 1 while the battle map is shown */
extern void fn_80312378(Mtx a, Mtx b, Mtx ab);   /* PSMTXConcat */
extern void fn_80312AC0(Mtx m, Vec* eye, Vec* up, Vec* target); /* C_MTXLookAt */
extern void fn_80312D2C(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT); /* C_MTXLightOrtho */

#if !TARGET_PC
/* .sdata2 order: the pool of this translation unit starts with 0.0f, pi / 180, the unsigned conversion constant, 0.1f
   and 0.05f (lbl_804CE038-lbl_804CE04C), ahead of the 32.0f and 0.5f of the function below, although their first loads
   come later (fn_801445E8, fn_80145980, fn_80146554, fn_80145078, fn_8014531C). Functions that the link dropped must
   have made them; the last two are what the start of the cloud process needs, which fn_80146BAC has inlined. These dead
   helpers (force_active off, dead-stripped; declared, so the TU generator keeps them) make them here. They are two
   because MWCC makes a conversion constant only after all literals of the same function. */
void fe10_sdata2_order_80144324(void);
void fe10_sdata2_order_80144324_1(void);
#pragma push
#pragma force_active off
void fe10_sdata2_order_80144324(void) {
    volatile float f;
    volatile double d;
    volatile unsigned int u = 0;
    f = 0.0f;
    f = 0.017453292f;
    d = u;
}
void fe10_sdata2_order_80144324_1(void) {
    volatile float f;
    f = 0.1f;
    f = 0.05f;
}
#pragma pop
#endif

static void MapCloud_UpdateMtx(MapCloud* cloud) {
    Mtx view;
    Mtx light;
    f32 half = 32.0f;
    Vec target = (Vec){half + cloud->x, half + cloud->y, -10.0f};
    Vec eye = (Vec){half + cloud->x, half + cloud->y, 10.0f};
    Vec up = (Vec){0.0f, -1.0f, 0.0f};
    fn_80312AC0(view, &eye, &up, &target);
    fn_80312D2C(light, -half, half, -half, half, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_80312378(light, view, cloud->mtx);
}

void fn_80144324(MapCloud* cloud) {
    MapWeather* weather = fn_80083B84(lbl_80386540);
    if (!weather->active) return;
    if (!fn_80068D74()) return;
    cloud->x += weather->wind.x * weather->speed;
    cloud->y += weather->wind.y * weather->speed;
    MapCloud_UpdateMtx(cloud);
}
}
