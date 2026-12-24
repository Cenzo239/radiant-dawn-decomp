#ifndef RI_SSHOP_STR_H
#define RI_SSHOP_STR_H
/* The strings of the second-hand shop screen (0x802020AC..0x80205778): message names (MJID_, MMM_, MESS_), a resource name
   (RID_) and sounds (SFX_). The compiler pools them into one read-only object, lbl_8036FBC0 (0xC1 bytes), so every file of
   the unit that uses one includes this header. Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (nothing calls it, the linker drops it): the strings in their original order, so that each
   one has its original offset in every file that includes this header. The unit has no code for MESS_NOTHING and
   SFX_SYS_CURSOR_WINDOW_MOVE1: they are in virtual functions of the item list (fn_801ED290 and fn_801EDC18 in the table
   lbl_8038E548). The original compiled those here too, but its linker kept the copies of an earlier unit. */
#pragma push
#pragma force_active off
static void SshopStrPool(const char** p) {
    p[0] = "";                             /* 0x00 */
    p[1] = "MJID_SSHOP";                   /* 0x01 */
    p[2] = "RID_BASE_SHOP_TALK_CHIP";      /* 0x0C */
    p[3] = "SFX_SYS_SELECT1";              /* 0x24 */
    p[4] = "SFX_SYS_CANCEL1";              /* 0x34 */
    p[5] = "MMM_SELL";                     /* 0x44 */
    p[6] = "MMM_DENIAL";                   /* 0x4D */
    p[7] = "SFX_SYS_MSG_OK1";              /* 0x58 */
    p[8] = "vector length error";          /* 0x68 */
    p[9] = "MESS_NOTHING";                 /* 0x7C */
    p[10] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* 0x89 */
    p[11] = "SFX_SYS_CURSOR_WINDOW_MOVE2"; /* 0xA5 */
}
#pragma pop
#endif

#endif
