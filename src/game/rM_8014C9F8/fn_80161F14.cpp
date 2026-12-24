/* fn_80161F14: AI, target filter (vtable lbl_803872F8 in fn_80161E04.cpp): v passes if it is hostile to the unit, and only
 * if the kind of the unit's side (lbl_803CAB38 + 0x14, one byte per side) is 0 or 1.
 * What makes it match: the kind is read through an inline that takes the filter (Kind(f) reads f->u->team itself), so
 * me->team is loaded again for the SameB call. */
#include "game/rM_8014C9F8/ai.h"

struct F {
    void* vt;
    Unit* u;   /* 0x4 */
    char** s;  /* 0x8 */
    u8 k;      /* 0xC */
};

extern "C" {

extern int fn_8010E398(void*, void*);
extern u8 lbl_803CAB38[];

static inline BOOL SameB(Unit* a, Unit* b) {
    return (u8)fn_8010E398(a->team, b->team) == 1;
}

static inline u8 Kind(const F* f) { return (lbl_803CAB38 + f->u->team[8])[0x14]; }

#pragma use_lmw_stmw off
int fn_80161F14(const F* f, Unit* v) {
    Unit* me = f->u;
    BOOL t = 0;
    int r;
    switch (Kind(f)) {
    case 0:
    case 1:
        t = 1;
        break;
    }
    r = 0;
    if (t && SameB(me, v)) {
        r = 1;
    }
    return r;
}

}
