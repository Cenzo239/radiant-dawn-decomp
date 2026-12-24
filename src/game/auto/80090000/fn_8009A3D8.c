#include "game/auto/m2c_prelude.h"

/* Length of a frame in milliseconds: a function of the original TU that is inlined everywhere (see
 * rD_8008E3B4/fn_80092D04.cpp). A plain literal gives fmuls f0, f0, f1: the operand order needs the call. */
static inline f32 MsPerFrame(void) { return 1000.0f / 60.0f; }

/* Frames to milliseconds. */
s32 fn_8009A3D8(s32 frames) {
    return (s32) ((f32) frames * MsPerFrame());
}
