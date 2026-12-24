#ifndef RA_U_8001528C_H
#define RA_U_8001528C_H

/* The code strings of GParticle.c (0x8001528C-0x80017F10), which the compiler pools into one read-only object
 * (lbl_80360DF8, 0x38 bytes). The functions write them as literals, so that the pool belongs to the source like in the
 * original. fn_8001528C has the first one; its file does not include this header because it feeds another link unit
 * too. */
#pragma pool_strings on
#pragma readonly_strings on

/* "the index of the particle animation is wrong" */
#define STR_BAD_INDEX                                                                                              \
    "\x83\x70\x81\x5B\x83\x65\x83\x42\x83\x4E\x83\x8B\x83\x41\x83\x6A\x83\x81\x83\x43\x83\x93\x83\x66\x83\x62\x83" \
    "\x4E\x83\x58\x82\xAA\x88\xD9\x8F\xED\x82\xC5\x82\xB7"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void GParticleStrPool(const char** p)
{
    p[0] = "";            /* 0x00: name of the allocations */
    p[1] = "GParticle.c"; /* 0x01 */
    p[2] = STR_BAD_INDEX; /* 0x0D */
}
#endif

#endif
