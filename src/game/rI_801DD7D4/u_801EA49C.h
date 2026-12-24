#ifndef RI_U_801EA49C_H
#define RI_U_801EA49C_H
/* The strings of 0x801EA49C..0x801EBA3C (the three panels with the values of a unit: summary, strengths, weapon levels), which
   the compiler pools into one read-only object, lbl_8036EF28 (0x75 bytes). The functions write them as literals, so that the
   pool belongs to the source like in the original. Only the files of this unit include it; fn_801EA538 (fn_801E9270.cpp,
   which also feeds other units) has the first string. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has its
   original offset in every file that includes this header. */
#pragma push
#pragma force_active off
extern "C" void fe10_pool_order_801EA49C(const char** p) {
    *p++ = "\x91\xD2\x8B\x40"; /* 0x00: Shift-JIS "waiting", the motion of the model in the summary (fn_801EA538) */
    *p++ = "%2d";              /* 0x05: level, experience, strength (fn_801EA5E4, fn_801EACE8) */
    *p++ = "\x81|\x81|";       /* 0x09: two full-width dashes, no experience */
    *p++ = "%3d /";            /* 0x0E: hit points */
    *p++ = "%3d";              /* 0x14 */
    *p++ = "00";               /* 0x18: width of a value (fn_801EACE8) */
    *p++ = ">>";               /* 0x1B: from the value to the changed one */
    *p++ = "MP_STR";           /* 0x1E: message ids of the seven strengths (fn_801EAF64) */
    *p++ = "MP_MPOW";
    *p++ = "MP_TECH";
    *p++ = "MP_QUICK";
    *p++ = "MP_LUCK";
    *p++ = "MP_DEF";
    *p++ = "MP_MDEF";
    *p++ = "MD_WLV_E";         /* 0x55: and of the weapon levels, build, weight and movement (fn_801EB490) */
    *p++ = "MP_BUILD";
    *p++ = "MP_WGT";
    *p++ = "MP_IDO";
}
#pragma pop
#endif

#endif
