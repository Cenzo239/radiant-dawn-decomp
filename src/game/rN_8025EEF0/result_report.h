#ifndef RN_8025EEF0_RESULT_REPORT_H
#define RN_8025EEF0_RESULT_REPORT_H
/* Result report (process "E_ResultReport", 0x8028784C-0x802889D8): one row for each chapter that was won. This header has
   the string pool, the state block and the variables of the original file. Only files of this unit may include it, because
   it defines the variables. The process script stands in fn_802889AC.cpp. */
#include "game/rN_8025EEF0/calls.h"

/* The strings of the functions are one pool, lbl_80373CF0, in the order in which the file first uses them. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): it gives each string its original offset in every file that
   includes this header. */
extern "C" void ResultReportStrPool(const char** p) {
    p[0] = "MESS_RESREPO_NONE";                /* 0x00 */
    p[1] = "%6d";                              /* 0x12 */
    p[2] = "window/resultreport/resultreport"; /* 0x16 */
    p[3] = ".cms";                             /* 0x37 */
    p[4] = "%s%s";                             /* 0x3C */
    p[5] = "MESS_RESREPO_RETURN";              /* 0x41 */
    p[6] = "%s%s %s%s";                        /* 0x55 */
    p[7] = "MESS_RESREPO_SCROLL";              /* 0x5F */
    p[8] = "SFX_SYS_CANCEL1";                  /* 0x73 */
    p[9] = "SFX_SYS_CURSOR_WINDOW_MOVE1";      /* 0x83 */
    p[10] = "";                                /* 0x9F */
}
#endif

/* One row, filled by fn_8006054C from the record of a chapter */
struct ReportRow {
    u8 chapter;             /* 0x0 number for fn_8010B094 */
    u8 pad1;
    s16 person;             /* 0x2 number for fn_8010B1B4, no such person: "MESS_RESREPO_NONE" */
    int value;              /* 0x4 the number in the last column */
};

/* The state of the process, 0x29C bytes */
struct ResultReport {
    void* tex;              /* 0x000 window/resultreport/resultreport.cms */
    void* bar;              /* 0x004 the scroll bar */
    s16 n;                  /* 0x008 number of rows */
    u8 padA[2];
    ReportRow rows[0x40];   /* 0x00C */
    s16 t, tMax;            /* 0x20C frames left of the scroll, frames in all */
    f32 cur, from, to;      /* 0x210 first line of the list: now, at the start and at the end of the scroll */
    char text[0x80];        /* 0x21C the help line */
};

struct ResultReportProc { u8 pad[0x30]; ResultReport* m30; };

struct Rect16 { s16 x, y, w, h; };

/* The variables of the original file, .sbss 0x804CC0D0..0x804CC0E8, in its order. */
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern ResultReportProc* lbl_804CC0D0;
extern ResultReport* lbl_804CC0D4;
extern s8 lbl_804CC0D8;
extern Rect16 lbl_804CC0E0;
#else
ResultReportProc* lbl_804CC0D0;
ResultReport* lbl_804CC0D4;
s8 lbl_804CC0D8;            /* lbl_804CC0E0 is constructed (it is a static of fn_80287B54) */
Rect16 lbl_804CC0E0;        /* clip rectangle of the list */
#endif
}

#endif
