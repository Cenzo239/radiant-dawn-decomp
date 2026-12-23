/* fn_801197F4 (0xD4): `val` of entry i of a support list minus the level stored for that pair of
 * characters, limited to 0..4. Proposed name (inferred): SupportData_GetRemaining.
 * The value is an s8 all the way: `s8 -= s8` is computed without a new sign extension, so the extsb
 * comes at each use. The u8 list field extends at the assignment, and the const parameter lets the
 * load go above the last register save. */
#include "game/rH_80112B48/types.h"

extern "C" {

/* Support pair: two characters and their level. */
struct SupEnt {
    void* a;
    void* b;
    s8 c;
    u8 pad9[3];
};

struct SupItem {
    void* pid;
    u8 flag;
    u8 val;
    u8 pad6[2];
};

struct SupData {
    void* pid;
    int count;
    SupItem e[1];
};

extern SupEnt lbl_80412C18[0x60];
extern int lbl_804CB80C;
extern void* fn_8010B1D8(void*);

static inline s8 SupGet(void* a, void* b) {
    int i;
    void* t;
    SupEnt* e;
    int n;
    s8 r;
    n = lbl_804CB80C;
    e = lbl_80412C18;
    for (i = 0, r = 0; i < n; i++, e++) {
        t = e->a;
        if ((a == t && b == e->b) || (a == e->b && b == t)) {
            r = e->c;
            break;
        }
    }
    return r;
}

s8 fn_801197F4(const SupData* p, int i) {
    s8 v = p->e[i].val;
    void* a = fn_8010B1D8(p->pid);
    v -= SupGet(a, p->e[i].pid);
    if (v > 4) {
        v = 4;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

}
