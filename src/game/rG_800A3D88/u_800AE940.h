#ifndef RG_U_800AE940_H
#define RG_U_800AE940_H

/* The code strings of the sky of the battle scene (one original file, 0x800AE940-0x800AF120), which the compiler pools
 * into one read-only object (lbl_803656F8, 0x58 bytes). The functions write them as literals, so that the pool belongs to
 * the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on

/* Setting that holds for all skies (Shift-JIS; fn_800A84A4 searches the battle data file for it). */
#define STR_SKY_SCALE "\x8B\xF3\x83\x58\x83\x50\x81\x5B\x83\x8B" /* "sky scale" */

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. Static, so that the generated unit keeps one copy. */
static void BattleSkyStrPool(const char** p)
{
    *p++ = "sky/%s/%s";            /* 0x00: the files of a sky, named after it */
    *p++ = ".cmp";                 /* 0x0A: the archive */
    *p++ = ".gs";                  /* 0x0F */
    *p++ = ".g";                   /* 0x13 */
    *p++ = ".tpl";                 /* 0x16 */
    *p++ = ".ga";                  /* 0x1B: the animation, not every sky has one */
    *p++ = "lens01";               /* 0x1F: node of the model; a sky that has it gets a lens flare */
    *p++ = STR_SKY_SCALE;          /* 0x26 */
    *p++ = "sun";                  /* 0x31: node of the model that faces the camera */
    *p++ = "sky/%s/%s.cmp";        /* 0x35 */
    *p++ = "window/lensflare.tpl"; /* 0x43: of a function that the link dropped, after fn_800AEE68 */
}
#endif

#endif
