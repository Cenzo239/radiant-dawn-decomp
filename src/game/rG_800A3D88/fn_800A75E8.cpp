/* Data tables: the 0x154 entry (table lbl_804CB650) a unit uses, by one of the
   two names of its rule record. Names guessed.
   - fn_800A7370 is the exact neighbour from fn_800A7528.cpp. It has to be
     compiled before fn_800A75E8, as in the original unit: it is the only
     earlier function there with floating-point code, and the load temporaries
     before the first call are r5/r4 only after such a function (r6/r5 else).
   - Saved registers: the lookup's locals in the order e, i, n with a u16 count,
     the rule lookup one inline deeper than that, the name an own local. */
#include "game/rG_800A3D88/types.h"

extern "C" {

extern u8* lbl_804CB650;
extern u8* lbl_804CB698;
extern const f32 lbl_804CD2C8;
extern const f32 lbl_804CD2CC;

int fn_80109A2C(u8**); /* reads one number of a table header; the first is the entry count */
int fn_80291188(const char*, const char*); /* strcmp */

#define TBL_COUNT(n, tbl) { u8* r_ = tbl; n = (u16)fn_80109A2C(&r_); fn_80109A2C(&r_); }
#define TBL_DATA(e, T, tbl) { u8* r_ = tbl; fn_80109A2C(&r_); fn_80109A2C(&r_); e = (T*)r_; }

struct Params {
    u8 pad[0x10];
    u32 flags;
    u8 pad14[4];
    s16 v[1];
};

static inline int Index98(const char* name) {
    if (name == NULL) {
        return 0;
    }
    int n;
    const char** e;
    int i;
    TBL_COUNT(n, lbl_804CB698);
    TBL_DATA(e, const char*, lbl_804CB698);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, *e) == 0) {
            return i;
        }
    }
    return -1;
}

f32 fn_800A7370(Params* self, const char* name) {
    int i = Index98(name);
    if (i < 0) {
        return lbl_804CD2C8;
    }
    return lbl_804CD2CC * self->v[i];
}

struct Entry154 {
    const char* name;
    u8 pad[0x150];
};

struct Rule {
    u8 pad[0xC];
    const char* a; /* 0x0C */
    const char* b; /* 0x10 */
};

struct UnitChr {
    u8 pad[0xEC];
    const char** ec; /* 0xEC: record whose first field is its name */
    const char** f0; /* 0xF0: the same */
};

const char* fn_800F416C(UnitChr*);
Rule* fn_800A7770(const char* f0, const char* ec, const char* id);

/* the body of fn_800A7528 */
static inline Entry154* Find154(const char* name) {
    Entry154* e;
    int i;
    u16 n;
    if (name == NULL) {
        return NULL;
    }
    TBL_COUNT(n, lbl_804CB650);
    TBL_DATA(e, Entry154, lbl_804CB650);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return e;
        }
    }
    return NULL;
}

static inline Rule* FindRule(UnitChr* u) {
    const char* f0;
    const char* ec;
    ec = *u->ec;
    f0 = *u->f0;
    return fn_800A7770(f0, ec, fn_800F416C(u));
}

static inline Rule* GetRule(UnitChr* u) {
    return FindRule(u);
}

Entry154* fn_800A75E8(UnitChr* u, int second) {
    const char* name;
    Rule* r = GetRule(u);
    if (r != NULL) {
        if (second) {
            name = r->b;
            return Find154(name);
        }
        name = r->a;
        return Find154(name);
    }
    return NULL;
}
}
