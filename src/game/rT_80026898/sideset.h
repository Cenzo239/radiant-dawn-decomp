#ifndef RT_SIDESET_H
#define RT_SIDESET_H

/* Set of the sides (0-10) whose units a loop takes: one byte per side, indexed with f4[8] of a unit. No data here: files
   of several link units include this header. */
#include "game/rT_80026898/types.h"

extern "C" void* memset(void*, int, int);

/* std::fill_n: the value goes by reference, so the compiler makes an object of the 0 that clearSides passes (.sdata,
   lbl_804CA0A0 in the battle map's main file). There is one per file because the call stands in one inline function. */
static inline void fillSides(u8* first, int n, const int& value) { memset(first, (u8)value, n); }
static inline void clearSides(u8* m) { fillSides(m, 0xb, 0); }

/* Adds the sides of a list that ends with 0xFF. */
static inline void markAll(u8* m, u8* q) {
    u8 c;
    while ((c = *q) != 0xff) {
        m[c] = 1;
        q++;
    }
}

#endif
