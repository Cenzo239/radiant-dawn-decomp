#ifndef RN_8025EEF0_UNIT_RANKING_H
#define RN_8025EEF0_UNIT_RANKING_H
/* Unit ranking (process "E_UnitRanking", 0x80283B08-0x80287834): the helpers its files share. Names guessed. Only files of
   this unit include it. The table of archives and the process script stand in fn_80283BC8.cpp.

   The helpers with strings are not static: a string literal of such an inline is a weak, writable object behind the
   unit's other data, one for all users. The function the compiler reads last comes first, and in it the last literal:
   that is the order of 0x80392D00-0x80392D50 and 0x804CAB58-0x804CAB78, so these functions stand here from the end of
   the data to its start. Their names must be unique in the link. */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {
extern char __files[];                                  /* FILE table; +0xA0 is stderr */
int fn_80290B48(void* file, const char* fmt, ...);      /* fprintf */
void fn_80291BD0(void);                                 /* abort */
void* fn_80079150(u32 size);                            /* operator new */
void* memset(void* p, int v, u32 n);
void fn_80080508(C4* c);
void* fn_8010B094(int a);                               /* a chapter by number */
const char* fn_80092904(void* p);                       /* its title */
const char* fn_8009285C(void* p);                       /* its part and number */
}

/* The chapter in which the unit fell */
inline void unitRankChapter(char* buf, u8* u) {
    void* v = fn_8010B094(u[0x38E]);
    fn_80290DDC(buf, "%s %s", fn_8009285C(v), fn_80092904(v));
}

/* That it fell; the text depends on flag 0x20 */
inline void unitRankDefeat(char* buf, u8* u) {
    if (*(u32*)(u + 0x10C) & 0x20) {
        fn_80290DDC(buf, "%s", fn_800D0864("WRR_DEFEAT2"));
    } else {
        fn_80290DDC(buf, "%s", fn_800D0864("WRR_DEFEAT"));
    }
}

/* Both in one line */
inline void unitRankChapterDefeat(char* buf, u8* u) {
    void* v = fn_8010B094(u[0x38E]);
    if (*(u32*)(u + 0x10C) & 0x20) {
        fn_80290DDC(buf, "%s %s%s", fn_8009285C(v), fn_80092904(v), fn_800D0864("WRR_DEFEAT2"));
    } else {
        fn_80290DDC(buf, "%s %s%s", fn_8009285C(v), fn_80092904(v), fn_800D0864("WRR_DEFEAT"));
    }
}

/* std::fill_n: the value is a reference, so the compiler makes an object of the 0 the call passes (0x804CAB50) */
static inline void fillBytes(u8* first, u32 n, const int& value) { memset(first, (u8)value, n); }

/* Marks the affiliations of a list that ends with 0xFF */
static inline void unitRankMark(u8* marked, const u8* list) {
    int k;
    fillBytes(marked, 0xB, 0);
    for (k = 0; list[k] != 0xFF; k++) marked[list[k]] = 1;
}

/* Text colour: this one with other values for red, green and blue */
static C4 unitRankBlack = {0, 0, 0, 0xFF}; /* 0x804CAB54 */
static inline void unitRankColour(u8 r, u8 g, u8 b) {
    C4 a;
    C4 c = unitRankBlack;
    c.r = r;
    c.g = g;
    c.b = b;
    *(u32*)&a = *(u32*)&c;
    fn_80080508(&a);
}

/* Room for n rows of the ranking (8 bytes each) */
inline void* unitRankAlloc(u32 n) {
    void* mem = fn_80079150(n * 8);
    if (mem == 0) {
        fn_80290B48(__files + 0xA0, "Memory allocation failure");
        fn_80291BD0();
    }
    return mem;
}

#endif
