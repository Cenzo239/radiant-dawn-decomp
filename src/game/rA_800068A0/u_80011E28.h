#ifndef RA_U_80011E28_H
#define RA_U_80011E28_H

/* The code strings of GMaterial.c (0x80011E28-0x800149F4), which the compiler pools into one read-only object
 * (lbl_80360D24, 0xBC bytes). The functions write them as literals, so that the pool belongs to the source like in the
 * original. fn_80011E28.cpp has them all but the last, in this order; it does not include this header because it feeds
 * other link units too. */
#include "game/rA_800068A0/gmtab.h"
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void GMaterialStrPool(const char** p)
{
    p[0] = "GMaterial.c";     /* 0x00 */
    p[1] = STR_TEV_OVER;      /* 0x0C */
    p[2] = STR_TEXMAP_OVER;   /* 0x28 */
    p[3] = STR_TEXCOORD_OVER; /* 0x40 */
    p[4] = STR_TEXMTX_OVER;   /* 0x5A */
    p[5] = STR_IND_OVER;      /* 0x73 */
    p[6] = STR_TEVREG_OVER;   /* 0x88 */
    p[7] = STR_KCOLOR_OVER;   /* 0xA0 */
    p[8] = "";                /* 0xBB: name of an allocation */
}
#endif

#endif
