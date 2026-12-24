/* AI: searches on the map for tiles and units (0x8016D070..0x80172E6C, one original file): the data that its functions
 * share, defined in fn_8016D070.cpp. Names are guesses. */
#ifndef RQ_U_8016D070_H
#define RQ_U_8016D070_H
#include "game/rQ_80163178/u_8016CB18.h"

extern "C" {

/* The tiles up to three steps away, as pairs of x and y offsets; 0x7FFF ends the list */
extern const s16 lbl_8036B278[];

/* The vtables of the visitors, with what they look for */
extern VisitorVt lbl_803877A0[1]; /* fn_8017252C: an empty tile to put a map object on */
extern VisitorVt lbl_803877B0[1]; /* fn_80172494: a unit to talk to */
extern VisitorVt lbl_803877C0[1]; /* fn_8017244C: a unit to shove, BesideVisitor */
extern VisitorVt lbl_803877D0[1]; /* fn_80171494: a door or a chest */
extern VisitorVt lbl_803877E0[1]; /* fn_8016D5D4: a part of the map with an event of action 0x37 or 0x3B */
extern VisitorVt lbl_803877F0[1]; /* fn_80171A30: a map object of kind 4 */
extern VisitorVt lbl_80387800[1]; /* fn_8016D1DC, fn_8016D27C: a tile with an event of an action */

}

#endif
