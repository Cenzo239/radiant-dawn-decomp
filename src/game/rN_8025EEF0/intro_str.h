/* The string pool of the title intro (0x8026A390..0x8026B968), lbl_8037307C, in the original order: the order in which
   the functions of the file first use the strings.
   IntroStringPool is scaffolding: it gives each string its pool offset in every file that includes this header and is
   not game code (dead-stripped at link time). */
#ifndef RN_8025EEF0_INTRO_STR_H
#define RN_8025EEF0_INTRO_STR_H
#if !TARGET_PC
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
extern "C" void IntroStringPool(const char** p) {
    p[0] = "%2d";               /* 0x00 */
    p[1] = "mat_jp";            /* 0x04 */
    p[2] = "mat_en";            /* 0x0B */
    p[3] = "mat_ml";            /* 0x12 */
    p[4] = "FE10Intro.bin";     /* 0x19 */
    p[5] = "intro/intro.cms";   /* 0x27 */
    p[6] = "intro.m";           /* 0x37 */
    p[7] = "FE10Intro";         /* 0x3F */
    p[8] = "BGM_TITLE1";        /* 0x49 */
    p[9] = "EID_UNIT_PROFILE";  /* 0x54 */
    p[10] = "intro/%s.cms";     /* 0x65 */
    p[11] = "EID_INTRO";        /* 0x72 */
    p[12] = "MP_STR";           /* 0x7C */
    p[13] = "MP_MPOW";          /* 0x83 */
    p[14] = "MP_TECH";          /* 0x8B */
    p[15] = "MP_QUICK";         /* 0x93 */
    p[16] = "MP_DEF";           /* 0x9C */
    p[17] = "MP_MDEF";          /* 0xA3 */
}
#pragma pop
#endif
#endif
