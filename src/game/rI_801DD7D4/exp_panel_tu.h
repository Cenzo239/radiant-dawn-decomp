#ifndef RI_EXP_PANEL_TU_H
#define RI_EXP_PANEL_TU_H
/* The bonus experience window and the item and unit panels of the unit pages (0x8021D964..0x8021F2CC, weak functions up
   to 0x8021F5C4): the string literals of one original translation unit, pooled into one read-only object (lbl_80371B80,
   0x138 bytes). Only this unit's files include it. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
   its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void ExpPanelStrPool(const char** p) {
    p[0] = "+0000";
    p[1] = "+%4d";
    p[2] = "MESS_EDU_EXP_BONUS";
    p[3] = "%s #C%02x%6d#c P";
    p[4] = "%s #C%02x%9d#c P";
    p[5] = "--";
    p[6] = "%2d";
    p[7] = "        ";
    p[8] = "    ";
    p[9] = "%s #C01%2d#c%s%s #C01%s";
    p[10] = "BMI_LV";
    p[11] = "BMI_EX";
    p[12] = "%s #C%02x%2d#c%s%s #C01%s";
    p[13] = "SFX_SYS_ALLOT_EVENT_EXP1";
    p[14] = "\n";
    p[15] = "";
    p[16] = "SFX_SYS_CAPACITY_UP1";
    p[17] = "MESS_EDU_SKL_SKILLITEM";
    p[18] = "\x81""|\x81""|\x81""|"; /* three full-width dashes */
    p[19] = "MESS_SHOPINFO_NUM";
    p[20] = "MESS_SHOPINFO_HAVE";
    p[21] = "#E#C%02x%s#c  %2d / #C%02x%2d#c";
    p[22] = "MD_CAPA_E";
}
#endif

#endif
