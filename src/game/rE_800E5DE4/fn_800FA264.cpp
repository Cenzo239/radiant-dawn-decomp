/*
 * fn_800FA264: exact. Draw callback registered by fn_800F98CC: draws the shadow blob of every visible unit
 * with flag 0x200 (fn_800F98E4), one or two per unit between pairs of model joints. The strength comes from
 * light set 1: brightness of its directional light, scaled down as the ambient colour gets brighter.
 *
 * Shape note: it matches only when an earlier function of the file has used a parameter or a call result; in
 * a file of its own MWCC schedules the `li r4,1` of the fn_80010DA4 call one slot late, which moves r4/r6/r7
 * (5 words). In the original unit (0x800F22E8..) many such functions come before it. fn_800F3F30 is one of
 * them, an exact setter whose home is fn_800F3360.c, and stands in for the rest here.
 */
#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/u_800F201C.h"
#pragma auto_inline off

extern "C" {
extern u8* lbl_804CB810;
extern void fn_80006A64(void*, void*, int);
extern void fn_80022254(void*, int);
extern void fn_80021B68(int);
extern void fn_803031CC(void);                    /* GXClearVtxDesc */
extern void fn_80302B80(int, int);                /* GXSetVtxDesc */
extern void fn_80303200(int, int, int, int, int); /* GXSetVtxAttrFmt */
extern void fn_80021B2C(int);
extern void fn_80021A08(int, int, int, int, int, int, int);
extern void fn_80021BF4(int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021C34(int);
extern void fn_803128AC(f32*, f32, f32, f32);     /* PSMTXTrans */
extern f32* fn_8000FB88(void);
extern void fn_80312378(f32*, f32*, f32*);        /* PSMTXConcat */
extern void fn_80307E48(f32*, int);               /* GXLoadPosMtxImm */
extern void fn_80021784(int);
extern void fn_80021860(int, int, int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021808(int, int, int, int, int);
extern void fn_80021EF8(int, int);
extern u8* fn_80010BB0(int);                      /* light set by index */
extern u8* fn_80010DA4(u8*, int);                 /* first light of a type in the set */
extern void fn_8010E41C(u8*, int);
extern void fn_800F98E4(MapUnit*, int, int, int);
extern void fn_80011838(int);

void fn_800F3F30(MapUnit* m, s8 v) {
    m->unkD8 = v;
}

static inline MapUnit* UnitAt(u8 id) {
    return id ? (MapUnit*)(lbl_804CB810 + (id - 1) * 0x3F0) : 0;
}

static inline int Vis(MapUnit* m) {
    if (m->flags2 & 0x40100009CULL) return 0;
    if ((m->flags2 & 0x240) == 0x40) return 0;
    if ((m->flags & 0x22U) != 2) return 0;
    return m->unk33 != 0;
}

void fn_800FA264(void) {
    u8 seen[0x10];
    u8 tex[0x20];
    f32 b[3][4];
    f32 a[3][4];
    fn_80006A64(lbl_804CB730, tex, 0);
    fn_80022254(tex, 0);
    fn_80021B68(2);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xB, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xB, 1, 5, 0);
    fn_80021B2C(1);
    fn_80021A08(4, 0, 1, 1, 0, 0, 2);
    fn_80021BF4(1);
    fn_80021CB4(0, 0, 0, 4);
    fn_80021C34(1);
    fn_803128AC(&a[0][0], 0.0f, 0.0f, -0.015f);
    fn_80312378(fn_8000FB88(), &a[0][0], &b[0][0]);
    fn_80307E48(&b[0][0], 0);
    fn_80021784(0);
    fn_80021860(1, 3, 0);
    fn_80021BA4(1, 4, 5, 7);
    fn_80021808(7, 0, 1, 7, 0);
    fn_80021EF8(0, 0);
    u8* c = fn_80010BB0(1);
    int base = (c[2] + c[3] + c[4]) / 3;
    int v = base;
    u8* e = fn_80010DA4(c, 1);
    if (e) v = (e[4] + e[5] + e[6]) / 3;
    v = v * (255 - base) / 255;
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    fn_8010E41C(seen, 3);
    for (int i = 1; i <= 254; i++) {
        MapUnit* m = UnitAt(i);
        if (m->tbl && seen[m->unkF4->unk8] && Vis(m) && (m->flags & 0x200)) {
            fn_800F98E4(m, m->joints[10], m->joints[11], v);
            if (m->joints[12] >= 0 && m->joints[13] >= 0) fn_800F98E4(m, m->joints[12], m->joints[13], v);
        }
    }
    fn_80011838(-1);
}
}
