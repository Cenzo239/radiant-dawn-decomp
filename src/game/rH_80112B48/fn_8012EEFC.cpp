/* Support links: break every support of a unit, on both sides (proposed name: UnitClearAllSupports). */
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
/* fn_8012E854 */
static inline SUnit* SupUnit(SUnit* u, int i) {
    if (i < 0) {
        return 0;
    }
    return fn_8012CECC(SupPid(u, i));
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
/* fn_8012ED88 */
static inline void SupClear(SUnit* u, int i) {
    if (i >= 0) {
        u->sup[i] = 0;
    }
}
void fn_8012EEFC(SUnit* u) {
    int i;
    if (Sup(Per(u)) == 0) {
        return;
    }
    u->pair = 0;
    for (i = 0; i < SupCount(u); i++) {
        SUnit* o = SupUnit(u, i);
        if (o) {
            s8 k = SupIdx(o, Per(u));
            if (k >= 0) {
                SupClear(u, i);
                SupClear(o, k);
                if (o->pair == Per(u)) {
                    o->pair = 0;
                }
            }
        }
    }
}
}
