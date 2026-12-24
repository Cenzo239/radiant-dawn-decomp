#ifndef RH_U_8012CB70_H
#define RH_U_8012CB70_H

/* What the per-function files of the unit table file (0x8012CB70-0x8012E264) share: its two variables and the set of sides
   with the constant it holds. The scripts are where their only user is (fn_8012D280.cpp). It defines data: only files whose
   functions are all in that link unit may include it. */
#include "game/rH_80112B48/unit.h"

/* The units of a side: a list linked by Unit.prev and Unit.next. */
struct Team {
    Unit* head;
    Unit* tail;
    int n;
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
extern Team* lbl_804CB814;
}
#else
/* The tables, which fn_8012CB70 creates. */
Unit* lbl_804CB810; /* 254 units; the id of a unit is its index + 1 (UnitGet) */
extern "C" {
Team* lbl_804CB814; /* 11 lists by side (Unit.team[8]); 4 has the unused units, 5 the absent ones */
}
#endif

extern "C" void* memset(void*, int, u32);

/* A set of sides, one flag for each. The value to fill it with comes by reference, so the 0 of SideClear is an object of
   its own (.sdata, lbl_804CA710) that all its uses share. */
static inline void SideFill(u8* tbl, const int& v) {
    memset(tbl, (u8)v, 0xb);
}
static inline void SideClear(u8* tbl) {
    SideFill(tbl, 0);
}
/* Add the sides of a list that ends with 0xff. */
static inline void SideSet(u8* tbl, const u8* a) {
    for (; *a != 0xff; a++) {
        tbl[*a] = 1;
    }
}

#endif
