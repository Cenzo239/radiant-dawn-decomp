#ifndef RC2_U_8005259C_H
#define RC2_U_8005259C_H
/* The string pool of the original file 800527F8-80053E7C, the player phase on the battle map (lbl_80361B8C, 0xB4
 * bytes, names of sound effects). The functions write their strings as literals; include this header in every file
 * that has one of them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
extern "C" void StringPool_80052B64(const char** p) {
    p[0] = "SFX_SYS_NOMOVE_UNIT_SELECT1"; /* 0x00 */
    p[1] = "SFX_SYS_ENEMY_UNIT_SELECT1";  /* 0x1C */
    p[2] = "SFX_SYS_UNIT_SELECT1";        /* 0x37 */
    p[3] = "SFX_SYS_ENEMY_UNIT_CANCEL1";  /* 0x4C */
    p[4] = "SFX_SYS_MISS1";               /* 0x67 */
    p[5] = "SFX_SYS_SELECT1";             /* 0x75 */
    p[6] = "SFX_SYS_UNIT_CANCEL1";        /* 0x85 */
    p[7] = "SFX_SYS_WINDOW_OPEN1";        /* 0x9A */
}
#endif
#endif
