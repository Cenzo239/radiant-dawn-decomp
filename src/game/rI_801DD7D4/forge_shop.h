#ifndef RI_FORGE_SHOP_H
#define RI_FORGE_SHOP_H
/* Strings of the forge shop scene (0x8022DFE0..0x80234954). Only the files of that link unit include this header.
   Standalone (plain C types), so the unit's C files can include it too. */

/* The literals of the scene's code are one pool in .rodata (lbl_80372600). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the pool in its original order, so that each string has
   its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void ForgeStrPool(const char** p) {
    p[0] = "";
    p[1] = "MJID_FSHOP";              /* 0x01 */
    p[2] = "RID_BASE_SHOP_TALK_CHIP"; /* 0x0C */
    p[3] = "SFX_SYS_MISS1";           /* 0x24 */
    p[4] = "SFX_SYS_SELECT1";         /* 0x32 */
    p[5] = "SFX_SYS_CANCEL1";         /* 0x42 */
    p[6] = "SFX_SYS_MSG_OK1";         /* 0x52 */
    p[7] = "IID_COIN";                /* 0x62 */
    p[8] = "#P%03x#C%02x%s#c";        /* 0x6B */
    p[9] = "%s#C%02x%s#c#P%03x";      /* 0x7C */
    p[10] = "SFX_SYS_CARD_TURN2";     /* 0x8F */
}
#endif

#ifdef __cplusplus
/* A literal inside an inline function is not pooled: it is a writable object of its own, and these objects end the
   unit's .data, the last one first (0x80390AE8..0x80390B55: fn_80232334, fn_802311CC, fn_80231130, fn_80231090 and
   the two below). */
extern "C" {
#if TARGET_PC
FE10_PROTO p32ret fn_8010B228(const char*);
#else
int fn_8010B228(const char*); /* item data by its id name */
#endif
}
inline int coinItem() { return fn_8010B228("IID_COIN"); }
inline int silverCardItem() { return fn_8010B228("IID_SILVERCARD"); }
#endif

#endif
