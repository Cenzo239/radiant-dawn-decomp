#ifndef RB_STATEFN_STR_H
#define RB_STATEFN_STR_H

/* The code strings of 0x8003CA20..0x80042ADC, which the compiler pools into one read-only object
 * (lbl_803615A8, 0x80 bytes). The functions write them as literals, so that the pool belongs to the
 * source like in the original. The strings of the functions that are inline in their classes are not
 * in the pool: see fn_8004288C.cpp. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so
 * that each one has its original offset in every file that includes this header. Static, so that the
 * generated unit keeps one copy only. */
static void RangeStrPool(const char** p)
{
    *p++ = "EID_ARROW4";             /* 0x00: arrow beside a value that changes */
    *p++ = "SFX_SYS_SELECT4";        /* 0x0B */
    *p++ = "IID_REST";               /* 0x1B, 0x24: the link dropped the functions that had these two, */
    *p++ = "IID_RELIVE";             /*             between fn_8003D484 and fn_8003DD6C */
    *p++ = "window/btl_mae/btl_mae"; /* 0x2F: textures of the battle preview */
    *p++ = ".cms";                   /* 0x46 */
    *p++ = "%3d";                    /* 0x4B */
    *p++ = " ??";                    /* 0x4F: the value of a unit whose status is hidden */
    *p++ = "\x81|\x81|";             /* 0x53: two full-width dashes, no counterattack */
    *p++ = "SFX_SYS_CANCEL1";        /* 0x58 */
    *p++ = "IID_ONAGER";             /* 0x68 */
    *p++ = "IID_FLUTTER";            /* 0x73 */
}
#endif

#endif
