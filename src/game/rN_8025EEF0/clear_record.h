#ifndef RN_8025EEF0_CLEAR_RECORD_H
#define RN_8025EEF0_CLEAR_RECORD_H
/* Clear record screen (ClearRecordProc, 0x80280F1C-0x802828B4): the types and helpers its files share.
   The helpers stand in the order their constants have in .sdata2 (from 0x804D0810): the {0, 0, 0, 0xFF} template of
   cola, the 0.0f and the int conversion constant of go, the 2.0f of tend. go and tend are plain static functions:
   the compiler inlines their calls, but also compiles them on their own, and that is where their constants are made.
   The table of archives and the process script are in fn_80280F1C.cpp. */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

/* One row of the list */
struct Rec {
    u8 pad0[8];
    u8 kind;                /* -1: empty row */
    u8 lv;
    s16 id;
    u32 pts;
    u32 pad10;
    u32 time;
};

struct RecScr {
    u8 pad[0x30];
    void* tex;
    u8 pad34[8];
    f32 cur, from, to;      /* 0x3C: scroll position */
    u16 t, tMax;
    u8 m4C, m4D, m4E;       /* first row, number of rows, frame counter */
    u8 pad4F;
    void* m50;              /* scroll bar */
    Rec* list;
    int count;
};

extern "C" {
void fn_80253EE4(const char* s, f32 v);
void fn_80080508(C4* c);
void fn_80080A94(f32 s);
void fn_80080ABC(f32 s, int a);
void fn_80080C24(const char* s);
}

/* Text or picture colour, opaque */
static inline void cola(u8 r, u8 g, u8 b) {
    C4 a;
    C4 c = {r, g, b, 0xFF};
    *(u32*)&a = *(u32*)&c;
    fn_80080508(&a);
}

/* The sounds and texts of the screen. Not static: each string literal of such an inline is a writable object of its own
   behind the unit's other data, weak and named after the function, so the names must be unique in the link. The function
   the compiler reads last comes first, and in it the last literal: that is the order of 0x80392B80-0x80392C18 and
   0x804CAB20-0x804CAB50, so the functions stand here from the end of the data to its start. (The original had the strings
   in the bodies of its class.) */
inline void clearRecPlayCancel() { fn_80253EE4("SFX_SYS_CANCEL1", 0.0f); }
inline void clearRecPlayMove() { fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f); }
inline void clearRecTitle(char* buf) { fn_80290DDC(buf, fn_800D0864("MRR_NAVI_SELECT")); }
inline void clearRecLap(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MRR_LAP")); }
inline void clearRecName(char* buf, const char* name) { fn_80290DDC(buf, "%s", name); }
inline void clearRecManiac(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MR_MANIACMODE")); }
inline void clearRecHard(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MR_HARDMODE")); }
inline void clearRecNormal(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MR_NORMALMODE")); }
inline void clearRecTime(char* buf, u32 s) { /* the two characters between the numbers are full-width colons */
    fn_80290DDC(buf, "%02d\x81\x46%02d\x81\x46%02d", s / 3600, (s % 3600) / 60, s % 60);
}
inline void clearRecNumber(char* buf, u32 n) { fn_80290DDC(buf, "%d", n); }
inline void clearRecHelpScroll(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MRR_HELP0")); }
inline void clearRecHelp(char* buf) { fn_80290DDC(buf, "%s", fn_800D0864("MRR_HELP")); }

/* Scroll to row k in t frames */
static void go(RecScr* o, u16 k, u16 t) {
    f32 w = k * -0x46;
    o->m4C = k;
    o->from = o->cur;
    o->to = w;
    o->tMax = t;
    o->t = t;
    clearRecPlayMove();
}

/* Print the text b with the colour p and the scale s */
static void tend(const C4* p, f32 s, const char* b) {
    C4 c = *p;
    fn_80080508(&c);
    fn_80080A94(s);
    fn_80080ABC(2.0f, 1);
    fn_80080C24(b);
    fn_80080308();
}

#endif
