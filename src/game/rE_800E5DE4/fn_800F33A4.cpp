/*
 * fn_800F33A4: exact. Texture matrix of a ground quad: the camera inline of mapcam.h, out of line.
 *
 * `up` is a constant the inline makes at each expansion, so lbl_80367AD0 is made here, between fn_800F2B04's
 * constants and fn_800F6AEC's; the eye direction lbl_80367AA0 comes earlier in the original file and is read
 * through its label.
 */
#include "game/rE_800E5DE4/types.h"
#include "game/rE_800E5DE4/mapro.h"
#include "game/rE_800E5DE4/mapcam.h"
#pragma auto_inline off
extern "C" {
void fn_800F33A4(int i, f32 (*out)[4], f32 x, f32 y, f32 w, f32 h, f32 ang)
{
    mapcam::Cam(lbl_80367AA0, i, out, x, y, w, h, ang);
}
}
