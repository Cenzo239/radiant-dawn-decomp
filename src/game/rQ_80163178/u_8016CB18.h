/* AI: the visitors of the three original files 0x8016CB18..0x80175294. A visitor is a small object that a search makes on
 * its stack: vtable, the unit that searches, and what it looks for. The map functions fn_800392FC..fn_800398E0 call it for
 * units or for tiles, and it puts the ones that it accepts in the list lbl_803E7320. Names are guesses. */
#ifndef RQ_U_8016CB18_H
#define RQ_U_8016CB18_H
#include "game/rQ_80163178/types.h"

/* The vtable of a visitor class, written as data: no RTTI (two zero words), then the function for a unit and the one for a
 * tile. A class has only one of them, or both; the other is the empty one of the base class. The code that makes a
 * visitor stores the address of its table. */
typedef void (*VisitUnit)(void* self, Unit* v);
typedef void (*VisitTile)(void* self, s8 x, s8 y);
struct VisitorVt {
    void* rtti;
    int offset;
    VisitUnit visitUnit;
    VisitTile visitTile;
};

class Filter;

/* Visitor of tiles that goes on to the units beside each of them. There are two classes: lbl_80387790 (fn_8016CB18.cpp)
 * and lbl_803877C0 (fn_8016D070.cpp). */
struct BesideVisitor {
    void* vt;  /* 0x0 */
    Unit* u;   /* 0x4: the unit that searches */
    Filter* f; /* 0x8: takes a unit or not */
    s8 x;      /* 0xC: the tile */
    s8 y;      /* 0xD */
    BesideVisitor(void* v, Unit* unit, Filter* filter) {
        f = filter;
        vt = v;
        u = unit;
    }
};

extern "C" {
void fn_8003CA18(void* self, Unit* v);    /* visitUnit of the base class */
void fn_8003CA1C(void* self, s8 x, s8 y); /* visitTile of the base class */
}

#endif
