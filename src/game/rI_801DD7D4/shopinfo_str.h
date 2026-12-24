#ifndef RI_SHOPINFO_STR_H
#define RI_SHOPINFO_STR_H
/* The strings of the information boxes of the shop screens (0x802007A8..0x802020AC): message names (MESS_, MMM_), formats
   and a sound (SFX_). The compiler pools them into one read-only object, lbl_8036F328 (0xA6 bytes), so every file of the
   unit that uses one includes this header. Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

/* three dashes in Shift-JIS, in place of a number or a name */
#define SHOPINFO_NONE "\x81\x7C\x81\x7C\x81\x7C"

#if !TARGET_PC
/* Scaffolding, not game code (nothing calls it, the linker drops it): the strings in their original order, so that each
   one has its original offset in every file that includes this header. */
#pragma push
#pragma force_active off
static void ShopInfoStrPool(const char** p) {
    p[0] = "MESS_SHOPINFO_NUM";           /* 0x00 */
    p[1] = "MESS_SHOPINFO_HAVE";          /* 0x12 */
    p[2] = SHOPINFO_NONE;                 /* 0x25 */
    p[3] = "MESS_SHOPINFO_GOLD";          /* 0x2C */
    p[4] = "MESS_SHOPINFO_MONEY";         /* 0x3F */
    p[5] = "MESS_SHOPINFO_COST";          /* 0x53 */
    p[6] = "%2d/";                        /* 0x66 */
    p[7] = "%2d";                         /* 0x6B */
    p[8] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* 0x6F */
    p[9] = "MESS_OUTFIT_OWNER";           /* 0x8B */
    p[10] = "MMM_YUSO";                   /* 0x9D */
}
#pragma pop
#endif

#endif
