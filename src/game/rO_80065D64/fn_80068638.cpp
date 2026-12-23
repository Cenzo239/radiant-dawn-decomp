/* fn_80068638 (0x39C): battle BGM table entry test. Exact. Names are guesses.
 * An entry is tested on the chapter, on the name, team and Unit +0xFD of the two units (with `either`, each value may
 * match the other unit instead) and on an event flag.
 * What set the saved registers, each checked by undoing it alone:
 *   - The s8 fields are compared in place. Read into int locals first, `na` drops below the allocator's neighbour
 *     limit as well and the parameters take r31..r29 (51 words differ).
 *   - The names come out of an inline three calls deep, one deeper than flagFind's index, so `nb` is coloured after
 *     that index and before the hash walker (two calls deep: 23 words). The original layering is unknown.
 *   - The flag name has its own local for each test, declared after n1/n2 (`e->flag` in place: 10 words). */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

struct FlagTable {
    u8 pad0[0x144];
    char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];  /* 0x344 */
    u8 bits[0x10];     /* 0x544 */
};

extern "C" {
extern u8 lbl_803CAB38[];
extern int fn_80291188(const char*, const char*); /* strcmp */
extern u32 fn_80076D18(const char*);              /* string hash */
extern char** fn_8006074C(void*);                 /* current chapter */

/* Event flags, as in rC_8004BE18/decls.h */
static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = fn_80076D18(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool flagExists(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagFind(t, name) >= 0;
}

/* Name of the unit's person. */
static inline char* personName(Unit* u) {
    char* name = u->person->name;
    return name;
}
static inline char* unitName(Unit* u) {
    return personName(u);
}
static inline char* battlerName(Unit* u) {
    return unitName(u);
}

struct BattleBgmEnt {
    u32 result;   /* 0 */
    char* chap;   /* 4: chapter, 0 = any */
    char* n1;     /* 8: name of the first unit, 0 = any */
    char* n2;     /* C: name of the second unit, 0 = any */
    char* flag;   /* 10: event flag, 0 = none */
    s8 t1;        /* 14: team of the first unit, < 0 = any */
    s8 t2;        /* 15: team of the second unit */
    s8 s1;        /* 16: Unit +0xFD of the first unit, < 0 = any */
    s8 s2;        /* 17: Unit +0xFD of the second unit */
    u8 val;       /* 18: wanted value of the flag */
    u8 either;    /* 19: the units may be swapped */
};

#pragma use_lmw_stmw on
BOOL fn_80068638(const BattleBgmEnt* e, Unit* a, Unit* b) {
    char* na = battlerName(a);
    char* nb = battlerName(b);
    if (e->chap != 0 && fn_80291188(e->chap, *fn_8006074C(lbl_803CAB38)) != 0) {
        return 0;
    }
    char* n1 = e->n1;
    if (n1 != 0 && fn_80291188(n1, na) != 0) {
        if (!e->either) {
            return 0;
        }
        if (fn_80291188(n1, nb) != 0) {
            return 0;
        }
    }
    if (e->t1 >= 0 && e->t1 != a->team[8]) {
        if (!e->either) {
            return 0;
        }
        if (e->t1 != b->team[8]) {
            return 0;
        }
    }
    if (e->s1 >= 0 && e->s1 != a->fd) {
        if (!e->either) {
            return 0;
        }
        if (e->s1 != b->fd) {
            return 0;
        }
    }
    char* n2 = e->n2;
    if (n2 != 0 && fn_80291188(n2, nb) != 0) {
        if (!e->either) {
            return 0;
        }
        if (fn_80291188(n2, na) != 0) {
            return 0;
        }
    }
    if (e->t2 >= 0 && e->t2 != b->team[8]) {
        if (!e->either) {
            return 0;
        }
        if (e->t2 != a->team[8]) {
            return 0;
        }
    }
    if (e->s2 >= 0 && e->s2 != b->fd) {
        if (!e->either) {
            return 0;
        }
        if (e->s2 != a->fd) {
            return 0;
        }
    }
    char* f1 = e->flag;
    if (f1 != 0 && !flagExists((FlagTable*)lbl_803CAB38, f1)) {
        return 0;
    }
    char* f2 = e->flag;
    if (f2 != 0 && (e->val != 0) != flagGet((FlagTable*)lbl_803CAB38, f2)) {
        return 0;
    }
    return 1;
}
}
