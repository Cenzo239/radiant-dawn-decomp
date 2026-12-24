#ifndef RN_8025EEF0_CLEAR_RECORD_H
#define RN_8025EEF0_CLEAR_RECORD_H
/* Clear record screen (ClearRecordProc, 0x80280F1C-0x802828B4): the types and helpers its files share.
   The helpers stand in the order their constants have in .sdata2 (from 0x804D0810): the {0, 0, 0, 0xFF} template of
   cola, the 0.0f and the int conversion constant of go, the 2.0f of tend. go and tend are plain static functions:
   the compiler inlines their calls, but also compiles them on their own, and that is where their constants are made. */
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
extern char lbl_80392BE8[];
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

/* Scroll to row k in t frames */
static void go(RecScr* o, u16 k, u16 t) {
    f32 w = k * -0x46;
    o->m4C = k;
    o->from = o->cur;
    o->to = w;
    o->tMax = t;
    o->t = t;
    fn_80253EE4(lbl_80392BE8, 0.0f);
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
