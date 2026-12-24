#ifndef RI_SUPPORT_STR_H
#define RI_SUPPORT_STR_H
/* The strings of the support screen (0x80213B4C..0x802167C8): message names (MESS_, MH_, MMM_) and sounds (SFX_). The
   compiler pools them into one read-only object, lbl_803712F8 (0x180 bytes), so every file of the unit that uses one
   includes this header. Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (never called, dead-stripped at link time): the strings in their original order, which is the
   order of their first use, so that each one has its original offset in every file that includes this header. */
#pragma push
#pragma force_active off
static void SupportStrPool(const char** p) {
    p[0] = "MESS_SUPPORT_ASK_SELUNIT";  /* 0x000 */
    p[1] = "";                          /* 0x019 */
    p[2] = "MESS_SUPPORT_HELP00";       /* 0x01A */
    p[3] = "MH_SUPPORT_NOSUPPORT_NG";   /* 0x02E */
    p[4] = "SFX_SYS_SELECT1";           /* 0x046 */
    p[5] = "SFX_SYS_CANCEL1";           /* 0x056 */
    p[6] = "MESS_SUPPORT_ASK_TGTUNIT";  /* 0x066 */
    p[7] = "MESS_SUPPORT_HELP01";       /* 0x07F */
    p[8] = "MH_SUPPORT_NOUNIT_NG";      /* 0x093 */
    p[9] = "MH_SUPPORT_NOREL_NG";       /* 0x0A8 */
    p[10] = "MMM_SUP_DEL";              /* 0x0BC */
    p[11] = "MMM_SUP_UP";               /* 0x0C8 */
    p[12] = "MESS_SUPPORT_ASK_ON";      /* 0x0D3 */
    p[13] = "MESS_COMMON_HELP00";       /* 0x0E7 */
    p[14] = "MESS_SUPPORT_ASK_CONFIRM"; /* 0x0FA */
    p[15] = "MESS_SUPPORT_LV_C";        /* 0x113 */
    p[16] = "SFX_FF_ITEM_GET1";         /* 0x125 */
    p[17] = "MESS_SUPPORT_LV_B";        /* 0x136 */
    p[18] = "MESS_SUPPORT_LV_A";        /* 0x148 */
    p[19] = "MESS_SUPPORT_LV_N";        /* 0x15A */
    p[20] = "SFX_FF_ITEM_LOST1";        /* 0x16C */
}
#pragma pop
#endif

#endif
