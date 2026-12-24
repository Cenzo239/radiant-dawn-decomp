#ifndef RL_U_80134140_H
#define RL_U_80134140_H
/* The constant vectors of the map display code, .rodata 0x80369450-0x803694C8 in DOL order.
 * fn_80134F90 and fn_80137BC8 reach them all from the start of the block, so it is defined once,
 * here, for both files. */
#include "game/rL_80133EB4/types.h"

/* Empty bounds: the minimum starts at the top, the maximum at the bottom.
 * They have names because fn_80133EB4 and fn_8013826C read them from other files; the port takes
 * the two objects from the dtk split. */
#if !TARGET_PC
extern "C" {
extern Vec lbl_80369450;
extern Vec lbl_8036945C;
__declspec(section ".rodata") Vec lbl_80369450 = {10000.0f, 10000.0f, 10000.0f};
__declspec(section ".rodata") Vec lbl_8036945C = {-10000.0f, -10000.0f, -10000.0f};
}
#endif

/* fn_80134F90: the middle of the screen and the whole screen (minimum, maximum). */
static const Vec sMidMin = {-0.25f, -0.25f, 0.0f};
static const Vec sMidMax = {0.25f, 0.25f, 0.0f};
static const Vec sScreenMin = {-1.0f, -1.0f, 0.0f};
static const Vec sScreenMax = {1.0f, 1.0f, 0.0f};

/* fn_80137BC8: the tile edges that leave two opposite corners (z is filled in there). */
static const Vec sEdgeRight = {1.0f, 0.0f, 0.0f};
static const Vec sEdgeUp = {0.0f, 1.0f, 0.0f};
static const Vec sEdgeLeft = {-1.0f, 0.0f, 0.0f};
static const Vec sEdgeDown = {0.0f, -1.0f, 0.0f};

#endif
