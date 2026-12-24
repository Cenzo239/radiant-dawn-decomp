#ifndef RI_ASSIGN_SKILL_H
#define RI_ASSIGN_SKILL_H

/* The strings of the "assign skill" screen (0x8022516C-0x802291A8): message ids (MESS_ of the caption and the help bar,
 * MH_ of a pop-up) and sounds. The compiler pools them into one object (lbl_80371E1C, 0x154 bytes), so every file of the
 * unit that uses one includes this header. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
extern "C" void AssignSkillStrPool(const char** p) {
    p[0] = "MESS_EDU_SKL_SELECTUNIT";    /* 0x000 */
    p[1] = "";                           /* 0x018 */
    p[2] = "MESS_EDU_SKL_HELP00";        /* 0x019 */
    p[3] = "MH_EDU_SKL_NONE_NG";         /* 0x02D */
    p[4] = "SFX_SYS_SELECT1";            /* 0x040 */
    p[5] = "SFX_SYS_CANCEL1";            /* 0x050 */
    p[6] = "MESS_EDU_SKL_SELECTOP";      /* 0x060 */
    p[7] = "MESS_EDU_SKL_HELP01";        /* 0x076 */
    p[8] = "MESS_EDU_SKL_SELECTSKILL";   /* 0x08A */
    p[9] = "MH_EDU_SKL_DUP_NG";          /* 0x0A3 */
    p[10] = "MH_EDU_SKL_CAPACITY_NG";    /* 0x0B5 */
    p[11] = "MH_EDU_SKL_ITEM_NG";        /* 0x0CC */
    p[12] = "MESS_EDU_SKL_GET_CONFIRM";  /* 0x0DF */
    p[13] = "MESS_COMMON_HELP00";        /* 0x0F8 */
    p[14] = "MH_EDU_SKL_FIXED_NG";       /* 0x10B */
    p[15] = "MH_EDU_SKL_ITEMCAP_NG";     /* 0x11F */
    p[16] = "MESS_EDU_SKL_DROP_CONFIRM"; /* 0x135 */
}
#endif

#endif
