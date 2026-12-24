#ifndef RN_8025EEF0_STAFFROLL_H
#define RN_8025EEF0_STAFFROLL_H
/* Staff roll (process "StaffRollProc", 0x802889D8-0x8028A540): the string pool and two helpers its files share. Only files of
   this unit may include it. The table of archives and the process script stand in fn_80288A98.cpp. */
#include "game/rN_8025EEF0/calls.h"

extern "C" {
u8* fn_8012CE54(const char* s);     /* the unit of a character, 0: never joined */
}

static inline BOOL hasNl(const char* s) {
    int i;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '\n') {
            return 1;
        }
    }
    return 0;
}

/* These two are not static: a string literal of such an inline is a weak, writable object behind the unit's other data, one
   for all users. The function the compiler reads last comes first, and in it the last literal (0x80392E98, 0x80392EA4,
   0x80392EBC). The names are guesses and must be unique in the link. */

/* Has the right column of line i a second line? The id of the text is printed over the literal. */
inline BOOL staffRollTwoLines(int i) {
    char* id = "MED_STAFFROLL_?000_?";
    fn_80290DDC(id, "MED_STAFFROLL_L%03d_R", i);
    return hasNl(fn_800D0864(id));
}

/* Did this character join, and is he not dead (class kind 6)? */
inline BOOL staffRollErlanAlive() {
    u8* u = fn_8012CE54("PID_ERLAN");
    BOOL b = 0;
    if (u != 0 && (*(u8**)(u + 0xF4))[8] != 6) {
        b = 1;
    }
    return b;
}

/* The strings of the functions are one pool, lbl_80373ECC, in the order in which the file first uses them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): it gives each string its original offset in every file that
   includes this header. */
extern "C" void StaffRollStrPool(const char** p) {
    p[0] = "ending.m";                          /* 0x000 */
    p[1] = "StaffRollData.bin";                 /* 0x009 */
    p[2] = "MED_STAFFROLL_LINES";               /* 0x01B */
    p[3] = "LBL_STAFFROLL_SOUND1A";             /* 0x02F */
    p[4] = "LBL_STAFFROLL_SOUND1B";             /* 0x045 */
    p[5] = "LBL_STAFFROLL_SND_BEGIN1";          /* 0x05B */
    p[6] = "LBL_STAFFROLL_SNDOUT_BEGIN1";       /* 0x074 */
    p[7] = "LBL_STAFFROLL_SNDOUT_TIME1";        /* 0x090 */
    p[8] = "LBL_STAFFROLL_SNDNEXT1";            /* 0x0AB */
    p[9] = "LBL_STAFFROLL_SOUND2A";             /* 0x0C2 */
    p[10] = "LBL_STAFFROLL_SOUND2B";            /* 0x0D8 */
    p[11] = "LBL_STAFFROLL_SND_BEGIN2";         /* 0x0EE */
    p[12] = "LBL_STAFFROLL_SNDOUT_BEGIN2";      /* 0x107 */
    p[13] = "LBL_STAFFROLL_SNDOUT_TIME2";       /* 0x123 */
    p[14] = "LBL_STAFFROLL_SNDNEXT2";           /* 0x13E */
    p[15] = "LBL_STAFFROLL_SCROLLSPEED";        /* 0x155 */
    p[16] = "LBL_STAFFROLL_SCROLLWAIT_BEGIN";   /* 0x16F */
    p[17] = "LBL_STAFFROLL_SCROLLWAIT_END";     /* 0x18E */
    p[18] = "LBL_STAFFROLL_LYRIC";              /* 0x1AB */
    p[19] = "MED_STAFFROLL_TITLE";              /* 0x1BF */
    p[20] = "MED_STAFFROLL_?000_?";             /* 0x1D3 */
    p[21] = "MED_STAFFROLL_L%03d_L";            /* 0x1E8 */
    p[22] = "MED_STAFFROLL_L%03d_C";            /* 0x1FE */
    p[23] = "MED_STAFFROLL_L%03d_R";            /* 0x214 */
    p[24] = "MED_STAFFROLL_COPY1";              /* 0x22A */
    p[25] = "MED_STAFFROLL_COPY2";              /* 0x23E */
    p[26] = "MED_STAFFROLL_COPY3";              /* 0x252 */
    p[27] = "MED_STAFFROLL_COPY4";              /* 0x266 */
    p[28] = "MED_STAFFROLL_COPY5";              /* 0x27A */
}
#endif

#endif
