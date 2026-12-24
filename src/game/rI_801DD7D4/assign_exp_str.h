#ifndef RI_ASSIGN_EXP_STR_H
#define RI_ASSIGN_EXP_STR_H
/* The strings of the bonus experience screen (0x8021F5C4..0x80221FD8): message names (MESS_ of the caption and the help
   bar, MH_ of a pop-up) and sounds. The compiler pools them into one read-only object, lbl_80371CCC (0xE4 bytes), so
   every file of the unit that uses one includes this header. Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (never called, dead-stripped at link time): the strings in their original order, which is the
   order of their first use, so that each one has its original offset in every file that includes this header. */
#pragma push
#pragma force_active off
static void AssignExpStrPool(const char** p) {
    p[0] = "MESS_EDU_EXP_SELECTUNIT";      /* 0x00 */
    p[1] = "";                             /* 0x18 */
    p[2] = "MESS_EDU_EXP_HELP00";          /* 0x19 */
    p[3] = "MH_EDU_EXP_LIMIT_NG";          /* 0x2D */
    p[4] = "MH_EDU_EXP_BONUS_NG";          /* 0x41 */
    p[5] = "SFX_SYS_SELECT1";              /* 0x55 */
    p[6] = "SFX_SYS_CANCEL1";              /* 0x65 */
    p[7] = "MESS_EDU_EXP_ASSIGN";          /* 0x75 */
    p[8] = "MESS_EDU_EXP_HELP01";          /* 0x89 */
    p[9] = "MH_EDU_ASSIGN_EXP";            /* 0x9D */
    p[10] = "MESS_EDU_EXP_ASSIGN_CONFIRM"; /* 0xAF */
    p[11] = "MESS_COMMON_HELP00";          /* 0xCB */
}
#pragma pop
#endif

#endif
