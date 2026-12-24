#ifndef RI_SHOP_STR_H
#define RI_SHOP_STR_H
/* The strings of the weapon shop and item shop screens (0x80205778..0x802124D8): message names (MESS_, MMM_, MJID_), a
   resource name (RID_) and sounds (SFX_). The compiler pools them into one read-only object, lbl_803711E8 (0xC5 bytes),
   so every file of the unit that uses one includes this header. Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (nothing calls it, the linker drops it): the strings in their original order, so that each
   one has its original offset in every file that includes this header. The unit has no code for the first two: they are
   in virtual functions of the item lists (fn_801EE298 and fn_801EEC20, fn_801EF2A0 and fn_801EFC28 for the weapon shop).
   The original compiled those here too, but its linker kept the copies of an earlier unit. */
#pragma push
#pragma force_active off
static void ShopStrPool(const char** p) {
    p[0] = "MESS_NOTHING";                /* 0x00 */
    p[1] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* 0x0D */
    p[2] = "SFX_SYS_CURSOR_WINDOW_MOVE2"; /* 0x29 */
    p[3] = "";                            /* 0x45 */
    p[4] = "MJID_WSHOP";                  /* 0x46 */
    p[5] = "MJID_ISHOP";                  /* 0x51 */
    p[6] = "RID_BASE_SHOP_TALK_CHIP";     /* 0x5C */
    p[7] = "SFX_SYS_MISS1";               /* 0x74 */
    p[8] = "SFX_SYS_SELECT1";             /* 0x82 */
    p[9] = "SFX_SYS_CANCEL1";             /* 0x92 */
    p[10] = "MMM_BUY";                    /* 0xA2 */
    p[11] = "MMM_DENIAL";                 /* 0xAA */
    p[12] = "SFX_SYS_MSG_OK1";            /* 0xB5 */
}
#pragma pop
#endif

#endif
