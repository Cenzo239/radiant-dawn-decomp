#ifndef RA_U_80006CF8_H
#define RA_U_80006CF8_H

/* The code strings of GActor.c (0x80006CF8-0x80009CD0), which the compiler pools into one read-only object
 * (lbl_80360AAC, 0x5C bytes). The functions write them as literals, so that the pool belongs to the source like in the
 * original. The messages of the asserts are Shift-JIS. */
#pragma pool_strings on
#pragma readonly_strings on

/* "received NULL as an argument" */
#define STR_ARG_NULL "\x88\xF8\x90\x94\x82\xC9NULL\x82\xF0\x8E\xF3\x82\xAF\x8E\xE6\x82\xE8\x82\xDC\x82\xB5\x82\xBD"
/* "could not allocate the memory" */
#define STR_NO_MEMORY \
    "\x83\x81\x83\x82\x83\x8A\x82\xAA\x8A\x6D\x95\xDB\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD"
/* "NULL was passed" */
#define STR_GIVEN_NULL "NULL\x82\xF0\x93\x6E\x82\xB3\x82\xEA\x82\xDC\x82\xB5\x82\xBD"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void GActorStrPool(const char** p)
{
    p[0] = "GActor.c";     /* 0x00 */
    p[1] = STR_ARG_NULL;   /* 0x09 */
    p[2] = "";             /* 0x24: name of every allocation */
    p[3] = STR_NO_MEMORY;  /* 0x25 */
    p[4] = STR_GIVEN_NULL; /* 0x42 */
}
#endif

#endif
