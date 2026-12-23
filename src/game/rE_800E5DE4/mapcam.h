#ifndef RE_800E5DE4_MAPCAM_H
#define RE_800E5DE4_MAPCAM_H

#include "game/rE_800E5DE4/types.h"

/*
 * The texture camera of the map unit's ground quads (shadow, marker): looks down at (x, y) with a (w, h)
 * projection and, when ang != 0, turns the quad `ang` degrees around its centre (i == 0: the up vector too).
 *
 * One inline: fn_800F33A4 is its out-of-line copy and fn_800F98E4 and fn_800FA590 expand it. What matters:
 * - Pass()/PassXY(): a by-value parameter, so the temporaries of the target and the eye get their stack slots
 *   next to the inline's own locals (a helper with its own local puts them below).
 * - `up` as a constant compound literal: every expansion gets a constant of its own (lbl_80367AD0 for
 *   fn_800F33A4, four for fn_800F98E4, one for fn_800FA590).
 * - dir is the eye direction {0, 0, -1}, one object for the whole file (lbl_80367AA0). Not const: MWCC would
 *   keep its values across the calls between two expansions.
 *
 * In a namespace, because the C files of the unit declare the matrix functions with other types.
 */
namespace mapcam {

typedef f32 Mtx34[3][4];

extern "C" {
extern void fn_80312378(f32 (*)[4], f32 (*)[4], f32 (*)[4]);                          /* PSMTXConcat */
extern void fn_80312654(f32 (*)[4], int, f32);                                       /* PSMTXRotRad */
extern void fn_803128AC(f32 (*)[4], f32, f32, f32);                                  /* PSMTXTrans */
extern void fn_80312AC0(f32 (*)[4], const Vec*, const Vec*, const Vec*);             /* C_MTXLookAt */
extern void fn_80312D2C(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32);         /* C_MTXLightOrtho */
extern void fn_80312DB4(f32 (*)[4], const Vec*, Vec*);                               /* PSMTXMultVec */
}

static inline Vec Pass(Vec v) { return v; }
static inline Vec PassXY(Vec v, f32 x, f32 y) { v.x = x; v.y = y; return v; }

static inline void Cam(Vec& dir, int i, f32 (*out)[4], f32 x, f32 y, f32 w, f32 h, f32 ang)
{
    Mtx34 proj;
    Mtx34 look;
    Mtx34 rot;
    Mtx34 tmp;
    Vec tgt = Pass((Vec){x, y, 0.0f});
    Vec eye = PassXY(dir, x, y);
    Vec up = (Vec){0.0f, 1.0f, 0.0f};
    if (0.0f != ang) {
        (fn_80312654)(rot, 'Z', 0.017453292f * ang);
        if (i == 0) {
            (fn_80312DB4)(rot, &up, &up);
        }
        (fn_80312AC0)(look, &eye, &up, &tgt);
        (fn_80312D2C)(proj, -w, w, -h, h, 0.5f, 0.5f, 0.5f, 0.5f);
        (fn_80312378)(proj, look, out);
        (fn_803128AC)(tmp, -0.5f, -0.5f, 0.0f);
        (fn_80312378)(rot, tmp, rot);
        (fn_803128AC)(tmp, 0.5f, 0.5f, 0.0f);
        (fn_80312378)(tmp, rot, rot);
        (fn_80312378)(rot, out, out);
    } else {
        (fn_80312AC0)(look, &eye, &up, &tgt);
        (fn_80312D2C)(proj, -w, w, -h, h, 0.5f, 0.5f, 0.5f, 0.5f);
        (fn_80312378)(proj, look, out);
    }
}

} /* namespace mapcam */

#endif
