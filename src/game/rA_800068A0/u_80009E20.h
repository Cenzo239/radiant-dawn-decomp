#ifndef RA_U_80009E20_H
#define RA_U_80009E20_H

/* The code strings of GAnim.c (0x80009E20-0x8000E510), which the compiler pools into one read-only object
 * (lbl_80360B08, 0x98 bytes): the name of the source and the messages of its asserts, partly Shift-JIS. The functions
 * write them as literals, so that the pool belongs to the source like in the original. fn_80009E20 has the first two;
 * its file does not include this header because it feeds other link units too. */
#pragma pool_strings on
#pragma readonly_strings on

/* "...: more flags than fit" */
#define STR_COMB_OVER \
    "GAnimCombFlagData():\x93\x6F\x98\x5E\x83\x74\x83\x89\x83\x4F\x82\xAA\x83\x49\x81\x5B\x83\x6F\x81\x5B"
/* "animations with GANIM_FLAG_DIRECT are not supported" */
#define STR_NO_DIRECT "GANIM_FLAG_DIRECT\x83\x41\x83\x6A\x83\x81\x82\xC9\x82\xCD\x96\xA2\x91\xCE\x89\x9E"
/* "too many animations to blend" */
#define STR_BLEND_OVER "\x83\x75\x83\x8C\x83\x93\x83\x68\x90\x94\x83\x49\x81\x5B\x83\x6F\x81\x5B"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void GAnimStrPool(const char** p)
{
    p[0] = "GAnim.c";      /* 0x00 */
    p[1] = "GAnimGetFlagListByAll():\x93\x6F\x98\x5E\x83\x74\x83\x89\x83\x4F\x82\xAA\x83\x49\x81\x5B\x83\x6F\x81\x5B"; /* 0x08 */
    p[2] = STR_COMB_OVER;  /* 0x35 */
    p[3] = STR_NO_DIRECT;  /* 0x5E */
    p[4] = STR_BLEND_OVER; /* 0x80 */
}
#endif

#endif
