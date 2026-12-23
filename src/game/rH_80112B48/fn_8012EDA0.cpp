/* Support links: break the support between a unit and one person, on both sides
   (proposed name: UnitClearSupport). */
#include "game/rH_80112B48/types.h"
extern "C" {
struct SupEnt {
    void* person;
    u8 pad4[4];
};
struct SupData {
    u8 pad0[4];
    u32 n;
    SupEnt e[1];
};
struct SPer {
    u8 pad0[0xdc];
    SupData* sup;
};
struct SUnit {
    u8 pad0[0xec];
    SPer* person;
    u8 padF0[0x2fc - 0xf0];
    SPer* pair; /* 0x2FC: person of the bonded partner */
    u8 sup[0x48];
};
extern SUnit* fn_8012CECC(void*);
/* The list is always reached through these two accessors: the pair of nested inlines is what makes
   CW reload +0xDC on every test of the search loop while it hoists +0xEC. */
static inline SPer* Per(SUnit* u) {
    return u->person;
}
static inline SupData* Sup(SPer* p) {
    return p->sup;
}
/* fn_8012E830 */
static inline u8 SupCount(SUnit* u) {
    SupData* d = Sup(Per(u));
    if (d == 0) {
        return 0;
    }
    return d->n;
}
static inline void* SupPid(SUnit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return Sup(Per(u))->e[i].person;
}
/* fn_8012E944 */
static inline s8 SupIdx(SUnit* u, void* pid) {
    s8 r = -1;
    int i;
    for (i = 0; i < SupCount(u); i++) {
        if (SupPid(u, i) == pid) {
            r = i;
            break;
        }
    }
    return r;
}
/* fn_8012E9B4 */
static inline s8 SupIdxUnit(SUnit* a, SUnit* b) {
    return SupIdx(a, Per(b));
}
/* The same search with the counter declared first: in the partner's copy the original gives the
   result a lower register than the counter. */
static inline s8 SupIdxPartner(SUnit* u, void* pid) {
    int i;
    s8 r = -1;
    for (i = 0; i < SupCount(u); i++) {
        if (SupPid(u, i) == pid) {
            r = i;
            break;
        }
    }
    return r;
}
/* fn_8012ED88 */
static inline void SupClear(SUnit* u, int i) {
    if (i >= 0) {
        u->sup[i] = 0;
    }
}
void fn_8012EDA0(SUnit* u, void* pid) {
    SUnit* o = fn_8012CECC(pid);
    s8 a;
    s8 b;
    if (Sup(Per(u)) == 0) {
        return;
    }
    if (u->pair == Per(o)) {
        u->pair = 0;
        o->pair = 0;
    }
    a = SupIdxUnit(u, o); /* one inline level deeper than b, so its locals are coloured after b's */
    b = SupIdxPartner(o, Per(u));
    SupClear(u, a);
    SupClear(o, b);
}
}
